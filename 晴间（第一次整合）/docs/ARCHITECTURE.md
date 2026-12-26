# 架构说明

本项目由 `quick-architecture` 生成，之后把**业务层接口改成 C 风格**，方便以 C 语言为主的团队分工实现。
当前骨架已经并入完成版的扩展结构（浅色海岸系原型）：新增 `AppPage` 顶栏/底栏基类、`PageRouter` 页面路由、4 个二级页面、`Clock`/`Music`/`AppDraft` 辅助模块，以及主题/页面骨架的新接口；这些扩展的业务和页面函数体仍是空壳。

## 总体分层

```text
+----------------------------- EasyX 页面层（C++） -----------------------------+
| App.cpp → GameCore → AbstractGameView → AppPage → views/pages/*             |
| 只负责窗口、输入、绘制、页面跳转；不直接改数据、不写文件                     |
+------------------------------------+---------------------------------------+
                                     |
                                     v
+----------------------------- 业务层（C 风格，.cpp 文件） ---------------------+
| controller/flow/*   流程函数：todo_*/focus_*/time_*/report_*/note_*/         |
|                     knowledge_*/ledger_*，负责校验、写入、保存               |
| controller/domain/  数据结构和纯规则：AppData / GameRules                    |
| utils/AppStore      本地文件读写、账本、备份恢复                            |
+-----------------------------------------------------------------------------+
```

**关键约束：**

- EasyX 的 `easyx.h` 要求 C++ 编译（`#error EasyX is only for C++`），所以页面层是 C++ 类；
  业务层文件虽然后缀是 `.cpp`，内容按 C 风格写。
- 业务层不使用 `class`、`std::string`、`std::vector`、`std::map`、`std::sort`、`std::chrono`；
  文本用 `char` 数组，列表用固定数组 + count。
- 业务层不包含 EasyX 头文件，不依赖页面；页面只调用业务函数。
- 数据结构容量固定，宏集中在 `controller/domain/AppData.h`。

## 目录与职责

| 路径 | 风格 | 当前状态 |
|---|---|---|
| `App.cpp` | C++ | 入口、`--selftest/--play`、首屏选择；**尚未接账本加载和页面导航** |
| `controller/GameCore.*` | C++ | EasyX 窗口、主循环、视图生命周期；已实现 |
| `global/GameRunTimeData.*`、`Const.h` | C++ | 当前视图、导航请求、退出标志；已实现 |
| `views/AbstractGameView.*`、`ViewStatus.h` | C++ | 页面基类与生命周期；已实现 |
| `views/AppPage.*` | C++ | **扩展**：顶栏/底栏、场景、音乐和导航基类；方法为空壳 |
| `views/PageRouter.*` | C++ | **扩展**：`PageId` 到 14 个页面对象的工厂 |
| `views/pages/*` | C++ | 14 个页面类/状态字段/注释已写好；`init()`/`draw()` 是空函数 |
| `global/AppDraft.*` | C 风格 | **扩展**：补录草稿、知识库目录前缀；函数体为空壳 |
| `utils/Clock.*` | C 风格接口 | **扩展**：日期/时间、日期加减、星期；函数体为空壳 |
| `utils/Music.*` | C 风格接口 | **扩展**：背景音乐播放/停止；函数体为空壳 |
| `comps/*` | C++ | 按钮、页面骨架（新增文本/标签/进度条/圆环/弹窗接口）、主题（新增颜色字段）；扩展函数体为空壳 |
| `controller/domain/AppTypes.h` | C 风格 | 枚举；已实现 |
| `controller/domain/AppData.h` | C 风格 | 固定数组数据结构；已实现 |
| `controller/domain/GameRules.h/.cpp` | C 风格 | 规则接口和注释；**函数体空实现** |
| `controller/flow/TodoFlow.h/.cpp` | C 风格 | 接口和注释；**函数体空实现** |
| `controller/flow/FocusFlow.h/.cpp` | C 风格 | 接口和注释；**函数体空实现** |
| `controller/flow/TimeFlow.h/.cpp` | C 风格 | 接口和注释；**函数体空实现** |
| `controller/flow/ReportFlow.h/.cpp` | C 风格 | 接口和注释；**函数体空实现** |
| `controller/flow/NoteFlow.h/.cpp` | C 风格 | 接口和注释；**函数体空实现** |
| `controller/flow/KnowledgeFlow.h/.cpp` | C 风格 | 接口和注释；**函数体空实现** |
| `controller/flow/LedgerFlow.h/.cpp` | C 风格 | 接口和注释（**扩展**音乐路径读取/保存）；**函数体空实现** |
| `utils/AppStore.h/.cpp` | C 风格 | 文件布局和接口注释；**函数体空实现** |
| `utils/SelfTest.*` | C++ | 4 个骨架断言 |
| `GameFlowController.h` 等 | C++ | 通用游戏骨架，暂未使用，后续可删 |

