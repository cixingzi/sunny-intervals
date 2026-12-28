// 空壳：本地账本管理待实现。
#include "LedgerPage.h"

/**
 * 功能: 调用 AppPage(PageId::Ledger) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
LedgerPage::LedgerPage() : AppPage(PageId::Ledger) {
}

/**
 * 功能: 调用 applyBackground。
 * 参数: 无
 * 返回值: void
 */
void LedgerPage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar；用 ledger_get_ledgers/ledger_get_current 取账本列表。
 *   2. 绘制账本行和“使用中/切换”标记。
 *   3. 处理鼠标：新建账本、切换账本、返回设置。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void LedgerPage::draw(long long dlt) {
    (void)dlt;
}
