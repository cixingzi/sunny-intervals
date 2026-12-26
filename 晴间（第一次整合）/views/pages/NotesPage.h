#pragma once

#include "../AppPage.h"
#include "../../controller/domain/AppData.h"

/**
 * 随笔页面（对应原型 P7）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class NotesPage : public AppPage {
public:
    /**
     * 功能: 调用 AppPage(PageId::Notes) 设置当前页面编号。
     * 参数: 无
     * 返回值: void
     */
    NotesPage();

protected:
    /**
     * 功能: 调用 applyBackground；搜索关键词清空，未选中随笔。
     * 参数: 无
     * 返回值: void
     */
    void init() override;

    /**
     * 功能:
     *   1. 调用 drawNavBar；用 note_get_notes 或 note_search 取列表。
     *   2. 绘制左侧列表、右侧详情、编辑/置顶/收知识库/删除按钮。
     *   3. 处理鼠标：搜索、新建、选随笔、编辑、置顶、收进知识库、删除。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;

private:
    /** 搜索关键词。 */
    char keyword[APP_TITLE_SIZE] = {0};
    /** 当前选中的随笔 id；-1 表示未选中。 */
    int selectedNoteId = -1;
};
