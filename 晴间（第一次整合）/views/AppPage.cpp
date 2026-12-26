#include <easyx.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "AppPage.h"
#include "../comps/panel/PageScaffold.h"
#include "../comps/theme/GameTheme.h"
#include "../controller/flow/FocusFlow.h"
#include "../controller/flow/LedgerFlow.h"
#include "../utils/AppStore.h"
#include "../utils/Clock.h"
#include "../utils/Music.h"

namespace {
    const PageId BOTTOM_PAGES[] = {
        PageId::Notes, PageId::Focus, PageId::Calendar,
        PageId::Knowledge, PageId::Todo, PageId::Report
    };
    const char* BOTTOM_LABELS[] = {"随笔", "专注", "日历", "知识库", "待办", "日报"};
    const int BOTTOM_COUNT = 6;
    const int TOP_BRAND_X = 28;
    const int SCENE_LEFT = 860;
    const int SCENE_WIDTH = 52;
    const int SCENE_GAP = 4;
    const int SCENE_TOP = 21;
    const int SCENE_HEIGHT = 26;
    const int QUIET_LEFT = 1084;
    const int SETTINGS_LEFT = 1148;
    const int HELP_LEFT = 1218;

    IMAGE backgroundImage;
    char loadedBackground[APP_PATH_SIZE];

    const char* musicBaseName(const char* path) {
        const char* slash;
        const char* backslash;
        if (path == NULL || path[0] == '\0') {
            return "未设置音乐";
        }
        slash = strrchr(path, '/');
        backslash = strrchr(path, '\\');
        if (backslash != NULL && (slash == NULL || backslash > slash)) {
            return backslash + 1;
        }
        if (slash != NULL) {
            return slash + 1;
        }
        return path;
    }

    bool inRect(int x, int y, int left, int top, int width, int height) {
        return x >= left && x <= left + width && y >= top && y <= top + height;
    }
}

/**
 * 功能:
 *   1. 保存当前页面编号。
 * 参数: page 当前页面编号
 * 返回值: void
 */
AppPage::AppPage(PageId page) : currentPage(page) {
}

/**
 * 功能:
 *   1. 如果 settings.background_path 非空，加载图片并画到窗口背景。
 *   2. 绘制顶栏：品牌、时间或专注倒计时、四个场景按钮、静赏、设置、帮助。
 *   3. 绘制底栏：随笔/专注/日历/知识库/待办/日报六个入口和音乐盒。
 * 参数: 无
 * 返回值: void
 */
void AppPage::drawNavBar() {
    int i;
    char clockText[APP_TIME_SIZE];
    char nowText[APP_DATETIME_SIZE];
    char today[APP_DATE_SIZE];
    char line[128];
    const char* backgroundPath = ledger_get_background(&appStore);
    long long nowMs = clock_now_ms();
    ThemeStyle currentTheme = ledger_get_theme(&appStore);

    clock_today(today, sizeof(today));
    focus_update(&appStore, nowMs, today);

    if (backgroundPath != NULL && backgroundPath[0] != '\0') {
        if (strcmp(backgroundPath, loadedBackground) != 0) {
            wchar_t widePath[APP_PATH_SIZE];
            MultiByteToWideChar(CP_UTF8, 0, backgroundPath, -1, widePath, APP_PATH_SIZE);
            loadimage(&backgroundImage, widePath, 1280, 720);
            snprintf(loadedBackground, sizeof(loadedBackground), "%s", backgroundPath);
        }
        putimage(0, 0, &backgroundImage);
    } else {
        loadedBackground[0] = '\0';
    }

    /* 顶栏 */
    setfillcolor(theme.panel);
    solidroundrect(16, 14, 1264, 54, 8, 8);
    setlinecolor(theme.line);
    setlinestyle(PS_SOLID, 1);
    roundrect(16, 14, 1264, 54, 8, 8);
    PageScaffold::drawTextColor("晴间｜海岸自习室", TOP_BRAND_X, 23, 16, theme.header);

    clock_now_text(nowText, sizeof(nowText));
    snprintf(clockText, sizeof(clockText), "%s", nowText + 11);
    if (focus_is_active()) {
        int remaining = focus_get_remaining_seconds(nowMs);
        if (focus_is_paused()) {
            snprintf(clockText, sizeof(clockText), "暂停 %02d:%02d", remaining / 60, remaining % 60);
        } else {
            snprintf(clockText, sizeof(clockText), "专注 %02d:%02d", remaining / 60, remaining % 60);
        }
    }
    setfillcolor(theme.chip);
    solidroundrect(232, 22, 330, 46, 6, 6);
    setlinecolor(theme.lineSoft);
    roundrect(232, 22, 330, 46, 6, 6);
    PageScaffold::drawTextColor(clockText, 242, 26, 13, theme.hint);

    for (i = 0; i < 4; ++i) {
        int x = SCENE_LEFT + i * (SCENE_WIDTH + SCENE_GAP);
        PageScaffold::drawButton(x, SCENE_TOP, SCENE_WIDTH, SCENE_HEIGHT,
                                 PageScaffold::themeName(i), (int)currentTheme == i);
    }
    PageScaffold::drawButton(QUIET_LEFT, SCENE_TOP, 58, SCENE_HEIGHT, "静赏", false);
    PageScaffold::drawButton(SETTINGS_LEFT, SCENE_TOP, 64, SCENE_HEIGHT, "设置", false);
    PageScaffold::drawButton(HELP_LEFT, SCENE_TOP, 30, SCENE_HEIGHT, "?", false);

    /* 底栏 */
    setfillcolor(theme.chip);
    solidroundrect(16, 640, 1264, 706, 8, 8);
    setlinecolor(theme.line);
    roundrect(16, 640, 1264, 706, 8, 8);
    for (i = 0; i < BOTTOM_COUNT; ++i) {
        PageId activePage = currentPage;
        if (activePage == PageId::KnowledgeCatalog) {
            activePage = PageId::Knowledge;
        } else if (activePage == PageId::SevenDay) {
            activePage = PageId::Report;
        }
        bool selected = BOTTOM_PAGES[i] == activePage;
        int x = 28 + i * 94;
        setfillcolor(selected ? theme.panel : theme.chip);
        solidroundrect(x, 652, x + 84, 692, 7, 7);
        setlinecolor(selected ? theme.accentLine : theme.chip);
        roundrect(x, 652, x + 84, 692, 7, 7);
        setlinecolor(selected ? theme.accent : theme.muted);
        rectangle(x + 10, 668, x + 23, 681);
        PageScaffold::drawTextColor(BOTTOM_LABELS[i], x + 30, 662, 15,
                                    selected ? theme.header : theme.text);
    }

    setfillcolor(theme.panel);
    solidroundrect(1010, 650, 1234, 694, 7, 7);
    setlinecolor(theme.line);
    roundrect(1010, 650, 1234, 694, 7, 7);
    snprintf(line, sizeof(line), "%s", musicBaseName(ledger_get_music_path(&appStore)));
    PageScaffold::drawTextColor(line, 1022, 661, 13, theme.text);
    PageScaffold::drawButton(1196, 656, 28, 28, ledger_is_music_enabled(&appStore) ? "■" : "▶", false);
}

