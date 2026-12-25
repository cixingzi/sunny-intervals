#pragma once

/**
 * 晴间业务层使用的枚举。
 * 这里按 C 风格写成普通枚举，不使用 enum class、std::string 或 STL；
 * 业务层文件可以保持 C 写法，页面层（EasyX/C++）调用这些结构体和函数。
 */

/** 事项分类（PRD 4.2.2 第 6 条）。 */
typedef enum {
    CATEGORY_UNCATEGORIZED = 0, /**< 未分类 */
    CATEGORY_STUDY = 1,         /**< 学习 */
    CATEGORY_WORK = 2,          /**< 工作 */
    CATEGORY_LIFE = 3           /**< 生活 */
} Category;

/** 事项优先级：低/中/高。 */
typedef enum {
    PRIORITY_LOW = 0,    /**< 低 */
    PRIORITY_MEDIUM = 1, /**< 中 */
    PRIORITY_HIGH = 2    /**< 高 */
} Priority;

/** 待办列表筛选方式（PRD T02）。 */
typedef enum {
    TASK_FILTER_ALL = 0,          /**< 全部 */
    TASK_FILTER_TODAY = 1,        /**< 今天（今天到期 + 逾期未完成） */
    TASK_FILTER_COMPLETED = 2,    /**< 已完成 */
    TASK_FILTER_INCOMPLETE = 3,   /**< 未完成 */
    TASK_FILTER_HIGH_PRIORITY = 4 /**< 高优先级 */
} TaskFilter;

/** 应用主题（PRD A05）。 */
typedef enum {
    THEME_CLEAR_SKY = 0,   /**< 晴空 */
    THEME_SUNSET = 1,      /**< 晚霞 */
    THEME_RAIN = 2,        /**< 听雨 */
    THEME_STARRY_NIGHT = 3 /**< 星夜 */
} ThemeStyle;

/** 时间记录来源：手动标注 / 专注完成。 */
typedef enum {
    TIME_ENTRY_MANUAL = 0, /**< 手动补录 */
    TIME_ENTRY_FOCUS = 1   /**< 专注记录 */
} TimeEntryKind;
