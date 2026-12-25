#pragma once

#include "ViewStatus.h"

class AbstractGameView;

/**
 * 抽象页面基类。
 * 生命周期：onEnter → onUpdate → onExit，由 GameCore 主心跳驱动。
 * 页面只负责展示、把输入映射为命令/导航；不要直接修改领域数据或写存档。
 */
class AbstractGameView {
public:
    /** 虚析构；由主循环在视图退休后统一释放。 */
    virtual ~AbstractGameView() = default;

    /** 进入页面：调用 init() 构建控件（只执行一次），然后切到 ON_UPDATE。 */
    void onEnter();

    /**
     * 每帧更新：BeginBatchDraw → cleardevice → draw(dlt) → EndBatchDraw。
     * @param dlt 帧间隔（毫秒），由主循环传入的真实帧间隔
     */
    void update(long long dlt);

    /** 退出页面：状态置 NONE，并把 nextView 交给运行时导航；实际删除由主循环延迟执行。 */
    void onExit();

    /** 返回当前生命周期状态，由 GameCore 主循环分发。 */
    ViewStatus getStatus() const;

    /**
     * 设置下一页面并进入 ON_EXIT；只能由主循环线程调用。
     * @param view 目标视图
     */
    void applyViewChange(AbstractGameView* view);

protected:
    /**
     * 提交导航请求，由主循环在后续帧统一应用。
     * 目标必须是将要创建的页面对象；不要在事件回调里直接替换当前页面或修改 status/nextView。
     * @param view 目标视图
     */
    void changeView(AbstractGameView* view);

    /** 初始化页面：构建内容、绑定事件。只在进入页面时调用一次。 */
    virtual void init() = 0;

    /**
     * 每帧内容更新或绘制。
     * @param dlt 帧间隔（毫秒）
     */
    virtual void draw(long long dlt) = 0;

    /** 当前视图状态 */
    ViewStatus status = ViewStatus::ON_ENTER;
    /** 要切换到的下一个页面 */
    AbstractGameView* nextView = nullptr;
};
