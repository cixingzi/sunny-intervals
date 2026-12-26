#pragma once

#include "../AppPage.h"

/**
 * 专注页面（对应原型 P3）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class GamePage : public AppPage {
public:
    /**
     * 功能: 调用 AppPage(PageId::Focus) 设置当前页面编号。
     * 参数: 无
     * 返回值: void
     */
    GamePage();

protected:
    /**
     * 功能: 调用 applyBackground；从 focus_get_task_id/get_planned_minutes 恢复本轮选择。
     * 参数: 无
     * 返回值: void
     */
    void init() override;

    /**
     * 功能:
     *   1. 调用 drawNavBar，取 today/nowMs，并调用 focus_update。
     *   2. 绘制时长标签、圆环、开始/暂停/继续/重置按钮和当前任务。
     *   3. 处理鼠标：选择时长、自定义、开始/暂停/继续、提前结束、重置、关联待办。
     *   4. 处理空格键：开始或暂停当前专注。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;

private:
    /** 下一轮专注关联的待办 id；-1 表示自由专注。 */
    int selectedTaskId = -1;
    /** 本轮计划专注分钟数。 */
    int selectedMinutes = 25;
};
