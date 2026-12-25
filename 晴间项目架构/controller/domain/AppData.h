#pragma once

#include <stdbool.h>
#include <string.h>

#include "AppTypes.h"

/*
 * 晴间业务数据模型（C 风格）。
 *
 * 设计说明：
 * - 所有文本都用固定长度的 char 数组保存，UTF-8 编码，字符串以 '\0' 结尾；
 * - 所有列表都用固定长度数组 + count 保存，不使用 std::vector / std::string；
 * - 容量常量集中在下面，超过容量时业务函数返回失败并在 error 中说明；
 * - 这些结构体只含普通字段（没有指针、没有 C++ 对象），可以整体 fwrite/fread 保存到文件。
 */

/** 各列表容量上限；课程项目够用，超出时保存/新增会失败并提示。 */
#define APP_MAX_TASKS 256
#define APP_MAX_SCHEDULES 128
#define APP_MAX_TIME_RECORDS 512
#define APP_MAX_NOTES 64
#define APP_MAX_TOPICS 64
#define APP_MAX_REVIEWS 366
#define APP_MAX_CHECKINS 64      /**< 每个待办/日程最多保存的打卡日期数 */
#define APP_MAX_NOTE_TAGS 8      /**< 每篇随笔最多标签数 */
#define APP_MAX_TOPIC_LINKS 16   /**< 每个主题最多连接数 */

#define APP_TITLE_SIZE 128       /**< 标题最大字符数（含结尾 '\0'） */
#define APP_DATE_SIZE 11         /**< YYYY-MM-DD + '\0' */
#define APP_TIME_SIZE 6          /**< HH:MM + '\0' */
#define APP_DATETIME_SIZE 17     /**< YYYY-MM-DD HH:MM + '\0' */
#define APP_NOTE_TEXT_SIZE 256   /**< 备注/今日一句最大字符数 */
#define APP_CONTENT_SIZE 1024    /**< 正文/内容最大字符数 */
#define APP_TAG_SIZE 32          /**< 单个标签最大字符数 */
#define APP_PATH_SIZE 256        /**< 目录/文件路径最大字符数 */
#define APP_LEDGER_NAME_SIZE 64  /**< 账本名最大字符数 */

/** 待办事项（PRD T01~T04）。 */
typedef struct {
    int id;                             /**< 唯一标识 */
    char title[APP_TITLE_SIZE];         /**< 标题 */
    Category category;                  /**< 分类 */
    Priority priority;                  /**< 优先级 */
    char plan_date[APP_DATE_SIZE];      /**< 计划日期 YYYY-MM-DD */
    bool completed;                     /**< 是否完成 */
    char complete_date[APP_DATE_SIZE];  /**< 完成日期；未完成时为空串 */
    char deadline[APP_DATETIME_SIZE];   /**< 截止时间 YYYY-MM-DD HH:MM；空表示不设置 */
    bool checkin_enabled;               /**< 是否开启每日打卡 */
    char checkin_dates[APP_MAX_CHECKINS][APP_DATE_SIZE]; /**< 已打卡日期 */
    int checkin_count;                  /**< 已打卡日期数量 */
} Task;

/** 日程事项（PRD T03/T04）。 */
typedef struct {
    int id;                             /**< 唯一标识 */
    char title[APP_TITLE_SIZE];         /**< 标题 */
    Category category;                  /**< 分类 */
    Priority priority;                  /**< 优先级 */
    char date[APP_DATE_SIZE];           /**< 日程日期 YYYY-MM-DD */
    char start_time[APP_TIME_SIZE];     /**< 开始时刻 HH:MM；空表示不设置 */
    char end_time[APP_TIME_SIZE];       /**< 结束时刻 HH:MM；空表示不设置 */
    char deadline[APP_DATETIME_SIZE];   /**< 截止时间；空表示不设置 */
    bool checkin_enabled;               /**< 是否开启每日打卡 */
    char checkin_dates[APP_MAX_CHECKINS][APP_DATE_SIZE]; /**< 已打卡日期 */
    int checkin_count;                  /**< 已打卡日期数量 */
    char note[APP_NOTE_TEXT_SIZE];      /**< 备注 */
} Schedule;

