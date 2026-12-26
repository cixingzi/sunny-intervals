# 晴间

晴间（本地时间管理桌面应用）的 C++17 / EasyX 工程骨架。由 `quick-architecture` 生成，
**业务层使用 C 风格接口**：数据、规则、存储、Flow 都使用 `struct`、`char` 数组、固定数组和普通函数，
不使用 `class`、`std::string`、`std::vector`、`std::map`。

> EasyX 的 `easyx.h` 要求 C++ 编译，所以页面层仍然是 C++ 类；业务层文件虽然后缀是 `.cpp`，
> 内容按 C 写法实现，C 语言同学可以直接读写这些业务文件。

## 当前状态

**已经打好接口和注释：**

- `controller/domain/AppTypes.h`、`AppData.h`：C 风格枚举和固定容量数据结构；
- `controller/domain/GameRules.h`：日期、筛选、重叠、汇总、校验等 26 个规则函数声明；
- `utils/AppStore.h`：账本文件读写、账本管理、备份恢复、迁移的函数声明；
- `controller/flow/*.h`：Todo/Focus/Time/Report/Note/Knowledge/Ledger 的 C 函数声明；
- `views/pages/*.h`：14 个页面的类、`init()`、`draw()` 和详细行为注释；
- `views/AppPage.h`：统一顶栏/底栏的页面基类；
- `views/PageRouter.h`：页面路由工厂，已有 14 个页面的创建映射；
- `utils/Clock.h`、`utils/Music.h`、`global/AppDraft.h`：时间、音乐、补录草稿和知识目录前缀接口；
- `controller/flow/LedgerFlow.h`：已加入音乐路径读取/保存接口；
- 业务层和页面函数的 .h/.cpp 都使用统一的“功能 / 参数 / 返回值”注释格式，功能按步骤编号。

**已经实现：**

- `controller/domain/GameRules.cpp`：26 个纯规则函数；
- `utils/AppStore.cpp`：账本文件读写、账本管理、备份恢复、迁移；
- `comps/panel/PageScaffold.cpp`：公共绘制、输入框和确认/提示弹窗；
- `comps/theme/GameTheme.cpp`：四套主题颜色切换；
- `views/AppPage.cpp`：顶栏/底栏、背景图、场景切换和音乐控制；
- `App.cpp`：启动时初始化并读取账本、应用主题、进入首页或专注页。

**函数体目前是空壳：**

- `controller/flow/*.cpp`：Todo/Focus/Time/Report/Note/Knowledge/Ledger 的函数体待实现；
- `views/pages/*.cpp`：14 个页面的 `init()`、`draw()` 是空函数；
- `utils/Clock.cpp`、`utils/Music.cpp`、`global/AppDraft.cpp`：函数体待实现；
- `utils/SelfTest.cpp`：只有 4 个骨架检查，当前 `--selftest` 输出 `SELFTEST PASS (4 passed, 0 failed)`。

**可以直接运行的基础设施：**

- `App.cpp`、`controller/GameCore`、`global/GameRunTimeData`、`views/AbstractGameView`；
- `comps/*` 的按钮、页面骨架和主题颜色。

## 目录

```text
controller/
├─ domain/        AppTypes、AppData、GameRules（C 风格）
├─ flow/          TodoFlow/FocusFlow/TimeFlow/ReportFlow/NoteFlow/KnowledgeFlow/LedgerFlow
├─ GameCore.*     主循环和 EasyX 窗口（已实现，C++）
└─ GameFlowController.h 等  通用骨架（暂时保留，C++）
global/           Const、GameRunTimeData、AppDraft（补录草稿/知识目录前缀）
views/            AbstractGameView、AppPage、PageRouter、ViewStatus、pages（14 个页面空壳，C++）
comps/            按钮、页面骨架、主题（页面骨架和主题已实现）
utils/            AppStore、Clock、Music、SelfTest
res/              图片/音频资源
docs/             架构说明
```

## 数据结构与容量

`AppData.h` 使用固定容量数组：

- `APP_MAX_TASKS 256`、`APP_MAX_SCHEDULES 128`、`APP_MAX_TIME_RECORDS 512`；
- `APP_MAX_NOTES 64`、`APP_MAX_TOPICS 64`、`APP_MAX_REVIEWS 366`；
- 标题 `APP_TITLE_SIZE 128`、正文 `APP_CONTENT_SIZE 1024`；
- 每个待办/日程最多 64 个打卡日期。

## 构建与运行

要求 Visual Studio（含 C++ 工具链）和 EasyX。工程根目录执行：

```bat
build.bat
run.bat --selftest
run.bat --play
```

- `build.bat` 通过 `vswhere` 定位 MSBuild，使用 `Release|x64` 构建 `game.slnx`。
- `--selftest` 不创建窗口，当前 4 个骨架检查。
- `--play` 跳过开始页，直接进入核心页。
- 工程使用 `_CRT_SECURE_NO_WARNINGS`，允许 C 风格的 `fopen`/`strcpy`。
- 业务层文件仍是 `.cpp`（按 C 风格写），以便整个工程继续用 C++ 编译器编译 EasyX 页面；
  若必须改 `.c` 后缀，需要同时修改 `.vcxproj` 和给头文件加 `extern "C"`。

## 下一步

1. `utils/AppStore.cpp`：按 `AppStore.h` 的步骤实现账本文件读写、账本切换、备份恢复、迁移；
2. `controller/domain/GameRules.cpp`：实现 26 个纯规则函数；
3. `controller/flow/*.cpp`：按头文件注释实现各 Flow；
4. `views/AppPage.cpp`：实现顶栏/底栏、场景、设置、音乐和导航；
5. `utils/Clock.cpp`、`utils/Music.cpp`、`global/AppDraft.cpp`：实现时间、音乐和跨页面草稿；
6. `views/pages/*.cpp`：按页面注释实现 `init()` / `draw()`，调用 Flow 的 C 函数；
7. `App.cpp` 接入 `store_init` / `store_load` 和页面导航；
8. 每完成一个模块，在 `utils/SelfTest.cpp` 中补断言。

## 约定

- 业务层不使用 C++ 类、STL、`std::string`、`std::vector`、`std::map`；
- 页面层是 EasyX/C++，只负责显示和输入，不直接改 `AppData`；
- 页面调用 `controller/flow/*.h` 和 `controller/domain/GameRules.h` 的 C 函数；
- 所有业务修改通过 Flow 函数，函数内部负责 `store_save` 和失败回滚；
- 日期格式 `YYYY-MM-DD`，时间 `HH:MM`，截止时间 `YYYY-MM-DD HH:MM`；
- `.gitignore` 忽略 `x64/`、`*.obj`、`*.pdb`、`*.exe`、`*.dat` 和 IDE 文件。
