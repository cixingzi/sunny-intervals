// 关联待办（对应原型 P12）。
#include <easyx.h>
#include <stdio.h>

#include "RelatedTodoPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/flow/FocusFlow.h"
#include "../../controller/flow/TodoFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

RelatedTodoPage::RelatedTodoPage() : AppPage(PageId::RelatedTodo) {
}

void RelatedTodoPage::init() {
    PageScaffold::applyBackground();
}

void RelatedTodoPage::draw(long long dlt) {
    Task tasks[12];
    int count;
    int i;
    char today[APP_DATE_SIZE];
    char line[256];
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    clock_today(today, sizeof(today));
    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("关联待办", 32, 80);
    PageScaffold::drawButton(410, 74, 64, 28, "返回", false);
    PageScaffold::drawButton(484, 74, 24, 28, "×", false);
    PageScaffold::drawButton(32, 118, 200, 32, "自由专注 · 取消关联", false);

    count = todo_get_tasks(&appStore, TASK_FILTER_INCOMPLETE, today, tasks, 12);
    if (count == 0) {
        PageScaffold::drawText("没有未完成的待办", 32, 190, 15);
        PageScaffold::drawText("也可以从自由专注开始", 32, 216, 13);
    }
    for (i = 0; i < count && i < 10; ++i) {
        int y = 174 + i * 36;
        setfillcolor(theme.muted);
        solidcircle(40, y + 10, 3);
        PageScaffold::drawTextColor(tasks[i].title, 56, y, 15, theme.text);
        PageScaffold::drawTextColor(tasks[i].plan_date, 330, y + 2, 12, theme.hint);
        PageScaffold::drawTextColor(">", 466, y, 15, theme.hint);
    }
    snprintf(line, sizeof(line), "点选一项，回到定时开始专注");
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
            if (msg.x >= 410 && msg.x <= 474 && msg.y >= 74 && msg.y <= 102) {
                changeView(createPage(PageId::Focus));
                return;
            }
            if (msg.x >= 32 && msg.x <= 232 && msg.y >= 118 && msg.y <= 150) {
                g_focus_state.task_id = -1;
                changeView(createPage(PageId::Focus));
                return;
            }
            if (msg.y >= 174 && msg.y < 174 + count * 36) {
                i = (msg.y - 174) / 36;
                if (i >= 0 && i < count && i < 10) {
                    g_focus_state.task_id = tasks[i].id;
                    changeView(createPage(PageId::Focus));
                    return;
                }
            }
        }
    }
}
