// 待办与日程流程（C 风格）；函数说明见 TodoFlow.h。
#include "TodoFlow.h"
#include<string.h>
#include <stdio.h>
#include "../domain/GameRules.h"


/**
 * 辅助函数: 安全填写错误信息，防止字符串缓冲区溢出
 */
static void set_error(char* error, int error_size, const char* msg) {
    if (error && error_size > 0) {
        snprintf(error, (size_t)error_size, "%s", msg);
    }
}


/**
 * 功能:
 *   1. 检查 store 是否为空。
 *   2. 调用 gr_filter_tasks 筛选并复制待办。
 * 参数: store 存储对象；filter 筛选条件；today 今天日期；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int todo_get_tasks(AppStore* store, TaskFilter filter, const char* today, Task* out, int max_out) {
    
        if (!store || !today || !out || max_out <= 0) {
            return 0;
        }
        return gr_filter_tasks(&store->data, filter, today, out, max_out);
   
}

/**
 * 功能:
 *   1. 检查 store、date、out 是否有效。
 *   2. 遍历 tasks，找出 plan_date 等于 date 的待办。
 *   3. 复制到 out，最多 max_out 条。
 * 参数: store 存储对象；date 日期 YYYY-MM-DD；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int todo_get_tasks_by_date(AppStore* store, const char* date, Task* out, int max_out) {
    if (!store || !date || !out||max_out<=0 ) return 0;
    int count = 0;
    for (int i = 0;i < store->data.task_count;i++) {
        if (count >= max_out) {
            break;
        }

        //strcmp 是<string.h>里
        //比较两个字符串 是否完全相同 的函数
        //相同返回0 
        // 用ASCII码来比较大小此处可以推理出--》日期先后
        //小于返回负数
        //大于返回正数
        if (strcmp(store->data.tasks[i].plan_date, date) == 0) {
            out[count] = store->data.tasks[i];
            count++;
        }
    }

 
    return count;
}

/**
 * 功能:
 *   1. 检查 store 是否为空。
 *   2. 遍历 tasks，找到 id 相同的待办。
 * 参数: store 存储对象；task_id 待办 id
 * 返回值: 找到返回只读指针；找不到或参数为空返回 NULL
 */
const Task* todo_find_task(AppStore* store, int task_id) {
    int i;
    if (!store) {
        return NULL;
    }
    for (i = 0; i < store->data.task_count; ++i) {
        if (task_id == store->data.tasks[i].id) {
            return &store->data.tasks[i];
        }
    }
    return NULL;
}

