// 纯规则层实现（C 风格）；详细说明见 GameRules.h。
#include "GameRules.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void set_error(char* error, int error_size, const char* message) {
    if (error != NULL && error_size > 0) {
        snprintf(error, (size_t)error_size, "%s", message);
    }
}

static bool trimmed_nonempty(const char* text) {
    const char* left;
    const char* right;
    if (text == NULL) {
        return false;
    }
    left = text;
    while (*left == ' ' || *left == '\t' || *left == '\r' || *left == '\n') {
        ++left;
    }
    right = text + strlen(text);
    while (right > left && (right[-1] == ' ' || right[-1] == '\t' || right[-1] == '\r' || right[-1] == '\n')) {
        --right;
    }
    return right > left;
}

static bool has_edge_space(const char* text) {
    size_t len;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    len = strlen(text);
    return text[0] == ' ' || text[0] == '\t' || text[0] == '\r' || text[0] == '\n' ||
           text[len - 1] == ' ' || text[len - 1] == '\t' || text[len - 1] == '\r' || text[len - 1] == '\n';
}

static bool all_digits(const char* text, int start, int count) {
    int i;
    for (i = 0; i < count; ++i) {
        if (!isdigit((unsigned char)text[start + i])) {
            return false;
        }
    }
    return true;
}

static bool parse_date(const char* date, int* year, int* month, int* day) {
    if (date == NULL || strlen(date) != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    if (!all_digits(date, 0, 4) || !all_digits(date, 5, 2) || !all_digits(date, 8, 2)) {
        return false;
    }
    *year = (date[0] - '0') * 1000 + (date[1] - '0') * 100 + (date[2] - '0') * 10 + (date[3] - '0');
    *month = (date[5] - '0') * 10 + (date[6] - '0');
    *day = (date[8] - '0') * 10 + (date[9] - '0');
    return true;
}

static int days_in_month(int year, int month) {
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2) {
        bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return leap ? 29 : 28;
    }
    return days[month - 1];
}

