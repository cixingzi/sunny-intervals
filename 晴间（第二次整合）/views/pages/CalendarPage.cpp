// 日历（对应原型 P14）。
#include <easyx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "CalendarPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/domain/GameRules.h"
#include "../../controller/flow/NoteFlow.h"
#include "../../controller/flow/TodoFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

static void showScheduleForm(AppStore* store, const char* date, int scheduleId) {
    Schedule schedule;
    char categoryText[8];
    char priorityText[8];
    char error[256];
    bool editing = scheduleId > 0;
    const Schedule* existing = editing ? todo_find_schedule(store, scheduleId) : NULL;
    FormField fields[7];

    schedule_reset(&schedule);
    if (editing) {
        if (existing == NULL) {
            PageScaffold::showMessage("日程不存在。");
            return;
        }
        schedule = *existing;
    } else {
        snprintf(schedule.date, APP_DATE_SIZE, "%s", date);
        schedule.category = CATEGORY_STUDY;
        schedule.priority = PRIORITY_MEDIUM;
    }
    snprintf(categoryText, sizeof(categoryText), "%d", (int)schedule.category);
    snprintf(priorityText, sizeof(priorityText), "%d", (int)schedule.priority);
    fields[0].label = "事件名称";
    fields[0].value = schedule.title;
    fields[0].value_size = sizeof(schedule.title);
    fields[0].multiline = false;
    fields[1].label = "日期 · 年-月-日（YYYY-MM-DD）";
    fields[1].value = schedule.date;
    fields[1].value_size = sizeof(schedule.date);
    fields[1].multiline = false;
    fields[2].label = "开始时间 · HH:MM（可留空）";
    fields[2].value = schedule.start_time;
    fields[2].value_size = sizeof(schedule.start_time);
    fields[2].multiline = false;
    fields[3].label = "结束时间 · HH:MM（可留空）";
    fields[3].value = schedule.end_time;
    fields[3].value_size = sizeof(schedule.end_time);
    fields[3].multiline = false;
    fields[4].label = "事件分类（0未分类 1学习 2工作 3生活）";
    fields[4].value = categoryText;
    fields[4].value_size = sizeof(categoryText);
    fields[4].multiline = false;
    fields[5].label = "优先级（0低 1中 2高）";
    fields[5].value = priorityText;
    fields[5].value_size = sizeof(priorityText);
    fields[5].multiline = false;
    fields[6].label = "备注（可留空）";
    fields[6].value = schedule.note;
    fields[6].value_size = sizeof(schedule.note);
    fields[6].multiline = true;
    if (!PageScaffold::showForm("日程事件", "设置日期、分类、优先级与提醒",
                                 "点击保存 · 点击取消",
                                 fields, 7, "保存")) {
        return;
    }
    schedule.category = (Category)atoi(categoryText);
    if (schedule.category < CATEGORY_UNCATEGORIZED || schedule.category > CATEGORY_LIFE) {
        schedule.category = CATEGORY_UNCATEGORIZED;
    }
    schedule.priority = (Priority)atoi(priorityText);
    if (schedule.priority < PRIORITY_LOW || schedule.priority > PRIORITY_HIGH) {
        schedule.priority = PRIORITY_LOW;
    }
    error[0] = '\0';
    if (editing) {
        if (!todo_edit_schedule(store, &schedule, error, sizeof(error))) {
            PageScaffold::showMessage(error);
        }
    } else {
        if (!todo_add_schedule(store, schedule, error, sizeof(error))) {
            PageScaffold::showMessage(error);
        }
    }
}

CalendarPage::CalendarPage() : AppPage(PageId::Calendar) {
    char today[APP_DATE_SIZE];
    clock_today(today, sizeof(today));
    snprintf(selectedDate, APP_DATE_SIZE, "%s", today);
    year = atoi(today);
    month = (today[5] - '0') * 10 + (today[6] - '0');
}

void CalendarPage::init() {
    PageScaffold::applyBackground();
}

