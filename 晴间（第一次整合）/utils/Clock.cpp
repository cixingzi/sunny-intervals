// 时间辅助函数（C 风格）；函数说明见 Clock.h。
#include "Clock.h"

#include<windows.h>
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include <string.h>

/**
 * 功能: 取当前本地日期，写成 YYYY-MM-DD。
 * 参数: out 输出缓冲区；out_size 缓冲区大小
 * 返回值: void
 */
void clock_today(char* out, int out_size) {
    if (out != NULL && out_size > 0) {
        out[0] = '\0';
        //获取本地日期
        time_t now = time(NULL);
        struct tm local_time;
        localtime_s(&local_time, &now);
        //记入缓冲区
        strftime(out, out_size, "%Y-%m-%d", &local_time);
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
        //获取本地日期
        time_t now = time(NULL);
        struct tm local_time;
        localtime_s(&local_time, &now);
        //记入缓冲区
        strftime(out, out_size, "%Y-%m-%d %H:%M", &local_time);
    }
}

/**
 * 功能: 返回当前系统毫秒时间戳，用于专注计时。
 * 参数: 无
 * 返回值: 毫秒时间戳
 */
long long clock_now_ms(void) {
    return (long long)GetTickCount64();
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

    //记入除2月外的天数，使用数组索引搜索对应月份天数
    int d[13] = { 0,31,0,31,30,31,30,31,31,30,31,30,31 };
    //创建临时变量ty,tm,td代表temp_year, temp_month, temp_day
    int ty = 0, tm = 0, td = 0;
    sscanf(date, "%04d-%02d-%02d", &ty, &tm, &td);

    //判断year, month合法性
    if (ty >= 1 && ty <= 9999 && tm >= 1 && tm <= 12) {
        //判断year是否为闰年
        if (tm == 2) {
            if ((ty % 4 == 0 && ty % 100) || ty % 400 == 0) {
                d[2] = 29;
            }
            else {
                d[2] = 28;
            }
        }
        //判断day合法性
        if (td >= 1 && td <= d[tm]) {
            //year,month,day同时合法时写入输出参数，并返回true
            *year = ty;
            *month = tm;
            *day = td;
            return true;
        }
    }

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

    //检查月份合法性
    if (month >= 1 && month <= 12) {
        int day = 0;
        //switch-case针对月份计入正确天数
        switch (month) {
        case 4:
        case 6:
        case 9:
        case 11:
            day = 30;
            break;
        case 2:
            //计算year是否为闰年年份
            if ((year % 4 == 0 && year % 100) || year % 400 == 0) {
                day = 29;
            }
            else {
                day = 28;
            }
            break;
        //代表1,3,5,7,8,10,12月份
        default:
            day = 31;
        }
        return day;
    }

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
        snprintf(out, out_size, "%04d-%02d-%02d", year, month, day);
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
        //创建临时变量
        int ty = 0, tm = 0, td = 0;
        clock_date_parts(date, &ty, &tm, &td);
        struct tm local_time {};
        local_time.tm_year = ty - 1900;
        local_time.tm_mon = tm - 1;
        local_time.tm_mday = td;
        time_t sec = mktime(&local_time);
        sec += (long long)days * 86400;
        localtime_s(&local_time, &sec);
        strftime(out, out_size, "%Y-%m-%d", &local_time);
        return true;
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