/**
 * 功能:
 *   1. 点击品牌返回 Home；点击场景按钮调用 ledger_set_theme。
 *   2. 点击静赏/帮助弹出提示；点击设置跳转 Settings。
 *   3. 点击底栏入口调用 changeView(createPage(...))；点击音乐盒切换音乐开关。
 * 参数: x/y 鼠标客户区坐标
 * 返回值: 已处理点击 true，否则 false
 */
bool AppPage::handleNavClick(int x, int y) {
    int i;
    char error[256];

    /* 顶栏：品牌、场景、静赏、设置、帮助 */
    if (inRect(x, y, 20, 16, 210, 36)) {
        if (currentPage != PageId::Home) {
            changeView(createPage(PageId::Home));
        }
        return true;
    }
    for (i = 0; i < 4; ++i) {
        int left = SCENE_LEFT + i * (SCENE_WIDTH + SCENE_GAP);
        if (inRect(x, y, left, SCENE_TOP, SCENE_WIDTH, SCENE_HEIGHT)) {
            error[0] = '\0';
            if (ledger_set_theme(&appStore, (ThemeStyle)i, error, sizeof(error))) {
                themeApply(i);
                PageScaffold::applyBackground();
            } else {
                PageScaffold::showMessage(error);
            }
            return true;
        }
    }
    if (inRect(x, y, QUIET_LEFT, SCENE_TOP, 58, SCENE_HEIGHT)) {
        PageScaffold::showMessage("静赏模式：把注意力留给眼前的事。");
        return true;
    }
    if (inRect(x, y, SETTINGS_LEFT, SCENE_TOP, 64, SCENE_HEIGHT)) {
        if (currentPage != PageId::Settings) {
            changeView(createPage(PageId::Settings));
        }
        return true;
    }
    if (inRect(x, y, HELP_LEFT, SCENE_TOP, 30, SCENE_HEIGHT)) {
        PageScaffold::showMessage("顶部可切换场景，底部切换页面；\n品牌“晴间”返回今日书桌。\n专注计时可在首页或专注页开始。");
        return true;
    }

    /* 底栏：六个主页面 */
    for (i = 0; i < BOTTOM_COUNT; ++i) {
        int left = 28 + i * 94;
        if (inRect(x, y, left, 652, 84, 40)) {
            if (BOTTOM_PAGES[i] != currentPage) {
                changeView(createPage(BOTTOM_PAGES[i]));
            }
            return true;
        }
    }
    if (inRect(x, y, 1010, 650, 224, 44)) {
        if (ledger_get_music_path(&appStore)[0] == '\0') {
            PageScaffold::showMessage("还没有设置音乐文件，请到“设置”中选择 WAV。");
            return true;
        }
        error[0] = '\0';
        if (!ledger_set_music_enabled(&appStore, !ledger_is_music_enabled(&appStore),
                                      error, sizeof(error))) {
            PageScaffold::showMessage(error);
        } else {
            music_sync(&appStore);
        }
        return true;
    }

    return false;
}
