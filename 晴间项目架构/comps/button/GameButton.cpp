#include <easyx.h>

#include "GameButton.h"
#include "../theme/GameTheme.h"

GameButton::GameButton(int x, int y, int width, int height, const wchar_t* text)
    : x(x), y(y), width(width), height(height), text(text) {
}

void GameButton::draw() const {
    setfillcolor(theme.button);
    setlinecolor(theme.header);
    setlinestyle(PS_SOLID, 2);
    solidroundrect(x, y, x + width, y + height, 8, 8);
    setlinestyle(PS_SOLID, 1);

    settextcolor(theme.text);
    setbkmode(TRANSPARENT);
    settextstyle(24, 0, L"微软雅黑");
    int textX = x + (width - textwidth(text.c_str())) / 2;
    int textY = y + (height - textheight(text.c_str())) / 2;
    outtextxy(textX, textY, text.c_str());
}

bool GameButton::contains(int mx, int my) const {
    return mx >= x && mx <= x + width && my >= y && my <= y + height;
}
