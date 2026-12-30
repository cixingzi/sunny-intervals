// 时间明细流程（C 风格）；函数说明见 TimeFlow.h。
#include "TimeFlow.h"

#include <stdio.h>
#include <string.h>

#include "../domain/GameRules.h"

static void set_error(char* error, int error_size, const char* message) {
    if (error != NULL && error_size > 0) {
        snprintf(error, (size_t)error_size, "%s", message);
    }
}

static void copy_text(char* dst, size_t dst_size, const char* src) {
    if (dst == NULL || dst_size == 0) {
        return;
    }
    snprintf(dst, dst_size, "%s", src != NULL ? src : "");
}

/**
 * 功能:
 *   1. 检查 store、date、out。
 *   2. 遍历 time_records，只复制 date 相同的记录。
 *   3. 最多复制 max_out 条。
 * 参数: store 存储对象；date 日期；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int time_get_records(AppStore* store, const char* date, TimeRecord* out, int max_out) {
    int count;
    int i;
    int written = 0;
    if (store == NULL || date == NULL || out == NULL || max_out <= 0) {
        return 0;
    }
    count = store->data.time_record_count;
    if (count > APP_MAX_TIME_RECORDS) {
        count = APP_MAX_TIME_RECORDS;
    }
    for (i = 0; i < count && written < max_out; ++i) {
        if (strcmp(store->data.time_records[i].date, date) == 0) {
            out[written++] = store->data.time_records[i];
        }
    }
    return written;
}

/**
 * 功能:
 *   1. 检查 store。
 *   2. 遍历 time_records，找到 id 相同的记录。
 * 参数: store 存储对象；record_id 记录 id
 * 返回值: 找到返回只读指针；找不到或参数为空返回 NULL
 */
const TimeRecord* time_find_record(AppStore* store, int record_id) {
    int count;
    int i;
    if (store == NULL) {
        return NULL;
    }
    count = store->data.time_record_count;
    if (count > APP_MAX_TIME_RECORDS) {
        count = APP_MAX_TIME_RECORDS;
    }
    for (i = 0; i < count; ++i) {
        if (store->data.time_records[i].id == record_id) {
            return &store->data.time_records[i];
        }
    }
    return NULL;
}

/**
 * 功能:
 *   1. 把 record.kind 强制设为 TIME_ENTRY_MANUAL。
 *   2. 调用 gr_validate_manual_record 校验日期、时间和重叠。
 *   3. 检查 time_record_count 是否达到 APP_MAX_TIME_RECORDS。
 *   4. 设置 id = next_time_record_id，duration_minutes = end_minute - start_minute。
 *   5. 追加记录，count++，next_time_record_id++，调用 store_save；失败回滚。
 * 参数: store 存储对象；record 待新增手动记录；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool time_add_manual_record(AppStore* store, TimeRecord record, char* error, int error_size) {
    int count;
    record.kind = TIME_ENTRY_MANUAL;
    record.id = -1;
    if (store == NULL) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    count = store->data.time_record_count;
    if (count < 0) {
        count = 0;
    }
    if (!gr_validate_manual_record(&record, store->data.time_records, count, error, error_size)) {
        return false;
    }
    if (count >= APP_MAX_TIME_RECORDS) {
        set_error(error, error_size, "时间记录数量已达上限");
        return false;
    }
    record.id = store->data.next_time_record_id;
    record.duration_minutes = record.end_minute - record.start_minute;
    store->data.time_records[count] = record;
    store->data.time_record_count = count + 1;
    store->data.next_time_record_id += 1;
    if (!store_save(store, error, error_size)) {
        store->data.time_record_count = count;
        store->data.next_time_record_id -= 1;
        return false;
    }
    return true;
}

/**
 * 功能:
 *   1. 按 record->id 找到原记录；找不到或不是手动记录时失败。
 *   2. 调用 gr_validate_manual_record 校验新值。
 *   3. 覆盖 date、start_minute、end_minute、category、note、task_id、deadline。
 *   4. 重算 duration_minutes = end_minute - start_minute。
 *   5. 调用 store_save；失败恢复原记录。
 * 参数: store 存储对象；record 编辑后的手动记录；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool time_edit_manual_record(AppStore* store, const TimeRecord* record,
                             char* error, int error_size) {
    TimeRecord original;
    TimeRecord incoming;
    TimeRecord* target;
    int count;
    int i;
    int index = -1;
    if (store == NULL) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (record == NULL) {
        set_error(error, error_size, "时间记录为空");
        return false;
    }
    incoming = *record;
    count = store->data.time_record_count;
    if (count > APP_MAX_TIME_RECORDS) {
        count = APP_MAX_TIME_RECORDS;
    }
    for (i = 0; i < count; ++i) {
        if (store->data.time_records[i].id == incoming.id) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        set_error(error, error_size, "时间记录不存在");
        return false;
    }
    if (store->data.time_records[index].kind != TIME_ENTRY_MANUAL) {
        set_error(error, error_size, "只能修改手动标注记录");
        return false;
    }
    if (!gr_validate_manual_record(&incoming, store->data.time_records, count, error, error_size)) {
        return false;
    }
    original = store->data.time_records[index];
    target = &store->data.time_records[index];
    copy_text(target->date, sizeof(target->date), incoming.date);
    target->start_minute = incoming.start_minute;
    target->end_minute = incoming.end_minute;
    target->category = incoming.category;
    copy_text(target->note, sizeof(target->note), incoming.note);
    target->task_id = incoming.task_id;
    copy_text(target->deadline, sizeof(target->deadline), incoming.deadline);
    target->duration_minutes = target->end_minute - target->start_minute;
    if (!store_save(store, error, error_size)) {
        store->data.time_records[index] = original;
        return false;
    }
    return true;
}

/**
 * 功能:
 *   1. 按 record_id 找到记录。
 *   2. 把后面的记录前移，time_record_count--。
 *   3. 调用 store_save；失败把原记录放回并恢复 count。
 * 参数: store 存储对象；record_id 记录 id；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool time_remove_record(AppStore* store, int record_id, char* error, int error_size) {
    TimeRecord removed;
    int count;
    int i;
    int index = -1;
    if (store == NULL) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    count = store->data.time_record_count;
    if (count > APP_MAX_TIME_RECORDS) {
        count = APP_MAX_TIME_RECORDS;
    }
    for (i = 0; i < count; ++i) {
        if (store->data.time_records[i].id == record_id) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        set_error(error, error_size, "时间记录不存在");
        return false;
    }
    removed = store->data.time_records[index];
    for (i = index; i < count - 1; ++i) {
        store->data.time_records[i] = store->data.time_records[i + 1];
    }
    store->data.time_record_count = count - 1;
    if (!store_save(store, error, error_size)) {
        for (i = count - 1; i > index; --i) {
            store->data.time_records[i] = store->data.time_records[i - 1];
        }
        store->data.time_records[index] = removed;
        store->data.time_record_count = count;
        return false;
    }
    return true;
}

/**
 * 功能: 调用 gr_category_minutes_on_date 统计某天四个分类的分钟数。
 * 参数: store 存储对象；date 日期；out 至少 4 个 int 的输出数组
 * 返回值: void
 */
