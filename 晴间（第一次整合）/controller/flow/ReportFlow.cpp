#include "ReportFlow.h"
#include <string.h>
#include <stdio.h>

/**
 * 功能：
 * 1. 检查 store, out, 并校验 date。
 * 2. 清空 out, 写入 date。
 * 3. 调用 gr_category_minutes_on_date 填分类分钟数。
 * 4. 计算总分钟数、专注轮数，并读取当天回顾。
 * 参数：store 存储对象；date 日报日期；out 日报快照输出
 * 返回值：成功 true，日期或参数非法 false
 */
bool report_build_daily_report(AppStore* store, const char* date, DailyReport* out)
{
    if (store == NULL || date == NULL || out == NULL)
        return false;
    if (!is_valid_date(date))
        return false;

    memset(out, 0, sizeof(DailyReport));
    strncpy(out->date, date, APP_DATE_SIZE - 1);
    out->date[APP_DATE_SIZE - 1] = '\0';

    if (!gr_category_minutes_on_date(store, date, out))
        return false;

    // 在这里补充：汇总总分钟、统计轮数，按你结构体成员写
    // out->total = ...;

    return true;
}

/**
 * 功能：调用 gr_recent_seven_days_focus 生成最近七天专注趋势。
 * 参数：store 存储对象；today 最后一天；out_dates 输出日期；out_minutes 输出分钟；max_days 最多天数
 * 返回值：实际生成天数
 */
int report_get_focus_trend(AppStore* store, const char* today,
    char out_dates[][APP_DATE_SIZE], int* out_minutes, int max_days)
{
    if (store == NULL || today == NULL || out_dates == NULL || out_minutes == NULL || max_days <= 0)
        return 0;

    return gr_recent_seven_days_focus(store, today, out_dates, out_minutes, max_days);
}

/**
 * 功能：
 * 1. 检查参数并初始化 out 为空回顾。
 * 2. 在 reviews 中按 date 查找，找到则复制到 out。
 * 3. 没找到但 date 合法时仍返回 true（空回顾）。
 * 参数：store 存储对象；date 日期；out 回顾输出
 * 返回值：日期合法或找到记录 true，否则 false
 */
bool report_get_review(AppStore* store, const char* date, DailyReview* out)
{
    if (store == NULL || date == NULL || out == NULL)
        return false;
    if (!is_valid_date(date))
        return false;

    memset(out, 0, sizeof(DailyReview));
    store_find_review(store, date, out);

    return true;
}

/**
 * 功能：
 * 1. 校验 date；非法写入错误并返回 false。
 * 2. 按 date 查找回顾，存在则记住原值，不存在则追加。
 * 3. 写入 mood 和 line。
 * 4. 调用 store_save；失败恢复原记录或回滚 count。
 * 参数：store 存储对象；date 日期；mood 心情；line 今日一句；error/error_size 错误信息
 * 返回值：成功 true，失败 false
 */
bool report_save_review(AppStore* store, const char* date, const char* mood, const char* line,
    char* error, int error_size)
{
    if (store == NULL || date == NULL || mood == NULL || line == NULL
        || error == NULL || error_size <= 0)
    {
        snprintf(error, error_size, "参数为空");
        return false;
    }
    if (!is_valid_date(date))
    {
        snprintf(error, error_size, "日期格式非法");
        return false;
    }

    DailyReview old_rev;
    memset(&old_rev, 0, sizeof(old_rev));
    bool has_old = store_find_review(store, date, &old_rev);

    if (!store_save(store, date, mood, line))
    {
        if (has_old)
        {
            store_save(store, date, old_rev.mood, old_rev.line);
        }
        snprintf(error, error_size, "存储写入失败");
        return false;
    }
    return true;
}

/**
 * 功能：
 * 1. 调用 report_build_daily_report 生成日报。
 * 2. 拼接标题、总分钟、四个分类及占比。
 * 3. 拼接完成事项、专注轮数、日程、心情和今日一句。
 * 参数：store 存储对象；date 日期；out 文本缓冲区；out_size 缓冲区大小
 * 返回值：成功 true，失败 false
 */
bool report_build_text(AppStore* store, const char* date, char* out, int out_size)
{
    if (store == NULL || date == NULL || out == NULL || out_size <= 0)
        return false;

    DailyReport dr;
    memset(&dr, 0, sizeof(dr));
    if (!report_build_daily_report(store, date, &dr))
        return false;

    DailyReview rev;
    memset(&rev, 0, sizeof(rev));
    report_get_review(store, date, &rev);

    int used = 0;
    used += snprintf(out + used, out_size - used, "==== %s 日报 ====\n", date);
    used += snprintf(out + used, out_size - used, "总专注时长：%d 分钟\n", dr.total);
    // 在这里按你结构体实际成员继续拼接各个分类、占比、轮数、心情等
    // used += snprintf(out + used, out_size - used, "xxx：%d\n", dr.xxx);

    if (used >= out_size)
        return false;
    return true;
}

/**
 * 功能：
 * 1. 调用 report_build_text 生成日报文本。
 * 2. 用 fopen 打开 output_path 并以二进制写入。
 * 3. 写失败或打不开文件时把原因写入 error。
 * 参数：store 存储对象；date 日期；output_path 导出路径；error/error_size 错误信息
 * 返回值：成功 true，失败 false
 */
bool report_export(AppStore* store, const char* date, const char* output_path,
    char* error, int error_size)
{
    if (store == NULL || date == NULL || output_path == NULL
        || error == NULL || error_size <= 0)
    {
        snprintf(error, error_size, "参数非法");
        return false;
    }

    char buf[2048];
    memset(buf, 0, sizeof(buf));
    if (!report_build_text(store, date, buf, sizeof(buf)))
    {
        snprintf(error, error_size, "生成日报文本失败");
        return false;
    }

    FILE* fp = fopen(output_path, "wb");
    if (fp == NULL)
    {
        snprintf(error, error_size, "打开文件失败");
        return false;
    }
    fputs(buf, fp);
    fclose(fp);
    return true;
}

