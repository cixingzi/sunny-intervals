// 页面要显示的数据、交互步骤和 NoteFlow/KnowledgeFlow 调用见 NotesPage.h 的详细注释。
#include <easyx.h>

#include "NotesPage.h"

/**
 * 功能: 调用 AppPage(PageId::Notes) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
NotesPage::NotesPage() : AppPage(PageId::Notes) {
}

/**
 * 功能: 调用 applyBackground；搜索关键词清空，未选中随笔。
 * 参数: 无
 * 返回值: void
 */
void NotesPage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar；用 note_get_notes 或 note_search 取列表。
 *   2. 绘制左侧列表、右侧详情、编辑/置顶/收知识库/删除按钮。
 *   3. 处理鼠标：搜索、新建、选随笔、编辑、置顶、收进知识库、删除。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void NotesPage::draw(long long dlt) {
    (void)dlt;
}
