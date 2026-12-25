// 页面要显示的数据、日报步骤和 ReportFlow 调用见 ResultPage.h 的详细注释。
#include <easyx.h>

#include "ResultPage.h"
#include "GamePage.h"
#include "HomePage.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../global/Const.h"

/**
 * 功能: 调用 AppPage(PageId::Report) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
ResultPage::ResultPage() : AppPage(PageId::Report) {
}

/**
 * 功能: 调用 applyBackground；selectedDate 初始化为今天。
 * 参数: 无
 * 返回值: void
 */
void ResultPage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar；用 report_build_daily_report 和 report_get_review 取日报与回顾。
 *   2. 绘制分类投入、当日足迹、心情、今日一句、保存和导出按钮。
 *   3. 处理鼠标：日期切换、保存回顾、导出、跳转 TimeDetail/SevenDay、选心情、写一句。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void ResultPage::draw(long long dlt) {
    (void)dlt;
}
