// 本地账本管理（对应原型 P11）。
#include <easyx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "LedgerPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/flow/FocusFlow.h"
#include "../../controller/flow/LedgerFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

LedgerPage::LedgerPage() : AppPage(PageId::Ledger) {
}

void LedgerPage::init() {
    PageScaffold::applyBackground();
}

void LedgerPage::draw(long long dlt) {
    char ledgers[APP_STORE_MAX_LEDGERS][APP_LEDGER_NAME_SIZE];
    int count;
    int i;
    char line[256];
    char error[256];
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("本地账本", 32, 80);
    PageScaffold::drawButton(390, 74, 80, 28, "+ 新账本", false);
    PageScaffold::drawButton(476, 74, 32, 28, "返回", false);
    PageScaffold::drawTextColor("本地账本各自保存记录，当前不跨设备同步。", 32, 120, 13, theme.hint);

    count = ledger_get_ledgers(&appStore, ledgers, APP_STORE_MAX_LEDGERS);
    if (count == 0) {
        PageScaffold::drawText("还没有账本", 32, 180, 15);
    }
    for (i = 0; i < count && i < 10; ++i) {
        int y = 160 + i * 42;
        bool current = strcmp(ledgers[i], ledger_get_current(&appStore)) == 0;
        PageScaffold::drawTextColor(ledgers[i], 32, y, 15, current ? theme.header : theme.text);
        if (current) {
            PageScaffold::drawTag(220, y - 2, "使用中", true);
        } else {
            PageScaffold::drawTextColor("切换 >", 400, y + 2, 12, theme.hint);
        }
        setlinecolor(theme.lineSoft);
        ::line(32, y + 26, 492, y + 26);
    }
    snprintf(line, sizeof(line), "共 %d 条", count);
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
            if (msg.y >= 74 && msg.y <= 102) {
                if (msg.x >= 390 && msg.x <= 470) {
                    char name[APP_LEDGER_NAME_SIZE];
                    char copyText[8];
                    FormField fields[2];
                    name[0] = '\0';
                    snprintf(copyText, sizeof(copyText), "%s", "0");
                    fields[0].label = "新账本名称";
                    fields[0].value = name;
                    fields[0].value_size = sizeof(name);
                    fields[0].multiline = false;
                    fields[1].label = "是否复制当前记录（0否 1是）";
                    fields[1].value = copyText;
                    fields[1].value_size = sizeof(copyText);
                    fields[1].multiline = false;
                    if (!PageScaffold::showForm("新账本名称", "", "点击确定 · 点击取消",
                                                 fields, 2, "确定")) {
                        return;
                    }
                    error[0] = '\0';
                    if (!ledger_create(&appStore, name, atoi(copyText) != 0, error, sizeof(error))) {
                        PageScaffold::showMessage(error);
                    }
                    return;
                }
                if (msg.x >= 476 && msg.x <= 508) {
                    changeView(createPage(PageId::Settings));
                    return;
                }
            }
            if (msg.y >= 150 && msg.y <= 570) {
                i = (msg.y - 160) / 42;
                if (i >= 0 && i < count && i < 10) {
                    if (strcmp(ledgers[i], ledger_get_current(&appStore)) != 0) {
                        if (focus_is_active() && !focus_is_paused() &&
                            !PageScaffold::confirm("专注正在运行，切换账本后本轮会暂停并留在原账本。确定吗？")) {
                            return;
                        }
                        error[0] = '\0';
                        if (!ledger_switch(&appStore, ledgers[i], error, sizeof(error))) {
                            PageScaffold::showMessage(error);
                        }
                    }
                    return;
                }
            }
        }
    }
}
