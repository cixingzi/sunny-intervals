#pragma once

#include "../AppPage.h"
#include "../../controller/domain/AppData.h"

/**
 * 日历页面（对应原型 P14）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class CalendarPage : public AppPage {
public:
    /**
     * 功能: 调用 AppPage(PageId::Calendar) 设置当前页面编号。
     * 参数: 无
     * 返回值: void
     */
    CalendarPage();

protected:
    /**
     * 功能: 调用 applyBackground；year/month/selectedDate 初始化到今天。
     * 参数: 无
     * 返回值: void
     */
    void init() override;

    /**
     * 功能:
     *   1. 调用 drawNavBar；计算当月第一天和天数。
     *   2. 用 todo_get_tasks_by_date/todo_get_schedules/note_get_notes 取选中日期的数据。
     *   3. 绘制月历、当天待办/日程/随笔、日程增删改按钮。
     *   4. 处理鼠标：翻月、选日期、今天、跳转日期、新增/编辑/删除日程、跳转待办/随笔/日报。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;

private:
    /** 当前显示年份。 */
    int year = 0;
    /** 当前显示月份。 */
    int month = 0;
    /** 当前选中日期 YYYY-MM-DD。 */
    char selectedDate[APP_DATE_SIZE] = {0};
};
