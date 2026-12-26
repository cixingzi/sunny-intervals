#pragma once

#include <mutex>
#include <queue>

#include "GameFlowController.h"

/**
 * 本地流程实现（通用骨架）。
 * 负责一局内的状态、计时、动作消费和结束判断；不负责绘制、音效和页面导航。
 * 晴间可将专注计时放到 FocusFlow，或保留本类作为主心跳动作入口。
 */
class LocalGameFlowController : public GameFlowController {
public:
    /** 开始或重置一轮流程：清空动作队列、状态和 elapsedMs。 */
    void start() override;

    /**
     * 推进一帧：累加 dlt，逐个消费动作队列并推进阶段/结算。
     * @param dlt 当前帧耗时（毫秒）
     */
    void update(long long dlt) override;

    /**
     * 提交一个动作，只入队，不直接修改状态；由主循环在 update 中消费。
     * @param action 玩家动作命令
     */
    void submitAction(const GameAction& action) override;

    /** 只读返回一局内的领域状态，供页面渲染。 */
    const GameState& getState() const override;

    /** 返回本局是否已经结束；由流程在 update 中判断。 */
    bool isFinished() const override;

private:
    /** 一局内的领域状态 */
    GameState state;
    /** 待处理动作队列：输入回调只入队，由主循环统一消费 */
    std::queue<GameAction> pendingActions;
    /** 保护动作队列 */
    mutable std::mutex actionMutex;
    /** 本局累计游戏时间（毫秒） */
    long long elapsedMs = 0;
};
