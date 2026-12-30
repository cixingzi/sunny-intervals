#pragma once

#include <easyx.h>

#define PAGE_FORM_MAX_FIELDS 8

/** 一个表单字段；value 指向页面自己的 char 缓冲区。 */
struct FormField {
    const char* label;
    char* value;
    int value_size;
    bool multiline;
};

/**
 * 页面公共骨架。
 * 统一背景、标题、面板、UTF-8 文本绘制和输入框调用。
 */
class PageScaffold {
public:
/**
 * 功能: 把窗口背景色设为 theme.background。
 * 参数: 无
 * 返回值: void
 */
    static void applyBackground();

/**
 * 功能: 用主题标题色居中绘制一行宽字符标题。
 * 参数: text 标题文字；y 标题顶部纵坐标
 * 返回值: void
 */
    static void drawTitle(const wchar_t* text, int y);

/**
 * 功能: 用主题提示色居中绘制一行宽字符提示。
 * 参数: text 提示文字；y 提示顶部纵坐标
 * 返回值: void
 */
    static void drawHint(const wchar_t* text, int y);

/**
 * 功能:
 *   1. 把 UTF-8 文本转成宽字符。
 *   2. 设置字体大小和正文颜色。
 *   3. 在 (x,y) 绘制文本。
 * 参数: utf8 UTF-8 文本；x/y 绘制坐标；size 字号
 * 返回值: void
 */
    static void drawText(const char* utf8, int x, int y, int size);

/**
 * 功能:
 *   1. 把 UTF-8 文本转成宽字符。
 *   2. 设置字体大小和指定颜色。
 *   3. 在 (x,y) 绘制文本。
 * 参数: utf8 UTF-8 文本；x/y 绘制坐标；size 字号；color 文本颜色
 * 返回值: void
 */
    static void drawTextColor(const char* utf8, int x, int y, int size, COLORREF color);

/**
 * 功能:
 *   1. 把 UTF-8 文本转成宽字符。
 *   2. 设置字号后用 textwidth 计算像素宽度。
 * 参数: utf8 UTF-8 文本；size 字号
 * 返回值: 文本像素宽度
 */
    static int textWidth(const char* utf8, int size);

/**
 * 功能:
 *   1. 用 theme.panel 填充矩形。
 *   2. 用 theme.line 画圆角边框。
 * 参数: x/y 左上角；width/height 宽高
 * 返回值: void
 */
    static void drawPanel(int x, int y, int width, int height);

/**
 * 功能:
 *   1. 在 (x,y) 画一条 theme.accent 竖条。
 *   2. 在竖条右侧绘制标题。
 * 参数: title 标题文字；x/y 标题左上角
 * 返回值: void
 */
    static void drawPanelTitle(const char* title, int x, int y);

/**
 * 功能:
 *   1. active 为 true 时用 accentSoft/accentLine，否则用 panel/line 填充圆角按钮。
 *   2. 在按钮内绘制 label。
 * 参数: x/y 左上角；width/height 宽高；label 文字；active 是否高亮
 * 返回值: void
 */
    static void drawButton(int x, int y, int width, int height, const char* label, bool active);

/**
 * 功能:
 *   1. 用虚线画圆角矩形。
 *   2. 把 label 居中绘制在矩形中间。
 * 参数: x/y 左上角；width/height 宽高；label 文字
 * 返回值: void
 */
    static void drawDashedBox(int x, int y, int width, int height, const char* label);

/**
 * 功能:
 *   1. 用 chip 或 accentSoft 填充小圆角标签。
 *   2. 在标签内绘制 label。
 * 参数: x/y 左上角；label 文字；active 是否高亮
 * 返回值: void
 */
    static void drawTag(int x, int y, const char* label, bool active);

/**
 * 功能:
 *   1. 用 lineSoft 画进度条底槽。
 *   2. 把 ratio 限制到 0~1，用 accentLine 画已完成部分。
 * 参数: x/y 左上角；width/height 宽高；ratio 进度比例
 * 返回值: void
 */
    static void drawProgress(int x, int y, int width, int height, double ratio);

/**
 * 功能:
 *   1. 用 lineSoft 画一个圆环。
 *   2. 在圆环中心绘制 value 和 label。
 * 参数: centerX/centerY 圆心；radius 半径；value 中心大字；label 中心小字；thickness 线宽
 * 返回值: void
 */
    static void drawRing(int centerX, int centerY, int radius, const char* value, const char* label, int thickness);

/**
 * 功能: 把分类编号转成中文名。
 * 参数: category 0未分类 1学习 2工作 3生活
 * 返回值: 分类名称字符串
 */
    static const char* categoryName(int category);

/**
 * 功能: 把优先级编号转成中文名。
 * 参数: priority 0低 1中 2高
 * 返回值: 优先级名称字符串
 */
    static const char* priorityName(int priority);

/**
 * 功能: 把主题编号转成中文名。
 * 参数: themeStyle 0晴空 1晚霞 2听雨 3星夜
 * 返回值: 主题名称字符串
 */
    static const char* themeName(int theme);

/**
 * 功能:
 *   1. 把 prompt/initial 转成宽字符，弹出 EasyX InputBox。
 *   2. 用户取消返回 false；确定则把结果转成 UTF-8 写入 out。
 * 参数: prompt 提示文字；initial 初始值；out 输出缓冲区；out_size 缓冲区大小
 * 返回值: 确定 true，取消 false
 */
    static bool inputText(const wchar_t* prompt, const char* initial, char* out, int out_size);

    /**
     * 功能:
     *   1. 在窗口中央绘制一个原型风格的多字段表单弹窗。
     *   2. 支持鼠标选择字段、键盘输入、Esc 取消、Enter 下一项/保存。
     * 参数: title 标题；subtitle 副标题；hint 底部提示；fields 字段数组；field_count 字段数；save_text 保存按钮文字
     * 返回值: 保存 true，取消 false
     */
    static bool showForm(const char* title, const char* subtitle, const char* hint,
                         FormField* fields, int field_count, const char* save_text);

/**
 * 功能: 弹出 UTF-8 消息提示。
 * 参数: utf8 提示文字
 * 返回值: void
 */
    static void showMessage(const char* utf8);

/**
 * 功能: 弹出“是/否”确认框。
 * 参数: utf8 确认文字
 * 返回值: 选择“是” true，选择“否” false
 */
    static bool confirm(const char* utf8);
};
