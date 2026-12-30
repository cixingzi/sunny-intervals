#include <cstdio>
#include <cstring>
#include <chrono>
#include <filesystem>
#include <string>

#include "../controller/flow/FocusFlow.h"
#include "../controller/flow/LedgerFlow.h"

#include "SelfTest.h"
#include "Clock.h"
#include "../controller/domain/AppData.h"
#include "../controller/domain/GameRules.h"
#include "../controller/domain/game/GameAction.h"
#include "../controller/flow/LocalGameFlowController.h"
#include "../global/Const.h"

namespace {
    /** 通过用例数 */
    int passed = 0;
    /** 失败用例数 */
    int failed = 0;

    /** 记录一个断言结果。 */
    void expect(bool condition, const char* name) {
        if (condition) {
            ++passed;
        } else {
            ++failed;
            std::printf("[FAIL] %s\n", name);
        }
    }

    static AppData data;
    static AppData summaryData;
    static Task taskTemplate;
    static Schedule scheduleTemplate;
    static TimeRecord recordTemplate;
}

bool runSelfTest() {
    passed = 0;
    failed = 0;

    expect(Const::WINDOW_WIDTH > 0 && Const::WINDOW_HEIGHT > 0, "window size is positive");
    expect(Const::HEARTBEAT_MS > 0, "heartbeat interval is positive");

    GameAction action(1, 2);
    expect(action.type == 1 && action.target == 2, "action value is initialized");

    LocalGameFlowController flow;
    flow.start();
    flow.update(16);
    expect(!flow.isFinished(), "skeleton flow remains unfinished");

    /* 日期、时间基础规则 */
    expect(gr_is_valid_date("2024-02-29"), "leap day is valid");
    expect(!gr_is_valid_date("2023-02-29"), "non-leap day is invalid");
    expect(!gr_is_valid_date("2024-13-01"), "month 13 is invalid");
    expect(gr_is_valid_clock_time("23:59"), "23:59 is valid");
    expect(!gr_is_valid_clock_time("24:00"), "24:00 is invalid");
    expect(gr_is_valid_datetime("2024-02-29 23:59"), "datetime format is valid");
    expect(gr_time_to_minutes("01:30") == 90, "time converts to minutes");

    {
        char text[64];
        gr_minutes_to_time(90, text, sizeof(text));
        expect(std::strcmp(text, "01:30") == 0, "minutes convert to time");
    }
    {
        char text[64];
        gr_deadline_text("2024-02-29 12:00", "2024-02-29 11:30", text, sizeof(text));
        expect(std::strcmp(text, "剩余 30 分钟") == 0, "deadline text is computed");
    }
    expect(gr_round_focus_minutes(1) == 1 && gr_round_focus_minutes(61) == 2, "focus minutes round up");
    expect(gr_round_focus_minutes(0) == 0, "zero focus seconds is zero minutes");
    expect(gr_ranges_overlap(540, 600, 570, 630), "overlapping ranges are detected");
    expect(!gr_ranges_overlap(540, 600, 600, 630), "touching ranges do not overlap");

    /* 待办与日程校验 */
    task_reset(&taskTemplate);
    std::snprintf(taskTemplate.title, APP_TITLE_SIZE, "%s", "复习数组");
    std::snprintf(taskTemplate.plan_date, APP_DATE_SIZE, "%s", "2024-02-29");
    taskTemplate.category = CATEGORY_STUDY;
    taskTemplate.priority = PRIORITY_HIGH;
    {
        char error[128];
        error[0] = '\0';
        expect(gr_validate_task(&taskTemplate, error, sizeof(error)), "valid task passes validation");
        expect(gr_is_due_today_or_overdue(&taskTemplate, "2024-02-29"), "today task is due");
        taskTemplate.completed = true;
        expect(!gr_is_due_today_or_overdue(&taskTemplate, "2024-02-29"), "completed task is not due");
        taskTemplate.completed = false;
        taskTemplate.title[0] = '\0';
        expect(!gr_validate_task(&taskTemplate, error, sizeof(error)), "empty task title is rejected");
    }

    schedule_reset(&scheduleTemplate);
    std::snprintf(scheduleTemplate.title, APP_TITLE_SIZE, "%s", "组会");
    std::snprintf(scheduleTemplate.date, APP_DATE_SIZE, "%s", "2024-02-29");
    std::snprintf(scheduleTemplate.start_time, APP_TIME_SIZE, "%s", "14:00");
    std::snprintf(scheduleTemplate.end_time, APP_TIME_SIZE, "%s", "15:00");
    scheduleTemplate.category = CATEGORY_STUDY;
    scheduleTemplate.priority = PRIORITY_MEDIUM;
    {
        char error[128];
        error[0] = '\0';
        expect(gr_validate_schedule(&scheduleTemplate, error, sizeof(error)), "valid schedule passes validation");
        std::snprintf(scheduleTemplate.end_time, APP_TIME_SIZE, "%s", "13:00");
        expect(!gr_validate_schedule(&scheduleTemplate, error, sizeof(error)), "reversed schedule time is rejected");
    }

    /* 待办筛选与打卡 */
    appdata_reset(&data);
    {
        Task first;
        Task second;
        Task out[4];
        task_reset(&first);
        std::snprintf(first.title, APP_TITLE_SIZE, "%s", "今天");
        std::snprintf(first.plan_date, APP_DATE_SIZE, "%s", "2024-02-29");
        first.category = CATEGORY_STUDY;
        first.priority = PRIORITY_HIGH;
        first.id = 1;
        task_reset(&second);
        std::snprintf(second.title, APP_TITLE_SIZE, "%s", "明天");
        std::snprintf(second.plan_date, APP_DATE_SIZE, "%s", "2024-03-01");
        second.category = CATEGORY_LIFE;
        second.priority = PRIORITY_LOW;
        second.id = 2;
        data.tasks[0] = first;
        data.tasks[1] = second;
        data.task_count = 2;
        expect(gr_filter_tasks(&data, TASK_FILTER_TODAY, "2024-02-29", out, 4) == 1, "today filter returns one task");
        expect(gr_filter_tasks(&data, TASK_FILTER_HIGH_PRIORITY, "2024-02-29", out, 4) == 1, "high priority filter returns one");
        expect(gr_is_checked_in(first.checkin_dates, first.checkin_count, "2024-02-29") == false, "empty checkin is false");
    }

    /* 手动补录重叠与分类统计 */
    time_record_reset(&recordTemplate);
    recordTemplate.kind = TIME_ENTRY_MANUAL;
    std::snprintf(recordTemplate.date, APP_DATE_SIZE, "%s", "2024-02-29");
    recordTemplate.start_minute = 540;
    recordTemplate.end_minute = 600;
    recordTemplate.category = CATEGORY_STUDY;
    recordTemplate.id = 1;
    {
        TimeRecord existing[1];
        TimeRecord overlapping;
        TimeRecord adjacent;
        char error[128];
        existing[0] = recordTemplate;
        time_record_reset(&overlapping);
        overlapping.kind = TIME_ENTRY_MANUAL;
        std::snprintf(overlapping.date, APP_DATE_SIZE, "%s", "2024-02-29");
        overlapping.start_minute = 570;
        overlapping.end_minute = 630;
        overlapping.category = CATEGORY_STUDY;
        overlapping.id = 2;
        expect(!gr_validate_manual_record(&overlapping, existing, 1, error, sizeof(error)), "overlapping manual record is rejected");
        time_record_reset(&adjacent);
        adjacent.kind = TIME_ENTRY_MANUAL;
        std::snprintf(adjacent.date, APP_DATE_SIZE, "%s", "2024-02-29");
        adjacent.start_minute = 600;
        adjacent.end_minute = 630;
        adjacent.category = CATEGORY_LIFE;
        adjacent.id = 3;
        expect(gr_validate_manual_record(&adjacent, existing, 1, error, sizeof(error)), "adjacent manual record is accepted");
    }

    appdata_reset(&summaryData);
    {
        TimeRecord manual;
        TimeRecord focus;
        int minutes[4];
        time_record_reset(&manual);
        manual.id = 1;
        manual.kind = TIME_ENTRY_MANUAL;
        std::snprintf(manual.date, APP_DATE_SIZE, "%s", "2024-02-29");
        manual.start_minute = 540;
        manual.end_minute = 600;
        manual.category = CATEGORY_STUDY;
        time_record_reset(&focus);
        focus.id = 2;
        focus.kind = TIME_ENTRY_FOCUS;
        std::snprintf(focus.date, APP_DATE_SIZE, "%s", "2024-02-29");
        focus.duration_minutes = 30;
        focus.category = CATEGORY_LIFE;
        summaryData.time_records[0] = manual;
        summaryData.time_records[1] = focus;
        summaryData.time_record_count = 2;
        gr_category_minutes_on_date(&summaryData, "2024-02-29", minutes);
        expect(minutes[CATEGORY_STUDY] == 60, "study minutes are summarized");
        expect(minutes[CATEGORY_LIFE] == 30, "focus minutes use record category");
        expect(gr_total_minutes_on_date(&summaryData, "2024-02-29") == 90, "total minutes are summarized");
        expect(gr_focus_minutes_on_date(&summaryData, "2024-02-29") == 30, "focus minutes are counted separately");
        expect(gr_focus_rounds_on_date(&summaryData, "2024-02-29") == 1, "focus rounds are counted separately");
    }

    /* 文本和账本科 */
    expect(gr_contains_keyword("Hello World", "world"), "keyword search is case insensitive");
    expect(!gr_contains_keyword("abc", "d"), "missing keyword returns false");
    expect(gr_is_valid_ledger_name("我的账本"), "ledger name is valid");
    expect(!gr_is_valid_ledger_name("访客"), "guest ledger name is reserved");
    expect(!gr_is_valid_ledger_name("a/b"), "ledger name with slash is rejected");
    {
        char text[APP_DATE_SIZE];
        clock_add_days("2024-02-28", 1, text, sizeof(text));
        expect(std::strcmp(text, "2024-02-29") == 0, "add days crosses leap day");
        clock_add_months("2024-01-31", 1, text, sizeof(text));
        expect(std::strcmp(text, "2024-02-29") == 0, "add months clamps to month end");
    }

    {
        namespace fs = std::filesystem;
        std::error_code ec;
        const auto original = fs::current_path(ec);
        const auto tempRoot = ec ? fs::path() : fs::temp_directory_path(ec);
        const auto nonce = std::chrono::steady_clock::now().time_since_epoch().count();
        const auto testDir = tempRoot / ("qingjian-selftest-" + std::to_string(nonce));
        const bool created = !ec && fs::create_directory(testDir, ec);
        if (created) fs::current_path(testDir, ec);
        expect(created && !ec, "create isolated ledger test directory");
        if (created && !ec) {
            static AppStore store;
            char error[256] = {};
            store_init(&store);
            const bool ready = store_load(&store, error, sizeof(error)) &&
                               ledger_create(&store, "SelfTest", false, error, sizeof(error));
            expect(ready, "open guest and create an empty named ledger");
            if (ready) {
                focus_start(&store, -1, 25, clock_now_ms() - 65000);
                expect(!ledger_switch(&store, "Missing", error, sizeof(error)) &&
                       focus_is_active() && !focus_is_paused(), "failed switch leaves timer running");
                expect(ledger_switch(&store, "SelfTest", error, sizeof(error)) &&
                       !focus_is_active() && store.data.time_record_count == 0,
                       "named ledger does not inherit the guest timer");
                expect(ledger_switch(&store, "访客", error, sizeof(error)) &&
                       focus_is_active() && focus_is_paused(), "guest timer is restored paused");
                expect(focus_finish_early(&store, clock_now_ms(), "2024-02-29", error, sizeof(error)) &&
                       store.data.time_record_count == 1 && store.data.time_records[0].duration_minutes == 2,
                       "guest focus is recorded once with rounded duration");
                expect(ledger_switch(&store, "SelfTest", error, sizeof(error)) &&
                       store.data.time_record_count == 0, "guest focus does not appear in named ledger");
            }
            fs::current_path(original, ec);
            expect(!ec, "restore original working directory");
        }
        if (created && !ec) {
            fs::remove_all(testDir, ec);
            expect(!ec, "remove isolated test directory");
        }
    }

    std::printf("SELFTEST %s (%d passed, %d failed)\n",
        failed == 0 ? "PASS" : "FAIL", passed, failed);
    return failed == 0;
}