/** 时间记录（手动标注或专注记录）。 */
typedef struct {
    int id;                             /**< 唯一标识 */
    TimeEntryKind kind;                 /**< 手动标注 / 专注 */
    char date[APP_DATE_SIZE];           /**< 计入日期 YYYY-MM-DD */
    int start_minute;                   /**< 手动标注开始分钟；专注记录为 -1 */
    int end_minute;                     /**< 手动标注结束分钟；专注记录为 -1 */
    int duration_minutes;               /**< 时长（分钟） */
    Category category;                  /**< 分类 */
    char note[APP_NOTE_TEXT_SIZE];      /**< 备注 */
    int task_id;                        /**< 关联待办 id；-1 表示未关联 */
    char deadline[APP_DATETIME_SIZE];   /**< 可选截止时间；空表示不设置 */
} TimeRecord;

/** 随笔（PRD R04）。 */
typedef struct {
    int id;                             /**< 唯一标识 */
    char title[APP_TITLE_SIZE];         /**< 标题 */
    char content[APP_CONTENT_SIZE];     /**< 正文 */
    char tags[APP_MAX_NOTE_TAGS][APP_TAG_SIZE]; /**< 标签 */
    int tag_count;                      /**< 标签数量 */
    bool pinned;                        /**< 是否置顶 */
    char created_at[APP_DATETIME_SIZE]; /**< 创建时间 */
    char updated_at[APP_DATETIME_SIZE]; /**< 修改时间 */
} Note;

/** 知识库主题（PRD K01/K02）。 */
typedef struct {
    int id;                             /**< 唯一标识 */
    char title[APP_TITLE_SIZE];         /**< 标题 */
    char content[APP_CONTENT_SIZE];     /**< 正文 */
    char category_path[APP_PATH_SIZE];  /**< 目录，如“学习/数据结构”，最多 8 级 */
    int linked_topic_ids[APP_MAX_TOPIC_LINKS]; /**< 已连接的主题 id */
    int linked_count;                   /**< 已连接数量 */
} Topic;

/** 某天的心情与今日一句。 */
typedef struct {
    char date[APP_DATE_SIZE];           /**< 日期 YYYY-MM-DD */
    char mood[APP_TITLE_SIZE];          /**< 心情 */
    char line[APP_NOTE_TEXT_SIZE];      /**< 今日一句 */
} DailyReview;

/** 应用设置（与账本数据分开保存）。 */
typedef struct {
    ThemeStyle theme;                   /**< 当前主题 */
    char background_path[APP_PATH_SIZE];/**< 背景资源路径；空表示纯色背景 */
    char music_path[APP_PATH_SIZE];     /**< 背景音乐路径 */
    bool music_enabled;                 /**< 是否播放背景音乐 */
} AppSettings;

/** 当前专注会话的运行状态。 */
typedef struct {
    bool active;                        /**< 是否正在计时（含暂停） */
    bool paused;                        /**< 是否暂停 */
    int task_id;                        /**< 关联待办 id；-1 自由专注 */
    int planned_minutes;                /**< 计划分钟数 1~180 */
    long long remaining_ms;             /**< 暂停时冻结的剩余毫秒 */
    long long elapsed_ms;               /**< 本轮已计时毫秒 */
    long long end_timestamp_ms;         /**< 预计结束的毫秒时间戳 */
} FocusState;

/** 某天日报摘要（页面需要完整列表时再调用对应查询函数）。 */
typedef struct {
    char date[APP_DATE_SIZE];           /**< 统计日期 */
    int category_minutes[4];            /**< 四个分类分钟数，下标同 Category */
    int total_minutes;                  /**< 总分钟数 */
    int focus_rounds;                   /**< 专注轮数 */
    DailyReview review;                 /**< 当天回顾 */
} DailyReport;

