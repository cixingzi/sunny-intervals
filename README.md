# `晴间 · 海岸自习室`项目

## 项目简介

晴间是一款 Windows 桌面端番茄 To Do 与时间日志工具。用户可以专注计时、安排每日事项、给时间记录分类和查看日报；项目也支持在本机切换多个账本。

本项目面向传统编程实训，主要使用 C 语言和 EasyX 完成业务逻辑、数据保存与界面绘制。当前交付内容为 EasyX 推荐版。

## 目录结构说明

- `documents` -- 项目说明、流程记录和界面预览
- `projects` -- 项目源码、Visual Studio 工程和测试源码
- `art` -- 界面背景与提示音资源
- `Seaside-EasyX.exe` -- 推荐版程序
- `启动晴间-推荐版.cmd` -- 推荐版启动脚本
- `README.md` -- 项目说明

```text
晴间-推荐版-改进版/
├─ documents/
│  ├─ 使用说明.md
│  ├─ 流程节点记录.md
│  └─ preview-pic/
│     ├─ dev-process-status.png
│     └─ 界面截图/
├─ projects/
│  ├─ src/
│  ├─ tests/
│  ├─ Build-EasyX.cmd
│  └─ Seaside.vcxproj
├─ art/
├─ Seaside-EasyX.exe
├─ 启动晴间-推荐版.cmd
└─ README.md
```

## 软件架构

### 后端技术

|技术|说明|版本|备注|
|----|----|----|----|
|后端服务|当前版本没有独立服务器|无|计时、事项、账本和统计均在本机运行|
|本地数据存储|保存事项、时间记录和账本|项目自定义 QJ 文件格式|访客账本和命名账本保存在程序目录|

### 前端技术

|技术|说明|版本|备注|
|----|----|----|----|
|C|业务逻辑、时间统计、事项编辑和存档|C17|项目主体代码|
|EasyX|桌面窗口绘制与图形界面|x64 Unicode|需安装匹配的 EasyX SDK|
|Windows API|窗口、文件选择和系统交互|随 Windows SDK|面向 Windows 桌面环境|
|C++|连接项目代码与 EasyX|C++17|`projects/src/easyx.cpp` 为接口桥接|

## 环境搭建

### 开发工具

|工具|说明|版本|备注|
|----|----|----|----|
|Visual Studio|C/C++ 工程编辑、编译与调试|未限定单一版本|安装“使用 C++ 的桌面开发”组件|
|Windows SDK|提供 Windows 桌面开发接口|随 Visual Studio 安装|构建时使用本机已安装版本|
|EasyX SDK|提供图形界面库|x64 Unicode，版本未固定|`EASYX_ROOT` 指向 SDK 目录|
|Git|源码版本管理|未限定|可按团队实训约定选用|

### 开发环境

|工具|版本|备注|
|----|----|----|
|Windows|10 / 11 x64|程序运行环境|
|MSVC|支持 C17 与 C++17 的版本|使用 Visual Studio C/C++ 桌面开发组件|
|Windows SDK|随开发环境安装|提供 Win32 接口和链接库|
|EasyX|x64 Unicode|需包含 `include` 与 `lib_vc2015` 目录|

### 安装教程

1. 将完整程序目录解压到有写入权限的位置，并保留 `art` 目录与程序放在一起。
2. 双击 `启动晴间-推荐版.cmd` 或 `Seaside-EasyX.exe` 启动程序。
3. 程序默认使用本地访客账本。命名账本、备份和恢复也保存在本机；当前版本没有注册登录和云端同步服务。
4. 如需编译源码，在开发者命令行设置 `EASYX_ROOT` 为 EasyX SDK 路径，然后运行 `projects/Build-EasyX.cmd`；也可以使用 Visual Studio 打开 `projects/Seaside.vcxproj`，选择 `Release` 和 `x64` 构建。

