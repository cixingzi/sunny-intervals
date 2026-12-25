// 页面要显示的数据、账本/设置步骤和 LedgerFlow 调用见 SettingsPage.h 的详细注释。
#include <easyx.h>

#include "SettingsPage.h"

/**
 * 功能: 调用 AppPage(PageId::Settings) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
SettingsPage::SettingsPage() : AppPage(PageId::Settings) {
}

/**
 * 功能: 调用 applyBackground。
 * 参数: 无
 * 返回值: void
 */
void SettingsPage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar；读取主题、背景、账本数量和音乐设置。
 *   2. 绘制更换背景、账本管理、备份/恢复/迁移、音乐设置按钮。
 *   3. 处理鼠标：设置背景、跳转 Ledger、备份/恢复/迁移、设置音乐路径、切换音乐。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void SettingsPage::draw(long long dlt) {
    (void)dlt;
}
