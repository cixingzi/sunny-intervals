#pragma once

#include <stdbool.h>

#include "../controller/domain/AppData.h"

/** EventPicker 选中事件后，暂存到这里的补录草稿。 */
typedef struct {
    bool has_draft;
    char date[APP_DATE_SIZE];
    int task_id;
    int schedule_id;
    char title[APP_TITLE_SIZE];
    Category category;
    Priority priority;
    char deadline[APP_DATETIME_SIZE];
    char note[APP_NOTE_TEXT_SIZE];
} TimeDraft;

extern TimeDraft g_timeDraft;

/** 知识库目录页选择的目录前缀；空串表示全部分类。 */
extern char g_knowledge_prefix[APP_PATH_SIZE];

/**
 * 功能:
 *   1. 把 g_timeDraft 全部清零。
 *   2. 把 task_id 和 schedule_id 设为 -1，表示未关联。
 * 参数: 无
 * 返回值: void
 */
void time_draft_clear(void);
