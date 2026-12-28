// 跨页面补录草稿和知识目录前缀。
#include "AppDraft.h"
#include <string.h>

TimeDraft g_timeDraft;
char g_knowledge_prefix[APP_PATH_SIZE];

/**
 * 功能:
 *   1. 把 g_timeDraft 全部清零。
 *   2. 把 task_id 和 schedule_id 设为 -1，表示未关联。
 * 参数: 无
 * 返回值: void
 */
void time_draft_clear(void) {
	memset(&g_timeDraft, 0, sizeof(g_timeDraft));
	g_timeDraft.task_id = g_timeDraft.schedule_id = -1;
}
