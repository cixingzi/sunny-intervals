// 时间明细（对应原型 P4）。
#include <easyx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "TimeDetailPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/domain/GameRules.h"
#include "../../controller/flow/TimeFlow.h"
#include "../../controller/flow/TodoFlow.h"
#include "../../global/AppDraft.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

static void showManualForm(AppStore* store, const TimeRecord* edit, const TimeDraft* draft, const char* defaultDate) {
    TimeRecord record;
    char startText[APP_TIME_SIZE];
    char endText[APP_TIME_SIZE];
    char categoryText[8];
    char error[256];
    bool editing = edit != NULL;
    FormField fields[6];

    time_record_reset(&record);
    if (editing) {
        record = *edit;
    } else {
        record.kind = TIME_ENTRY_MANUAL;
        snprintf(record.date, APP_DATE_SIZE, "%s", defaultDate);
        record.category = CATEGORY_STUDY;
        if (draft != NULL) {
            snprintf(record.date, APP_DATE_SIZE, "%s", draft->date);
            record.category = draft->category;
            record.task_id = draft->task_id;
            snprintf(record.note, APP_NOTE_TEXT_SIZE, "%s", draft->title);
            snprintf(record.deadline, APP_DATETIME_SIZE, "%s", draft->deadline);
        }
    }
    if (editing) {
        gr_minutes_to_time(record.start_minute, startText, sizeof(startText));
        gr_minutes_to_time(record.end_minute, endText, sizeof(endText));
    } else {
        snprintf(startText, sizeof(startText), "%s", "09:00");
        snprintf(endText, sizeof(endText), "%s", "09:30");
    }
    snprintf(categoryText, sizeof(categoryText), "%d", (int)record.category);
    fields[0].label = "事件名称";
    fields[0].value = record.note;
    fields[0].value_size = sizeof(record.note);
    fields[0].multiline = false;
    fields[1].label = "日期 · 年-月-日（YYYY-MM-DD）";
    fields[1].value = record.date;
    fields[1].value_size = sizeof(record.date);
    fields[1].multiline = false;
    fields[2].label = "开始时间 · HH:MM";
    fields[2].value = startText;
    fields[2].value_size = sizeof(startText);
    fields[2].multiline = false;
    fields[3].label = "结束时间 · HH:MM";
    fields[3].value = endText;
    fields[3].value_size = sizeof(endText);
    fields[3].multiline = false;
    fields[4].label = "事件分类（0未分类 1学习 2工作 3生活）";
    fields[4].value = categoryText;
    fields[4].value_size = sizeof(categoryText);
    fields[4].multiline = false;
    fields[5].label = "重要事件截止时间 · 留空关闭";
    fields[5].value = record.deadline;
    fields[5].value_size = sizeof(record.deadline);
    fields[5].multiline = false;
    if (!PageScaffold::showForm("时间标注", "记录实际时间，可关联已有事件",
                                 "点击保存 · 点击取消",
                                 fields, 6, "保存")) {
        return;
    }
    record.start_minute = gr_time_to_minutes(startText);
    record.end_minute = gr_time_to_minutes(endText);
    record.category = (Category)atoi(categoryText);
    if (record.category < CATEGORY_UNCATEGORIZED || record.category > CATEGORY_LIFE) {
        record.category = CATEGORY_UNCATEGORIZED;
    }
    error[0] = '\0';
    if (editing) {
        if (!time_edit_manual_record(store, &record, error, sizeof(error))) {
            PageScaffold::showMessage(error);
        }
    } else {
        if (!time_add_manual_record(store, record, error, sizeof(error))) {
            PageScaffold::showMessage(error);
        }
    }
}

TimeDetailPage::TimeDetailPage() : AppPage(PageId::TimeDetail), draftPending(false) {
    clock_today(selectedDate, sizeof(selectedDate));
}

void TimeDetailPage::init() {
    PageScaffold::applyBackground();
    draftPending = g_timeDraft.has_draft;
    if (draftPending && g_timeDraft.date[0] != '\0') {
        snprintf(selectedDate, sizeof(selectedDate), "%s", g_timeDraft.date);
    }
}

