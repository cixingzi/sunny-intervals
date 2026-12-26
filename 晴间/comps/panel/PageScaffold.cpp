#include <easyx.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "PageScaffold.h"
#include "../../global/Const.h"
#include "../theme/GameTheme.h"

static int scaledSize(int size) {
    if (size <= 16) {
        return size + 2;
    }
    if (size <= 30) {
        return size + 4;
    }
    return size + 6;
}

static int toWide(const char* utf8, wchar_t* out, int out_count) {
    if (out == NULL || out_count <= 0) {
        return 0;
    }
    out[0] = L'\0';
    if (utf8 == NULL || utf8[0] == '\0') {
        return 0;
    }
    return MultiByteToWideChar(CP_UTF8, 0, utf8, -1, out, out_count);
}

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
    settextstyle(scaledSize(40), 0, L"微软雅黑");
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
    settextstyle(scaledSize(22), 0, L"微软雅黑");
    settextcolor(theme.hint);
    setbkmode(TRANSPARENT);
    int x = (Const::WINDOW_WIDTH - textwidth(text)) / 2;
    outtextxy(x, y, text);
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
    wchar_t wide[1024];
    if (utf8 == NULL) {
        return;
    }
    if (toWide(utf8, wide, 1024) == 0) {
        return;
    }
    settextstyle(scaledSize(size), 0, L"微软雅黑");
    settextcolor(color);
    setbkmode(TRANSPARENT);
    outtextxy(x, y, wide);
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
    drawTextColor(utf8, x, y, size, theme.text);
}

/**
 * 功能:
 *   1. 把 UTF-8 文本转成宽字符。
 *   2. 设置字号后用 textwidth 计算像素宽度。
 * 参数: utf8 UTF-8 文本；size 字号
 * 返回值: 文本像素宽度
 */
int PageScaffold::textWidth(const char* utf8, int size) {
    wchar_t wide[1024];
    if (utf8 == NULL) {
        return 0;
    }
    if (toWide(utf8, wide, 1024) == 0) {
        return 0;
    }
    settextstyle(scaledSize(size), 0, L"微软雅黑");
    return textwidth(wide);
}

/**
 * 功能:
 *   1. 用 theme.panel 填充矩形。
 *   2. 用 theme.line 画圆角边框。
 * 参数: x/y 左上角；width/height 宽高
 * 返回值: void
 */
void PageScaffold::drawPanel(int x, int y, int width, int height) {
    setfillcolor(theme.panel);
    solidroundrect(x, y, x + width, y + height, 8, 8);
    setlinecolor(theme.line);
    setlinestyle(PS_SOLID, 1);
    roundrect(x, y, x + width, y + height, 8, 8);
}

/**
 * 功能:
 *   1. 在 (x,y) 画一条 theme.accent 竖条。
 *   2. 在竖条右侧绘制标题。
 * 参数: title 标题文字；x/y 标题左上角
 * 返回值: void
 */
void PageScaffold::drawPanelTitle(const char* title, int x, int y) {
    setfillcolor(theme.accent);
    solidrectangle(x, y + 2, x + 3, y + 18);
    drawTextColor(title, x + 10, y, 20, theme.header);
}

/**
 * 功能:
 *   1. active 为 true 时用 accentSoft/accentLine，否则用 panel/line 填充圆角按钮。
 *   2. 在按钮内绘制 label。
 * 参数: x/y 左上角；width/height 宽高；label 文字；active 是否高亮
 * 返回值: void
 */
void PageScaffold::drawButton(int x, int y, int width, int height, const char* label, bool active) {
    setfillcolor(active ? theme.accentSoft : theme.panel);
    solidroundrect(x, y, x + width, y + height, 6, 6);
    setlinecolor(active ? theme.accentLine : theme.line);
    roundrect(x, y, x + width, y + height, 6, 6);
    drawTextColor(label != NULL ? label : "", x + 10, y + (height - 18) / 2, height <= 28 ? 14 : 15,
                  active ? theme.header : theme.text);
}

/**
 * 功能:
 *   1. 用虚线画圆角矩形。
 *   2. 把 label 居中绘制在矩形中间。
 * 参数: x/y 左上角；width/height 宽高；label 文字
 * 返回值: void
 */
