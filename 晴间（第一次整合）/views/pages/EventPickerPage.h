#pragma once

#include "../AppPage.h"
#include "../../controller/domain/AppData.h"

/**
 * 事件选择页面（对应原型 P5）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class EventPickerPage : public AppPage {
public:
    /**
     * 功能: 调用 AppPage(PageId::EventPicker) 设置当前页面编号。
     * 参数: 无
     * 返回值: void
     */
    EventPickerPage();

protected:
    /**
     * 功能: 调用 applyBackground；默认分类和优先级按页面字段初始化。
     * 参数: 无
     * 返回值: void
     */
    void init() override;

    /**
     * 功能:
     *   1. 调用 drawNavBar，按 category/priority 过滤待办和日程。
     *   2. 绘制分类/优先级标签、事件列表、自由标注和返回按钮。
     *   3. 处理鼠标：选事件或自由标注时填充 g_timeDraft，然后跳回 TimeDetail。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;

private:
    /** 当前分类筛选。 */
    Category category = CATEGORY_STUDY;
    /** 当前优先级筛选。 */
    Priority priority = PRIORITY_MEDIUM;
};
