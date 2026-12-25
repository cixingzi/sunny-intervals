// 时间辅助函数（C 风格）；函数说明见 Clock.h。
#include "Clock.h"

#include <string.h>

/**
 * 功能: 取当前本地日期，写成 YYYY-MM-DD。
 * 参数: out 输出缓冲区；out_size 缓冲区大小
 * 返回值: void
 */
void clock_today(char* out, int out_size) {
    if (out != NULL && out_size > 0) {
        out[0] = '\0';
    }
}

/**
 * 功能: 取当前本地日期时间，写成 YYYY-MM-DD HH:MM。
 * 参数: out 输出缓冲区；out_size 缓冲区大小
 * 返回值: void
 */
void clock_now_text(char* out, int out_size) {
    if (out != NULL && out_size > 0) {
        out[0] = '\0';
    }
}

/**
 * 功能: 返回当前系统毫秒时间戳，用于专注计时。
 * 参数: 无
 * 返回值: 毫秒时间戳
 */
long long clock_now_ms(void) {
    return 0;
}

/**
 * 功能:
 *   1. 校验 date 是否是合法日期。
 *   2. 解析年、月、日并写入输出参数。
 * 参数: date 日期字符串；year/month/day 输出年月日
 * 返回值: 成功 true，失败 false
 */
bool clock_date_parts(const char* date, int* year, int* month, int* day) {
    (void)date;
    (void)year;
    (void)month;
    (void)day;
    return false;
}

/**
 * 功能:
 *   1. 检查月份在 1~12。
 *   2. 2 月按闰年判断，其他月份返回固定天数。
 * 参数: year 年份；month 月份
 * 返回值: 当月天数；月份非法返回 0
 */
int clock_days_in_month(int year, int month) {
    (void)year;
    (void)month;
    return 0;
}

/**
 * 功能: 把年月日格式化为 YYYY-MM-DD。
 * 参数: year/month/day 年月日；out 输出缓冲区；out_size 缓冲区大小
 * 返回值: void
 */
void clock_format_date(int year, int month, int day, char* out, int out_size) {
    (void)year;
    (void)month;
    (void)day;
    if (out != NULL && out_size > 0) {
        out[0] = '\0';
    }
}

/**
 * 功能:
 *   1. 解析 date。
 *   2. 转成时间戳后加 days 天。
 *   3. 再格式化回 YYYY-MM-DD 写入 out。
 * 参数: date 原日期；days 偏移天数；out 输出日期；out_size 缓冲区大小
 * 返回值: 成功 true，失败 false
 */
bool clock_add_days(const char* date, int days, char* out, int out_size) {
    (void)date;
    (void)days;
    if (out != NULL && out_size > 0) {
        out[0] = '\0';
    }
    return false;
}

/**
 * 功能:
 *   1. 解析 date，计算目标年月。
 *   2. 如果原日超过目标月天数，钳制到当月最后一天。
 *   3. 格式化回 YYYY-MM-DD。
 * 参数: date 原日期；months 偏移月数；out 输出日期；out_size 缓冲区大小
 * 返回值: 成功 true，失败 false
 */
bool clock_add_months(const char* date, int months, char* out, int out_size) {
    (void)date;
    (void)months;
    if (out != NULL && out_size > 0) {
        out[0] = '\0';
    }
    return false;
}

/**
 * 功能: 计算日期是星期几。
 * 参数: date 日期 YYYY-MM-DD
 * 返回值: 0=周日，1=周一，...，6=周六；非法日期返回 -1
 */
int clock_weekday(const char* date) {
    (void)date;
    return -1;
}
