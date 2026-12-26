// 账本与设置流程（C 风格）；函数说明见 LedgerFlow.h。
#include "LedgerFlow.h"

/**
 * 功能: 调用 store_list_ledgers 取账本名列表。
 * 参数: store 存储对象；out 输出二维字符数组；max_out 输出上限
 * 返回值: 实际写入条数
 */
int ledger_get_ledgers(AppStore* store, char out[][APP_LEDGER_NAME_SIZE], int max_out) {
    (void)store;
    (void)out;
    (void)max_out;
    return 0;
}

/**
 * 功能: 调用 store_current_ledger 返回当前账本名。
 * 参数: store 存储对象
 * 返回值: 当前账本名；store 为空返回空串
 */
const char* ledger_get_current(AppStore* store) {
    (void)store;
    return "";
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
    return false;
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
    return false;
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
    return false;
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
    return false;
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
    return false;
}

/**
 * 功能: 取 store->settings.theme。
 * 参数: store 存储对象
 * 返回值: 当前主题；store 为空返回 THEME_CLEAR_SKY
 */
ThemeStyle ledger_get_theme(AppStore* store) {
    (void)store;
    return THEME_CLEAR_SKY;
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
    (void)store;
    (void)theme;
    (void)error;
    (void)error_size;
    return false;
}

/**
 * 功能: 取 store->settings.background_path。
 * 参数: store 存储对象
 * 返回值: 背景路径；store 为空返回空串
 */
const char* ledger_get_background(AppStore* store) {
    (void)store;
    return "";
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
    (void)store;
    (void)path;
    (void)error;
    (void)error_size;
    return false;
}

/**
 * 功能: 取 store->settings.music_path。
 * 参数: store 存储对象
 * 返回值: 音乐路径；store 为空返回空串
 */
const char* ledger_get_music_path(AppStore* store) {
    (void)store;
    return "";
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
    (void)store;
    (void)path;
    (void)error;
    (void)error_size;
    return false;
}

/**
 * 功能: 取 store->settings.music_enabled。
 * 参数: store 存储对象
 * 返回值: 音乐开关；store 为空返回 false
 */
bool ledger_is_music_enabled(AppStore* store) {
    (void)store;
    return false;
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
    (void)store;
    (void)enabled;
    (void)error;
    (void)error_size;
    return false;
}
