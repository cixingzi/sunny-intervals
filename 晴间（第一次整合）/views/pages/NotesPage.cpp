// 随笔（对应原型 P7）。
#include <easyx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "NotesPage.h"
#include "../PageRouter.h"
#include "../../comps/panel/PageScaffold.h"
#include "../../comps/theme/GameTheme.h"
#include "../../controller/flow/NoteFlow.h"
#include "../../utils/AppStore.h"

static void splitTags(const char* text, Note* note) {
    char copy[APP_NOTE_TEXT_SIZE];
    char* token;
    int count = 0;
    note->tag_count = 0;
    if (text == NULL) {
        return;
    }
    snprintf(copy, sizeof(copy), "%s", text);
    token = strtok(copy, ",， ");
    while (token != NULL && count < APP_MAX_NOTE_TAGS) {
        if (token[0] != '\0') {
            snprintf(note->tags[count], APP_TAG_SIZE, "%s", token);
            ++count;
        }
        token = strtok(NULL, ",， ");
    }
    note->tag_count = count;
}

static void showNoteForm(AppStore* store, int noteId) {
    Note note;
    char tags[512];
    char error[256];
    bool editing = noteId > 0;
    const Note* existing = editing ? note_find(store, noteId) : NULL;
    int i;
    FormField fields[3];

    note_reset(&note);
    if (editing) {
        if (existing == NULL) {
            PageScaffold::showMessage("随笔不存在。");
            return;
        }
        note = *existing;
    }
    tags[0] = '\0';
    for (i = 0; i < note.tag_count; ++i) {
        if (i > 0) {
            strncat(tags, ",", sizeof(tags) - strlen(tags) - 1);
        }
        strncat(tags, note.tags[i], sizeof(tags) - strlen(tags) - 1);
    }
    fields[0].label = "标题";
    fields[0].value = note.title;
    fields[0].value_size = sizeof(note.title);
    fields[0].multiline = false;
    fields[1].label = "标签 · 用空格或逗号分隔，可留空";
    fields[1].value = tags;
    fields[1].value_size = sizeof(tags);
    fields[1].multiline = false;
    fields[2].label = "正文";
    fields[2].value = note.content;
    fields[2].value_size = sizeof(note.content);
    fields[2].multiline = true;
    if (!PageScaffold::showForm("随笔记", "标题、标签与正文",
                                 "点击保存 · 点击取消",
                                 fields, 3, "保存")) {
        return;
    }
    splitTags(tags, &note);
    error[0] = '\0';
    if (editing) {
        if (!note_edit(store, &note, error, sizeof(error))) {
            PageScaffold::showMessage(error);
        }
    } else {
        if (!note_add(store, note, error, sizeof(error))) {
            PageScaffold::showMessage(error);
        }
    }
}

NotesPage::NotesPage() : AppPage(PageId::Notes), selectedNoteId(-1) {
    keyword[0] = '\0';
}

void NotesPage::init() {
    PageScaffold::applyBackground();
}

