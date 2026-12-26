#pragma once

#include "../AppPage.h"

/**
 * 知识库分类目录页面（对应原型 P9）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class KnowledgeCatalogPage : public AppPage {
public:
    KnowledgeCatalogPage();
protected:
    /**
     * 功能: 调用 applyBackground。
     * 参数: 无
     * 返回值: void
     */
    void init() override;
    /**
     * 功能:
     *   1. 调用 drawNavBar；按一级目录统计 appStore.data.topics。
     *   2. 绘制“全部分类”和各目录数量。
     *   3. 处理鼠标：选择目录时写入 g_knowledge_prefix，返回 KnowledgePage。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;
};
