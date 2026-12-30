// 日报（对应原型 P6）。
#include <direct.h>
#include <easyx.h>
#include <stdio.h>
#include <string.h>

#include "ResultPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/domain/GameRules.h"
#include "../../controller/flow/NoteFlow.h"
#include "../../controller/flow/ReportFlow.h"
#include "../../controller/flow/TodoFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

ResultPage::ResultPage() : AppPage(PageId::Report) {
    clock_today(selectedDate, sizeof(selectedDate));
}

void ResultPage::init() {
    PageScaffold::applyBackground();
}

void ResultPage::draw(long long dlt) {
    DailyReport report;
    DailyReview review;
    Task completed[10];
    Schedule schedules[10];
    Note notes[10];
    char line[300];
    char error[256];
    int completedCount;
    int scheduleCount;
    int noteCount;
    int notesToday = 0;
    int i;
    char today[APP_DATE_SIZE];
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    clock_today(today, sizeof(today));
    PageScaffold::drawPanel(16, 66, 640, 560);
    PageScaffold::drawPanelTitle("日报", 32, 80);
    PageScaffold::drawButton(150, 74, 26, 28, "<", false);
    PageScaffold::drawTextColor(selectedDate, 184, 82, 15, theme.header);
    PageScaffold::drawButton(290, 74, 26, 28, ">", false);
    PageScaffold::drawButton(324, 74, 54, 28, "今天", false);
    PageScaffold::drawButton(386, 74, 54, 28, "保存", false);
    PageScaffold::drawButton(448, 74, 54, 28, "导出", false);
    PageScaffold::drawButton(600, 74, 24, 28, "×", false);

    report_build_daily_report(&appStore, selectedDate, &report);
    report_get_review(&appStore, selectedDate, &review);
    PageScaffold::drawPanel(32, 118, 292, 420);
    PageScaffold::drawTextColor("时间分布", 46, 128, 13, theme.hint);
    snprintf(line, sizeof(line), "%d 分", report.total_minutes);
    PageScaffold::drawRing(100, 210, 38, line, "总投入", 7);
    for (i = 0; i < 4; ++i) {
        int y = 152 + i * 28;
        setfillcolor(theme.muted);
        solidcircle(154, y + 8, 3);
        PageScaffold::drawTextColor(PageScaffold::categoryName(i), 166, y, 12, theme.hint);
        snprintf(line, sizeof(line), "%d 分", report.category_minutes[i]);
        PageScaffold::drawTextColor(line, 250, y, 12, theme.text);
    }
    PageScaffold::drawButton(46, 292, 108, 28, "时间明细 >", false);
    PageScaffold::drawButton(166, 292, 108, 28, "七日专注", false);
    PageScaffold::drawText("当日足迹", 46, 338, 16);
    scheduleCount = todo_get_schedules(&appStore, selectedDate, schedules, 10);
    noteCount = note_get_notes(&appStore, notes, 10);
    for (i = 0; i < noteCount; ++i) {
        if (strncmp(notes[i].created_at, selectedDate, 10) == 0) {
            ++notesToday;
        }
    }
    if (scheduleCount == 0 && notesToday == 0) {
        PageScaffold::drawTextColor("这一天还没有记录", 46, 370, 13, theme.hint);
    } else {
        int y = 370;
        for (i = 0; i < scheduleCount && i < 3; ++i) {
            snprintf(line, sizeof(line), "日程 · %s", schedules[i].title);
            PageScaffold::drawTextColor(line, 46, y, 13, theme.hint);
            y += 22;
        }
        for (i = 0; i < noteCount && i < 2; ++i) {
            if (strncmp(notes[i].created_at, selectedDate, 10) == 0) {
                snprintf(line, sizeof(line), "随笔 · %s", notes[i].title);
                PageScaffold::drawTextColor(line, 46, y, 13, theme.hint);
                y += 22;
            }
        }
    }
    snprintf(line, sizeof(line), "共 %d 条", scheduleCount + notesToday);
    PageScaffold::drawTextColor(line, 46, 512, 12, theme.hint);

    PageScaffold::drawPanel(336, 118, 288, 420);
    PageScaffold::drawText("今日回顾", 350, 128, 16);
    completedCount = gr_completed_tasks_on_date(&appStore.data, selectedDate, completed, 10);
    snprintf(line, sizeof(line), "%d 完成待办", completedCount);
    PageScaffold::drawTextColor(line, 350, 164, 13, theme.hint);
    snprintf(line, sizeof(line), "%d 专注轮数", report.focus_rounds);
    PageScaffold::drawTextColor(line, 482, 164, 13, theme.hint);
    snprintf(line, sizeof(line), "%d 新增随笔", notesToday);
    PageScaffold::drawTextColor(line, 350, 190, 13, theme.hint);
    snprintf(line, sizeof(line), "%d 日程", scheduleCount);
    PageScaffold::drawTextColor(line, 482, 190, 13, theme.hint);

    PageScaffold::drawText("今天的心情", 350, 232, 16);
    {
        static const char* moods[4] = {"平静", "明亮", "有点累", "暖洋洋"};
        for (i = 0; i < 4; ++i) {
            PageScaffold::drawButton(350 + (i % 2) * 138, 262 + (i / 2) * 34, 128, 28, moods[i],
                                     strcmp(review.mood, moods[i]) == 0);
        }
    }
    PageScaffold::drawText("今日一句", 350, 350, 16);
    PageScaffold::drawButton(430, 344, 80, 28, "写一句", false);
    PageScaffold::drawTextColor(review.line[0] != '\0' ? review.line : "写下一句今天想记住的话。",
                                350, 384, 13, theme.hint);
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
                if (msg.x >= 150 && msg.x <= 176) {
                    clock_add_days(selectedDate, -1, selectedDate, sizeof(selectedDate));
                    return;
                }
                if (msg.x >= 290 && msg.x <= 316) {
                    clock_add_days(selectedDate, 1, selectedDate, sizeof(selectedDate));
                    return;
                }
                if (msg.x >= 324 && msg.x <= 378) {
                    clock_today(selectedDate, sizeof(selectedDate));
                    return;
                }
                if (msg.x >= 386 && msg.x <= 440) {
                    char mood[APP_TITLE_SIZE];
                    char lineText[APP_NOTE_TEXT_SIZE];
                    FormField fields[2];
                    snprintf(mood, sizeof(mood), "%s", review.mood);
                    snprintf(lineText, sizeof(lineText), "%s", review.line);
                    fields[0].label = "今天的心情";
                    fields[0].value = mood;
                    fields[0].value_size = sizeof(mood);
                    fields[0].multiline = false;
                    fields[1].label = "今日一句";
                    fields[1].value = lineText;
                    fields[1].value_size = sizeof(lineText);
                    fields[1].multiline = true;
                    if (PageScaffold::showForm("日报回顾", "记录今天的心情和想留下的话",
                                                 "点击保存 · 点击取消",
                                                 fields, 2, "保存")) {
                        error[0] = '\0';
                        if (!report_save_review(&appStore, selectedDate, mood, lineText, error, sizeof(error))) {
                            PageScaffold::showMessage(error);
                        }
                    }
                    return;
                }
                if (msg.x >= 448 && msg.x <= 502) {
                    char path[APP_PATH_SIZE];
                    _mkdir("reports");
                    snprintf(path, sizeof(path), "reports/report_%s.txt", selectedDate);
                    error[0] = '\0';
                    if (report_export(&appStore, selectedDate, path, error, sizeof(error))) {
                        PageScaffold::showMessage("日报已导出到 reports 目录。");
                    } else {
                        PageScaffold::showMessage(error);
                    }
                    return;
                }
            }
            if (msg.x >= 184 && msg.x <= 290 && msg.y >= 74 && msg.y <= 106) {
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
                    } else {
                        PageScaffold::showMessage("日期格式错误。");
                    }
                }
                return;
            }
            if (msg.x >= 46 && msg.x <= 154 && msg.y >= 292 && msg.y <= 320) {
                changeView(createPage(PageId::TimeDetail));
                return;
            }
            if (msg.x >= 166 && msg.x <= 274 && msg.y >= 292 && msg.y <= 320) {
                changeView(createPage(PageId::SevenDay));
                return;
            }
            if (msg.x >= 350 && msg.x <= 616 && msg.y >= 262 && msg.y <= 326) {
                static const char* moods[4] = {"平静", "明亮", "有点累", "暖洋洋"};
                int col = msg.x >= 488 ? 1 : 0;
                int row = msg.y >= 296 ? 1 : 0;
                int index = row * 2 + col;
                if (index >= 0 && index < 4) {
                    error[0] = '\0';
                    if (!report_save_review(&appStore, selectedDate, moods[index], review.line, error, sizeof(error))) {
                        PageScaffold::showMessage(error);
                    }
                }
                return;
            }
            if (msg.x >= 430 && msg.x <= 510 && msg.y >= 344 && msg.y <= 372) {
                char lineText[APP_NOTE_TEXT_SIZE];
                FormField field;
                snprintf(lineText, sizeof(lineText), "%s", review.line);
                field.label = "内容";
                field.value = lineText;
                field.value_size = sizeof(lineText);
                field.multiline = true;
                if (PageScaffold::showForm("今日一句", "留下一句今天想记住的话",
                                             "点击保存 · 点击取消", &field, 1, "保存")) {
                    error[0] = '\0';
                    if (!report_save_review(&appStore, selectedDate, review.mood, lineText, error, sizeof(error))) {
                        PageScaffold::showMessage(error);
                    }
                }
                return;
            }
        }
    }
}