void time_get_category_minutes(AppStore* store, const char* date, int out[4]) {
    gr_category_minutes_on_date(store != NULL ? &store->data : NULL, date, out);
}

/**
 * 功能: 调用 gr_total_minutes_on_date 返回某天总分钟数。
 * 参数: store 存储对象；date 日期
 * 返回值: 总分钟数
 */
int time_get_total_minutes(AppStore* store, const char* date) {
    return gr_total_minutes_on_date(store != NULL ? &store->data : NULL, date);
}

/**
 * 功能:
 *   1. 取四个分类分钟数。
 *   2. 计算该分类分钟数占总分钟数的比例。
 * 参数: store 存储对象；date 日期；category 分类
 * 返回值: 0.0~1.0 的比例
 */
double time_get_category_ratio(AppStore* store, const char* date, Category category) {
    int minutes[4];
    int total;
    int part = 0;
    time_get_category_minutes(store, date, minutes);
    total = minutes[0] + minutes[1] + minutes[2] + minutes[3];
    if ((int)category >= 0 && (int)category < 4) {
        part = minutes[(int)category];
    }
    return gr_ratio(part, total);
}

/**
 * 功能:
 *   1. 遍历 tasks。
 *   2. 只收集 category 和 priority 都匹配的待办。
 *   3. 复制到 out，最多 max_out 条。
 * 参数: store 存储对象；category 分类；priority 优先级；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int time_find_task_options(AppStore* store, Category category, Priority priority,
                           Task* out, int max_out) {
    int count;
    int i;
    int written = 0;
    if (store == NULL || out == NULL || max_out <= 0) {
        return 0;
    }
    count = store->data.task_count;
    if (count > APP_MAX_TASKS) {
        count = APP_MAX_TASKS;
    }
    for (i = 0; i < count && written < max_out; ++i) {
        const Task* task = &store->data.tasks[i];
        if (task->category == category && task->priority == priority) {
            out[written++] = *task;
        }
    }
    return written;
}

/**
 * 功能:
 *   1. 遍历 schedules。
 *   2. 只收集 category 和 priority 都匹配的日程。
 *   3. 复制到 out，最多 max_out 条。
 * 参数: store 存储对象；category 分类；priority 优先级；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int time_find_schedule_options(AppStore* store, Category category, Priority priority,
                               Schedule* out, int max_out) {
    int count;
    int i;
    int written = 0;
    if (store == NULL || out == NULL || max_out <= 0) {
        return 0;
    }
    count = store->data.schedule_count;
    if (count > APP_MAX_SCHEDULES) {
        count = APP_MAX_SCHEDULES;
    }
    for (i = 0; i < count && written < max_out; ++i) {
        const Schedule* schedule = &store->data.schedules[i];
        if (schedule->category == category && schedule->priority == priority) {
            out[written++] = *schedule;
        }
    }
    return written;
}
