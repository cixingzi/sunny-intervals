#include "LocalGameFlowController.h"

void LocalGameFlowController::start() {
    elapsedMs = 0;
    std::lock_guard<std::mutex> lock(actionMutex);
    while (!pendingActions.empty()) {
        pendingActions.pop();
    }
    // TODO: 初始化 GameState、阶段和计时。
}

void LocalGameFlowController::update(long long dlt) {
    elapsedMs += dlt > 0 ? dlt : 0;
    std::lock_guard<std::mutex> lock(actionMutex);
    while (!pendingActions.empty()) {
        GameAction action = pendingActions.front();
        pendingActions.pop();
        // TODO: 校验并处理动作。
        (void)action;
    }
    // TODO: 基于 elapsedMs 推进阶段、AI 行动和结算判断。
}

void LocalGameFlowController::submitAction(const GameAction& action) {
    std::lock_guard<std::mutex> lock(actionMutex);
    pendingActions.push(action);
}

const GameState& LocalGameFlowController::getState() const {
    return state;
}

bool LocalGameFlowController::isFinished() const {
    // TODO: 返回当前流程的结算状态。
    return false;
}
