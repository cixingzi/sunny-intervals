#pragma once

#include "../domain/GameState.h"
#include "../domain/game/GameAction.h"

/**
 * 流程控制器抽象父类（通用骨架）。
 * 定义流程生命周期、动作提交和只读状态查询；具体模式由子类实现。
 * 晴间落地时，可让需要每帧推进的流程（如专注计时）继承它；
 * 待办/时间明细等 CRUD 功能使用 TodoFlow / TimeFlow 等独立流程。
 * 不负责绘制、音效和页面导航；通用流程按主心跳传入的 dlt 累加。
 */
class GameFlowController {
public:
    /** 虚析构。 */
    virtual ~GameFlowController() = default;

    /** 开始或重置一轮流程：清空动作队列、状态和计时。 */
    virtual void start() = 0;

    /**
     * 推进一帧：累加 dlt、消费动作队列并推进阶段；由主循环调用。
     * @param dlt 当前帧耗时（毫秒）
     */
    virtual void update(long long dlt) = 0;

    /**
     * 提交一个动作，只入队，不直接修改状态；由主循环在 update 中消费。
     * @param action 玩家动作命令
     */
    virtual void submitAction(const GameAction& action) = 0;

    /** 只读返回流程状态，供页面渲染。 */
    virtual const GameState& getState() const = 0;

    /** 返回本轮流程是否结束；不负责绘制或跳转。 */
    virtual bool isFinished() const = 0;
};
