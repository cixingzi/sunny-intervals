#pragma once

/**
 * 视图状态。
 * 由 GameCore 主循环按 NONE → ON_ENTER → ON_UPDATE → ON_EXIT 分发；
 * 页面或事件回调不要直接改写状态。
 */
enum class ViewStatus {
    /** 空状态 */
    NONE,
    /** 进入状态 */
    ON_ENTER,
    /** 更新状态 */
    ON_UPDATE,
    /** 退出状态 */
    ON_EXIT
};
