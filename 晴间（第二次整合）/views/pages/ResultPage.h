#pragma once

#include "../AppPage.h"
#include "../../controller/domain/AppData.h"

/**
 * 日报页面（对应原型 P6）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class ResultPage : public AppPage {
public:
    /**
     * 功能: 调用 AppPage(PageId::Report) 设置当前页面编号。
     * 参数: 无
     * 返回值: void
     */
    ResultPage();

protected:
    /**
     * 功能: 调用 applyBackground；selectedDate 初始化为今天。
     * 参数: 无
     * 返回值: void
     */
    void init() override;

    /**
     * 功能:
     *   1. 调用 drawNavBar；用 report_build_daily_report 和 report_get_review 取日报与回顾。
     *   2. 绘制分类投入、当日足迹、心情、今日一句、保存和导出按钮。
     *   3. 处理鼠标：日期切换、保存回顾、导出、跳转 TimeDetail/SevenDay、选心情、写一句。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;

private:
    /** 当前查看日期 YYYY-MM-DD。 */
    char selectedDate[APP_DATE_SIZE] = {0};
};