## 数据与存储

- `AppData` 是账本业务数据的唯一来源：`tasks/schedules/time_records/notes/topics/reviews`
  固定数组 + count，以及 `next_*_id`。
- 全局 `AppStore appStore` 准备用来保存当前账本数据和设置；页面/Flow 通过 `&appStore` 访问。
- 存储目录规划为 `data/`（当前 `store_*` 还是空壳，尚未创建文件）：
  `current.txt`、`ledgers.txt`、`ledger_0.dat ...`、`settings.dat`、`backups/`。
- 需要保存的修改统一走 Flow；Flow 修改内存后调用 `store_save()`，失败要回滚。
- `g_focus_state` 是全局专注状态，供首页、专注页、设置页共享。
- `g_timeDraft` 是事件选择 → 时间明细的补录草稿；`g_knowledge_prefix` 是知识库目录筛选前缀。

## 页面与业务层的关系

页面接入时按下面方式调用 C 业务函数：

```cpp
AppStore* store = &appStore;
Task tasks[APP_MAX_TASKS];
int count = todo_get_tasks(store, TASK_FILTER_TODAY, today, tasks, APP_MAX_TASKS);

char error[128];
Task task;
task_reset(&task);
snprintf(task.title, APP_TITLE_SIZE, "%s", "复习数组");
snprintf(task.plan_date, APP_DATE_SIZE, "%s", today);
todo_add_task(store, task, error, sizeof(error));
```

页面只使用 `char` 数组、固定数组和 Flow 的返回值；不要直接改 `appStore.data`。

## 主循环与跨页面数据

- `GameCore` 主循环按真实 `dlt` 驱动 `onEnter/update/onExit`；页面切换走 `changeView`。
- 页面导航走 `AppPage::handleNavClick` + `createPage(PageId)`；具体页面实现时再接 Flow。
- 窗口常量已按扩展结构改为 1280 × 720。
- 页面控件状态放页面自身；业务数据放 `AppStore`；跨页面补录草稿放 `AppDraft`。
- 专注按 PRD 4.2.5 使用系统绝对时间 `now_ms`，不使用 `dlt`；其他页面动画仍用 `dlt`。
- 输入在页面 `draw` 中轮询 EasyX 消息（主线程）。

## 自测与构建

```bat
build.bat
run.bat --selftest
run.bat --play
```

当前 `--selftest` 是 4 个骨架检查，输出 `SELFTEST PASS (4 passed, 0 failed)`。

## 实现顺序建议

1. `GameRules.cpp`：先实现日期/时间、重叠、汇总等纯函数并补测试；
2. `AppStore.cpp`：实现账本文件读写；
3. 各 `controller/flow/*.cpp`：实现 Flow；
4. `views/AppPage.cpp`、`utils/Clock.cpp`、`utils/Music.cpp`、`global/AppDraft.cpp`：实现扩展基础设施；
5. `views/pages/*.cpp`：按页面头文件注释实现 14 个页面；
6. `App.cpp`：接 `store_init/store_load` 和页面导航；
7. 清理旧的 `GameFlowController` / `LocalGameFlowController`。
