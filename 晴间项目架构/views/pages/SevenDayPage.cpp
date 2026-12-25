// 空壳：七日专注待实现。
#include "SevenDayPage.h"

/**
 * 功能: 调用 AppPage(PageId::SevenDay) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
SevenDayPage::SevenDayPage() : AppPage(PageId::SevenDay) {
}

/**
 * 功能: 调用 applyBackground。
 * 参数: 无
 * 返回值: void
 */
void SevenDayPage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar；用 report_get_focus_trend 取最近七天数据。
 *   2. 绘制七日柱状图和总分钟数。
 *   3. 处理鼠标：返回日报。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void SevenDayPage::draw(long long dlt) {
    (void)dlt;
}
