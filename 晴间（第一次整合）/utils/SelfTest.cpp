#include <cstdio>

#include "SelfTest.h"
#include "../controller/domain/game/GameAction.h"
#include "../controller/flow/LocalGameFlowController.h"
#include "../global/Const.h"

namespace {
    /** 通过用例数 */
    int passed = 0;
    /** 失败用例数 */
    int failed = 0;

    /**
     * 记录一个断言结果：通过时累计 passed；失败时输出 [FAIL] 名称并累计 failed。
     */
    void expect(bool condition, const char* name) {
        if (condition) {
            ++passed;
        } else {
            ++failed;
            std::printf("[FAIL] %s\n", name);
        }
    }
}

bool runSelfTest() {
    passed = 0;
    failed = 0;

    expect(Const::WINDOW_WIDTH > 0 && Const::WINDOW_HEIGHT > 0, "window size is positive");
    expect(Const::HEARTBEAT_MS > 0, "heartbeat interval is positive");

    GameAction action(1, 2);
    expect(action.type == 1 && action.target == 2, "action value is initialized");

    LocalGameFlowController flow;
    flow.start();
    flow.update(16);
    expect(!flow.isFinished(), "skeleton flow remains unfinished");

    std::printf("SELFTEST %s (%d passed, %d failed)\n",
        failed == 0 ? "PASS" : "FAIL", passed, failed);
    return failed == 0;
}