/**
 * 功能:
 *   1. 调用 gr_validate_task 校验 task；失败返回 false。
 *   2. 检查 task_count 是否达到 APP_MAX_TASKS。
 *   3. 设置 id = next_task_id，completed = false，complete_date 清空，checkin_count = 0。
 *   4. 写入 tasks[task_count]，count++，next_task_id++。
 *   5. 调用 store_save；失败回滚 count 和 next_task_id。
 * 参数: store 存储对象；task 待新增待办；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_add_task(AppStore* store, Task task, char* error, int error_size) {
    if (!store) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (!gr_validate_task(&task, error, error_size)) {
        return false;
    }
    if (store->data.task_count >= APP_MAX_TASKS) {
        set_error(error, error_size, "待办列表已满");
        return false;
    }

    task.id = store->data.next_task_id;
    task.completed = false;
    task.complete_date[0] = '\0';
    task.checkin_count = 0;

    store->data.tasks[store->data.task_count] = task;
    store->data.task_count++;
    store->data.next_task_id++;

    if (!store_save(store, error, error_size)) {
        store->data.task_count--;
        store->data.next_task_id--;
        return false;
    }

    return true;
}

/**
 * 功能:
 *   1. 按 task->id 找到待办；找不到返回“待办不存在”。
 *   2. 调用 gr_validate_task 校验新字段。
 *   3. 覆盖 title、category、priority、plan_date、deadline、checkin_enabled。
 *   4. 保留原 completed、complete_date、checkin_dates、checkin_count。
 *   5. 调用 store_save；失败恢复原字段。
 * 参数: store 存储对象；task 编辑后的待办；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_edit_task(AppStore* store, const Task* task, char* error, int error_size) {
    if (!store || !task) {
        set_error(error, error_size, "参数为空");
        return false;
    }
    Task* target = (Task*)todo_find_task(store, task->id);
    if (!target) {
        set_error(error, error_size, "待办不存在");
        return false;
    }
    if (!gr_validate_task(task, error, error_size)) {
        return false;
    }

    Task backup = *target;

    strncpy(target->title, task->title, sizeof(target->title));
    target->category = task->category;
    target->priority = task->priority;
    strncpy(target->plan_date, task->plan_date, sizeof(target->plan_date));
    strncpy(target->deadline, task->deadline, sizeof(target->deadline));
    target->checkin_enabled = task->checkin_enabled;

    if (!store_save(store, error, error_size)) {
        *target = backup;
        return false;
    }

    return true;
}

/**
 * 功能:
 *   1. 按 task_id 找到待办；找不到失败。
 *   2. 把后面的任务前移，task_count--。
 *   3. 调用 store_save；失败把原任务放回并恢复 count。
 * 参数: store 存储对象；task_id 待办 id；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_remove_task(AppStore* store, int task_id, char* error, int error_size) {
    if (!store) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    int target_idx = -1;
    for (int i = 0; i < store->data.task_count; i++) {
        if (store->data.tasks[i].id == task_id) {
            target_idx = i;
            break;
        }
    }
    if (target_idx == -1) {
        set_error(error, error_size, "待办不存在");
        return false;
    }

    Task backup = store->data.tasks[target_idx];

    for (int i = target_idx; i < store->data.task_count - 1; i++) {
        store->data.tasks[i] = store->data.tasks[i + 1];
    }
    store->data.task_count--;

    if (!store_save(store, error, error_size)) {
        store->data.task_count++;
        for (int i = store->data.task_count - 1; i > target_idx; i--) {
            store->data.tasks[i] = store->data.tasks[i - 1];
        }
        store->data.tasks[target_idx] = backup;
        return false;
    }

    return true;
}

/**
 * 功能:
 *   1. 按 task_id 找到待办。
 *   2. completed 为 true 时写 completed = true、complete_date = today；
 *      否则写 completed = false、complete_date 清空。
 *   3. 调用 store_save；失败恢复原值。
 * 参数: store 存储对象；task_id 待办 id；completed 目标完成状态；today 今天日期；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_set_completed(AppStore* store, int task_id, bool completed, const char* today,
                        char* error, int error_size) {
    if (!store || !today) {
        set_error(error, error_size, "参数为空");
        return false;
    }
    Task* target = (Task*)todo_find_task(store, task_id);
    if (!target) {
        set_error(error, error_size, "待办不存在");
        return false;
    }

    bool old_completed = target->completed;
    char old_date[APP_DATE_SIZE];
    strncpy(old_date, target->complete_date, sizeof(old_date));

    target->completed = completed;
    if (completed) {
        strncpy(target->complete_date, today, sizeof(target->complete_date));
    }
    else {
        target->complete_date[0] = '\0';
    }

    if (!store_save(store, error, error_size)) {
        target->completed = old_completed;
        strncpy(target->complete_date, old_date, sizeof(target->complete_date));
        return false;
    }

    return true;
}

/**
 * 功能:
 *   1. 检查 store、date、out 是否有效。
 *   2. 遍历 schedules，找出 date 相同的日程。
 *   3. 复制到 out，最多 max_out 条。
 * 参数: store 存储对象；date 日期；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int todo_get_schedules(AppStore* store, const char* date, Schedule* out, int max_out) {
    if (!store || !date || !out || max_out <= 0) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < store->data.schedule_count; i++) {
        if (count >= max_out) {
            break;
        }
        if (strcmp(store->data.schedules[i].date, date) == 0) {
            out[count] = store->data.schedules[i];
            count++;
        }
    }
    return count;
}

/**
 * 功能:
 *   1. 检查 store 是否为空。
 *   2. 遍历 schedules，找到 id 相同的日程。
 * 参数: store 存储对象；schedule_id 日程 id
 * 返回值: 找到返回只读指针；找不到或参数为空返回 NULL
 */