/** 当前账本的全部持久数据。 */
typedef struct {
    Task tasks[APP_MAX_TASKS];                  /**< 待办 */
    int task_count;                             /**< 待办数量 */
    Schedule schedules[APP_MAX_SCHEDULES];      /**< 日程 */
    int schedule_count;                         /**< 日程数量 */
    TimeRecord time_records[APP_MAX_TIME_RECORDS]; /**< 时间记录 */
    int time_record_count;                      /**< 时间记录数量 */
    Note notes[APP_MAX_NOTES];                  /**< 随笔 */
    int note_count;                             /**< 随笔数量 */
    Topic topics[APP_MAX_TOPICS];               /**< 知识库主题 */
    int topic_count;                            /**< 主题数量 */
    DailyReview reviews[APP_MAX_REVIEWS];       /**< 每日回顾 */
    int review_count;                           /**< 回顾数量 */

    int next_task_id;                           /**< 下一个待办 id */
    int next_schedule_id;                       /**< 下一个日程 id */
    int next_time_record_id;                    /**< 下一个时间记录 id */
    int next_note_id;                           /**< 下一个随笔 id */
    int next_topic_id;                          /**< 下一个主题 id */
} AppData;

/**
 * 重置整个 AppData。
 * 用 memset 清零所有数组/count，并把 next_task_id 等 5 个 id 都设为 1。
 * 只改内存，不删除 data/ 下的文件；用于空账本初始化或测试。
 * data 为 NULL 时直接返回。
 */
static inline void appdata_reset(AppData* data) {
    if (data == NULL) {
        return;
    }
    memset(data, 0, sizeof(*data));
    data->next_task_id = 1;
    data->next_schedule_id = 1;
    data->next_time_record_id = 1;
    data->next_note_id = 1;
    data->next_topic_id = 1;
}

/**
 * 恢复默认设置：主题晴空、背景/音乐路径为空、音乐关闭。
 * 不写 settings.dat；需要保存时再调用 store_save_settings。
 */
static inline void appsettings_reset(AppSettings* settings) {
    memset(settings, 0, sizeof(*settings));
    settings->theme = THEME_CLEAR_SKY;
}

/**
 * 把一条待办清零（标题、日期、打卡数组、completed 等全部清空）。
 * 页面新建 Task 变量后应先调用，避免未初始化字符导致校验失败。
 */
static inline void task_reset(Task* task) {
    memset(task, 0, sizeof(*task));
}

/**
 * 把一条日程清零（标题、日期、起止时间、打卡、备注等全部清空）。
 * 页面新建 Schedule 后应先调用。
 */
static inline void schedule_reset(Schedule* schedule) {
    memset(schedule, 0, sizeof(*schedule));
}

/**
 * 把一条时间记录清零，并设置默认值：task_id = -1、start_minute = -1、end_minute = -1。
 * 专注记录的起止分钟保持 -1；手动记录由页面填 0~1439。
 */
static inline void time_record_reset(TimeRecord* record) {
    memset(record, 0, sizeof(*record));
    record->task_id = -1;
    record->start_minute = -1;
    record->end_minute = -1;
}

/**
 * 把一篇随笔清零（标题、正文、标签、置顶、时间全部清空）。
 * 新建 Form 时先调用，再填写用户输入。
 */
static inline void note_reset(Note* note) {
    memset(note, 0, sizeof(*note));
}

/**
 * 把一个知识库主题清零（标题、正文、目录、连接数组全部清空）。
 * 新建主题或删除后复用位置时调用。
 */
static inline void topic_reset(Topic* topic) {
    memset(topic, 0, sizeof(*topic));
}

/**
 * 把一条每日回顾清零（日期、心情、今日一句）。
 * report_get_review 找不到记录时会用它先清空 out。
 */
static inline void review_reset(DailyReview* review) {
    memset(review, 0, sizeof(*review));
}
