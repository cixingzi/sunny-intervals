#pragma once

#include <easyx.h>

/**
 * 项目主题颜色。
 * 浅色海岸系取自界面原型图；四套场景由设置/顶栏切换。
 */
struct GameTheme {
    /** 页面背景色 */
    COLORREF background = RGB(250, 249, 246);
    /** 面板背景色 */
    COLORREF panel = RGB(255, 255, 255);
    /** 按钮/选中背景色 */
    COLORREF button = RGB(228, 240, 242);
    /** 按钮悬浮背景色 */
    COLORREF buttonHover = RGB(232, 242, 244);
    /** 正文颜色 */
    COLORREF text = RGB(34, 54, 58);
    /** 标题/强调颜色 */
    COLORREF header = RGB(27, 71, 82);
    /** 提示文字颜色 */
    COLORREF hint = RGB(112, 133, 137);
    /** 辅助文字颜色 */
    COLORREF muted = RGB(147, 165, 168);
    /** 边框色 */
    COLORREF line = RGB(210, 223, 225);
    /** 浅边框色 */
    COLORREF lineSoft = RGB(228, 236, 238);
    /** 主强调色 */
    COLORREF accent = RGB(45, 108, 122);
    /** 强调浅底色 */
    COLORREF accentSoft = RGB(232, 242, 244);
    /** 强调边框色 */
    COLORREF accentLine = RGB(156, 195, 204);
    /** 列表/标签底色 */
    COLORREF chip = RGB(244, 247, 247);
    /** 暖色底 */
    COLORREF warm = RGB(247, 244, 237);
};

/** 全局主题对象 */
extern GameTheme theme;

/**
 * 功能:
 *   1. style=0 使用晴空（海岸浅色）配色。
 *   2. style=1 使用晚霞暖色，style=2 使用听雨蓝灰，style=3 使用星夜深色。
 *   3. 把 background/panel/button/text/header/hint 等颜色写入全局 theme。
 * 参数: style 主题编号 0~3
 * 返回值: void
 */
void themeApply(int style);
