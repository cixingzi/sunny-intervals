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

    //创建临时变量ty,tm,td代表temp_year, temp_month, temp_day
    int ty = 0, tm = 0, td = 0;
    if (sscanf(date, "%04d-%02d-%02d", &ty, &tm, &td) != 3) {
        return false;
    }

    //判断year, month合法性
    if (ty >= 1 && ty <= 9999 && tm >= 1 && tm <= 12) {
        //寻找当月最大天数
        int max_d=clock_days_in_month(ty, tm);
        //判断day合法性
        if (td >= 1 && td <= max_d) {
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

    //检查年份合法性
    if (year < 1 || year>9999) {
        return 0;
    }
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
        //获取当前时间的年月日
        if (clock_date_parts(date, &ty, &tm, &td) == false) {
            return false;
        }
        struct tm xc_local_time {};
        xc_local_time.tm_year = ty - 1900;
        xc_local_time.tm_mon = tm - 1;
        xc_local_time.tm_mday = td;
        //转为时间戳，进行偏移计算
        time_t sec = mktime(&xc_local_time);
        sec += (long long)days * 86400;
        if (localtime_s(&xc_local_time, &sec)!=0) {
            return false;
        }
        //偏移后转化成偏移后时间，并格式化
        strftime(out, out_size, "%Y-%m-%d", &xc_local_time);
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
        //解析date
        int xc_year = 0, xc_month = 0, xc_day = 0;
        if (clock_date_parts(date, &xc_year, &xc_month, &xc_day) == true) {
            //计算目标年月
                //1.把月份转为0基（0~11）
            xc_month += months - 1;
                //2.偏移后为负值，直到变正前，每次月份+12，年数-1
            while (xc_month < 0) {
                xc_month += 12;
                xc_year--;
            }
                //3.计算年份
            xc_year += (xc_month / 12);
                //4.计算月份（包含转回1基）
            xc_month %= 12;
            xc_month += 1;
            //寻找当月最大天数
            int max_d = clock_days_in_month(xc_year, xc_month);
            //防止过度偏移
            if (max_d == 0) {
                return false;
            }
            //如果原日超过目标月天数，钳制到当月最后一天
            if (xc_day > max_d && max_d) {
                xc_day = max_d;
            }
            clock_format_date(xc_year, xc_month, xc_day, out, out_size);
            return true;
        }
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
    int xc_y = 0, xc_m = 0, xc_d = 0;
    if (clock_date_parts(date, &xc_y, &xc_m, &xc_d) == true) {
        //1.如月份为1，2月，则转化为上一年的13，14月
        if (xc_m == 1 || xc_m == 2) {
            xc_m += 12;
            xc_y -= 1;
        }
        //2.计算w，对应结果
        //基姆拉尔森公式
        int w = (xc_d + 2 * xc_m + 3 * (xc_m + 1) / 5 + xc_y + xc_y / 4 - xc_y / 100 + xc_y / 400 + 1) % 7;
        return w;
    }
    return -1;
}
