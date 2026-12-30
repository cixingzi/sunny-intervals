// 事件选择（对应原型 P5）。
#include <easyx.h>
#include <stdio.h>
#include <string.h>

#include "EventPickerPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/flow/TimeFlow.h"
#include "../../global/AppDraft.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

EventPickerPage::EventPickerPage() : AppPage(PageId::EventPicker), category((Category)-1), priority((Priority)-1) {
}

void EventPickerPage::init() {
    PageScaffold::applyBackground();
}

void EventPickerPage::draw(long long dlt) {
    static const char* categoryLabels[5] = {"全部分类", "未分类", "学习", "工作", "生活"};
    static const char* priorityLabels[4] = {"全部优先级", "低", "中", "高"};
    Task tasks[16];
    Schedule schedules[16];
    int taskCount = 0;
    int scheduleCount = 0;
    int i;
    int x;
    char line[300];
    char draftDate[APP_DATE_SIZE];
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    clock_today(draftDate, sizeof(draftDate));
    if (g_timeDraft.date[0] != '\0') {
        snprintf(draftDate, sizeof(draftDate), "%s", g_timeDraft.date);
    }
    for (i = 0; i < appStore.data.task_count && taskCount < 16; ++i) {
        const Task* task = &appStore.data.tasks[i];
        if (((int)category < 0 || (int)task->category == (int)category) &&
            ((int)priority < 0 || (int)task->priority == (int)priority)) {
            tasks[taskCount++] = *task;
        }
    }
    for (i = 0; i < appStore.data.schedule_count && scheduleCount < 16; ++i) {
        const Schedule* schedule = &appStore.data.schedules[i];
        if (((int)category < 0 || (int)schedule->category == (int)category) &&
            ((int)priority < 0 || (int)schedule->priority == (int)priority)) {
            schedules[scheduleCount++] = *schedule;
        }
    }

    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("选择事件", 32, 80);
    PageScaffold::drawButton(322, 74, 82, 28, "自由标注", false);
    PageScaffold::drawButton(410, 74, 64, 28, "返回", false);
    PageScaffold::drawButton(484, 74, 24, 28, "×", false);

    x = 32;
    for (i = 0; i < 5; ++i) {
        int active = (i == 0 && (int)category < 0) || (i > 0 && (int)category == i - 1);
        PageScaffold::drawTag(x, 118, categoryLabels[i], active);
        x += PageScaffold::textWidth(categoryLabels[i], 13) + 18 + 8;
    }
    x = 32;
    for (i = 0; i < 4; ++i) {
        int active = (i == 0 && (int)priority < 0) || (i > 0 && (int)priority == i - 1);
        PageScaffold::drawTag(x, 150, priorityLabels[i], active);
        x += PageScaffold::textWidth(priorityLabels[i], 13) + 18 + 8;
    }

    if (taskCount + scheduleCount == 0) {
        PageScaffold::drawText("没有匹配的事件", 32, 220, 14);
        PageScaffold::drawText("调整筛选，或使用自由标注", 32, 244, 13);
    }
    for (i = 0; i < taskCount && i < 12; ++i) {
        int y = 196 + i * 32;
        setfillcolor(theme.muted);
        solidcircle(38, y + 8, 3);
        snprintf(line, sizeof(line), "%s", tasks[i].title);
        PageScaffold::drawTextColor(line, 54, y, 15, theme.text);
        PageScaffold::drawTag(330, y - 2, PageScaffold::categoryName(tasks[i].category), false);
        PageScaffold::drawTextColor(">", 466, y, 15, theme.hint);
    }
    for (i = 0; i < scheduleCount && taskCount + i < 12; ++i) {
        int y = 196 + (taskCount + i) * 32;
        setfillcolor(theme.muted);
        solidcircle(38, y + 8, 3);
        snprintf(line, sizeof(line), "%s", schedules[i].title);
        PageScaffold::drawTextColor(line, 54, y, 15, theme.text);
        PageScaffold::drawTag(330, y - 2, "日程", false);
        PageScaffold::drawTextColor(">", 466, y, 15, theme.hint);
    }
    snprintf(line, sizeof(line), "共 %d 条", taskCount + scheduleCount);
    PageScaffold::drawTextColor(line, 32, 594, 12, theme.hint);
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
            if (msg.x >= 484 && msg.x <= 508 && msg.y >= 74 && msg.y <= 102) {
                changeView(createPage(PageId::Home));
                return;
            }
            if (msg.y >= 74 && msg.y <= 102) {
                if (msg.x >= 410 && msg.x <= 474) {
                    changeView(createPage(PageId::TimeDetail));
                    return;
                }
                if (msg.x >= 322 && msg.x <= 404) {
                    time_draft_clear();
                    snprintf(g_timeDraft.date, APP_DATE_SIZE, "%s", draftDate);
                    g_timeDraft.has_draft = true;
                    g_timeDraft.task_id = -1;
                    g_timeDraft.schedule_id = -1;
                    g_timeDraft.category = (int)category >= 0 ? category : CATEGORY_UNCATEGORIZED;
                    g_timeDraft.priority = (int)priority >= 0 ? priority : PRIORITY_MEDIUM;
                    changeView(createPage(PageId::TimeDetail));
                    return;
                }
            }
            x = 32;
            for (i = 0; i < 5; ++i) {
                int width = PageScaffold::textWidth(categoryLabels[i], 13) + 18;
                if (msg.y >= 118 && msg.y <= 142 && msg.x >= x && msg.x <= x + width) {
                    category = (Category)(i == 0 ? -1 : i - 1);
                    return;
                }
                x += width + 8;
            }
            x = 32;
            for (i = 0; i < 4; ++i) {
                int width = PageScaffold::textWidth(priorityLabels[i], 13) + 18;
                if (msg.y >= 150 && msg.y <= 174 && msg.x >= x && msg.x <= x + width) {
                    priority = (Priority)(i == 0 ? -1 : i - 1);
                    return;
                }
                x += width + 8;
            }
            if (msg.y >= 196 && msg.y < 196 + (taskCount + scheduleCount) * 32) {
                int index = (msg.y - 196) / 32;
                if (index >= 0 && index < 12 && index < taskCount + scheduleCount) {
                    if (index < taskCount) {
                        time_draft_clear();
                        snprintf(g_timeDraft.date, APP_DATE_SIZE, "%s", draftDate);
                        g_timeDraft.has_draft = true;
                        g_timeDraft.task_id = tasks[index].id;
                        g_timeDraft.schedule_id = -1;
                        snprintf(g_timeDraft.title, APP_TITLE_SIZE, "%s", tasks[index].title);
                        g_timeDraft.category = tasks[index].category;
                        g_timeDraft.priority = tasks[index].priority;
                        snprintf(g_timeDraft.deadline, APP_DATETIME_SIZE, "%s", tasks[index].deadline);
                    } else {
                        int si = index - taskCount;
                        time_draft_clear();
                        snprintf(g_timeDraft.date, APP_DATE_SIZE, "%s", draftDate);
                        g_timeDraft.has_draft = true;
                        g_timeDraft.task_id = -1;
                        g_timeDraft.schedule_id = schedules[si].id;
                        snprintf(g_timeDraft.title, APP_TITLE_SIZE, "%s", schedules[si].title);
                        g_timeDraft.category = schedules[si].category;
                        g_timeDraft.priority = schedules[si].priority;
                        snprintf(g_timeDraft.deadline, APP_DATETIME_SIZE, "%s", schedules[si].deadline);
                    }
                    changeView(createPage(PageId::TimeDetail));
                    return;
                }
            }
        }
    }
}
