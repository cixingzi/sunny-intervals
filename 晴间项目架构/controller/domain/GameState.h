#pragma once

/**
 * 一局流程内的领域状态占位。
 * 晴间账本的持久业务数据请使用 controller/domain/AppData（由 AppStore 持有）；
 * 不要在本类和 AppData 同时保存同一份数据。
 */
class GameState {
    // TODO: 若沿用通用流程，只在此添加单次流程内的临时字段；待办、时间记录、随笔等持久数据放 AppData。
};