static long long days_from_civil(int year, int month, int day) {
    long long y = year;
    long long m = month;
    long long d = day;
    long long era;
    long long yoe;
    long long doy;
    long long doe;
    y -= m <= 2;
    era = (y >= 0 ? y : y - 399) / 400;
    yoe = y - era * 400;
    doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

static void civil_from_days(long long days, int* year, int* month, int* day) {
    long long z = days + 719468;
    long long era = (z >= 0 ? z : z - 146096) / 146097;
    long long doe = z - era * 146097;
    long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long y = yoe + era * 400;
    long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long long mp = (5 * doy + 2) / 153;
    long long d = doy - (153 * mp + 2) / 5 + 1;
    long long m = mp + (mp < 10 ? 3 : -9);
    y += (m <= 2);
    *year = (int)y;
    *month = (int)m;
    *day = (int)d;
}

static int datetime_to_minutes(const char* date_time) {
    int year;
    int month;
    int day;
    char date[APP_DATE_SIZE];
    char time[APP_TIME_SIZE];
    memcpy(date, date_time, 10);
    date[10] = '\0';
    memcpy(time, date_time + 11, 5);
    time[5] = '\0';
    parse_date(date, &year, &month, &day);
    return (int)(days_from_civil(year, month, day) * 1440) + gr_time_to_minutes(time);
}

/**
 * 功能:
 *   1. 检查 date 长度为 10，第 5、8 个字符是 '-'，其余字符都是数字。
 *   2. 解析年、月、日；年必须在 1~9999，月必须在 1~12。
 *   3. 日必须在 1~当月天数，2 月按闰年判断（能被 4 整除且不能被 100 整除，或能被 400 整除）。
 * 参数: date 待校验日期字符串，格式 YYYY-MM-DD
 * 返回值: 合法 true，否则 false
 */
bool gr_is_valid_date(const char* date) {
    int year;
    int month;
    int day;
    if (!parse_date(date, &year, &month, &day)) {
        return false;
    }
    if (year < 1 || year > 9999 || month < 1 || month > 12) {
        return false;
    }
    return day >= 1 && day <= days_in_month(year, month);
}

/**
 * 功能:
 *   1. 检查 time 长度为 5，第 3 个字符是 ':'，其余都是数字。
 *   2. 解析小时和分钟；小时 0~23，分钟 0~59。
 * 参数: time 待校验时间字符串，格式 HH:MM
 * 返回值: 合法 true，否则 false
 */
bool gr_is_valid_clock_time(const char* time) {
    int hour;
    int minute;
    if (time == NULL || strlen(time) != 5 || time[2] != ':') {
        return false;
    }
    if (!all_digits(time, 0, 2) || !all_digits(time, 3, 2)) {
        return false;
    }
    hour = (time[0] - '0') * 10 + (time[1] - '0');
    minute = (time[3] - '0') * 10 + (time[4] - '0');
    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

/**
 * 功能:
 *   1. 检查 date_time 长度为 16，第 11 个字符是空格。
 *   2. 前 10 个字符调用 gr_is_valid_date。
 *   3. 后 5 个字符调用 gr_is_valid_clock_time。
 *   4. 两者都合法才返回 true。
 * 参数: date_time 待校验时间字符串，格式 YYYY-MM-DD HH:MM
 * 返回值: 合法 true，否则 false
 */
bool gr_is_valid_datetime(const char* date_time) {
    char date[APP_DATE_SIZE];
    char time[APP_TIME_SIZE];
    if (date_time == NULL || strlen(date_time) != 16 || date_time[10] != ' ') {
        return false;
    }
    memcpy(date, date_time, 10);
    date[10] = '\0';
    memcpy(time, date_time + 11, 5);
    time[5] = '\0';
    return gr_is_valid_date(date) && gr_is_valid_clock_time(time);
}

/**
 * 功能:
 *   1. 调用 gr_is_valid_clock_time 校验 time；失败返回 -1。
 *   2. hour 取前两位，minute 取后两位。
 *   3. 返回 hour * 60 + minute。
 * 参数: time HH:MM 字符串
 * 返回值: 0~1439；格式非法返回 -1
 */
int gr_time_to_minutes(const char* time) {
    if (!gr_is_valid_clock_time(time)) {
        return -1;
    }
    return ((time[0] - '0') * 10 + (time[1] - '0')) * 60 + (time[3] - '0') * 10 + (time[4] - '0');
}

/**
 * 功能:
 *   1. 把 minutes 限制到 0~1439。
 *   2. 计算 hour = minutes / 60、minute = minutes % 60。
 *   3. 写入 "HH:MM" 并保证 '\0' 结尾。
 * 参数: minutes 分钟数；out 输出缓冲区；out_size 缓冲区大小
 * 返回值: void
 */
void gr_minutes_to_time(int minutes, char* out, int out_size) {
    if (out == NULL || out_size <= 0) {
        return;
    }
    if (minutes < 0) {
        minutes = 0;
    }
    if (minutes > 1439) {
        minutes = 1439;
    }
    snprintf(out, (size_t)out_size, "%02d:%02d", minutes / 60, minutes % 60);
}

/**
 * 功能:
 *   1. 检查 data、out 指针和 max_out。
 *   2. 遍历 data->tasks，按 filter 判断每条待办是否命中。
 *   3. 命中的待办复制到 out，最多写 max_out 条。
 *   4. 返回实际写入条数。
 * 参数: data 账本数据；filter 筛选条件；today 今天日期；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int gr_filter_tasks(const AppData* data, TaskFilter filter, const char* today, Task* out, int max_out) {
    int i;
    int count = 0;
    if (data == NULL || out == NULL || max_out <= 0) {
        return 0;
    }
    for (i = 0; i < data->task_count && count < max_out; ++i) {
        const Task* task = &data->tasks[i];
        bool include = false;
        if (filter == TASK_FILTER_TODAY) {
            include = gr_is_due_today_or_overdue(task, today);
        } else if (filter == TASK_FILTER_COMPLETED) {
            include = task->completed;
        } else if (filter == TASK_FILTER_INCOMPLETE) {
            include = !task->completed;
        } else if (filter == TASK_FILTER_HIGH_PRIORITY) {
            include = task->priority == PRIORITY_HIGH;
        } else {
            include = true;
        }
        if (include) {
            out[count++] = *task;
        }
    }
    return count;
}

/**
 * 功能:
 *   1. 检查 task、today 是否为空，today 是否合法。
 *   2. 已完成的待办返回 false。
 *   3. plan_date 必须合法，且 plan_date <= today 时返回 true。
 * 参数: task 待办数据；today 今天日期 YYYY-MM-DD
 * 返回值: 今天到期或已逾期且未完成返回 true，否则 false
 */
bool gr_is_due_today_or_overdue(const Task* task, const char* today) {
    if (task == NULL || task->completed || !gr_is_valid_date(today)) {
        return false;
    }
    if (task->plan_date[0] == '\0' || !gr_is_valid_date(task->plan_date)) {
        return false;
    }
    return strcmp(task->plan_date, today) <= 0;
}

/**
 * 功能:
 *   1. 检查 dates、date 是否为空。
 *   2. 遍历 count 行，比较 dates[i] 和 date。
 *   3. 找到相同日期返回 true，否则 false。
 * 参数: dates 打卡日期二维数组；count 日期数量；date 要查找的日期
 * 返回值: 找到 true，否则 false
 */
bool gr_is_checked_in(const char dates[][APP_DATE_SIZE], int count, const char* date) {
    int i;
    if (dates == NULL || date == NULL) {
        return false;
    }
    for (i = 0; i < count; ++i) {
        if (strcmp(dates[i], date) == 0) {
            return true;
        }
    }
    return false;
}

/**
 * 功能:
 *   1. deadline 为空或格式非法时，把 out 置为空串。
 *   2. 计算 deadline 与 now 的分钟差。
 *   3. 按差值写入“已超时 / 剩余 N 天 / 剩余 N 小时 / 剩余 N 分钟”。
 * 参数: deadline 截止时间；now 当前时间；out 输出缓冲区；out_size 缓冲区大小
 * 返回值: void
 */
void gr_deadline_text(const char* deadline, const char* now, char* out, int out_size) {
    int diff;
    if (out == NULL || out_size <= 0) {
        return;
    }
    out[0] = '\0';
    if (deadline == NULL || deadline[0] == '\0' || !gr_is_valid_datetime(deadline) || !gr_is_valid_datetime(now)) {
        return;
    }
    diff = datetime_to_minutes(deadline) - datetime_to_minutes(now);
    if (diff <= 0) {
        snprintf(out, (size_t)out_size, "%s", "已超时");
    } else if (diff >= 1440) {
        snprintf(out, (size_t)out_size, "剩余 %d 天", diff / 1440);
    } else if (diff >= 60) {
        snprintf(out, (size_t)out_size, "剩余 %d 小时", diff / 60);
    } else {
        snprintf(out, (size_t)out_size, "剩余 %d 分钟", diff);
    }
}

/**
 * 功能:
 *   1. 检查 task 是否为空。
 *   2. 校验标题、计划日期、完成日期、截止时间、分类、优先级。
 *   3. 校验 checkin_count 和每个打卡日期。
 *   4. 第一处错误写入 error，返回 false。
 * 参数: task 待校验待办；error 错误缓冲区；error_size 缓冲区大小
 * 返回值: 通过 true，失败 false
 */
bool gr_validate_task(const Task* task, char* error, int error_size) {
    int i;
    if (task == NULL) {
        set_error(error, error_size, "待办数据为空");
        return false;
    }
    if (!trimmed_nonempty(task->title)) {
        set_error(error, error_size, "标题不能为空");
        return false;
    }
    if (!gr_is_valid_date(task->plan_date)) {
        set_error(error, error_size, "计划日期格式应为 YYYY-MM-DD");
        return false;
    }
    if (task->complete_date[0] != '\0' && !gr_is_valid_date(task->complete_date)) {
        set_error(error, error_size, "完成日期格式应为 YYYY-MM-DD");
        return false;
    }
    if (task->deadline[0] != '\0' && !gr_is_valid_datetime(task->deadline)) {
        set_error(error, error_size, "截止时间格式应为 YYYY-MM-DD HH:MM");
        return false;
    }
    if (task->category < CATEGORY_UNCATEGORIZED || task->category > CATEGORY_LIFE) {
        set_error(error, error_size, "待办分类非法");
        return false;
    }
    if (task->priority < PRIORITY_LOW || task->priority > PRIORITY_HIGH) {
        set_error(error, error_size, "待办优先级非法");
        return false;
    }
    if (task->checkin_count < 0 || task->checkin_count > APP_MAX_CHECKINS) {
        set_error(error, error_size, "打卡日期数量非法");
        return false;
    }
    for (i = 0; i < task->checkin_count; ++i) {
        if (!gr_is_valid_date(task->checkin_dates[i])) {
            set_error(error, error_size, "打卡日期格式应为 YYYY-MM-DD");
            return false;
        }
    }
    return true;
}

/**
 * 功能:
 *   1. 检查 schedule 是否为空。
 *   2. 校验标题、日期、开始/结束时间、截止时间、分类、优先级。
 *   3. 校验 checkin_count 和每个打卡日期。
 *   4. 第一处错误写入 error，返回 false。
 * 参数: schedule 待校验日程；error 错误缓冲区；error_size 缓冲区大小
 * 返回值: 通过 true，失败 false
 */
bool gr_validate_schedule(const Schedule* schedule, char* error, int error_size) {
    int i;
    if (schedule == NULL) {
        set_error(error, error_size, "日程数据为空");
        return false;
    }
    if (!trimmed_nonempty(schedule->title)) {
        set_error(error, error_size, "日程标题不能为空");
        return false;
    }
    if (!gr_is_valid_date(schedule->date)) {
        set_error(error, error_size, "日程日期格式应为 YYYY-MM-DD");
        return false;
    }
    if ((schedule->start_time[0] == '\0') != (schedule->end_time[0] == '\0')) {
        set_error(error, error_size, "开始和结束时间要么都填，要么都留空");
        return false;
    }
    if (schedule->start_time[0] != '\0') {
        if (!gr_is_valid_clock_time(schedule->start_time) || !gr_is_valid_clock_time(schedule->end_time)) {
            set_error(error, error_size, "日程时间格式应为 HH:MM");
            return false;
        }
        if (gr_time_to_minutes(schedule->end_time) <= gr_time_to_minutes(schedule->start_time)) {
            set_error(error, error_size, "结束时间必须晚于开始时间");
            return false;
        }
    }
    if (schedule->deadline[0] != '\0' && !gr_is_valid_datetime(schedule->deadline)) {
        set_error(error, error_size, "截止时间格式应为 YYYY-MM-DD HH:MM");
        return false;
    }
    if (schedule->category < CATEGORY_UNCATEGORIZED || schedule->category > CATEGORY_LIFE) {
        set_error(error, error_size, "日程分类非法");
        return false;
    }
    if (schedule->priority < PRIORITY_LOW || schedule->priority > PRIORITY_HIGH) {
        set_error(error, error_size, "日程优先级非法");
        return false;
    }
    if (schedule->checkin_count < 0 || schedule->checkin_count > APP_MAX_CHECKINS) {
        set_error(error, error_size, "打卡日期数量非法");
        return false;
    }
    for (i = 0; i < schedule->checkin_count; ++i) {
        if (!gr_is_valid_date(schedule->checkin_dates[i])) {
            set_error(error, error_size, "打卡日期格式应为 YYYY-MM-DD");
            return false;
        }
    }
    return true;
}

/**
 * 功能:
 *   1. seconds <= 0 返回 0。
 *   2. 返回 (seconds + 59) / 60。
 * 参数: seconds 已用秒数
 * 返回值: 向上取整后的分钟数
 */
int gr_round_focus_minutes(int seconds) {
    if (seconds <= 0) {
        return 0;
    }
    return (seconds + 59) / 60;
}

/**
 * 功能:
 *   1. record 为空返回 CATEGORY_UNCATEGORIZED。
 *   2. task_id >= 0 时在 data->tasks 中查找对应待办，找到返回待办分类。
 *   3. 找不到或自由专注时返回 record 自身分类。
 * 参数: data 账本数据；record 专注记录
 * 返回值: 统计使用的分类
 */
Category gr_resolve_focus_category(const AppData* data, const TimeRecord* record) {
    int i;
    if (record == NULL) {
        return CATEGORY_UNCATEGORIZED;
    }
    if (data != NULL && record->task_id >= 0) {
        for (i = 0; i < data->task_count; ++i) {
            if (data->tasks[i].id == record->task_id) {
                return data->tasks[i].category;
            }
        }
    }
    return record->category;
}

/**
 * 功能:
 *   1. 遍历 data->time_records。
 *   2. 只统计 kind == TIME_ENTRY_FOCUS 且 date 相同的记录。
 *   3. 累加 duration_minutes，忽略负数。
 * 参数: data 账本数据；date 日期 YYYY-MM-DD
 * 返回值: 当天专注总分钟数
 */
int gr_focus_minutes_on_date(const AppData* data, const char* date) {
    int i;
    int total = 0;
    if (data == NULL || date == NULL) {
        return 0;
    }
    for (i = 0; i < data->time_record_count; ++i) {
        const TimeRecord* record = &data->time_records[i];
        if (record->kind == TIME_ENTRY_FOCUS && strcmp(record->date, date) == 0) {
            total += record->duration_minutes > 0 ? record->duration_minutes : 0;
        }
    }
    return total;
}

/**
 * 功能:
 *   1. 遍历 data->time_records。
 *   2. 统计 kind == TIME_ENTRY_FOCUS 且 date 相同的记录条数。
 * 参数: data 账本数据；date 日期 YYYY-MM-DD
 * 返回值: 当天专注轮数
 */
int gr_focus_rounds_on_date(const AppData* data, const char* date) {
    int i;
    int count = 0;
    if (data == NULL || date == NULL) {
        return 0;
    }
    for (i = 0; i < data->time_record_count; ++i) {
        const TimeRecord* record = &data->time_records[i];
        if (record->kind == TIME_ENTRY_FOCUS && strcmp(record->date, date) == 0) {
            ++count;
        }
    }
    return count;
}

/**
 * 功能:
 *   1. 任一时间段 start >= end 时返回 false。
 *   2. 判断 start_a < end_b && start_b < end_a。
 * 参数: start_a/end_a 时间段 A；start_b/end_b 时间段 B
 * 返回值: 有重叠 true，无重叠 false
 */
bool gr_ranges_overlap(int start_a, int end_a, int start_b, int end_b) {
    if (start_a >= end_a || start_b >= end_b) {
        return false;
    }
    return start_a < end_b && start_b < end_a;
}

/**
 * 功能:
 *   1. 检查 record 非空且 kind == TIME_ENTRY_MANUAL。
 *   2. 校验日期、起止分钟、分类、截止时间。
 *   3. 遍历 existing；跳过自己、非手动记录、不同日期的记录。
 *   4. 同日手动记录与 record 重叠时写入错误并返回 false。
 * 参数: record 待校验记录；existing 现有记录数组；existing_count 现有数量；error/error_size 错误信息
 * 返回值: 通过 true，失败 false
 */
bool gr_validate_manual_record(const TimeRecord* record, const TimeRecord* existing, int existing_count,
                               char* error, int error_size) {
    int i;
    if (record == NULL) {
        set_error(error, error_size, "时间记录为空");
        return false;
    }
    if (record->kind != TIME_ENTRY_MANUAL) {
        set_error(error, error_size, "只能通过本接口保存手动标注");
        return false;
    }
    if (!gr_is_valid_date(record->date)) {
        set_error(error, error_size, "日期格式应为 YYYY-MM-DD");
        return false;
    }
    if (record->start_minute < 0 || record->start_minute > 1439 ||
        record->end_minute < 0 || record->end_minute > 1439) {
        set_error(error, error_size, "时间必须在 00:00~23:59 之间");
        return false;
    }
    if (record->end_minute <= record->start_minute) {
        set_error(error, error_size, "结束时间必须晚于开始时间");
        return false;
    }
    if (record->category < CATEGORY_UNCATEGORIZED || record->category > CATEGORY_LIFE) {
        set_error(error, error_size, "记录分类非法");
        return false;
    }
    if (record->deadline[0] != '\0' && !gr_is_valid_datetime(record->deadline)) {
        set_error(error, error_size, "截止时间格式应为 YYYY-MM-DD HH:MM");
        return false;
    }
    for (i = 0; i < existing_count; ++i) {
        const TimeRecord* other = &existing[i];
        if (other->id == record->id || other->kind != TIME_ENTRY_MANUAL || strcmp(other->date, record->date) != 0) {
            continue;
        }
        if (gr_ranges_overlap(record->start_minute, record->end_minute, other->start_minute, other->end_minute)) {
            set_error(error, error_size, "该时间段与已有记录重叠");
            return false;
        }
    }
    return true;
}

/**
 * 功能:
 *   1. 先把 out[0..3] 清零。
 *   2. 遍历 time_records，只处理 date 相同的记录。
 *   3. 专注记录取 gr_resolve_focus_category 和 duration_minutes；
 *      手动记录取 record->category 和 end_minute - start_minute。
 *   4. 结果累加到 out[(int)category]，负数按 0 处理。
 * 参数: data 账本数据；date 日期；out 至少 4 个 int 的输出数组
 * 返回值: void
 */
void gr_category_minutes_on_date(const AppData* data, const char* date, int out[4]) {
    int i;
    int c;
    if (out == NULL) {
        return;
    }
    for (c = 0; c < 4; ++c) {
        out[c] = 0;
    }
    if (data == NULL || date == NULL) {
        return;
    }
    for (i = 0; i < data->time_record_count; ++i) {
        const TimeRecord* record = &data->time_records[i];
        int minutes;
        Category category;
        if (strcmp(record->date, date) != 0) {
            continue;
        }
        if (record->kind == TIME_ENTRY_FOCUS) {
            category = gr_resolve_focus_category(data, record);
            minutes = record->duration_minutes;
        } else {
            category = record->category;
            minutes = record->end_minute - record->start_minute;
        }
        if (minutes < 0) {
            minutes = 0;
        }
        if (category >= CATEGORY_UNCATEGORIZED && category <= CATEGORY_LIFE) {
            out[(int)category] += minutes;
        }
    }
}

/**
 * 功能:
 *   1. 调用 gr_category_minutes_on_date 取四个分类分钟数。
 *   2. 返回四个值之和。
 * 参数: data 账本数据；date 日期
 * 返回值: 当天总分钟数
 */
int gr_total_minutes_on_date(const AppData* data, const char* date) {
    int minutes[4];
    gr_category_minutes_on_date(data, date, minutes);
    return minutes[0] + minutes[1] + minutes[2] + minutes[3];
}

/**
 * 功能:
 *   1. total <= 0 或 part <= 0 返回 0.0。
 *   2. part >= total 返回 1.0。
 *   3. 否则返回 (double)part / (double)total。
 * 参数: part 部分值；total 总值
 * 返回值: 比值，范围 0.0~1.0
 */
double gr_ratio(int part, int total) {
    if (total <= 0 || part <= 0) {
        return 0.0;
    }
    if (part >= total) {
        return 1.0;
    }
    return (double)part / (double)total;
}

/**
 * 功能:
 *   1. 检查参数和 today 是否合法。
 *   2. 取最近 max_days 天（最多 7 天），按日期升序生成日期。
 *   3. 对每个日期调用 gr_focus_minutes_on_date 写入分钟数。
 * 参数: data 账本数据；today 最后一天；out_dates 输出日期；out_minutes 输出分钟；max_days 最多天数
 * 返回值: 实际生成的天数
 */
int gr_recent_seven_days_focus(const AppData* data, const char* today,
                               char out_dates[][APP_DATE_SIZE], int* out_minutes, int max_days) {
    int year;
    int month;
    int day;
    long long today_days;
    int limit;
    int i;
    if (out_dates == NULL || out_minutes == NULL || max_days <= 0 || !gr_is_valid_date(today)) {
        return 0;
    }
    if (!parse_date(today, &year, &month, &day)) {
        return 0;
    }
    today_days = days_from_civil(year, month, day);
    limit = max_days < 7 ? max_days : 7;
    for (i = 0; i < limit; ++i) {
        int y;
        int m;
        int d;
        civil_from_days(today_days - (limit - 1 - i), &y, &m, &d);
        snprintf(out_dates[i], APP_DATE_SIZE, "%04d-%02d-%02d", y, m, d);
        out_minutes[i] = gr_focus_minutes_on_date(data, out_dates[i]);
    }
    return limit;
}

/**
 * 功能:
 *   1. 遍历 data->tasks。
 *   2. 只取 completed == true 且 complete_date 等于 date 的待办。
 *   3. 复制到 out，最多 max_out 条。
 * 参数: data 账本数据；date 完成日期；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int gr_completed_tasks_on_date(const AppData* data, const char* date, Task* out, int max_out) {
    int i;
    int count = 0;
    if (data == NULL || date == NULL || out == NULL || max_out <= 0) {
        return 0;
    }
    for (i = 0; i < data->task_count && count < max_out; ++i) {
        const Task* task = &data->tasks[i];
        if (task->completed && strcmp(task->complete_date, date) == 0) {
            out[count++] = *task;
        }
    }
    return count;
}

/**
 * 功能:
 *   1. keyword 为空返回 true。
 *   2. text 或 keyword 为空返回 false。
 *   3. 在 text 中按 ASCII 大小写不敏感查找 keyword。
 * 参数: text 被搜索文本；keyword 关键词
 * 返回值: 找到 true，否则 false
 */
bool gr_contains_keyword(const char* text, const char* keyword) {
    int i;
    int j;
    size_t text_len;
    size_t keyword_len;
    if (keyword == NULL || keyword[0] == '\0') {
        return true;
    }
    if (text == NULL) {
        return false;
    }
    text_len = strlen(text);
    keyword_len = strlen(keyword);
    if (keyword_len > text_len) {
        return false;
    }
    for (i = 0; i <= (int)(text_len - keyword_len); ++i) {
        for (j = 0; j < (int)keyword_len; ++j) {
            if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)keyword[j])) {
                break;
            }
        }
        if (j == (int)keyword_len) {
            return true;
        }
    }
    return false;
}

