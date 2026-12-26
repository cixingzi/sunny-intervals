#pragma once

#include <string>

/**
 * 通用文字按钮。
 * 只负责绘制和命中判断，不处理点击后的业务语义；业务动作由页面绑定。
 */

class GameButton {
public:
    /**
     * 构造按钮并保存位置、尺寸和文字。
     * @param x 左上角横坐标
     * @param y 左上角纵坐标
     * @param width 宽度
     * @param height 高度
     * @param text 按钮文字
     */
    GameButton(int x, int y, int width, int height, const wchar_t* text);

    /** 按主题颜色绘制圆角按钮和居中文字；由页面在绘制阶段调用。 */
    void draw() const;

    /**
     * 判断鼠标坐标是否落在按钮矩形内（包含边界）。
     * @param mx 横坐标
     * @param my 纵坐标
     * @return 在按钮内返回 true
     */
    bool contains(int mx, int my) const;

private:
    /** 左上角横坐标 */
    int x;
    /** 左上角纵坐标 */
    int y;
    /** 按钮宽度 */
    int width;
    /** 按钮高度 */
    int height;
    /** 按钮文字 */
    std::wstring text;
};
