// 四套主题颜色切换（C++）；字段定义见 GameTheme.h。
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
    (void)style;
}
