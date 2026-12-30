// 待办（对应原型 P2）。
#include <easyx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "TodoPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/domain/GameRules.h"
#include "../../controller/flow/FocusFlow.h"
#include "../../controller/flow/TodoFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

static void showTaskForm(AppStore* store, int taskId) {
    Task task;
    char categoryText[8];
    char priorityText[8];
    char checkinText[8];
    char error[256];
    bool editing = taskId > 0;
    const Task* existing = editing ? todo_find_task(store, taskId) : NULL;
    FormField fields[6];

    task_reset(&task);
    if (editing) {
        if (existing == NULL) {
            PageScaffold::showMessage("待办不存在。");
            return;
        }
        task = *existing;
    } else {
        clock_today(task.plan_date, sizeof(task.plan_date));
    }
    if (editing) {
        snprintf(categoryText, sizeof(categoryText), "%d", (int)task.category);
        snprintf(priorityText, sizeof(priorityText), "%d", (int)task.priority);
        snprintf(checkinText, sizeof(checkinText), "%d", task.checkin_enabled ? 1 : 0);
    } else {
        categoryText[0] = '\0';
        priorityText[0] = '\0';
        checkinText[0] = '\0';
    }

    fields[0].label = "事件名称";
    fields[0].value = task.title;
    fields[0].value_size = sizeof(task.title);
    fields[0].multiline = false;
    fields[1].label = "日期 · 年-月-日（YYYY-MM-DD）";
    fields[1].value = task.plan_date;
    fields[1].value_size = sizeof(task.plan_date);
    fields[1].multiline = false;
    fields[2].label = "事件分类（0未分类 1学习 2工作 3生活）";
    fields[2].value = categoryText;
    fields[2].value_size = sizeof(categoryText);
    fields[2].multiline = false;
    fields[3].label = "优先级（0低 1中 2高）";
    fields[3].value = priorityText;
    fields[3].value_size = sizeof(priorityText);
    fields[3].multiline = false;
    fields[4].label = "重要事件截止时间 · 留空关闭";
    fields[4].value = task.deadline;
    fields[4].value_size = sizeof(task.deadline);
    fields[4].multiline = false;
    fields[5].label = "打卡方式（0不打卡 1每日打卡）";
    fields[5].value = checkinText;
    fields[5].value_size = sizeof(checkinText);
    fields[5].multiline = false;

    if (!PageScaffold::showForm("待办事项", "设置日期、分类、优先级与提醒",
                                 "点击保存 · 点击取消",
                                 fields, 6, "保存")) {
        return;
    }
    task.category = (Category)atoi(categoryText);
    if (task.category < CATEGORY_UNCATEGORIZED || task.category > CATEGORY_LIFE) {
        task.category = CATEGORY_UNCATEGORIZED;
    }
    task.priority = (Priority)atoi(priorityText);
    if (task.priority < PRIORITY_LOW || task.priority > PRIORITY_HIGH) {
        task.priority = PRIORITY_LOW;
    }
    task.checkin_enabled = atoi(checkinText) != 0;

    error[0] = '\0';
    if (editing) {
        if (!todo_edit_task(store, &task, error, sizeof(error))) {
            PageScaffold::showMessage(error);
        }
    } else {
        if (!todo_add_task(store, task, error, sizeof(error))) {
            PageScaffold::showMessage(error);
        }
    }
}

TodoPage::TodoPage() : AppPage(PageId::Todo), filter(TASK_FILTER_ALL) {
}

void TodoPage::init() {
    PageScaffold::applyBackground();
}

