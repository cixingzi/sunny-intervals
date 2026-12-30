// 今日书桌（对应原型 P1）。
#include <easyx.h>
#include <stdio.h>
#include <string.h>

#include "HomePage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/domain/GameRules.h"
#include "../../controller/flow/FocusFlow.h"
#include "../../controller/flow/TodoFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

HomePage::HomePage() : AppPage(PageId::Home) {
}

void HomePage::init() {
    PageScaffold::applyBackground();
}

void HomePage::draw(long long dlt) {
    static const char* weekNames[7] = {"星期日", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六"};
    char today[APP_DATE_SIZE];
    char now[APP_DATETIME_SIZE];
    char clockText[APP_TIME_SIZE];
    char dateText[64];
    char line[256];
    char deadlineText[64];
    Task tasks[8];
    int taskCount;
    int year;
    int month;
    int day;
    int weekday;
    int i;
    int totalMinutes;
    long long nowMs;
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    clock_today(today, sizeof(today));
    clock_now_text(now, sizeof(now));
    nowMs = clock_now_ms();
    focus_update(&appStore, nowMs, today);
    clock_date_parts(today, &year, &month, &day);
    weekday = clock_weekday(today);
    if (weekday < 0) {
        weekday = 0;
    }
    snprintf(clockText, sizeof(clockText), "%s", now + 11);
    snprintf(dateText, sizeof(dateText), "%d 月 %d 日 · %s", month, day, weekNames[weekday]);
    totalMinutes = gr_total_minutes_on_date(&appStore.data, today);

    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("今日书桌", 32, 80);
    PageScaffold::drawTextColor(dateText, 390, 85, 13, theme.hint);
    PageScaffold::drawTextColor(clockText, 32, 118, 44, theme.header);
    PageScaffold::drawText("留一点时间，专注眼前的事", 32, 178, 15);

    if (focus_is_active()) {
        PageScaffold::drawButton(32, 214, 120, 38, focus_is_paused() ? "继续专注" : "暂停专注", true);
    } else {
        PageScaffold::drawButton(32, 214, 120, 38, "开始专注", true);
    }
    if (focus_is_active()) {
        int remaining = focus_get_remaining_seconds(nowMs);
        snprintf(line, sizeof(line), "%02d:%02d >", remaining / 60, remaining % 60);
        PageScaffold::drawButton(162, 214, 110, 38, line, false);
    } else {
        PageScaffold::drawButton(162, 214, 110, 38, "25 分钟 >", false);
    }

    PageScaffold::drawText("今日待办", 32, 278, 18);
    PageScaffold::drawButton(410, 272, 74, 28, "全部 >", false);
    taskCount = todo_get_tasks(&appStore, TASK_FILTER_TODAY, today, tasks, 8);
    if (taskCount == 0) {
        PageScaffold::drawButton(32, 318, 452, 34, "+ 添加第一件待办", false);
        PageScaffold::drawText("今天没有到期的待办", 32, 366, 14);
    } else {
        for (i = 0; i < taskCount && i < 6; ++i) {
            int y = 318 + i * 36;
            setfillcolor(tasks[i].completed ? theme.accent : theme.panel);
            setlinecolor(theme.muted);
            setlinestyle(PS_SOLID, 1);
            circle(44, y + 8, 6);
            if (tasks[i].completed) {
                solidcircle(44, y + 8, 5);
            }
            PageScaffold::drawTextColor(tasks[i].title, 60, y, 16, theme.text);
            snprintf(line, sizeof(line), "%s", tasks[i].completed ? "已完成" : PageScaffold::categoryName(tasks[i].category));
            PageScaffold::drawTextColor(line, 360, y + 1, 13, theme.hint);
            if (!tasks[i].completed && tasks[i].deadline[0] != '\0') {
                gr_deadline_text(tasks[i].deadline, now, deadlineText, sizeof(deadlineText));
                PageScaffold::drawTextColor(deadlineText, 60, y + 20, 12, theme.muted);
            }
        }
    }

    snprintf(line, sizeof(line), "今日投入 %d 分钟", totalMinutes);
    PageScaffold::drawTextColor(line, 32, 586, 14, theme.hint);
    PageScaffold::drawButton(400, 576, 84, 28, "看日报 >", false);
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
            if (msg.x >= 32 && msg.x <= 152 && msg.y >= 214 && msg.y <= 252) {
                if (focus_is_active()) {
                    if (focus_is_paused()) {
                        focus_resume(nowMs);
                    } else {
                        focus_pause(nowMs);
                    }
                } else {
                    focus_start(&appStore, -1, 25, nowMs);
                }
                return;
            }
            if (msg.x >= 162 && msg.x <= 272 && msg.y >= 214 && msg.y <= 252) {
                changeView(createPage(PageId::Focus));
                return;
            }
            if (msg.x >= 410 && msg.x <= 484 && msg.y >= 272 && msg.y <= 300) {
                changeView(createPage(PageId::Todo));
                return;
            }
            if (msg.x >= 32 && msg.x <= 484 && msg.y >= 318 && msg.y <= 534) {
                if (taskCount == 0) {
                    changeView(createPage(PageId::Todo));
                }
                return;
            }
            if (msg.x >= 400 && msg.x <= 484 && msg.y >= 576 && msg.y <= 604) {
                changeView(createPage(PageId::Report));
                return;
            }
        }
    }
}
