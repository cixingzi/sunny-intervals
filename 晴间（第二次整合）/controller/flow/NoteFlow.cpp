// 随笔流程（C 风格）；函数说明见 NoteFlow.h。
#include "NoteFlow.h"
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <ctime>

#include "../domain/GameRules.h"

namespace
{
    // qsort比较回调：置顶优先；updated_at日期倒序，新日期在前
    static int cmp_note(const void* a, const void* b)
    {
        const Note* na = static_cast<const Note*>(a);
        const Note* nb = static_cast<const Note*>(b);

        if (na->pinned != nb->pinned)
        {
            return nb->pinned - na->pinned;
        }
        // YYYY-MM-DD 字典序等价时间先后，倒序排列
        return strcmp(nb->updated_at, na->updated_at);
    }

    // 获取当前本地日期，输出 YYYY-MM-DD
    static void fill_current_date(char* buf, int buf_size)
    {
        time_t now = time(nullptr);
        tm tm_now{};
        localtime_s(&tm_now, &now);
        strftime(buf, static_cast<size_t>(buf_size), "%Y-%m-%d", &tm_now);
    }
}

/**
 * 功能:
 *   1. 检查 store、out。
 *   2. 复制 notes 到临时数组。
 *   3. 按“置顶优先，其次 updated_at 倒序”排序。
 *   4. 最多输出 max_out 条并返回数量。
 * 参数: store 存储对象；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int note_get_notes(AppStore* store, Note* out, int max_out) {
    if (store == nullptr || out == nullptr || max_out <= 0)
    {
        return 0;
    }
    int total = store->data.note_count;
    if (total <= 0)
    {
        return 0;
    }

    Note* temp = static_cast<Note*>(malloc(sizeof(Note) * static_cast<size_t>(total)));
    if (temp == nullptr)
    {
        return 0;
    }
    memcpy(temp, store->data.notes, sizeof(Note) * static_cast<size_t>(total));

    qsort(temp, static_cast<size_t>(total), sizeof(Note), cmp_note);

    int write_cnt = (total < max_out) ? total : max_out;
    memcpy(out, temp, sizeof(Note) * static_cast<size_t>(write_cnt));

    free(temp);
    return write_cnt;
}

/**
 * 功能:
 *   1. 检查 store。
 *   2. 遍历 notes，找到 id 相同的随笔。
 * 参数: store 存储对象；note_id 随笔 id
 * 返回值: 找到返回只读指针；找不到或参数为空返回 NULL
 */
const Note* note_find(AppStore* store, int note_id) {
    if (store == nullptr || note_id <= 0)
    {
        return NULL;
    }
    int cnt = store->data.note_count;
    for (int i = 0; i < cnt; ++i)
    {
        if (store->data.notes[i].id == note_id)
        {
            return &store->data.notes[i];
        }
    }
    return NULL;
}

