// 七日专注（对应原型 P13）。
#include <easyx.h>
#include <stdio.h>

#include "SevenDayPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/flow/ReportFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

SevenDayPage::SevenDayPage() : AppPage(PageId::SevenDay) {
}

void SevenDayPage::init() {
    PageScaffold::applyBackground();
}

void SevenDayPage::draw(long long dlt) {
    char today[APP_DATE_SIZE];
    char dates[7][APP_DATE_SIZE];
    int minutes[7];
    int count;
    int total = 0;
    int maxMinutes = 1;
    int i;
    char line[128];
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    clock_today(today, sizeof(today));
    count = report_get_focus_trend(&appStore, today, dates, minutes, 7);
    for (i = 0; i < count; ++i) {
        total += minutes[i];
        if (minutes[i] > maxMinutes) {
            maxMinutes = minutes[i];
        }
    }

    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("七日专注", 32, 80);
    PageScaffold::drawButton(410, 74, 64, 28, "返回", false);
    PageScaffold::drawButton(484, 74, 24, 28, "×", false);
    snprintf(line, sizeof(line), "七日合计 %d 分钟", total);
    PageScaffold::drawTextColor(line, 32, 122, 16, theme.header);
    PageScaffold::drawTextColor("点日期查看当天日报", 330, 126, 12, theme.hint);

    setlinecolor(theme.line);
    ::line(40, 520, 492, 520);
    for (i = 0; i < count; ++i) {
        int height = minutes[i] > 0 ? (int)((double)minutes[i] / maxMinutes * 300.0) : 4;
        int x = 56 + i * 60;
        setfillcolor(theme.accentLine);
        solidroundrect(x, 520 - height, x + 32, 520, 4, 4);
        snprintf(line, sizeof(line), "%d", minutes[i]);
        PageScaffold::drawTextColor(line, x + 6, 520 - height - 20, 12, theme.hint);
        snprintf(line, sizeof(line), "%s", dates[i] + 5);
        PageScaffold::drawTextColor(line, x + 2, 530, 12, theme.hint);
    }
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
            if (msg.x >= 410 && msg.x <= 474 && msg.y >= 74 && msg.y <= 102) {
                changeView(createPage(PageId::Report));
                return;
            }
            if (msg.x >= 484 && msg.x <= 508 && msg.y >= 74 && msg.y <= 102) {
                changeView(createPage(PageId::Home));
                return;
            }
        }
    }
}