void PageScaffold::drawDashedBox(int x, int y, int width, int height, const char* label) {
    int labelWidth = textWidth(label, 16);
    setlinestyle(PS_DASH, 1);
    setlinecolor(theme.accentLine);
    roundrect(x, y, x + width, y + height, 8, 8);
    setlinestyle(PS_SOLID, 1);
    if (label != NULL && label[0] != '\0') {
        drawTextColor(label, x + (width - labelWidth) / 2, y + (height - 30) / 2, 16, theme.hint);
    }
}

/**
 * 功能:
 *   1. 用 chip 或 accentSoft 填充小圆角标签。
 *   2. 在标签内绘制 label。
 * 参数: x/y 左上角；label 文字；active 是否高亮
 * 返回值: void
 */
void PageScaffold::drawTag(int x, int y, const char* label, bool active) {
    int width = textWidth(label, 13) + 18;
    setfillcolor(active ? theme.accentSoft : theme.chip);
    solidroundrect(x, y, x + width, y + 24, 5, 5);
    setlinecolor(active ? theme.accentLine : theme.line);
    roundrect(x, y, x + width, y + 24, 5, 5);
    drawTextColor(label, x + 9, y + 4, 13, active ? theme.accent : theme.hint);
}

/**
 * 功能:
 *   1. 用 lineSoft 画进度条底槽。
 *   2. 把 ratio 限制到 0~1，用 accentLine 画已完成部分。
 * 参数: x/y 左上角；width/height 宽高；ratio 进度比例
 * 返回值: void
 */
void PageScaffold::drawProgress(int x, int y, int width, int height, double ratio) {
    int filled;
    if (ratio < 0.0) {
        ratio = 0.0;
    }
    if (ratio > 1.0) {
        ratio = 1.0;
    }
    setfillcolor(theme.lineSoft);
    solidroundrect(x, y, x + width, y + height, 3, 3);
    filled = (int)(width * ratio);
    if (filled > 0) {
        setfillcolor(theme.accentLine);
        solidroundrect(x, y, x + filled, y + height, 3, 3);
    }
}

/**
 * 功能:
 *   1. 用 lineSoft 画一个圆环。
 *   2. 在圆环中心绘制 value 和 label。
 * 参数: centerX/centerY 圆心；radius 半径；value 中心大字；label 中心小字；thickness 线宽
 * 返回值: void
 */
void PageScaffold::drawRing(int centerX, int centerY, int radius, const char* value, const char* label, int thickness) {
    int valueWidth;
    int labelWidth;
    setlinestyle(PS_SOLID, thickness);
    setlinecolor(theme.lineSoft);
    circle(centerX, centerY, radius);
    setlinestyle(PS_SOLID, 1);
    valueWidth = textWidth(value, radius > 80 ? 40 : 22);
    labelWidth = textWidth(label, radius > 80 ? 14 : 12);
    drawTextColor(value, centerX - valueWidth / 2,
                  centerY - (radius > 80 ? 42 : 22), radius > 80 ? 40 : 22, theme.header);
    drawTextColor(label, centerX - labelWidth / 2,
                  centerY + (radius > 80 ? 18 : 14), radius > 80 ? 14 : 12, theme.hint);
}

/**
 * 功能: 把分类编号转成中文名。
 * 参数: category 0未分类 1学习 2工作 3生活
 * 返回值: 分类名称字符串
 */
const char* PageScaffold::categoryName(int category) {
    static const char* names[4] = {"未分类", "学习", "工作", "生活"};
    if (category < 0 || category > 3) {
        return "未分类";
    }
    return names[category];
}

/**
 * 功能: 把优先级编号转成中文名。
 * 参数: priority 0低 1中 2高
 * 返回值: 优先级名称字符串
 */
const char* PageScaffold::priorityName(int priority) {
    static const char* names[3] = {"低", "中", "高"};
    if (priority < 0 || priority > 2) {
        return "低";
    }
    return names[priority];
}

/**
 * 功能: 把主题编号转成中文名。
 * 参数: themeStyle 0晴空 1晚霞 2听雨 3星夜
 * 返回值: 主题名称字符串
 */
const char* PageScaffold::themeName(int theme) {
    static const char* names[4] = {"晴空", "晚霞", "听雨", "星夜"};
    if (theme < 0 || theme > 3) {
        return "晴空";
    }
    return names[theme];
}

