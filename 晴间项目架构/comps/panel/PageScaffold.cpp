#include <easyx.h>

#include "PageScaffold.h"
#include "../../global/Const.h"
#include "../theme/GameTheme.h"

/**
 * 功能: 把窗口背景色设为 theme.background。
 * 参数: 无
 * 返回值: void
 */
void PageScaffold::applyBackground() {
    setbkcolor(theme.background);
}

/**
 * 功能: 用主题标题色居中绘制一行宽字符标题。
 * 参数: text 标题文字；y 标题顶部纵坐标
 * 返回值: void
 */
void PageScaffold::drawTitle(const wchar_t* text, int y) {
    settextstyle(40, 0, L"微软雅黑");
    settextcolor(theme.header);
    setbkmode(TRANSPARENT);
    int x = (Const::WINDOW_WIDTH - textwidth(text)) / 2;
    outtextxy(x, y, text);
}

/**
 * 功能: 用主题提示色居中绘制一行宽字符提示。
 * 参数: text 提示文字；y 提示顶部纵坐标
 * 返回值: void
 */
void PageScaffold::drawHint(const wchar_t* text, int y) {
    settextstyle(22, 0, L"微软雅黑");
    settextcolor(theme.hint);
    setbkmode(TRANSPARENT);
    int x = (Const::WINDOW_WIDTH - textwidth(text)) / 2;
    outtextxy(x, y, text);
}

/**
 * 功能:
 *   1. 把 UTF-8 文本转成宽字符。
 *   2. 设置字体大小和正文颜色。
 *   3. 在 (x,y) 绘制文本。
 * 参数: utf8 UTF-8 文本；x/y 绘制坐标；size 字号
 * 返回值: void
 */
void PageScaffold::drawText(const char* utf8, int x, int y, int size) {
    (void)utf8;
    (void)x;
    (void)y;
    (void)size;
}

/**
 * 功能:
 *   1. 把 UTF-8 文本转成宽字符。
 *   2. 设置字体大小和指定颜色。
 *   3. 在 (x,y) 绘制文本。
 * 参数: utf8 UTF-8 文本；x/y 绘制坐标；size 字号；color 文本颜色
 * 返回值: void
 */
void PageScaffold::drawTextColor(const char* utf8, int x, int y, int size, COLORREF color) {
    (void)utf8;
    (void)x;
    (void)y;
    (void)size;
    (void)color;
}

/**
 * 功能:
 *   1. 把 UTF-8 文本转成宽字符。
 *   2. 设置字号后用 textwidth 计算像素宽度。
 * 参数: utf8 UTF-8 文本；size 字号
 * 返回值: 文本像素宽度
 */
int PageScaffold::textWidth(const char* utf8, int size) {
    (void)utf8;
    (void)size;
    return 0;
}

/**
 * 功能:
 *   1. 用 theme.panel 填充矩形。
 *   2. 用 theme.line 画圆角边框。
 * 参数: x/y 左上角；width/height 宽高
 * 返回值: void
 */
void PageScaffold::drawPanel(int x, int y, int width, int height) {
    (void)x;
    (void)y;
    (void)width;
    (void)height;
}

/**
 * 功能:
 *   1. 在 (x,y) 画一条 theme.accent 竖条。
 *   2. 在竖条右侧绘制标题。
 * 参数: title 标题文字；x/y 标题左上角
 * 返回值: void
 */
void PageScaffold::drawPanelTitle(const char* title, int x, int y) {
    (void)title;
    (void)x;
    (void)y;
}

/**
 * 功能:
 *   1. active 为 true 时用 accentSoft/accentLine，否则用 panel/line 填充圆角按钮。
 *   2. 在按钮内绘制 label。
 * 参数: x/y 左上角；width/height 宽高；label 文字；active 是否高亮
 * 返回值: void
 */
void PageScaffold::drawButton(int x, int y, int width, int height, const char* label, bool active) {
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)label;
    (void)active;
}

/**
 * 功能:
 *   1. 用虚线画圆角矩形。
 *   2. 把 label 居中绘制在矩形中间。
 * 参数: x/y 左上角；width/height 宽高；label 文字
 * 返回值: void
 */
void PageScaffold::drawDashedBox(int x, int y, int width, int height, const char* label) {
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)label;
}

/**
 * 功能:
 *   1. 用 chip 或 accentSoft 填充小圆角标签。
 *   2. 在标签内绘制 label。
 * 参数: x/y 左上角；label 文字；active 是否高亮
 * 返回值: void
 */
void PageScaffold::drawTag(int x, int y, const char* label, bool active) {
    (void)x;
    (void)y;
    (void)label;
    (void)active;
}

/**
 * 功能:
 *   1. 用 lineSoft 画进度条底槽。
 *   2. 把 ratio 限制到 0~1，用 accentLine 画已完成部分。
 * 参数: x/y 左上角；width/height 宽高；ratio 进度比例
 * 返回值: void
 */
void PageScaffold::drawProgress(int x, int y, int width, int height, double ratio) {
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)ratio;
}

/**
 * 功能:
 *   1. 用 lineSoft 画一个圆环。
 *   2. 在圆环中心绘制 value 和 label。
 * 参数: centerX/centerY 圆心；radius 半径；value 中心大字；label 中心小字；thickness 线宽
 * 返回值: void
 */
void PageScaffold::drawRing(int centerX, int centerY, int radius, const char* value, const char* label, int thickness) {
    (void)centerX;
    (void)centerY;
    (void)radius;
    (void)value;
    (void)label;
    (void)thickness;
}

/**
 * 功能: 把分类编号转成中文名。
 * 参数: category 0未分类 1学习 2工作 3生活
 * 返回值: 分类名称字符串
 */
const char* PageScaffold::categoryName(int category) {
    (void)category;
    return "";
}

/**
 * 功能: 把优先级编号转成中文名。
 * 参数: priority 0低 1中 2高
 * 返回值: 优先级名称字符串
 */
const char* PageScaffold::priorityName(int priority) {
    (void)priority;
    return "";
}

/**
 * 功能: 把主题编号转成中文名。
 * 参数: themeStyle 0晴空 1晚霞 2听雨 3星夜
 * 返回值: 主题名称字符串
 */
const char* PageScaffold::themeName(int themeStyle) {
    (void)themeStyle;
    return "";
}

/**
 * 功能:
 *   1. 把 prompt/initial 转成宽字符，弹出 EasyX InputBox。
 *   2. 用户取消返回 false；确定则把结果转成 UTF-8 写入 out。
 * 参数: prompt 提示文字；initial 初始值；out 输出缓冲区；out_size 缓冲区大小
 * 返回值: 确定 true，取消 false
 */
bool PageScaffold::inputText(const wchar_t* prompt, const char* initial, char* out, int out_size) {
    (void)prompt;
    (void)initial;
    if (out != NULL && out_size > 0) {
        out[0] = '\0';
    }
    return false;
}

/**
 * 功能: 弹出 UTF-8 消息提示。
 * 参数: utf8 提示文字
 * 返回值: void
 */
void PageScaffold::showMessage(const char* utf8) {
    (void)utf8;
}

/**
 * 功能: 弹出“是/否”确认框。
 * 参数: utf8 确认文字
 * 返回值: 选择“是” true，选择“否” false
 */
bool PageScaffold::confirm(const char* utf8) {
    (void)utf8;
    return false;
}