void TodoPage::draw(long long dlt) {
    static const char* filterLabels[5] = {"全部", "今天", "已完成", "未完成", "高优先级"};
    Task tasks[12];
    Task todayTasks[32];
    int taskCount;
    int todayCount;
    int i;
    int x;
    char today[APP_DATE_SIZE];
    char now[APP_DATETIME_SIZE];
    char line[300];
    char deadlineText[64];
    char error[256];
    long long nowMs;
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    clock_today(today, sizeof(today));
    clock_now_text(now, sizeof(now));
    nowMs = clock_now_ms();

    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("待办", 32, 80);
    PageScaffold::drawButton(404, 74, 74, 28, "+ 新待办", false);
    PageScaffold::drawButton(484, 74, 24, 28, "×", false);

    todayCount = todo_get_tasks_by_date(&appStore, today, todayTasks, 32);
    {
        int done = 0;
        for (i = 0; i < todayCount; ++i) {
            if (todayTasks[i].completed) {
                ++done;
            }
        }
        snprintf(line, sizeof(line), "到期进度 %d / %d", done, todayCount);
        PageScaffold::drawTextColor(line, 32, 118, 13, theme.hint);
        PageScaffold::drawProgress(150, 126, 180, 6,
                                   todayCount > 0 ? (double)done / (double)todayCount : 0.0);
    }

    x = 32;
    for (i = 0; i < 5; ++i) {
        PageScaffold::drawTag(x, 150, filterLabels[i], (int)filter == i);
        x += PageScaffold::textWidth(filterLabels[i], 13) + 18 + 8;
    }

    taskCount = todo_get_tasks(&appStore, filter, today, tasks, 12);
    if (taskCount == 0) {
        PageScaffold::drawText("无待办", 32, 210, 16);
        PageScaffold::drawText("点击右上角的「+ 新待办」", 32, 236, 14);
    }
    for (i = 0; i < taskCount && i < 10; ++i) {
        const Task* task = &tasks[i];
        int y = 194 + i * 36;
        setfillcolor(task->completed ? theme.accent : theme.panel);
        setlinecolor(theme.muted);
        setlinestyle(PS_SOLID, 1);
        circle(42, y + 10, 6);
        if (task->completed) {
            solidcircle(42, y + 10, 5);
        }
        snprintf(line, sizeof(line), "%s", task->title);
        PageScaffold::drawTextColor(line, 60, y, 15, task->completed ? theme.muted : theme.text);
        snprintf(line, sizeof(line), "%s · %s", PageScaffold::categoryName(task->category), task->plan_date);
        PageScaffold::drawTextColor(line, 220, y + 2, 12, theme.hint);
        PageScaffold::drawTag(320, y - 2, PageScaffold::priorityName(task->priority), false);
        if (!task->completed && task->deadline[0] != '\0') {
            gr_deadline_text(task->deadline, now, deadlineText, sizeof(deadlineText));
            PageScaffold::drawTextColor(deadlineText, 60, y + 18, 11, theme.muted);
        }
        PageScaffold::drawTextColor("专注", 374, y + 2, 12, theme.accent);
        PageScaffold::drawTextColor(task->checkin_enabled ? (todo_is_task_checked_in(&appStore, task->id, today) ? "已打卡" : "打卡") : "编辑",
                                     408, y + 2, 12, theme.hint);
        PageScaffold::drawTextColor("删除", 452, y + 2, 12, theme.hint);
    }
    snprintf(line, sizeof(line), "共 %d 条", taskCount);
    PageScaffold::drawTextColor(line, 32, 592, 12, theme.hint);
    PageScaffold::drawDashedBox(528, 66, 736, 560, "自选背景图");

    {
        ExMessage msg;
        while (peekmessage(&msg, EX_MOUSE)) {
            if (msg.message != WM_LBUTTONDOWN) {
                continue;
            }
            if (handleNavClick(msg.x, msg.y)) {
                return;
            }
            if (msg.x >= 404 && msg.x <= 478 && msg.y >= 74 && msg.y <= 102) {
                showTaskForm(&appStore, 0);
                return;
            }
            if (msg.x >= 484 && msg.x <= 508 && msg.y >= 74 && msg.y <= 102) {
                changeView(createPage(PageId::Home));
                return;
            }
            x = 32;
            for (i = 0; i < 5; ++i) {
                int width = PageScaffold::textWidth(filterLabels[i], 13) + 18;
                if (msg.y >= 150 && msg.y <= 174 && msg.x >= x && msg.x <= x + width) {
                    filter = (TaskFilter)i;
                    return;
                }
                x += width + 8;
            }
            if (msg.y < 194 || msg.y > 570) {
                continue;
            }
            i = (msg.y - 194) / 36;
            if (i < 0 || i >= taskCount || i >= 10) {
                continue;
            }
            if (msg.x >= 34 && msg.x <= 52) {
                if (!todo_set_completed(&appStore, tasks[i].id, !tasks[i].completed, today, error, sizeof(error))) {
                    PageScaffold::showMessage(error);
                }
                return;
            }
            if (msg.x >= 370 && msg.x <= 402) {
                focus_start(&appStore, tasks[i].id, 25, nowMs);
                changeView(createPage(PageId::Focus));
                return;
            }
            if (msg.x >= 404 && msg.x <= 442) {
                if (tasks[i].checkin_enabled) {
                    if (!todo_toggle_task_checkin(&appStore, tasks[i].id, today, error, sizeof(error))) {
                        PageScaffold::showMessage(error);
                    }
                } else {
                    showTaskForm(&appStore, tasks[i].id);
                }
                return;
            }
            if (msg.x >= 446) {
                if (PageScaffold::confirm("确定删除这条待办吗？")) {
                    if (!todo_remove_task(&appStore, tasks[i].id, error, sizeof(error))) {
                        PageScaffold::showMessage(error);
                    }
                }
                return;
            }
            showTaskForm(&appStore, tasks[i].id);
            return;
        }
    }
}