/**
 * 功能:
 *   1. 路径不能为空、不能以 '/' 开头或结尾、不能含 "//"。
 *   2. 按 '/' 分割，级数必须在 1~8。
 * 参数: category_path 知识库目录路径
 * 返回值: 合法 true，否则 false
 */
bool gr_is_valid_topic_path(const char* category_path) {
    int levels = 0;
    size_t len;
    size_t i;
    bool segment_has_char = false;
    if (category_path == NULL || category_path[0] == '\0' || category_path[0] == '/' ||
        category_path[strlen(category_path) - 1] == '/') {
        return false;
    }
    len = strlen(category_path);
    for (i = 0; i < len; ++i) {
        if (category_path[i] == '/') {
            if (!segment_has_char) {
                return false;
            }
            ++levels;
            segment_has_char = false;
        } else {
            segment_has_char = true;
        }
    }
    if (!segment_has_char) {
        return false;
    }
    ++levels;
    return levels >= 1 && levels <= 8;
}

/**
 * 功能:
 *   1. 检查 topic 是否为空。
 *   2. 标题去掉首尾空白后不能为空。
 *   3. 调用 gr_is_valid_topic_path 校验目录。
 *   4. 失败原因写入 error。
 * 参数: topic 待校验主题；error 错误缓冲区；error_size 缓冲区大小
 * 返回值: 通过 true，失败 false
 */
