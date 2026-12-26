#include "GameTheme.h"

GameTheme theme;

/**
 * 功能:
 *   1. style=0 使用晴空（海岸浅色）配色。
 *   2. style=1 使用晚霞暖色，style=2 使用听雨蓝灰，style=3 使用星夜深色。
 *   3. 把 background/panel/button/text/header/hint 等颜色写入全局 theme。
 * 参数: style 主题编号 0~3
 * 返回值: void
 */
void themeApply(int style) {
    switch (style) {
    case 1:
        theme.background = RGB(250, 246, 238);
        theme.panel = RGB(255, 252, 246);
        theme.button = RGB(255, 229, 211);
        theme.buttonHover = RGB(255, 238, 224);
        theme.text = RGB(82, 49, 36);
        theme.header = RGB(132, 66, 35);
        theme.hint = RGB(139, 102, 84);
        theme.muted = RGB(167, 137, 119);
        theme.line = RGB(232, 213, 199);
        theme.lineSoft = RGB(241, 227, 216);
        theme.accent = RGB(176, 96, 54);
        theme.accentSoft = RGB(255, 238, 227);
        theme.accentLine = RGB(224, 174, 145);
        theme.chip = RGB(251, 245, 239);
        theme.warm = RGB(250, 241, 231);
        break;
    case 2:
        theme.background = RGB(239, 245, 246);
        theme.panel = RGB(250, 253, 253);
        theme.button = RGB(214, 230, 234);
        theme.buttonHover = RGB(224, 237, 240);
        theme.text = RGB(30, 53, 61);
        theme.header = RGB(33, 74, 88);
        theme.hint = RGB(92, 116, 124);
        theme.muted = RGB(130, 152, 158);
        theme.line = RGB(192, 214, 220);
        theme.lineSoft = RGB(215, 230, 234);
        theme.accent = RGB(42, 98, 115);
        theme.accentSoft = RGB(222, 238, 242);
        theme.accentLine = RGB(146, 183, 193);
        theme.chip = RGB(240, 247, 248);
        theme.warm = RGB(243, 246, 244);
        break;
    case 3:
        theme.background = RGB(28, 35, 46);
        theme.panel = RGB(39, 48, 62);
        theme.button = RGB(64, 88, 104);
        theme.buttonHover = RGB(78, 104, 122);
        theme.text = RGB(226, 236, 240);
        theme.header = RGB(170, 206, 218);
        theme.hint = RGB(148, 171, 182);
        theme.muted = RGB(112, 136, 148);
        theme.line = RGB(66, 86, 101);
        theme.lineSoft = RGB(54, 70, 83);
        theme.accent = RGB(104, 166, 184);
        theme.accentSoft = RGB(50, 73, 89);
        theme.accentLine = RGB(82, 130, 147);
        theme.chip = RGB(45, 58, 73);
        theme.warm = RGB(51, 56, 64);
        break;
    case 0:
    default:
        theme.background = RGB(250, 249, 246);
        theme.panel = RGB(255, 255, 255);
        theme.button = RGB(228, 240, 242);
        theme.buttonHover = RGB(232, 242, 244);
        theme.text = RGB(34, 54, 58);
        theme.header = RGB(27, 71, 82);
        theme.hint = RGB(112, 133, 137);
        theme.muted = RGB(147, 165, 168);
        theme.line = RGB(210, 223, 225);
        theme.lineSoft = RGB(228, 236, 238);
        theme.accent = RGB(45, 108, 122);
        theme.accentSoft = RGB(232, 242, 244);
        theme.accentLine = RGB(156, 195, 204);
        theme.chip = RGB(244, 247, 247);
        theme.warm = RGB(247, 244, 237);
        break;
    }
}
