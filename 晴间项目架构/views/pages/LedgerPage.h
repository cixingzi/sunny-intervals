#pragma once

#include "../AppPage.h"

/**
 * 本地账本管理页面（对应原型 P11）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class LedgerPage : public AppPage {
public:
    LedgerPage();
protected:
    /**
     * 功能: 调用 applyBackground。
     * 参数: 无
     * 返回值: void
     */
    void init() override;
    /**
     * 功能:
     *   1. 调用 drawNavBar；用 ledger_get_ledgers/ledger_get_current 取账本列表。
     *   2. 绘制账本行和“使用中/切换”标记。
     *   3. 处理鼠标：新建账本、切换账本、返回设置。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;
};
