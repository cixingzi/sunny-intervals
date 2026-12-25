#pragma once

#include "../AppPage.h"
#include "../../controller/domain/AppData.h"

/**
 * 知识库页面（对应原型 P8）。
 * 具体操作步骤见 init() 和 draw() 的函数注释。
 */
class KnowledgePage : public AppPage {
public:
    /**
     * 功能: 调用 AppPage(PageId::Knowledge) 设置当前页面编号。
     * 参数: 无
     * 返回值: void
     */
    KnowledgePage();

protected:
    /**
     * 功能: 调用 applyBackground；读取 g_knowledge_prefix 复制到 categoryPrefix，并清空全局前缀。
     * 参数: 无
     * 返回值: void
     */
    void init() override;

    /**
     * 功能:
     *   1. 调用 drawNavBar；按 keyword/categoryPrefix 过滤主题。
     *   2. 绘制主题关系图、选中主题详情和操作按钮。
     *   3. 处理鼠标：目录、搜索、新建、选主题、编辑、连接/断开、删除。
     * 参数: dlt 帧间隔
     * 返回值: void
     */
    void draw(long long dlt) override;

private:
    /** 搜索关键词。 */
    char keyword[APP_TITLE_SIZE] = {0};
    /** 目录前缀；空串表示全部分类。 */
    char categoryPrefix[APP_PATH_SIZE] = {0};
    /** 当前选中的主题 id；-1 表示未选中。 */
    int selectedTopicId = -1;
};