void TimeDetailPage::draw(long long dlt) {
    static const char* categoryNames[4] = {"未分类", "学习", "工作", "生活"};
    TimeRecord records[10];
    TimeRecord backup;
    TimeDraft draft;
    int count;
    int minutes[4];
    int total;
    int i;
    char now[APP_DATETIME_SIZE];
    char line[300];
    char timeText[APP_TIME_SIZE];
    char endText[APP_TIME_SIZE];
    char error[256];
    (void)dlt;

    if (draftPending) {
        draft = g_timeDraft;
        draftPending = false;
        time_draft_clear();
        showManualForm(&appStore, NULL, &draft, selectedDate);
    }

    PageScaffold::applyBackground();
    drawNavBar();
    clock_now_text(now, sizeof(now));
    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("时间明细", 32, 80);
    PageScaffold::drawButton(150, 74, 26, 28, "<", false);
    PageScaffold::drawTextColor(selectedDate, 184, 82, 15, theme.header);
    PageScaffold::drawButton(300, 74, 26, 28, ">", false);
    PageScaffold::drawButton(340, 74, 70, 28, "+ 补录", false);
    PageScaffold::drawButton(414, 74, 60, 28, "返回", false);
    PageScaffold::drawButton(484, 74, 24, 28, "×", false);

    time_get_category_minutes(&appStore, selectedDate, minutes);
    total = minutes[0] + minutes[1] + minutes[2] + minutes[3];
    PageScaffold::drawPanel(32, 118, 224, 160);
    PageScaffold::drawTextColor("时间分布", 46, 128, 13, theme.hint);
    snprintf(line, sizeof(line), "%d 分", total);
    PageScaffold::drawRing(144, 210, 44, line, "总投入", 8);

    PageScaffold::drawPanel(268, 118, 216, 160);
    PageScaffold::drawTextColor("分类明细", 282, 128, 13, theme.hint);
    for (i = 0; i < 4; ++i) {
        int y = 156 + i * 28;
        setfillcolor(theme.muted);
        solidcircle(286, y + 8, 3);
        PageScaffold::drawTextColor(categoryNames[i], 298, y, 12, theme.hint);
        snprintf(line, sizeof(line), "%d 分", minutes[i]);
        PageScaffold::drawTextColor(line, 390, y, 12, theme.text);
        snprintf(line, sizeof(line), "%.1f%%", gr_ratio(minutes[i], total) * 100.0);
        PageScaffold::drawTextColor(line, 438, y, 12, theme.muted);
    }

    PageScaffold::drawText("时间明细", 32, 296, 16);
    count = time_get_records(&appStore, selectedDate, records, 10);
    if (count == 0) {
        PageScaffold::drawTextColor("暂无记录，可以从补录开始。", 32, 330, 14, theme.hint);
    }
    for (i = 0; i < count && i < 8; ++i) {
        const TimeRecord* record = &records[i];
        int y = 330 + i * 32;
        setfillcolor(theme.muted);
        solidcircle(38, y + 8, 3);
        if (record->kind == TIME_ENTRY_MANUAL) {
            gr_minutes_to_time(record->start_minute, timeText, sizeof(timeText));
            gr_minutes_to_time(record->end_minute, endText, sizeof(endText));
            snprintf(line, sizeof(line), "%s", record->note[0] != '\0' ? record->note : "时间标注");
            PageScaffold::drawTextColor(line, 54, y, 15, theme.text);
            snprintf(line, sizeof(line), "手动 · %s-%s · %s", timeText, endText,
                     PageScaffold::categoryName(record->category));
            PageScaffold::drawTextColor(line, 54, y + 17, 11, theme.hint);
        } else {
            const Task* linked = record->task_id >= 0 ? todo_find_task(&appStore, record->task_id) : NULL;
            snprintf(line, sizeof(line), "%s", linked != NULL ? linked->title : "自由专注");
            PageScaffold::drawTextColor(line, 54, y, 15, theme.text);
            snprintf(line, sizeof(line), "专注 · %d 分钟 · %s", record->duration_minutes,
                     PageScaffold::categoryName(record->category));
            PageScaffold::drawTextColor(line, 54, y + 17, 11, theme.hint);
        }
        if (record->kind == TIME_ENTRY_MANUAL) {
            PageScaffold::drawTextColor("编辑", 386, y + 2, 12, theme.hint);
        }
        PageScaffold::drawTextColor("删除", 432, y + 2, 12, theme.hint);
    }
    snprintf(line, sizeof(line), "共 %d 条", count);
    PageScaffold::drawTextColor(line, 32, 594, 12, theme.hint);
    PageScaffold::drawDashedBox(528, 66, 736, 560, "自选背景图");

    {
        ExMessage msg;
        while (peekmessage(&msg, EX_MOUSE)) {
            if (msg.message != WM_LBUTTONDOWN) {
                continue;
            }
            if (handleNavClick(msg.x, msg.y)) {
                return;
            }
            if (msg.x >= 484 && msg.x <= 508 && msg.y >= 74 && msg.y <= 102) {
                changeView(createPage(PageId::Home));
                return;
            }
            if (msg.y >= 74 && msg.y <= 102) {
                if (msg.x >= 150 && msg.x <= 176) {
                    clock_add_days(selectedDate, -1, selectedDate, sizeof(selectedDate));
                    return;
                }
                if (msg.x >= 300 && msg.x <= 326) {
                    clock_add_days(selectedDate, 1, selectedDate, sizeof(selectedDate));
                    return;
                }
                if (msg.x >= 340 && msg.x <= 410) {
                    time_draft_clear();
                    snprintf(g_timeDraft.date, APP_DATE_SIZE, "%s", selectedDate);
                    changeView(createPage(PageId::EventPicker));
                    return;
                }
                if (msg.x >= 414 && msg.x <= 474) {
                    changeView(createPage(PageId::Report));
                    return;
                }
            }
            if (msg.x >= 184 && msg.x <= 292 && msg.y >= 74 && msg.y <= 106) {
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
            if (msg.y >= 330 && msg.y <= 586) {
                i = (msg.y - 330) / 32;
                if (i >= 0 && i < count && i < 8) {
                    if (msg.x >= 430) {
                        if (PageScaffold::confirm("确定删除这条时间记录吗？")) {
                            if (!time_remove_record(&appStore, records[i].id, error, sizeof(error))) {
                                PageScaffold::showMessage(error);
                            }
                        }
                    } else if (msg.x >= 380 && records[i].kind == TIME_ENTRY_MANUAL) {
                        backup = records[i];
                        showManualForm(&appStore, &backup, NULL, selectedDate);
                    }
                    return;
                }
            }
        }
    }
}
