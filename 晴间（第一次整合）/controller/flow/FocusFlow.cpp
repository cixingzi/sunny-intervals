// 专注流程（C 风格）；函数说明见 FocusFlow.h。
#include "FocusFlow.h"

#include <stdio.h>

#include "../domain/GameRules.h"

FocusState g_focus_state = {false, false, -1, 25, 0, 0, 0};

static void set_error(char* error, int error_size, const char* message) {
    if (error != NULL && error_size > 0) {
        snprintf(error, (size_t)error_size, "%s", message);
    }
}

static Category focus_record_category(const AppStore* store, int task_id) {
    int i;
    if (store != NULL && task_id >= 0) {
        for (i = 0; i < store->data.task_count && i < APP_MAX_TASKS; ++i) {
            if (store->data.tasks[i].id == task_id) {
                return store->data.tasks[i].category;
            }
        }
    }
    return CATEGORY_UNCATEGORIZED;
}

static bool append_focus_record(AppStore* store, const char* date, int minutes,
                                char* error, int error_size) {
    TimeRecord record;
    int count;
    if (store == NULL) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    count = store->data.time_record_count;
    if (count < 0) {
        count = 0;
    }
    if (count >= APP_MAX_TIME_RECORDS) {
        set_error(error, error_size, "时间记录数量已达上限");
        return false;
    }
    time_record_reset(&record);
    record.id = store->data.next_time_record_id;
    record.kind = TIME_ENTRY_FOCUS;
    snprintf(record.date, sizeof(record.date), "%s", date != NULL ? date : "");
    record.duration_minutes = minutes;
    record.task_id = g_focus_state.task_id;
    record.category = focus_record_category(store, g_focus_state.task_id);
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
 *   1. 把 minutes 限制到 1~180。
 *   2. 校验 task_id：找不到对应待办时改成 -1（自由专注）。
 *   3. 设置 active = true、paused = false、task_id、planned_minutes。
 *   4. 计算 remaining_ms、elapsed_ms = 0、end_timestamp_ms = now_ms + 分钟数 * 60000。
 * 参数: store 存储对象；task_id 关联待办 id（-1 表示自由专注）；minutes 计划分钟；now_ms 当前毫秒
 * 返回值: void
 */
void focus_start(AppStore* store, int task_id, int minutes, long long now_ms) {
    long long total_ms;
    int i;
    if (minutes < 1) {
        minutes = 1;
    } else if (minutes > 180) {
        minutes = 180;
    }
    if (task_id < 0 || store == NULL) {
        task_id = -1;
    } else {
        bool found = false;
        for (i = 0; i < store->data.task_count && i < APP_MAX_TASKS; ++i) {
            if (store->data.tasks[i].id == task_id) {
                found = true;
                break;
            }
        }
        if (!found) {
            task_id = -1;
        }
    }
    total_ms = (long long)minutes * 60000LL;
    g_focus_state.active = true;
    g_focus_state.paused = false;
    g_focus_state.task_id = task_id;
    g_focus_state.planned_minutes = minutes;
    g_focus_state.remaining_ms = total_ms;
    g_focus_state.elapsed_ms = 0;
    g_focus_state.end_timestamp_ms = now_ms + total_ms;
}

/**
 * 功能:
 *   1. 只有 active 且未暂停时才处理。
 *   2. 计算剩余毫秒，写入 remaining_ms。
 *   3. 根据已过时间更新 elapsed_ms，并设置 paused = true。
 * 参数: now_ms 当前毫秒时间戳
 * 返回值: void
 */
void focus_pause(long long now_ms) {
    long long total_ms;
    long long remaining;
    if (!g_focus_state.active || g_focus_state.paused) {
        return;
    }
    total_ms = (long long)g_focus_state.planned_minutes * 60000LL;
    remaining = g_focus_state.end_timestamp_ms - now_ms;
    if (remaining < 0) {
        remaining = 0;
    } else if (remaining > total_ms) {
        remaining = total_ms;
    }
    g_focus_state.remaining_ms = remaining;
    g_focus_state.elapsed_ms = total_ms - remaining;
    g_focus_state.paused = true;
}

/**
 * 功能:
 *   1. 只有 active 且 paused 时才处理。
 *   2. 设置 paused = false。
 *   3. 用 now_ms + remaining_ms 重新计算 end_timestamp_ms。
 * 参数: now_ms 当前毫秒时间戳
 * 返回值: void
 */
void focus_resume(long long now_ms) {
    if (!g_focus_state.active || !g_focus_state.paused) {
        return;
    }
    g_focus_state.paused = false;
    g_focus_state.end_timestamp_ms = now_ms + g_focus_state.remaining_ms;
}

/**
 * 功能:
 *   1. 没有进行中的专注时写入错误并返回 false。
 *   2. 计算本轮已用毫秒（暂停时用 elapsed_ms，否则用 end - now）。
 *   3. 秒数 <= 0 时返回“专注时间不足 1 秒”。
 *   4. 用 gr_round_focus_minutes 计算分钟数，追加一条 TIME_ENTRY_FOCUS 记录并保存。
 *   5. 成功后调用 focus_reset。
 * 参数: store 存储对象；now_ms 当前毫秒；date 日期；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool focus_finish_early(AppStore* store, long long now_ms, const char* date,
                        char* error, int error_size) {
    long long total_ms;
    long long elapsed;
    long long seconds;
    int minutes;
    if (!g_focus_state.active) {
        set_error(error, error_size, "当前没有进行中的专注");
        return false;
    }
    if (store == NULL) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (date == NULL || !gr_is_valid_date(date)) {
        set_error(error, error_size, "日期格式应为 YYYY-MM-DD");
        return false;
    }
    total_ms = (long long)g_focus_state.planned_minutes * 60000LL;
    if (g_focus_state.paused) {
        elapsed = g_focus_state.elapsed_ms;
    } else {
        elapsed = total_ms - (g_focus_state.end_timestamp_ms - now_ms);
    }
    if (elapsed < 0) {
        elapsed = 0;
    } else if (elapsed > total_ms) {
        elapsed = total_ms;
    }
    seconds = elapsed / 1000;
    if (seconds <= 0) {
        set_error(error, error_size, "专注时间不足 1 秒");
        return false;
    }
    minutes = gr_round_focus_minutes((int)seconds);
    if (!append_focus_record(store, date, minutes, error, error_size)) {
        return false;
    }
    focus_reset();
    return true;
}

/**
 * 功能:
 *   1. 设置 active = false、paused = false。
 *   2. 清空 remaining_ms、elapsed_ms、end_timestamp_ms。
 * 参数: 无
 * 返回值: void
 */
void focus_reset(void) {
    g_focus_state.active = false;
    g_focus_state.paused = false;
    g_focus_state.remaining_ms = 0;
    g_focus_state.elapsed_ms = 0;
    g_focus_state.end_timestamp_ms = 0;
}

/**
 * 功能:
 *   1. 只有 active、未暂停且 date 有效时才处理。
 *   2. now_ms 到达 end_timestamp_ms 时，把本轮按 planned_minutes 写入时间记录。
 *   3. 写入成功后调用 focus_reset。
 * 参数: store 存储对象；now_ms 当前毫秒；date 日期
 * 返回值: void
 */
void focus_update(AppStore* store, long long now_ms, const char* date) {
    if (!g_focus_state.active || g_focus_state.paused) {
        return;
    }
    if (store == NULL || date == NULL || !gr_is_valid_date(date)) {
        return;
    }
    if (now_ms < g_focus_state.end_timestamp_ms) {
        return;
    }
    if (append_focus_record(store, date, g_focus_state.planned_minutes, NULL, 0)) {
        focus_reset();
    }
}

/**
 * 功能: 返回当前专注是否正在进行（含暂停）。
 * 参数: 无
 * 返回值: active 为 true 时返回 true
 */
bool focus_is_active(void) {
    return g_focus_state.active;
}

/**
 * 功能: 返回当前专注是否处于暂停状态。
 * 参数: 无
 * 返回值: paused 为 true 时返回 true
 */
bool focus_is_paused(void) {
    return g_focus_state.paused;
}

/**
 * 功能: 返回本轮计划分钟数。
 * 参数: 无
 * 返回值: planned_minutes
 */
int focus_get_planned_minutes(void) {
    return g_focus_state.planned_minutes;
}

/**
 * 功能: 返回本轮关联待办 id。
 * 参数: 无
 * 返回值: task_id；-1 表示自由专注
 */
int focus_get_task_id(void) {
    return g_focus_state.task_id;
}

/**
 * 功能:
 *   1. 未开始时返回 0。
 *   2. 暂停时用 remaining_ms，运行时用 end_timestamp_ms - now_ms。
 *   3. 把剩余毫秒向上取整为秒返回。
 * 参数: now_ms 当前毫秒
 * 返回值: 剩余秒数
 */
int focus_get_remaining_seconds(long long now_ms) {
    long long remaining;
    if (!g_focus_state.active) {
        return 0;
    }
    if (g_focus_state.paused) {
        remaining = g_focus_state.remaining_ms;
    } else {
        remaining = g_focus_state.end_timestamp_ms - now_ms;
    }
    if (remaining <= 0) {
        return 0;
    }
    return (int)((remaining + 999LL) / 1000LL);
}

/**
 * 功能: 调用 gr_focus_minutes_on_date 取某天专注分钟数。
 * 参数: store 存储对象；date 日期
 * 返回值: 当天专注分钟数
 */
int focus_get_today_focus_minutes(AppStore* store, const char* date) {
    return gr_focus_minutes_on_date(store != NULL ? &store->data : NULL, date);
}

/**
 * 功能: 调用 gr_focus_rounds_on_date 取某天专注轮数。
 * 参数: store 存储对象；date 日期
 * 返回值: 当天专注轮数
 */
int focus_get_today_rounds(AppStore* store, const char* date) {
    return gr_focus_rounds_on_date(store != NULL ? &store->data : NULL, date);
}

/**
 * 功能:
 *   1. 从 time_records 末尾向前遍历。
 *   2. 只收集 kind == TIME_ENTRY_FOCUS 的记录。
 *   3. 最多收集 max_out 条。
 * 参数: store 存储对象；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int focus_get_recent_records(AppStore* store, TimeRecord* out, int max_out) {
    int count;
    int i;
    int written = 0;
    if (store == NULL || out == NULL || max_out <= 0) {
        return 0;
    }
    count = store->data.time_record_count;
    if (count > APP_MAX_TIME_RECORDS) {
        count = APP_MAX_TIME_RECORDS;
    }
    for (i = count - 1; i >= 0 && written < max_out; --i) {
        if (store->data.time_records[i].kind == TIME_ENTRY_FOCUS) {
            out[written++] = store->data.time_records[i];
        }
    }
    return written;
}
