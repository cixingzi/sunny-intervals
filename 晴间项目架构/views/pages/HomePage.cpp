// 页面要显示的数据、交互步骤和跳转规则见 HomePage.h 的详细注释。
#include <easyx.h>

#include "HomePage.h"
#include "../pages/GamePage.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"

/**
 * 功能: 调用 AppPage(PageId::Home) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
HomePage::HomePage() : AppPage(PageId::Home) {
}

/**
 * 功能: 调用 PageScaffold::applyBackground 设置页面背景。
 * 参数: 无
 * 返回值: void
 */
void HomePage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar，取 today/now/nowMs，并调用 focus_update。
 *   2. 调用 todo_get_tasks(TASK_FILTER_TODAY) 取今日待办，用 gr_total_minutes_on_date 取今日投入。
 *   3. 绘制日期、当前时间、今日待办列表、专注区和日报入口。
 *   4. 处理鼠标：导航、开始/暂停/继续专注、跳转 Focus/Todo/Report。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void HomePage::draw(long long dlt) {
    (void)dlt;
}
