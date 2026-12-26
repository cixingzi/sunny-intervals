// 页面要显示的数据、事件选择步骤和 TimeFlow 调用见 EventPickerPage.h 的详细注释。
#include <easyx.h>

#include "EventPickerPage.h"

/**
 * 功能: 调用 AppPage(PageId::EventPicker) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
EventPickerPage::EventPickerPage() : AppPage(PageId::EventPicker) {
}

/**
 * 功能: 调用 applyBackground；默认分类和优先级按页面字段初始化。
 * 参数: 无
 * 返回值: void
 */
void EventPickerPage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar，按 category/priority 过滤待办和日程。
 *   2. 绘制分类/优先级标签、事件列表、自由标注和返回按钮。
 *   3. 处理鼠标：选事件或自由标注时填充 g_timeDraft，然后跳回 TimeDetail。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void EventPickerPage::draw(long long dlt) {
    (void)dlt;
}
