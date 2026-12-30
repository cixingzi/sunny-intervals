#include <cstdio>
#include <string>

#include "comps/theme/GameTheme.h"
#include "controller/GameCore.h"
#include "utils/AppStore.h"
#include "utils/Music.h"
#include "utils/SelfTest.h"
#include "views/pages/GamePage.h"
#include "views/pages/HomePage.h"

/**
 * 程序入口。
 * 实现要点：解析 --selftest / --play；--selftest 不创建窗口，直接运行无界面自测；
 * 默认进入开始页，首屏构造器交给 GameCore；页面切换由 GameCore 主循环统一处理。
 * @param argc 参数数量
 * @param argv 参数列表
 * @return 进程退出码
 */
int main(int argc, char* argv[]) {
    const std::string arg = argc > 1 ? argv[1] : "";

    if (arg == "--selftest") {
        return runSelfTest() ? 0 : 1;
    }

    store_init(&appStore);
    {
        char store_error[256];
        store_error[0] = '\0';
        if (!store_load(&appStore, store_error, sizeof(store_error))) {
            std::fprintf(stderr, "账本读取失败：%s\n", store_error);
            return 1;
        }
        themeApply((int)appStore.settings.theme);
        music_sync(&appStore);
    }

    const bool skipStart = arg == "--play";
    GameCore core;
    if (skipStart) {
        core.start([]() { return new GamePage(); });
    } else {
        core.start([]() { return new HomePage(); });
    }
    return 0;
}
