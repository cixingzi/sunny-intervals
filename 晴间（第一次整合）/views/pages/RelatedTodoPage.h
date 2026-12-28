#pragma once

#include "../AppPage.h"

/**
 * 关联待办页面（对应原型 P12）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class RelatedTodoPage : public AppPage {
public:
    RelatedTodoPage();
protected:
    /**
     * 功能: 调用 applyBackground。
     * 参数: 无
     * 返回值: void
     */
    void init() override;
    /**
     * 功能:
     *   1. 调用 drawNavBar；用 todo_get_tasks(TASK_FILTER_INCOMPLETE) 取未完成待办。
     *   2. 绘制自由专注按钮和待办列表。
     *   3. 处理鼠标：自由专注设 task_id=-1；选待办设 g_focus_state.task_id，然后返回 FocusPage。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;
};
