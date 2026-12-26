#pragma once

#include "../AppPage.h"
#include "../../controller/domain/AppData.h"

/**
 * 待办页面（对应原型 P2）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class TodoPage : public AppPage {
public:
    /**
     * 功能: 调用 AppPage(PageId::Todo) 设置当前页面编号。
     * 参数: 无
     * 返回值: void
     */
    TodoPage();

protected:
    /**
     * 功能: 调用 PageScaffold::applyBackground 设置背景；默认筛选为全部。
     * 参数: 无
     * 返回值: void
     */
    void init() override;

    /**
     * 功能:
     *   1. 调用 drawNavBar，取 today/now。
     *   2. 用 todo_get_tasks(filter, today) 取列表；用 todo_get_tasks_by_date 计算到期进度。
     *   3. 绘制筛选标签、进度、待办行和按钮。
     *   4. 处理鼠标：导航、切换 filter、新建/编辑/删除/完成/打卡/专注。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;

private:
    /** 当前筛选状态。 */
    TaskFilter filter = TASK_FILTER_ALL;
};