bool gr_validate_topic(const Topic* topic, char* error, int error_size) {
    if (topic == NULL) {
        set_error(error, error_size, "主题数据为空");
        return false;
    }
    if (!trimmed_nonempty(topic->title)) {
        set_error(error, error_size, "主题标题不能为空");
        return false;
    }
    if (!gr_is_valid_topic_path(topic->category_path)) {
        set_error(error, error_size, "目录格式错误，最多八级且不能有空目录");
        return false;
    }
    return true;
}

/**
 * 功能:
 *   1. 名字非空，首尾不能有空白。
 *   2. 不能是“访客”、"."、"..”；长度不超过 32。
 *   3. 不能含控制字符或 Windows 非法字符 < > : " / \ | ? *。
 * 参数: name 账本名
 * 返回值: 合法 true，否则 false
 */
bool gr_is_valid_ledger_name(const char* name) {
    size_t len;
    size_t i;
    if (name == NULL || name[0] == '\0' || has_edge_space(name)) {
        return false;
    }
    if (strcmp(name, "访客") == 0) {
        return false;
    }
    len = strlen(name);
    if (len > 32) {
        return false;
    }
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
        return false;
    }
    for (i = 0; i < len; ++i) {
        unsigned char ch = (unsigned char)name[i];
        if (ch < 32) {
            return false;
        }
        if (strchr("<>:\"/\\|?*", (int)ch) != NULL) {
            return false;
        }
    }
    return true;
}
