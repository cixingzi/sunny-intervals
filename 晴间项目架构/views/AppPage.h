#pragma once

#include "AbstractGameView.h"
#include "PageRouter.h"

/**
 * 带原形图顶栏/底栏的页面基类。
 * 页面在 draw 开头调用 drawNavBar()，处理鼠标时调用 handleNavClick()，点击导航后返回 true。
 */
class AppPage : public AbstractGameView {
public:
/**
 * 功能:
 *   1. 保存当前页面编号。
 * 参数: page 当前页面编号
 * 返回值: void
 */
    explicit AppPage(PageId page);
    virtual ~AppPage() = default;

protected:
/**
 * 功能:
 *   1. 如果 settings.background_path 非空，加载图片并画到窗口背景。
 *   2. 绘制顶栏：品牌、时间或专注倒计时、四个场景按钮、静赏、设置、帮助。
 *   3. 绘制底栏：随笔/专注/日历/知识库/待办/日报六个入口和音乐盒。
 * 参数: 无
 * 返回值: void
 */
    void drawNavBar();

/**
 * 功能:
 *   1. 点击品牌返回 Home；点击场景按钮调用 ledger_set_theme。
 *   2. 点击静赏/帮助弹出提示；点击设置跳转 Settings。
 *   3. 点击底栏入口调用 changeView(createPage(...))；点击音乐盒切换音乐开关。
 * 参数: x/y 鼠标客户区坐标
 * 返回值: 已处理点击 true，否则 false
 */
    bool handleNavClick(int x, int y);

    /** 当前页面编号。 */
    PageId currentPage;
};
