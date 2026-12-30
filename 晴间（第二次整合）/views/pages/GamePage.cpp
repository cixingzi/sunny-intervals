// 专注（对应原型 P3）。
#include <easyx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GamePage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/domain/GameRules.h"
#include "../../controller/flow/FocusFlow.h"
#include "../../controller/flow/TodoFlow.h"
#include "../../utils/AppStore.h"
#include "../../utils/Clock.h"

GamePage::GamePage() : AppPage(PageId::Focus), selectedTaskId(-1), selectedMinutes(25) {
}

void GamePage::init() {
    PageScaffold::applyBackground();
    selectedTaskId = focus_get_task_id();
    if (focus_is_active()) {
        selectedMinutes = focus_get_planned_minutes();
    }
}

void GamePage::draw(long long dlt) {
    static const int durations[4] = {25, 45, 5, 15};
    char today[APP_DATE_SIZE];
    char line[256];
    char remainingText[16];
    char error[256];
    int i;
    int x;
    long long nowMs;
    int remaining;
    int currentTaskId;
    const Task* task;
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    clock_today(today, sizeof(today));
    nowMs = clock_now_ms();
    focus_update(&appStore, nowMs, today);

    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("专注", 32, 80);
    snprintf(line, sizeof(line), "今日 %d 分钟 / %d 轮",
             focus_get_today_focus_minutes(&appStore, today), focus_get_today_rounds(&appStore, today));
    PageScaffold::drawTextColor(line, 350, 86, 13, theme.hint);
    PageScaffold::drawButton(484, 74, 24, 28, "×", false);

    x = 32;
    for (i = 0; i < 4; ++i) {
        snprintf(line, sizeof(line), "%d 分钟", durations[i]);
        PageScaffold::drawTag(x, 120, line, selectedMinutes == durations[i]);
        x += PageScaffold::textWidth(line, 13) + 18 + 8;
    }
    PageScaffold::drawButton(x, 120, 70, 24, "自定义", false);

    remaining = focus_is_active() ? focus_get_remaining_seconds(nowMs) : selectedMinutes * 60;
    snprintf(remainingText, sizeof(remainingText), "%02d:%02d", remaining / 60, remaining % 60);
    PageScaffold::drawRing(266, 340, 110, remainingText,
                           focus_is_active() ? (focus_is_paused() ? "已暂停" : "专注进行中") : "准备开始", 12);
    PageScaffold::drawTextColor("空格键 · 开始 / 暂停", 190, 466, 13, theme.hint);

    if (focus_is_active()) {
        PageScaffold::drawButton(32, 492, 210, 38, focus_is_paused() ? "继续专注" : "暂停", true);
    } else {
        PageScaffold::drawButton(32, 492, 210, 38, "开始专注", true);
    }
    PageScaffold::drawButton(258, 492, 186, 38, "重置", false);

    currentTaskId = focus_is_active() ? focus_get_task_id() : selectedTaskId;
    task = currentTaskId >= 0 ? todo_find_task(&appStore, currentTaskId) : NULL;
    PageScaffold::drawPanel(32, 542, 452, 70);
    PageScaffold::drawText("这次专注", 44, 550, 14);
    PageScaffold::drawButton(372, 544, 100, 24, "关联待办 >", false);
    snprintf(line, sizeof(line), "%s", task != NULL ? task->title : "自由专注");
    PageScaffold::drawTextColor(line, 44, 576, 14, theme.hint);
    PageScaffold::drawTextColor("提前结束", 400, 584, 12, theme.hint);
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
            x = 32;
            for (i = 0; i < 4; ++i) {
                char label[20];
                int width;
                snprintf(label, sizeof(label), "%d 分钟", durations[i]);
                width = PageScaffold::textWidth(label, 13) + 18;
                if (msg.y >= 120 && msg.y <= 144 && msg.x >= x && msg.x <= x + width) {
                    if (selectedMinutes == durations[i]) {
                        return;
                    }
                    if (focus_is_active()) {
                        if (PageScaffold::confirm("更换时长会重置本轮，本轮不会计入，确定吗？")) {
                            focus_reset();
                            selectedMinutes = durations[i];
                        }
                    } else {
                        selectedMinutes = durations[i];
                    }
                    return;
                }
                x += width + 8;
            }
            if (msg.x >= x && msg.x <= x + 70 && msg.y >= 120 && msg.y <= 144) {
                char text[16];
                FormField field;
                snprintf(text, sizeof(text), "%d", selectedMinutes);
                field.label = "分钟";
                field.value = text;
                field.value_size = sizeof(text);
                field.multiline = false;
                if (PageScaffold::showForm("自定义专注时长", "设置这一轮的时长，可选 1 至 180 分钟",
                                             "点击确定 · 点击取消", &field, 1, "确定")) {
                    char* end = NULL;
                    long minutes = strtol(text, &end, 10);
                    if (end == text || *end != '\0' || minutes < 1 || minutes > 180) {
                        PageScaffold::showMessage("请输入 1~180 之间的整数分钟数。");
                    } else if (minutes == selectedMinutes) {
                        return;
                    } else if (focus_is_active() && !PageScaffold::confirm("更换时长会重置本轮，本轮不会计入，确定吗？")) {
                        return;
                    } else {
                        if (focus_is_active()) {
                            focus_reset();
                        }
                        selectedMinutes = (int)minutes;
                    }
                }
                return;
            }
            if (msg.x >= 32 && msg.x <= 242 && msg.y >= 492 && msg.y <= 530) {
                if (focus_is_active()) {
                    if (focus_is_paused()) {
                        focus_resume(nowMs);
                    } else {
                        focus_pause(nowMs);
                    }
                } else {
                    focus_start(&appStore, selectedTaskId, selectedMinutes, nowMs);
                }
                return;
            }
            if (msg.x >= 258 && msg.x <= 444 && msg.y >= 492 && msg.y <= 530) {
                if (focus_is_active() && !PageScaffold::confirm("重置后这一轮将不计入专注分钟。继续吗？")) {
                    return;
                }
                focus_reset();
                return;
            }
            if (msg.x >= 372 && msg.x <= 472 && msg.y >= 544 && msg.y <= 568) {
                if (focus_is_active()) {
                    PageScaffold::showMessage("专注进行中，结束后再选择待办。");
                    return;
                }
                changeView(createPage(PageId::RelatedTodo));
                return;
            }
            if (msg.x >= 380 && msg.x <= 460 && msg.y >= 580 && msg.y <= 602) {
                error[0] = '\0';
                if (!focus_finish_early(&appStore, nowMs, today, error, sizeof(error))) {
                    PageScaffold::showMessage(error);
                }
                return;
            }
        }
    }
    {
        ExMessage key;
        while (peekmessage(&key, EX_KEY)) {
            if (key.message == WM_KEYDOWN && key.vkcode == VK_SPACE) {
                if (focus_is_active()) {
                    if (focus_is_paused()) {
                        focus_resume(nowMs);
                    } else {
                        focus_pause(nowMs);
                    }
                } else {
                    focus_start(&appStore, selectedTaskId, selectedMinutes, nowMs);
                }
            }
        }
    }
}