void NotesPage::draw(long long dlt) {
    Note notes[10];
    int count;
    int i;
    char line[300];
    char error[256];
    const Note* selected;
    (void)dlt;

    PageScaffold::applyBackground();
    drawNavBar();
    PageScaffold::drawPanel(16, 66, 500, 560);
    PageScaffold::drawPanelTitle("随笔", 32, 80);
    snprintf(line, sizeof(line), "%d 篇 · 当日随笔", note_get_notes(&appStore, notes, 10));
    PageScaffold::drawTextColor(line, 120, 86, 12, theme.hint);
    PageScaffold::drawButton(330, 74, 80, 28, "搜索随笔", false);
    PageScaffold::drawButton(414, 74, 56, 28, "+ 随笔", true);
    PageScaffold::drawButton(484, 74, 24, 28, "×", false);

    PageScaffold::drawTag(32, 118, "全部随笔", true);
    if (keyword[0] != '\0') {
        snprintf(line, sizeof(line), "搜索：%s", keyword);
        PageScaffold::drawTextColor(line, 120, 122, 12, theme.hint);
    }

    if (keyword[0] != '\0') {
        count = note_search(&appStore, keyword, notes, 10);
    } else {
        count = note_get_notes(&appStore, notes, 10);
    }
    if (count > 0 && (selectedNoteId < 0 || note_find(&appStore, selectedNoteId) == NULL)) {
        selectedNoteId = notes[0].id;
    }
    if (count == 0) {
        PageScaffold::drawText("无随笔", 32, 190, 15);
        PageScaffold::drawText("点击右上角的「+ 随笔」", 32, 216, 13);
    }
    for (i = 0; i < count && i < 10; ++i) {
        int y = 160 + i * 32;
        if (notes[i].id == selectedNoteId) {
            setfillcolor(theme.accentSoft);
            solidroundrect(28, y - 3, 168, y + 25, 6, 6);
        }
        PageScaffold::drawTextColor(notes[i].title, 36, y, 14, notes[i].id == selectedNoteId ? theme.header : theme.text);
    }
    snprintf(line, sizeof(line), "%d 篇", count);
    PageScaffold::drawTextColor(line, 32, 594, 12, theme.hint);

    selected = selectedNoteId >= 0 ? note_find(&appStore, selectedNoteId) : NULL;
    PageScaffold::drawPanel(180, 150, 304, 420);
    if (selected == NULL) {
        PageScaffold::drawText("无随笔", 280, 300, 15);
        PageScaffold::drawText("点击「+ 随笔」开始", 256, 326, 13);
    } else {
        PageScaffold::drawTextColor(selected->created_at, 194, 162, 12, theme.hint);
        if (selected->pinned) {
            PageScaffold::drawTag(380, 156, "置顶", true);
        }
        PageScaffold::drawTextColor(selected->title, 194, 188, 20, theme.header);
        snprintf(line, sizeof(line), "标签 %d", selected->tag_count);
        PageScaffold::drawTextColor(line, 194, 220, 12, theme.hint);
        setlinecolor(theme.lineSoft);
        ::line(194, 244, 470, 244);
        PageScaffold::drawTextColor(selected->content, 194, 260, 14, theme.text);
        PageScaffold::drawButton(194, 520, 90, 30, "编辑全文", false);
        PageScaffold::drawButton(290, 520, 70, 30, "删除", false);
    }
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
            if (msg.y >= 74 && msg.y <= 102) {
                if (msg.x >= 330 && msg.x <= 410) {
                    char text[APP_TITLE_SIZE];
                    FormField field;
                    snprintf(text, sizeof(text), "%s", keyword);
                    field.label = "关键词";
                    field.value = text;
                    field.value_size = sizeof(text);
                    field.multiline = false;
                    if (PageScaffold::showForm("搜索随笔", "搜索标题、正文或标签",
                                                 "点击搜索 · 点击取消", &field, 1, "搜索")) {
                        snprintf(keyword, sizeof(keyword), "%s", text);
                    }
                    return;
                }
                if (msg.x >= 414 && msg.x <= 470) {
                    showNoteForm(&appStore, 0);
                    return;
                }
            }
            if (msg.y >= 150 && msg.y <= 500 && msg.x >= 28 && msg.x <= 168) {
                i = (msg.y - 160) / 32;
                if (i >= 0 && i < count && i < 10) {
                    selectedNoteId = notes[i].id;
                }
                return;
            }
            if (selected != NULL) {
                if (msg.x >= 194 && msg.x <= 284 && msg.y >= 520 && msg.y <= 550) {
                    showNoteForm(&appStore, selected->id);
                    return;
                }
                if (msg.x >= 290 && msg.x <= 360 && msg.y >= 520 && msg.y <= 550) {
                    if (PageScaffold::confirm("确定删除这篇随笔吗？")) {
                        if (!note_remove(&appStore, selected->id, error, sizeof(error))) {
                            PageScaffold::showMessage(error);
                        } else {
                            selectedNoteId = -1;
                        }
                    }
                    return;
                }
                if (msg.x >= 376 && msg.x <= 430 && msg.y >= 156 && msg.y <= 180) {
                    if (!note_set_pinned(&appStore, selected->id, !selected->pinned, error, sizeof(error))) {
                        PageScaffold::showMessage(error);
                    }
                    return;
                }
            }
        }
    }
}
