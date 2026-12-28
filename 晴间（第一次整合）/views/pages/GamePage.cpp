// 页面要显示的数据、交互步骤和专注流程调用见 GamePage.h 的详细注释。
#include <easyx.h>

#include "GamePage.h"
#include "ResultPage.h"
#include "HomePage.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../controller/flow/LocalGameFlowController.h"
#include "../../global/Const.h"

/**
 * 功能: 调用 AppPage(PageId::Focus) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
GamePage::GamePage() : AppPage(PageId::Focus) {
}

/**
 * 功能: 调用 applyBackground；从 focus_get_task_id/get_planned_minutes 恢复本轮选择。
 * 参数: 无
 * 返回值: void
 */
void GamePage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar，取 today/nowMs，并调用 focus_update。
 *   2. 绘制时长标签、圆环、开始/暂停/继续/重置按钮和当前任务。
 *   3. 处理鼠标：选择时长、自定义、开始/暂停/继续、提前结束、重置、关联待办。
 *   4. 处理空格键：开始或暂停当前专注。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void GamePage::draw(long long dlt) {
    (void)dlt;
}
