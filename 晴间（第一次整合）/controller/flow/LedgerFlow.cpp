// 账本与设置流程（C 风格）；函数说明见 LedgerFlow.h。
#include "LedgerFlow.h"

#include <stdio.h>
#include <string.h>

#include "../domain/GameRules.h"
#include "FocusFlow.h"
#include "../../utils/Clock.h"

// 账本编号稳定（只追加，不删除）；未结束的专注只在本次运行中保留。
static FocusState ledger_focus[APP_STORE_MAX_LEDGERS];

/** 把中文失败原因写入 error，最多写 error_size - 1 个字符并保证 '\0' 结尾。 */
static void ledger_set_error(char* error, int error_size, const char* message) {
    if (error != NULL && error_size > 0) {
        snprintf(error, (size_t)error_size, "%s", message);
    }
}

/**
 * 功能: 调用 store_list_ledgers 取账本名列表。
 * 参数: store 存储对象；out 输出二维字符数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int ledger_get_ledgers(AppStore* store, char out[][APP_LEDGER_NAME_SIZE], int max_out) {
    (void)store;
    (void)out;
    (void)max_out;
    if (store == NULL || out == NULL || max_out <= 0) {
        return 0;
    }
    return store_list_ledgers(store, out, max_out);
}

/**
 * 功能: 调用 store_current_ledger 返回当前账本名。
 * 参数: store 存储对象
 * 返回值: 当前账本名；store 为空返回空串
 */
const char* ledger_get_current(AppStore* store) {
    (void)store;
    if (store == NULL) {
        return "";
    }
    return store_current_ledger(store);
}

/**
 * 功能:
 *   1. 检查 store、name，并用 gr_is_valid_ledger_name 校验名字。
 *   2. 调用 store_create_ledger 创建账本。
 * 参数: store 存储对象；name 新账本名；copy_current 是否复制当前账本；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_create(AppStore* store, const char* name, bool copy_current,
                   char* error, int error_size) {
    (void)store;
    (void)name;
    (void)copy_current;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (name == NULL || name[0] == '\0') {
        ledger_set_error(error, error_size, "账本名不能为空");
        return false;
    }
    if (!gr_is_valid_ledger_name(name)) {
        ledger_set_error(error, error_size, "账本名不合法");
        return false;
    }
    return store_create_ledger(store, name, copy_current, error, error_size);
}

/**
 * 功能: 直接调用 store_switch_ledger 切换账本。
 * 参数: store 存储对象；name 目标账本名；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_switch(AppStore* store, const char* name, char* error, int error_size) {
    (void)store;
    (void)name;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (name == NULL || name[0] == '\0') {
        ledger_set_error(error, error_size, "账本名为空");
        return false;
    }
    char ledgers[APP_STORE_MAX_LEDGERS][APP_LEDGER_NAME_SIZE];
    int previous = -1;
    int next = -1;
    const int count = store_list_ledgers(store, ledgers, APP_STORE_MAX_LEDGERS);
    for (int i = 0; i < count; ++i) {
        if (strcmp(ledgers[i], store_current_ledger(store)) == 0) previous = i;
        if (strcmp(ledgers[i], name) == 0) next = i;
    }
    if (previous < 0 || next < 0) {
        ledger_set_error(error, error_size, "找不到当前账本或目标账本");
        return false;
    }
    if (previous == next) return true;
    if (!store_switch_ledger(store, name, error, error_size)) return false;

    focus_pause(clock_now_ms());
    ledger_focus[previous] = g_focus_state;
    if (ledger_focus[next].planned_minutes == 0) {
        g_focus_state = {false, false, -1, 25, 0, 0, 0};
    } else {
        g_focus_state = ledger_focus[next];
    }
    return true;
}

/**
 * 功能: 直接调用 store_backup_ledger 备份当前账本。
 * 参数: store 存储对象；out_path 备份路径输出；out_size 缓冲区大小；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_backup(AppStore* store, char* out_path, int out_size, char* error, int error_size) {
    (void)store;
    (void)out_path;
    (void)out_size;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (out_path == NULL || out_size <= 0) {
        ledger_set_error(error, error_size, "备份参数为空");
        return false;
    }
    return store_backup_ledger(store, out_path, out_size, error, error_size);
}

/**
 * 功能: 直接调用 store_restore_ledger 恢复当前账本。
 * 参数: store 存储对象；backup_path 备份路径；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_restore(AppStore* store, const char* backup_path, char* error, int error_size) {
    (void)store;
    (void)backup_path;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (backup_path == NULL || backup_path[0] == '\0') {
        ledger_set_error(error, error_size, "备份路径为空");
        return false;
    }
    return store_restore_ledger(store, backup_path, error, error_size);
}

/**
 * 功能: 直接调用 store_migrate_legacy_save 迁移旧存档。
 * 参数: store 存储对象；legacy_path 旧存档路径；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_migrate(AppStore* store, const char* legacy_path, char* error, int error_size) {
    (void)store;
    (void)legacy_path;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (legacy_path == NULL || legacy_path[0] == '\0') {
        ledger_set_error(error, error_size, "旧存档路径为空");
        return false;
    }
    return store_migrate_legacy_save(store, legacy_path, error, error_size);
}

/**
 * 功能: 取 store->settings.theme。
 * 参数: store 存储对象
 * 返回值: 当前主题；store 为空返回 THEME_CLEAR_SKY
 */
