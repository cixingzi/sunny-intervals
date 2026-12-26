#pragma once

#include <atomic>

class AbstractGameView;

/**
 * 运行期共享数据。
 * 只保存跨页面/跨局的数据；晴间账本的持久业务数据放 utils/AppStore 中的 AppData，
 * 一局内的流程状态放各自 Flow/GameState。
 */
class GameRunTimeData {
public:
    /** 退出标志：窗口关闭或页面请求退出时置位；主循环读到后结束。 */
    std::atomic<bool> isExit{false};


    /** 返回当前正在调度的视图；只应在主循环线程读取。 */
    AbstractGameView* getCurrView() const;

    /**
     * 主循环应用导航后切换当前视图，并把旧视图延迟到帧末释放。
     * 只能在主循环线程调用，不要从按钮回调直接调用。
     * @param nextView 目标视图
     */
    void changeView(AbstractGameView* nextView);

    /**
     * 提交一次导航请求，可由事件回调调用。
     * 只保留最新请求（原子 exchange 替换单槽），不直接改当前视图。
     * @param nextView 目标视图
     */
    void requestViewChange(AbstractGameView* nextView);

    /**
     * 取出并清空待应用的导航请求，仅由主循环调用。
     * @return 目标视图；没有请求时返回 nullptr
     */
    AbstractGameView* takePendingView();

    /** 释放已经退休的旧视图，仅由主循环调用，避免在页面自身回调中 delete this。 */
    void cleanupRetiredView();

private:
    /** 当前正在调度的视图，只由主循环线程修改。 */
    AbstractGameView* currView = nullptr;
    /** 等待主循环统一释放的旧视图。 */
    AbstractGameView* retiredView = nullptr;
    /** 事件回调提交、等待主循环应用的导航目标。 */
    std::atomic<AbstractGameView*> pendingView{nullptr};
};

/** 全局运行期数据对象 */
extern GameRunTimeData runtimeData;