const Schedule* todo_find_schedule(AppStore* store, int schedule_id) {
    int i;
    if (!store) {
        return NULL;
    }
    for (i = 0; i < store->data.schedule_count; ++i) {
        if (schedule_id == store->data.schedules[i].id) {
            return &store->data.schedules[i];
        }
    }
    return NULL;
}

/**
 * 功能:
 *   1. 调用 gr_validate_schedule 校验。
 *   2. 检查 schedule_count 是否达到 APP_MAX_SCHEDULES。
 *   3. 设置 id = next_schedule_id，checkin_count = 0。
 *   4. 写入 schedules[schedule_count]，count++，next_schedule_id++。
 *   5. 调用 store_save；失败回滚 count 和 next_schedule_id。
 * 参数: store 存储对象；schedule 待新增日程；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_add_schedule(AppStore* store, Schedule schedule, char* error, int error_size) {
    if (!store) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (!gr_validate_schedule(&schedule, error, error_size)) {
        return false;
    }
    if (store->data.schedule_count >= APP_MAX_SCHEDULES) {
        set_error(error, error_size, "日程列表已满");
        return false;
    }

    schedule.id = store->data.next_schedule_id;
    schedule.checkin_count = 0;

    store->data.schedules[store->data.schedule_count] = schedule;
    store->data.schedule_count++;
    store->data.next_schedule_id++;

    if (!store_save(store, error, error_size)) {
        store->data.schedule_count--;
        store->data.next_schedule_id--;
        return false;
    }

    return true;
}

/**
 * 功能:
 *   1. 按 schedule->id 找到日程；找不到失败。
 *   2. 调用 gr_validate_schedule 校验。
 *   3. 覆盖 title、category、priority、date、start_time、end_time、deadline、note。
 *   4. 保留原打卡日期和打卡数量。
 *   5. 调用 store_save；失败恢复原字段。
 * 参数: store 存储对象；schedule 编辑后的日程；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_edit_schedule(AppStore* store, const Schedule* schedule, char* error, int error_size) {
    if (!store || !schedule) {
        set_error(error, error_size, "参数为空");
        return false;
    }
    Schedule* target = (Schedule*)todo_find_schedule(store, schedule->id);
    if (!target) {
        set_error(error, error_size, "日程不存在");
        return false;
    }
    if (!gr_validate_schedule(schedule, error, error_size)) {
        return false;
    }

    Schedule backup = *target;

    strncpy(target->title, schedule->title, sizeof(target->title));
    target->category = schedule->category;
    target->priority = schedule->priority;
    strncpy(target->date, schedule->date, sizeof(target->date));
    strncpy(target->start_time, schedule->start_time, sizeof(target->start_time));
    strncpy(target->end_time, schedule->end_time, sizeof(target->end_time));
    strncpy(target->deadline, schedule->deadline, sizeof(target->deadline));
    strncpy(target->note, schedule->note, sizeof(target->note));

    if (!store_save(store, error, error_size)) {
        *target = backup;
        return false;
    }

    return true;
}

/**
 * 功能:
 *   1. 按 schedule_id 找到日程；找不到失败。
 *   2. 把后面的日程前移，schedule_count--。
 *   3. 调用 store_save；失败把原日程放回并恢复 count。
 * 参数: store 存储对象；schedule_id 日程 id；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_remove_schedule(AppStore* store, int schedule_id, char* error, int error_size) {
    if (!store) {
        set_error(error, error_size, "存储对象为空");
        return false;
    }
    int target_idx = -1;
    for (int i = 0; i < store->data.schedule_count; i++) {
        if (store->data.schedules[i].id == schedule_id) {
            target_idx = i;
            break;
        }
    }
    if (target_idx == -1) {
        set_error(error, error_size, "日程不存在");
        return false;
    }

    Schedule backup = store->data.schedules[target_idx];

    for (int i = target_idx; i < store->data.schedule_count - 1; i++) {
        store->data.schedules[i] = store->data.schedules[i + 1];
    }
    store->data.schedule_count--;

    if (!store_save(store, error, error_size)) {
        store->data.schedule_count++;
        for (int i = store->data.schedule_count - 1; i > target_idx; i--) {
            store->data.schedules[i] = store->data.schedules[i - 1];
        }
        store->data.schedules[target_idx] = backup;
        return false;
    }

    return true;
}

/**
 * 功能:
 *   1. 找到待办，检查 checkin_enabled 和 date 是否合法。
 *   2. 在 checkin_dates 中查找 date；找到则移除，找不到则新增。
 *   3. 新增前检查 checkin_count 是否达到 APP_MAX_CHECKINS。
 *   4. 调用 store_save；失败恢复原待办。
 * 参数: store 存储对象；task_id 待办 id；date 打卡日期；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_toggle_task_checkin(AppStore* store, int task_id, const char* date,
                              char* error, int error_size) {
    const Task* task = todo_find_task(store, task_id);
    if (!task || !date) {
        return false;
    }
    return gr_is_checked_in(task->checkin_dates, task->checkin_count, date);
}

/**
 * 功能:
 *   1. 找到日程，检查 checkin_enabled 和 date 是否合法。
 *   2. 在 checkin_dates 中查找 date；找到则移除，找不到则新增。
 *   3. 新增前检查 checkin_count 是否达到 APP_MAX_CHECKINS。
 *   4. 调用 store_save；失败恢复原日程。
 * 参数: store 存储对象；schedule_id 日程 id；date 打卡日期；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool todo_toggle_schedule_checkin(AppStore* store, int schedule_id, const char* date,
                                  char* error, int error_size) {
    if (!store || !date) {
        set_error(error, error_size, "参数为空");
        return false;
    }
    Schedule* target = (Schedule*)todo_find_schedule(store, schedule_id);
    if (!target) {
        set_error(error, error_size, "日程不存在");
        return false;
    }

    Schedule backup = *target;

    int exist_idx = -1;
    for (int i = 0; i < target->checkin_count; i++) {
        if (strcmp(target->checkin_dates[i], date) == 0) {
            exist_idx = i;
            break;
        }
    }

    if (exist_idx != -1) {
        for (int i = exist_idx; i < target->checkin_count - 1; i++) {
            strncpy(target->checkin_dates[i], target->checkin_dates[i + 1], APP_DATE_SIZE);
        }
        target->checkin_count--;
    }
    else {
        if (target->checkin_count >= APP_MAX_CHECKINS) {
            set_error(error, error_size, "已达到最大打卡次数");
            return false;
        }
        strncpy(target->checkin_dates[target->checkin_count], date, APP_DATE_SIZE);
        target->checkin_count++;
    }

    if (!store_save(store, error, error_size)) {
        *target = backup;
        return false;
    }

    return true;
}

/**
 * 功能:
 *   1. 找到待办。
 *   2. 调用 gr_is_checked_in 判断 date 是否在打卡日期中。
 * 参数: store 存储对象；task_id 待办 id；date 日期
 * 返回值: 已打卡 true，否则 false
 */
bool todo_is_task_checked_in(AppStore* store, int task_id, const char* date) {

    //因为todo_find_task的返回值类型为只读，所以接收也应为 只读
const  Task * task=todo_find_task(store, task_id);

if (!task || !date) return false;

return gr_is_checked_in(task->checkin_dates, task->checkin_count, date);



}

/**
 * 功能:
 *   1. 找到日程。
 *   2. 调用 gr_is_checked_in 判断 date 是否在打卡日期中。
 * 参数: store 存储对象；schedule_id 日程 id；date 日期
 * 返回值: 已打卡 true，否则 false
 */
bool todo_is_schedule_checked_in(AppStore* store, int schedule_id, const char* date) {
    const Schedule* schedule = todo_find_schedule(store, schedule_id);
    if (!schedule || !date) {
        return false;
    }
    return gr_is_checked_in(schedule->checkin_dates, schedule->checkin_count, date);
}
