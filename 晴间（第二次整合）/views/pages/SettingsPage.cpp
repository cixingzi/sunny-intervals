// 书桌设置（对应原型 P10）。
#include <easyx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "SettingsPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/flow/LedgerFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Music.h"

SettingsPage::SettingsPage() : AppPage(PageId::Settings) {
}

void SettingsPage::init() {
    PageScaffold::applyBackground();
}

void SettingsPage::draw(long long dlt) {
    char ledgers[APP_STORE_MAX_LEDGERS][APP_LEDGER_NAME_SIZE];
    int ledgerCount;
    char line[300];
    char error[256];
    char path[APP_PATH_SIZE];
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("书桌设置", 32, 80);
    PageScaffold::drawButton(484, 74, 24, 28, "×", false);
    snprintf(line, sizeof(line), "当前场景 / %s · %s", PageScaffold::themeName((int)ledger_get_theme(&appStore)),
             ledger_get_background(&appStore)[0] != '\0' ? "自选背景" : "纯色背景");
    PageScaffold::drawTextColor(line, 32, 122, 13, theme.hint);

    PageScaffold::drawButton(32, 156, 150, 30, "更换背景", false);
    PageScaffold::drawButton(190, 156, 100, 30, "恢复原图", false);
    snprintf(line, sizeof(line), "背景：%s", ledger_get_background(&appStore)[0] != '\0'
                 ? ledger_get_background(&appStore) : "（纯色）");
    PageScaffold::drawTextColor(line, 32, 198, 12, theme.hint);

    ledgerCount = ledger_get_ledgers(&appStore, ledgers, APP_STORE_MAX_LEDGERS);
    snprintf(line, sizeof(line), "本地账本 · %d", ledgerCount);
    PageScaffold::drawTextColor(line, 32, 244, 14, theme.text);
    PageScaffold::drawButton(32, 272, 170, 30, "切换与管理账本", false);
    PageScaffold::drawTextColor("当前不跨设备同步", 220, 280, 12, theme.hint);

    PageScaffold::drawButton(32, 328, 110, 30, "创建备份", false);
    PageScaffold::drawButton(150, 328, 120, 30, "从备份恢复", false);
    PageScaffold::drawButton(280, 328, 110, 30, "迁移旧档", false);

    PageScaffold::drawTextColor("背景音乐", 32, 388, 14, theme.text);
    PageScaffold::drawButton(110, 382, 110, 30, "设置音乐", false);
    PageScaffold::drawButton(230, 382, 110, 30, ledger_is_music_enabled(&appStore) ? "停止音乐" : "播放音乐", false);
    snprintf(line, sizeof(line), "音乐文件：%s", ledger_get_music_path(&appStore)[0] != '\0'
                 ? ledger_get_music_path(&appStore) : "（未设置）");
    PageScaffold::drawTextColor(line, 32, 424, 12, theme.hint);
    PageScaffold::drawTextColor("各账本独立备份，背景资源单独保存。", 32, 590, 12, theme.hint);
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
            if (msg.y >= 156 && msg.y <= 186) {
                if (msg.x >= 32 && msg.x <= 182) {
                    FormField field;
                    snprintf(path, sizeof(path), "%s", ledger_get_background(&appStore));
                    field.label = "路径";
                    field.value = path;
                    field.value_size = sizeof(path);
                    field.multiline = false;
                    if (PageScaffold::showForm("背景图片", "输入 PNG/JPG/BMP 路径",
                                                 "点击确定 · 点击取消", &field, 1, "确定")) {
                        error[0] = '\0';
                        if (!ledger_set_background(&appStore, path, error, sizeof(error))) {
                            PageScaffold::showMessage(error);
                        }
                    }
                    return;
                }
                if (msg.x >= 190 && msg.x <= 290) {
                    error[0] = '\0';
                    if (!ledger_set_background(&appStore, "", error, sizeof(error))) {
                        PageScaffold::showMessage(error);
                    }
                    return;
                }
            }
            if (msg.x >= 32 && msg.x <= 202 && msg.y >= 272 && msg.y <= 302) {
                changeView(createPage(PageId::Ledger));
                return;
            }
            if (msg.y >= 328 && msg.y <= 358) {
                if (msg.x >= 32 && msg.x <= 142) {
                    error[0] = '\0';
                    if (ledger_backup(&appStore, path, sizeof(path), error, sizeof(error))) {
                        PageScaffold::showMessage(path);
                    } else {
                        PageScaffold::showMessage(error);
                    }
                    return;
                }
                if (msg.x >= 150 && msg.x <= 270) {
                    FormField field;
                    path[0] = '\0';
                    field.label = "路径";
                    field.value = path;
                    field.value_size = sizeof(path);
                    field.multiline = false;
                    if (PageScaffold::showForm("备份文件路径", "", "点击确定 · 点击取消",
                                                 &field, 1, "确定")) {
                        if (PageScaffold::confirm("恢复备份会覆盖当前账本，确定吗？")) {
                            error[0] = '\0';
                            if (!ledger_restore(&appStore, path, error, sizeof(error))) {
                                PageScaffold::showMessage(error);
                            }
                        }
                    }
                    return;
                }
                if (msg.x >= 280 && msg.x <= 390) {
                    FormField field;
                    path[0] = '\0';
                    field.label = "路径";
                    field.value = path;
                    field.value_size = sizeof(path);
                    field.multiline = false;
                    if (PageScaffold::showForm("旧存档路径", "", "点击确定 · 点击取消",
                                                 &field, 1, "确定")) {
                        if (PageScaffold::confirm("确定读取旧存档并迁移吗？")) {
                            error[0] = '\0';
                            if (!ledger_migrate(&appStore, path, error, sizeof(error))) {
                                PageScaffold::showMessage(error);
                            }
                        }
                    }
                    return;
                }
            }
            if (msg.y >= 382 && msg.y <= 412) {
                if (msg.x >= 110 && msg.x <= 220) {
                    FormField field;
                    snprintf(path, sizeof(path), "%s", ledger_get_music_path(&appStore));
                    field.label = "路径";
                    field.value = path;
                    field.value_size = sizeof(path);
                    field.multiline = false;
                    if (PageScaffold::showForm("背景音乐", "输入 WAV/MP3 文件路径",
                                                 "点击确定 · 点击取消", &field, 1, "确定")) {
                        error[0] = '\0';
                        if (!ledger_set_music_path(&appStore, path, error, sizeof(error))) {
                            PageScaffold::showMessage(error);
                        } else {
                            music_sync(&appStore);
                        }
                    }
                    return;
                }
                if (msg.x >= 230 && msg.x <= 340) {
                    error[0] = '\0';
                    if (!ledger_set_music_enabled(&appStore, !ledger_is_music_enabled(&appStore),
                                                  error, sizeof(error))) {
                        PageScaffold::showMessage(error);
                    } else {
                        music_sync(&appStore);
                    }
                    return;
                }
            }
        }
    }
}
