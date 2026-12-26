#pragma once

#include "../AppPage.h"

/**
 * 七日专注页面（对应原型 P13）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class SevenDayPage : public AppPage {
public:
    SevenDayPage();
protected:
    /**
     * 功能: 调用 applyBackground。
     * 参数: 无
     * 返回值: void
     */
    void init() override;
    /**
     * 功能:
     *   1. 调用 drawNavBar；用 report_get_focus_trend 取最近七天数据。
     *   2. 绘制七日柱状图和总分钟数。
     *   3. 处理鼠标：返回日报。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;
};
