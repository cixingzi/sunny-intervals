// 页面要显示的数据、交互步骤和 TimeFlow 调用见 TimeDetailPage.h 的详细注释。
#include <easyx.h>

#include "TimeDetailPage.h"

/**
 * 功能: 调用 AppPage(PageId::TimeDetail) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
TimeDetailPage::TimeDetailPage() : AppPage(PageId::TimeDetail) {
}

/**
 * 功能: 调用 applyBackground；若 g_timeDraft.has_draft，复制草稿日期并设置 draftPending。
 * 参数: 无
 * 返回值: void
 */
void TimeDetailPage::init() {
}

/**
 * 功能:
 *   1. 若 draftPending，调用补录表单并把 g_timeDraft 清空。
 *   2. 调用 drawNavBar，用 time_get_records/time_get_category_minutes 取当天数据。
 *   3. 绘制日期切换、统计卡、记录列表和补录/编辑/删除按钮。
 *   4. 处理鼠标：日期切换、补录跳转 EventPicker、编辑/删除记录、返回日报。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void TimeDetailPage::draw(long long dlt) {
    (void)dlt;
}