void CalendarPage::draw(long long dlt) {
    static const char* weekdayLabels[7] = {"一", "二", "三", "四", "五", "六", "日"};
    Task tasks[8];
    Schedule schedules[8];
    Note notes[6];
    int taskCount;
    int scheduleCount;
    int noteCount;
    int firstWeekday;
    int days;
    int day;
    int col;
    int row;
    int index;
    char dateText[APP_DATE_SIZE];
    char monthText[32];
    char line[300];
    int selectedYear;
    int selectedMonth;
    int selectedDay;
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    PageScaffold::drawPanel(16, 66, 640, 560);
    PageScaffold::drawPanelTitle("日历", 32, 80);
    PageScaffold::drawButton(360, 74, 78, 28, "跳转日期", false);
    PageScaffold::drawButton(446, 74, 56, 28, "今天", false);
    PageScaffold::drawButton(510, 74, 70, 28, "+ 日程", true);
    PageScaffold::drawButton(600, 74, 24, 28, "×", false);

    PageScaffold::drawPanel(32, 118, 260, 420);
    PageScaffold::drawButton(44, 128, 26, 26, "<", false);
    snprintf(monthText, sizeof(monthText), "%04d 年 %d 月", year, month);
    PageScaffold::drawTextColor(monthText, 120, 134, 15, theme.header);
    PageScaffold::drawButton(218, 128, 26, 26, ">", false);
    for (col = 0; col < 7; ++col) {
        PageScaffold::drawTextColor(weekdayLabels[col], 48 + col * 34, 168, 12, theme.hint);
    }
    snprintf(dateText, APP_DATE_SIZE, "%04d-%02d-01", year, month);
    firstWeekday = clock_weekday(dateText);
    firstWeekday = firstWeekday < 0 ? 0 : (firstWeekday + 6) % 7;
    days = clock_days_in_month(year, month);
    for (day = 1; day <= days; ++day) {
        index = firstWeekday + day - 1;
        col = index % 7;
        row = index / 7;
        snprintf(dateText, APP_DATE_SIZE, "%04d-%02d-%02d", year, month, day);
        if (strcmp(dateText, selectedDate) == 0) {
            setfillcolor(theme.accentSoft);
            solidroundrect(40 + col * 34, 190 + row * 38, 70 + col * 34, 220 + row * 38, 5, 5);
        }
        snprintf(line, sizeof(line), "%d", day);
        PageScaffold::drawTextColor(line, 51 + col * 34, 198 + row * 38, 13,
                                    strcmp(dateText, selectedDate) == 0 ? theme.header : theme.text);
    }
    PageScaffold::drawTextColor("日程 · 待办 · 随笔", 44, 494, 11, theme.hint);

    PageScaffold::drawPanel(304, 118, 320, 420);
    clock_date_parts(selectedDate, &selectedYear, &selectedMonth, &selectedDay);
    snprintf(line, sizeof(line), "%d 月 %d 日", selectedMonth, selectedDay);
    PageScaffold::drawTextColor(line, 318, 128, 16, theme.header);
    PageScaffold::drawButton(530, 122, 76, 26, "日报 >", false);
    PageScaffold::drawPanel(318, 164, 292, 310);
    taskCount = todo_get_tasks_by_date(&appStore, selectedDate, tasks, 8);
    scheduleCount = todo_get_schedules(&appStore, selectedDate, schedules, 8);
    noteCount = note_get_notes(&appStore, notes, 6);
    if (taskCount + scheduleCount == 0) {
        int hasNote = 0;
        int k;
        for (k = 0; k < noteCount; ++k) {
            if (strncmp(notes[k].created_at, selectedDate, 10) == 0) {
                hasNote = 1;
            }
        }
        if (!hasNote) {
            PageScaffold::drawText("这一天还空着", 330, 280, 14);
            PageScaffold::drawText("添加日程，或记一件待办", 330, 306, 12);
        }
    }
    index = 0;
    for (day = 0; day < taskCount && index < 6; ++day, ++index) {
        int y = 178 + index * 34;
        setfillcolor(theme.muted);
        solidcircle(330, y + 8, 3);
        PageScaffold::drawTextColor(tasks[day].title, 344, y, 13, theme.text);
    }
    for (day = 0; day < scheduleCount && index < 8; ++day, ++index) {
        int y = 178 + index * 34;
        char timeText[32];
        setfillcolor(theme.muted);
        solidcircle(330, y + 8, 3);
        snprintf(timeText, sizeof(timeText), "%s-%s", schedules[day].start_time, schedules[day].end_time);
        snprintf(line, sizeof(line), "%s  %s", schedules[day].title, timeText);
        PageScaffold::drawTextColor(line, 344, y, 13, theme.text);
        PageScaffold::drawTextColor("×", 590, y, 12, theme.hint);
    }
    for (day = 0; day < noteCount && index < 9; ++day) {
        if (strncmp(notes[day].created_at, selectedDate, 10) == 0) {
            int y = 178 + index * 34;
            setfillcolor(theme.muted);
            solidcircle(330, y + 8, 3);
            snprintf(line, sizeof(line), "随笔 %s", notes[day].title);
            PageScaffold::drawTextColor(line, 344, y, 13, theme.text);
            ++index;
        }
    }
    PageScaffold::drawButton(318, 488, 80, 28, "+ 待办", false);
    PageScaffold::drawButton(406, 488, 86, 28, "当天随笔", false);
    snprintf(line, sizeof(line), "%d / %d", taskCount + scheduleCount, taskCount + scheduleCount);
    PageScaffold::drawTextColor(line, 570, 494, 12, theme.hint);
    PageScaffold::drawDashedBox(668, 66, 596, 560, "自选背景图");

    {
        ExMessage msg;
        while (peekmessage(&msg, EX_MOUSE)) {
            if (msg.message != WM_LBUTTONDOWN) {
                continue;
            }
            if (handleNavClick(msg.x, msg.y)) {
                return;
            }
            if (msg.x >= 600 && msg.x <= 624 && msg.y >= 74 && msg.y <= 102) {
                changeView(createPage(PageId::Home));
                return;
            }
            if (msg.y >= 74 && msg.y <= 102) {
                if (msg.x >= 360 && msg.x <= 438) {
                    char text[APP_DATE_SIZE];
                    FormField field;
                    snprintf(text, sizeof(text), "%s", selectedDate);
                    field.label = "日期";
                    field.value = text;
                    field.value_size = sizeof(text);
                    field.multiline = false;
                    if (PageScaffold::showForm("跳转日期", "输入年、月、日，共八位数字",
                                                 "点击确定 · 点击取消", &field, 1, "确定")) {
                        if (gr_is_valid_date(text)) {
                            snprintf(selectedDate, sizeof(selectedDate), "%s", text);
                            year = atoi(selectedDate);
                            month = (selectedDate[5] - '0') * 10 + (selectedDate[6] - '0');
                        } else {
                            PageScaffold::showMessage("日期格式错误。");
                        }
                    }
                    return;
                }
                if (msg.x >= 446 && msg.x <= 502) {
                    clock_today(selectedDate, sizeof(selectedDate));
                    year = atoi(selectedDate);
                    month = (selectedDate[5] - '0') * 10 + (selectedDate[6] - '0');
                    return;
                }
                if (msg.x >= 510 && msg.x <= 580) {
                    showScheduleForm(&appStore, selectedDate, 0);
                    return;
                }
            }
            if (msg.x >= 44 && msg.x <= 70 && msg.y >= 128 && msg.y <= 154) {
                snprintf(dateText, APP_DATE_SIZE, "%04d-%02d-01", year, month);
                clock_add_months(dateText, -1, dateText, sizeof(dateText));
                year = atoi(dateText);
                month = (dateText[5] - '0') * 10 + (dateText[6] - '0');
                return;
            }
            if (msg.x >= 218 && msg.x <= 244 && msg.y >= 128 && msg.y <= 154) {
                snprintf(dateText, APP_DATE_SIZE, "%04d-%02d-01", year, month);
                clock_add_months(dateText, 1, dateText, sizeof(dateText));
                year = atoi(dateText);
                month = (dateText[5] - '0') * 10 + (dateText[6] - '0');
                return;
            }
            if (msg.x >= 32 && msg.x <= 292 && msg.y >= 186 && msg.y <= 474) {
                col = (msg.x - 40) / 34;
                row = (msg.y - 190) / 38;
                if (col >= 0 && col < 7 && row >= 0 && row < 6) {
                    day = row * 7 + col - firstWeekday + 1;
                    if (day >= 1 && day <= days) {
                        snprintf(selectedDate, APP_DATE_SIZE, "%04d-%02d-%02d", year, month, day);
                    }
                }
                return;
            }
            if (msg.x >= 318 && msg.x <= 394 && msg.y >= 488 && msg.y <= 516) {
                changeView(createPage(PageId::Todo));
                return;
            }
            if (msg.x >= 406 && msg.x <= 492 && msg.y >= 488 && msg.y <= 516) {
                changeView(createPage(PageId::Notes));
                return;
            }
            if (msg.x >= 530 && msg.x <= 606 && msg.y >= 122 && msg.y <= 148) {
                changeView(createPage(PageId::Report));
                return;
            }
            if (msg.y >= 178 && msg.y <= 450 && msg.x >= 318 && msg.x <= 610) {
                index = (msg.y - 178) / 34;
                if (index >= 0 && index < taskCount + scheduleCount) {
                    if (index >= taskCount) {
                        int si = index - taskCount;
                        if (si < scheduleCount) {
                            if (msg.x >= 560) {
                                if (PageScaffold::confirm("确定删除这个日程吗？")) {
                                    char error[256];
                                    if (!todo_remove_schedule(&appStore, schedules[si].id, error, sizeof(error))) {
                                        PageScaffold::showMessage(error);
                                    }
                                }
                            } else {
                                showScheduleForm(&appStore, selectedDate, schedules[si].id);
                            }
                        }
                    }
                    return;
                }
            }
        }
    }
}
