#pragma once

/**
 * 玩家动作命令。
 * 只携带动作类型与目标；落地晴间时可扩展动作类型（新增/完成待办、开始/暂停专注、
 * 新增时间记录等）。页面只创建动作并提交，流程负责解释和校验。
 */
struct GameAction {
    /** 空动作 */
    static constexpr int NONE = 0;

    /** 动作类型 */
    int type = NONE;
    /** 目标编号；无目标时通常为 -1 */
    int target = -1;

    /** 构造空动作（type=NONE，target=-1）。 */
    GameAction() = default;

    /**
     * 构造动作命令。
     * @param type 动作类型
     * @param target 目标编号；无目标时传 -1
     */
    explicit GameAction(int type, int target = -1) : type(type), target(target) {
    }
};
