#include <algorithm>
#include <chrono>
#include <windows.h>

#include <easyx.h>

#include "GameCore.h"
#include "../comps/theme/GameTheme.h"
#include "../global/Const.h"
#include "../global/GameRunTimeData.h"
#include "../views/AbstractGameView.h"

namespace {
    /** 原始窗口过程 */
    WNDPROC oldWndProc = nullptr;

    /**
     * 处理窗口关闭消息，把退出请求交给主循环。
     */
    LRESULT CALLBACK closeHandler(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
        if (message == WM_CLOSE) {
            runtimeData.isExit = true;
            return 0;
        }
        return CallWindowProc(oldWndProc, hwnd, message, wParam, lParam);
    }
}

void GameCore::setup() {
    HWND hwnd = initgraph(Const::WINDOW_WIDTH, Const::WINDOW_HEIGHT);
    SetWindowTextW(hwnd, Const::WINDOW_TITLE);
    oldWndProc = reinterpret_cast<WNDPROC>(GetWindowLongPtr(hwnd, GWLP_WNDPROC));
    SetWindowLongPtr(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(closeHandler));
    setbkcolor(theme.background);
}

void GameCore::end() {
    AbstractGameView* pending = runtimeData.takePendingView();
    if (pending != nullptr) {
        delete pending;
    }
    runtimeData.changeView(nullptr);
    runtimeData.cleanupRetiredView();
    closegraph();
}

void GameCore::start(std::function<AbstractGameView*()> initialViewFactory) {
    setup();
    runtimeData.changeView(initialViewFactory());

    auto previous = std::chrono::steady_clock::now();
    while (!runtimeData.isExit) {
        auto frameStart = std::chrono::steady_clock::now();

        AbstractGameView* pending = runtimeData.takePendingView();
        if (pending != nullptr) {
            AbstractGameView* current = runtimeData.getCurrView();
            if (current != nullptr) {
                current->applyViewChange(pending);
            } else {
                runtimeData.changeView(pending);
            }
        }

        AbstractGameView* view = runtimeData.getCurrView();
        if (view == nullptr) {
            break;
        }

        long long dlt = std::chrono::duration_cast<std::chrono::milliseconds>(
            frameStart - previous).count();
        previous = frameStart;

        switch (view->getStatus()) {
        case ViewStatus::ON_ENTER:
            view->onEnter();
            break;
        case ViewStatus::ON_UPDATE:
            view->update(dlt);
            break;
        case ViewStatus::ON_EXIT:
            view->onExit();
            break;
        case ViewStatus::NONE:
        default:
            break;
        }

        runtimeData.cleanupRetiredView();

        auto cost = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - frameStart).count();
        long long sleepMs = std::max<long long>(Const::HEARTBEAT_MS - cost, 0);
        if (sleepMs > 0) {
            Sleep(static_cast<DWORD>(sleepMs));
        }
    }
    end();
}
