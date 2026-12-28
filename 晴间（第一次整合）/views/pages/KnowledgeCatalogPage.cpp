// 空壳：知识库分类目录待实现。
#include "KnowledgeCatalogPage.h"

/**
 * 功能: 调用 AppPage(PageId::KnowledgeCatalog) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
KnowledgeCatalogPage::KnowledgeCatalogPage() : AppPage(PageId::KnowledgeCatalog) {
}

/**
 * 功能: 调用 applyBackground。
 * 参数: 无
 * 返回值: void
 */
void KnowledgeCatalogPage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar；按一级目录统计 appStore.data.topics。
 *   2. 绘制“全部分类”和各目录数量。
 *   3. 处理鼠标：选择目录时写入 g_knowledge_prefix，返回 KnowledgePage。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void KnowledgeCatalogPage::draw(long long dlt) {
    (void)dlt;
}
