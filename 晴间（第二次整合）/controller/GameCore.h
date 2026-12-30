#pragma once

#include <functional>

class AbstractGameView;

/**
 * 游戏过程控制：初始视图、主心跳调度和退出。
 */
class GameCore {
public:
    /**
     * 启动主循环。
     * 实现要点：初始化 EasyX 窗口，注入首屏构造器，按当前视图状态分发
     * onEnter / update / onExit；每帧计算真实 dlt；窗口关闭或请求退出后释放资源。
     * @param initialViewFactory 初始页面构造器，由调用方决定首屏
     */
    void start(std::function<AbstractGameView*()> initialViewFactory);

private:
    /**
     * 初始化图形窗口：initgraph、设置标题、安装关闭消息处理并设置背景色。
     * 这里不创建任何具体页面，初始页面由 start 的构造器注入。
     */
    void setup();

    /** 释放尚未挂载/已退休的视图，并 closegraph；从主循环退出时调用一次。 */
    void end();
};