ThemeStyle ledger_get_theme(AppStore* store) {
    (void)store;
    if (store == NULL) {
        return THEME_CLEAR_SKY;
    }
    return store->settings.theme;
}

/**
 * 功能:
 *   1. 检查主题枚举范围。
 *   2. 记住旧主题，写入新主题。
 *   3. 调用 store_save_settings；失败恢复旧主题。
 * 参数: store 存储对象；theme 目标主题；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_set_theme(AppStore* store, ThemeStyle theme, char* error, int error_size) {
    ThemeStyle old_theme;
    (void)store;
    (void)theme;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    if ((int)theme < (int)THEME_CLEAR_SKY || (int)theme > (int)THEME_STARRY_NIGHT) {
        ledger_set_error(error, error_size, "主题类型不合法");
        return false;
    }
    old_theme = store->settings.theme;
    store->settings.theme = theme;
    if (!store_save_settings(store, error, error_size)) {
        store->settings.theme = old_theme;
        return false;
    }
    return true;
}

/**
 * 功能: 取 store->settings.background_path。
 * 参数: store 存储对象
 * 返回值: 背景路径；store 为空返回空串
 */
const char* ledger_get_background(AppStore* store) {
    (void)store;
    if (store == NULL) {
        return "";
    }
    return store->settings.background_path;
}

/**
 * 功能:
 *   1. 检查 store、path；非空路径先用 fopen 检查文件可读。
 *   2. 记住旧路径，写入新路径。
 *   3. 调用 store_save_settings；失败恢复旧路径。
 * 参数: store 存储对象；path 背景路径；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_set_background(AppStore* store, const char* path, char* error, int error_size) {
    char new_path[APP_PATH_SIZE];
    char old_path[APP_PATH_SIZE];
    (void)store;
    (void)path;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (path == NULL) {
        ledger_set_error(error, error_size, "背景路径为空");
        return false;
    }
    if (strlen(path) >= APP_PATH_SIZE) {
        ledger_set_error(error, error_size, "背景路径过长");
        return false;
    }
    if (path[0] != '\0') {
        FILE* probe = fopen(path, "rb");
        if (probe == NULL) {
            ledger_set_error(error, error_size, "背景文件无法读取");
            return false;
        }
        fclose(probe);
    }
    snprintf(new_path, sizeof(new_path), "%s", path);
    snprintf(old_path, sizeof(old_path), "%s", store->settings.background_path);
    snprintf(store->settings.background_path, sizeof(store->settings.background_path), "%s", new_path);
    if (!store_save_settings(store, error, error_size)) {
        snprintf(store->settings.background_path, sizeof(store->settings.background_path), "%s", old_path);
        return false;
    }
    return true;
}

/**
 * 功能: 取 store->settings.music_path。
 * 参数: store 存储对象
 * 返回值: 音乐路径；store 为空返回空串
 */
const char* ledger_get_music_path(AppStore* store) {
    (void)store;
    if (store == NULL) {
        return "";
    }
    return store->settings.music_path;
}

/**
 * 功能:
 *   1. 检查 store、path；非空路径先用 fopen 检查文件可读。
 *   2. 记住旧路径，写入新路径。
 *   3. 调用 store_save_settings；失败恢复旧路径。
 * 参数: store 存储对象；path 音乐路径；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_set_music_path(AppStore* store, const char* path, char* error, int error_size) {
    char new_path[APP_PATH_SIZE];
    char old_path[APP_PATH_SIZE];
    (void)store;
    (void)path;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    if (path == NULL) {
        ledger_set_error(error, error_size, "音乐路径为空");
        return false;
    }
    if (strlen(path) >= APP_PATH_SIZE) {
        ledger_set_error(error, error_size, "音乐路径过长");
        return false;
    }
    if (path[0] != '\0') {
        FILE* probe = fopen(path, "rb");
        if (probe == NULL) {
            ledger_set_error(error, error_size, "音乐文件无法读取");
            return false;
        }
        fclose(probe);
    }
    snprintf(new_path, sizeof(new_path), "%s", path);
    snprintf(old_path, sizeof(old_path), "%s", store->settings.music_path);
    snprintf(store->settings.music_path, sizeof(store->settings.music_path), "%s", new_path);
    if (!store_save_settings(store, error, error_size)) {
        snprintf(store->settings.music_path, sizeof(store->settings.music_path), "%s", old_path);
        return false;
    }
    return true;
}

/**
 * 功能: 取 store->settings.music_enabled。
 * 参数: store 存储对象
 * 返回值: 音乐开关；store 为空返回 false
 */
bool ledger_is_music_enabled(AppStore* store) {
    (void)store;
    if (store == NULL) {
        return false;
    }
    return store->settings.music_enabled;
}

/**
 * 功能:
 *   1. 检查 store。
 *   2. 记住旧值，写入 enabled。
 *   3. 调用 store_save_settings；失败恢复旧值。
 * 参数: store 存储对象；enabled 目标开关；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool ledger_set_music_enabled(AppStore* store, bool enabled, char* error, int error_size) {
    bool old_enabled;
    (void)store;
    (void)enabled;
    (void)error;
    (void)error_size;
    if (store == NULL) {
        ledger_set_error(error, error_size, "存储对象为空");
        return false;
    }
    old_enabled = store->settings.music_enabled;
    store->settings.music_enabled = enabled;
    if (!store_save_settings(store, error, error_size)) {
        store->settings.music_enabled = old_enabled;
        return false;
    }
    return true;
}
