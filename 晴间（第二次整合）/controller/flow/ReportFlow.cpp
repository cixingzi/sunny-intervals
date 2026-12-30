// 日报流程实现（C 风格）；函数说明见 ReportFlow.h。
#include "ReportFlow.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "../domain/GameRules.h"

static void report_set_error(char* error, int error_size, const char* message) {
    if (error != NULL && error_size > 0) {
        snprintf(error, (size_t)error_size, "%s", message);
    }
}

static void append_text(char* out, int out_size, const char* text) {
    size_t len;
    if (out == NULL || out_size <= 0 || text == NULL) {
        return;
    }
    len = strlen(out);
    if (len < (size_t)out_size - 1) {
        snprintf(out + len, (size_t)out_size - len, "%s", text);
    }
}

static void append_format(char* out, int out_size, const char* format, ...) {
    char buffer[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    append_text(out, out_size, buffer);
}

bool report_build_daily_report(AppStore* store, const char* date, DailyReport* out) {
    if (store == NULL || out == NULL || !gr_is_valid_date(date)) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->date, APP_DATE_SIZE, "%s", date);
    gr_category_minutes_on_date(&store->data, date, out->category_minutes);
    out->total_minutes = out->category_minutes[0] + out->category_minutes[1] +
                         out->category_minutes[2] + out->category_minutes[3];
    out->focus_rounds = gr_focus_rounds_on_date(&store->data, date);
    report_get_review(store, date, &out->review);
    return true;
}

int report_get_focus_trend(AppStore* store, const char* today,
                           char out_dates[][APP_DATE_SIZE], int* out_minutes, int max_days) {
    if (store == NULL) {
        return 0;
    }
    return gr_recent_seven_days_focus(&store->data, today, out_dates, out_minutes, max_days);
}

bool report_get_review(AppStore* store, const char* date, DailyReview* out) {
    int i;
    if (store == NULL || out == NULL || date == NULL) {
        return false;
    }
    review_reset(out);
    snprintf(out->date, APP_DATE_SIZE, "%s", date);
    for (i = 0; i < store->data.review_count; ++i) {
        if (strcmp(store->data.reviews[i].date, date) == 0) {
            *out = store->data.reviews[i];
            return true;
        }
    }
    return gr_is_valid_date(date);
}

bool report_save_review(AppStore* store, const char* date, const char* mood, const char* line,
                        char* error, int error_size) {
    int i;
    DailyReview backup;
    bool found = false;
    if (store == NULL || date == NULL || !gr_is_valid_date(date)) {
        report_set_error(error, error_size, "日期格式应为 YYYY-MM-DD");
        return false;
    }
    for (i = 0; i < store->data.review_count; ++i) {
        if (strcmp(store->data.reviews[i].date, date) == 0) {
            found = true;
            backup = store->data.reviews[i];
            break;
        }
    }
    if (!found) {
        if (store->data.review_count >= APP_MAX_REVIEWS) {
            report_set_error(error, error_size, "回顾记录数量已达上限");
            return false;
        }
        i = store->data.review_count;
        review_reset(&store->data.reviews[i]);
        snprintf(store->data.reviews[i].date, APP_DATE_SIZE, "%s", date);
        ++store->data.review_count;
    }
    snprintf(store->data.reviews[i].mood, APP_TITLE_SIZE, "%s", mood != NULL ? mood : "");
    snprintf(store->data.reviews[i].line, APP_NOTE_TEXT_SIZE, "%s", line != NULL ? line : "");
    if (!store_save(store, error, error_size)) {
        if (found) {
            store->data.reviews[i] = backup;
        } else {
            --store->data.review_count;
        }
        return false;
    }
    return true;
}

bool report_build_text(AppStore* store, const char* date, char* out, int out_size) {
    static const char* category_names[4] = {"未分类", "学习", "工作", "生活"};
    DailyReport report;
    DailyReview review;
    int i;
    int c;
    if (store == NULL || out == NULL || out_size <= 0 || !gr_is_valid_date(date)) {
        return false;
    }
    if (!report_build_daily_report(store, date, &report)) {
        return false;
    }
    out[0] = '\0';
    append_format(out, out_size, "【%s 日报】\n", date);
    append_format(out, out_size, "总投入：%d 分钟\n", report.total_minutes);
    for (c = 0; c < 4; ++c) {
        append_format(out, out_size, "%s：%d 分钟（%.1f%%）\n", category_names[c],
                      report.category_minutes[c],
                      gr_ratio(report.category_minutes[c], report.total_minutes) * 100.0);
    }
    append_text(out, out_size, "完成事项：\n");
    {
        int found = 0;
        for (i = 0; i < store->data.task_count; ++i) {
            const Task* task = &store->data.tasks[i];
            if (task->completed && strcmp(task->complete_date, date) == 0) {
                append_format(out, out_size, "- %s\n", task->title);
                ++found;
            }
        }
        if (!found) {
            append_text(out, out_size, "（无）\n");
        }
    }
    append_format(out, out_size, "专注轮数：%d\n", report.focus_rounds);
    append_text(out, out_size, "日程：\n");
    {
        int found = 0;
        for (i = 0; i < store->data.schedule_count; ++i) {
            const Schedule* schedule = &store->data.schedules[i];
            if (strcmp(schedule->date, date) == 0) {
                append_format(out, out_size, "- %s\n", schedule->title);
                ++found;
            }
        }
        if (!found) {
            append_text(out, out_size, "（无）\n");
        }
    }
    report_get_review(store, date, &review);
    append_format(out, out_size, "心情：%s\n", review.mood);
    append_format(out, out_size, "今日一句：%s\n", review.line);
    return true;
}

bool report_export(AppStore* store, const char* date, const char* output_path,
                   char* error, int error_size) {
    char text[8192];
    FILE* file;
    if (store == NULL || output_path == NULL) {
        report_set_error(error, error_size, "导出参数为空");
        return false;
    }
    if (!report_build_text(store, date, text, sizeof(text))) {
        report_set_error(error, error_size, "日报生成失败");
        return false;
    }
    file = fopen(output_path, "wb");
    if (file == NULL) {
        report_set_error(error, error_size, "无法写入日报文件");
        return false;
    }
    if (fwrite(text, 1, strlen(text), file) != strlen(text)) {
        fclose(file);
        report_set_error(error, error_size, "日报写入失败");
        return false;
    }
    fclose(file);
    return true;
}