/**
 * 功能:
 *   1. 把 prompt/initial 转成宽字符，弹出 EasyX InputBox。
 *   2. 用户取消返回 false；确定则把结果转成 UTF-8 写入 out。
 * 参数: prompt 提示文字；initial 初始值；out 输出缓冲区；out_size 缓冲区大小
 * 返回值: 确定 true，取消 false
 */
bool PageScaffold::inputText(const wchar_t* prompt, const char* initial, char* out, int out_size) {
    wchar_t buffer[512];
    wchar_t initial_wide[512];
    if (out == NULL || out_size <= 0) {
        return false;
    }
    out[0] = '\0';
    if (initial == NULL) {
        initial = "";
    }
    toWide(initial, initial_wide, 512);
    wcscpy_s(buffer, 512, initial_wide);
    if (!InputBox(buffer, 512, prompt, L"晴间", buffer, 0, 0, true)) {
        return false;
    }
    if (WideCharToMultiByte(CP_UTF8, 0, buffer, -1, out, out_size, NULL, NULL) <= 0) {
        out[0] = '\0';
        return false;
    }
    return true;
}

static void drawModalCard(const char* title, const char* message, bool twoButtons) {
    char copy[1024];
    char* line;
    char* next;
    int lineY = 316;
    int cardX = 425;
    int cardY = 250;
    int cardW = 430;
    int cardH = 190;
    int i;
    (void)i;

    setfillcolor(theme.background);
    solidrectangle(0, 0, Const::WINDOW_WIDTH, Const::WINDOW_HEIGHT);
    setfillcolor(theme.panel);
    solidroundrect(cardX, cardY, cardX + cardW, cardY + cardH, 10, 10);
    setlinecolor(theme.line);
    setlinestyle(PS_SOLID, 1);
    roundrect(cardX, cardY, cardX + cardW, cardY + cardH, 10, 10);
    setfillcolor(theme.accent);
    solidrectangle(cardX + 20, cardY + 24, cardX + 23, cardY + 40);
    PageScaffold::drawTextColor(title, cardX + 32, cardY + 20, 17, theme.header);

    snprintf(copy, sizeof(copy), "%s", message != NULL ? message : "");
    line = copy;
    while (line != NULL) {
        next = strchr(line, '\n');
        if (next != NULL) {
            *next = '\0';
        }
        PageScaffold::drawTextColor(line, cardX + 22, lineY, 14, theme.text);
        lineY += 22;
        line = next != NULL ? next + 1 : NULL;
    }
    if (twoButtons) {
        PageScaffold::drawButton(cardX + 130, cardY + cardH - 55, 100, 34, "否", false);
        PageScaffold::drawButton(cardX + 250, cardY + cardH - 55, 100, 34, "是", true);
    } else {
        PageScaffold::drawButton(cardX + 165, cardY + cardH - 55, 100, 34, "确定", true);
    }
    FlushBatchDraw();
}

/**
 * 功能: 弹出 UTF-8 消息提示。
 * 参数: utf8 提示文字
 * 返回值: void
 */
void PageScaffold::showMessage(const char* utf8) {
    ExMessage msg;
    drawModalCard("晴间 · 海岸自习室", utf8, false);
    while (true) {
        if (peekmessage(&msg, EX_MOUSE) && msg.message == WM_LBUTTONDOWN) {
            if (msg.x >= 590 && msg.x <= 690 && msg.y >= 385 && msg.y <= 419) {
                return;
            }
        }
        Sleep(10);
    }
}

/**
 * 功能: 弹出“是/否”确认框。
 * 参数: utf8 确认文字
 * 返回值: 选择“是” true，选择“否” false
 */
bool PageScaffold::confirm(const char* utf8) {
    ExMessage msg;
    drawModalCard("晴间 · 确认", utf8, true);
    while (true) {
        if (peekmessage(&msg, EX_MOUSE) && msg.message == WM_LBUTTONDOWN) {
            if (msg.x >= 555 && msg.x <= 655 && msg.y >= 385 && msg.y <= 419) {
                return false;
            }
            if (msg.x >= 675 && msg.x <= 775 && msg.y >= 385 && msg.y <= 419) {
                return true;
            }
        }
        Sleep(10);
    }
}