/**
 * 功能:
 *   1. 调用 note_get_notes 取已排序的随笔。
 *   2. 用 gr_contains_keyword 匹配标题、正文和每个标签。
 *   3. 最多输出 max_out 条，保持原排序。
 * 参数: store 存储对象；keyword 关键词；out 输出数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int note_search(AppStore* store, const char* keyword, Note* out, int max_out) {
    if (store == nullptr || keyword == nullptr || out == nullptr || max_out <= 0)
    {
        return 0;
    }
    Note buf[APP_MAX_NOTES];
    int total = note_get_notes(store, buf, APP_MAX_NOTES);
    int wrote = 0;
    for (int i = 0; i < total; ++i)
    {
        bool match = gr_contains_keyword(buf[i].title, keyword) ||
                     gr_contains_keyword(buf[i].content, keyword);
        for (int t = 0; t < buf[i].tag_count && !match; ++t)
        {
            match = gr_contains_keyword(buf[i].tags[t], keyword);
        }
        if (match)
        {
            if (wrote >= max_out)
            {
                break;
            }
            out[wrote++] = buf[i];
        }
    }
    return wrote;
}

/**
 * 功能:
 *   1. 检查标题非空、标签数量合法。
 *   2. 检查 note_count 是否达到 APP_MAX_NOTES。
 *   3. 设置 id = next_note_id，创建/更新时间写入当前时间。
 *   4. 追加随笔，count++，next_note_id++。
 *   5. 调用 store_save；失败回滚 count 和 next_note_id。
 * 参数: store 存储对象；note 待新增随笔；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool note_add(AppStore* store, Note note, char* error, int error_size) {
    if (store == nullptr || error == nullptr || error_size <= 0)
    {
        snprintf(error, static_cast<size_t>(error_size), "参数为空");
        return false;
    }
    if (note.title[0] == '\0')
    {
        snprintf(error, static_cast<size_t>(error_size), "标题不能为空");
        return false;
    }
    if (note.tag_count < 0 || note.tag_count > APP_MAX_NOTE_TAGS)
    {
        snprintf(error, static_cast<size_t>(error_size), "标签数量非法");
        return false;
    }
    if (store->data.note_count >= APP_MAX_NOTES)
    {
        snprintf(error, static_cast<size_t>(error_size), "随笔数量已达上限");
        return false;
    }

    note.id = store->data.next_note_id;
    fill_current_date(note.created_at, APP_DATETIME_SIZE);
    fill_current_date(note.updated_at, APP_DATETIME_SIZE);

    int idx = store->data.note_count;
    store->data.notes[idx] = note;
    store->data.note_count++;
    store->data.next_note_id++;

    if (!store_save(store, error, error_size))
    {
        // 保存失败，回滚计数和自增id
        store->data.note_count--;
        store->data.next_note_id--;
        return false;
    }
    return true;
}

/**
 * 功能:
 *   1. 按 note->id 找到原随笔；找不到失败。
 *   2. 校验标题和标签。
 *   3. 覆盖 title、content、tags、tag_count、pinned，更新 updated_at。
 *   4. 调用 store_save；失败恢复原随笔。
 * 参数: store 存储对象；note 编辑后的随笔；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool note_edit(AppStore* store, const Note* note, char* error, int error_size) {
    if (store == nullptr || note == nullptr || error == nullptr || error_size <= 0)
    {
        snprintf(error, static_cast<size_t>(error_size), "参数为空");
        return false;
    }

    Note* target = nullptr;
    int cnt = store->data.note_count;
    for (int i = 0; i < cnt; ++i)
    {
        if (store->data.notes[i].id == note->id)
        {
            target = &store->data.notes[i];
            break;
        }
    }
    if (target == nullptr)
    {
        snprintf(error, static_cast<size_t>(error_size), "找不到该随笔");
        return false;
    }

    if (note->title[0] == '\0')
    {
        snprintf(error, static_cast<size_t>(error_size), "标题不能为空");
        return false;
    }
    if (note->tag_count < 0 || note->tag_count > APP_MAX_NOTE_TAGS)
    {
        snprintf(error, static_cast<size_t>(error_size), "标签数量非法");
        return false;
    }

    Note backup = *target;
    *target = *note;
    fill_current_date(target->updated_at, APP_DATETIME_SIZE);

    if (!store_save(store, error, error_size))
    {
        // 保存失败，恢复原随笔数据
        *target = backup;
        return false;
    }
    return true;
}

/**
 * 功能:
 *   1. 按 note_id 找到随笔。
 *   2. 把后面的随笔前移，note_count--。
 *   3. 调用 store_save；失败把原随笔放回并恢复 count。
 * 参数: store 存储对象；note_id 随笔 id；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool note_remove(AppStore* store, int note_id, char* error, int error_size) {
    if (store == nullptr || error == nullptr || error_size <= 0)
    {
        snprintf(error, static_cast<size_t>(error_size), "参数为空");
        return false;
    }
    int cnt = store->data.note_count;
    int pos = -1;
    for (int i = 0; i < cnt; ++i)
    {
        if (store->data.notes[i].id == note_id)
        {
            pos = i;
            break;
        }
    }
    if (pos == -1)
    {
        snprintf(error, static_cast<size_t>(error_size), "找不到随笔");
        return false;
    }

    Note backup = store->data.notes[pos];
    // 后续元素前移覆盖
    for (int i = pos; i + 1 < cnt; ++i)
    {
        store->data.notes[i] = store->data.notes[i + 1];
    }
    store->data.note_count--;

    if (!store_save(store, error, error_size))
    {
        // 保存失败，回滚：元素归位、恢复计数
        for (int i = cnt - 1; i > pos; --i)
        {
            store->data.notes[i] = store->data.notes[i - 1];
        }
        store->data.notes[pos] = backup;
        store->data.note_count++;
        return false;
    }
    return true;
}

/**
 * 功能:
 *   1. 按 note_id 找到随笔。
 *   2. 修改 pinned。
 *   3. 调用 store_save；失败恢复原值。
 * 参数: store 存储对象；note_id 随笔 id；pinned 目标置顶状态；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool note_set_pinned(AppStore* store, int note_id, bool pinned, char* error, int error_size) {
    if (store == nullptr || error == nullptr || error_size <= 0)
    {
        snprintf(error, static_cast<size_t>(error_size), "参数为空");
        return false;
    }
    Note* target = nullptr;
    int cnt = store->data.note_count;
    for (int i = 0; i < cnt; ++i)
    {
        if (store->data.notes[i].id == note_id)
        {
            target = &store->data.notes[i];
            break;
        }
    }
    if (target == nullptr)
    {
        snprintf(error, static_cast<size_t>(error_size), "找不到随笔");
        return false;
    }

    bool old_val = target->pinned;
    target->pinned = pinned;
    fill_current_date(target->updated_at, APP_DATETIME_SIZE);

    if (!store_save(store, error, error_size))
    {
        // 保存失败，恢复原置顶状态
        target->pinned = old_val;
        return false;
    }
    return true;
}