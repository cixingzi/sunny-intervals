// 页面要显示的数据、关系图步骤和 KnowledgeFlow 调用见 KnowledgePage.h 的详细注释。
#include <easyx.h>

#include "KnowledgePage.h"

/**
 * 功能: 调用 AppPage(PageId::Knowledge) 设置当前页面编号。
 * 参数: 无
 * 返回值: void
 */
KnowledgePage::KnowledgePage() : AppPage(PageId::Knowledge) {
}

/**
 * 功能: 调用 applyBackground；读取 g_knowledge_prefix 复制到 categoryPrefix，并清空全局前缀。
 * 参数: 无
 * 返回值: void
 */
void KnowledgePage::init() {
}

/**
 * 功能:
 *   1. 调用 drawNavBar；按 keyword/categoryPrefix 过滤主题。
 *   2. 绘制主题关系图、选中主题详情和操作按钮。
 *   3. 处理鼠标：目录、搜索、新建、选主题、编辑、连接/断开、删除。
 * 参数: dlt 帧间隔
 * 返回值: void
 */
void KnowledgePage::draw(long long dlt) {
    (void)dlt;
}
