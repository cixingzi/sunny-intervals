#pragma once

#include <stdbool.h>

#include "../controller/domain/AppData.h"

/*
 * 本地账本存储（C 风格）。
 *
 * 文件布局（相对工程根目录，目录不存在时自动创建）：
 *   data/current.txt             当前账本名（一行文本）
 *   data/ledgers.txt             账本名列表，第一行固定“访客”，后面是命名账本；最多 8 个命名账本
 *   data/ledger_0.dat            访客账本数据（二进制）
 *   data/ledger_1.dat ...        命名账本数据，编号与 ledgers.txt 行号对应
 *   data/settings.dat            主题/背景/音乐设置
 *   data/backups/                备份文件
 *
 * 账本文件格式：
 * - 8 字节 magic（QJLDG01）+ int version + AppData 结构体；
 * - 设置文件：8 字节 magic（QJSTG01）+ int version + AppSettings；
 * - 读取时先检查 magic 和 version，再读数据；失败不清空当前内存数据、不覆盖原文件。
 *
 * 约定：
 * - 存储层只接受 AppStore*，所有函数都不保存 C++ 对象；
 * - store_save/store_save_settings 用 fopen/fwrite 写文件；
 * - 页面通过 Flow 调用存储，不直接调这些函数；
 * - 带 error 的函数失败时把中文原因写入 error，最多写 error_size-1 个字符。
 */

#define APP_STORE_DIR "data"
#define APP_STORE_MAX_NAMED_LEDGERS 8
#define APP_STORE_MAX_LEDGERS (APP_STORE_MAX_NAMED_LEDGERS + 1)

/** 账本存储对象；整个程序只有一个全局 appStore。 */
typedef struct {
    AppData data;                         /**< 当前账本数据 */
    AppSettings settings;                 /**< 应用设置（独立保存） */
    char current_ledger[APP_LEDGER_NAME_SIZE]; /**< 当前账本名，默认“访客” */
} AppStore;

/** 全局唯一存储对象，定义在 AppStore.cpp。 */
extern AppStore appStore;

/**
 * 功能:
 *   1. 调用 appdata_reset(&store->data)：把 AppData 全部清零，并把
 *      next_task_id、next_schedule_id、next_time_record_id、next_note_id、next_topic_id 都设为 1。
 *   2. 调用 appsettings_reset(&store->settings)：theme = THEME_CLEAR_SKY（0，晴空），
 *      background_path = ""，music_path = ""，music_enabled = false。
 *   3. 把 store->current_ledger 写成字符串 "访客"（即写入字符 '访'、'客'、'\0'）。
 * 参数: store 要初始化的存储对象
 * 返回值: void
 */
void store_init(AppStore* store);

/**
 * 功能:
 *   1. 创建 data/ 和 data/backups/。
 *   2. 读 data/current.txt 并去掉行尾换行；文件不存在或读到的字符串为空时，当前账本名用 "访客"。
 *   3. 在 data/ledgers.txt 中查当前账本名；找不到返回 false。
 *   4. 读对应 ledger_<编号>.dat 到临时 AppData：
 *      当前是 "访客" 且 ledger_0.dat 不存在时调用 appdata_reset（空数据，不报错）；
 *      命名账本文件不存在，或 magic/version 不对、读取不完整时返回 false。
 *   5. 读 data/settings.dat；文件不存在时调用 appsettings_reset（theme=晴空、背景空、音乐路径空、音乐关闭）；
 *      文件存在但 magic/version 不对或读取不完整时返回 false。
 *   6. 全部成功后再赋给 store；失败不改 store 原有数据。
 * 参数: store 目标存储对象；error 错误缓冲区；error_size 缓冲区大小
 * 返回值: 成功 true，失败 false
 */
bool store_load(AppStore* store, char* error, int error_size);

/**
 * 功能:
 *   1. 找到 current_ledger 在账本列表中的编号。
 *   2. 把 store->data 写入 data/ledger_<编号>.dat。
 *   3. 写失败时把原因写入 error。
 * 参数: store 当前存储对象；error 错误缓冲区；error_size 缓冲区大小
 * 返回值: 成功 true，失败 false
 */
bool store_save(AppStore* store, char* error, int error_size);

/**
 * 功能:
 *   1. 把 store->settings 写入 data/settings.dat。
 *   2. 只写设置，不写账本；失败时把原因写入 error。
 * 参数: store 当前存储对象；error 错误缓冲区；error_size 缓冲区大小
 * 返回值: 成功 true，失败 false
 */
bool store_save_settings(AppStore* store, char* error, int error_size);

/**
 * 功能:
 *   1. 读 data/ledgers.txt 得到账本名列表。
 *   2. out[0] 固定复制字符串 "访客"；out[1..] 按 data/ledgers.txt 顺序复制命名账本。
 *   3. 最多复制 max_out 条，返回实际数量。
 * 参数: store 存储对象；out 输出二维字符数组；max_out 最多输出条数
 * 返回值: 实际写入的账本名数量
 */
int store_list_ledgers(AppStore* store, char out[][APP_LEDGER_NAME_SIZE], int max_out);

/**
 * 功能:
 *   1. 用 gr_is_valid_ledger_name 校验名字。
 *   2. 读账本列表，名字重复时失败。
 *   3. 已有 1 个 "访客" 加 8 个命名账本（共 9 个）时失败。
 *   4. copy_current 为 true 复制当前数据，否则使用空 AppData。
 *   5. 写 ledger_<新编号>.dat，并把名字追加到 ledgers.txt。
 *   6. 不自动切换当前账本。
 * 参数: store 存储对象；name 新账本名；copy_current 是否复制当前账本；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool store_create_ledger(AppStore* store, const char* name, bool copy_current,
                         char* error, int error_size);

/**
 * 功能:
 *   1. 目标和当前相同直接返回 true。
 *   2. 目标不存在返回失败。
 *   3. 先 store_save 保存当前账本；失败不切换。
 *   4. 读目标账本到临时 AppData；失败不切换。
 *   5. 成功后替换 data、current_ledger，并写 data/current.txt。
 * 参数: store 存储对象；name 目标账本名；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool store_switch_ledger(AppStore* store, const char* name, char* error, int error_size);

/**
 * 功能:
 *   1. 先调用 store_save 保存当前账本。
 *   2. 把当前 ledger_<编号>.dat 复制到 data/backups/ledger_<编号>_<时间>.dat。
 *   3. 把完整备份路径写入 out_path。
 * 参数: store 存储对象；out_path 备份路径输出；out_size 缓冲区大小；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool store_backup_ledger(AppStore* store, char* out_path, int out_size,
                         char* error, int error_size);

/**
 * 功能:
 *   1. 读 backup_path 到临时 AppData；失败不修改当前账本。
 *   2. 保存当前账本。
 *   3. 把当前账本复制到 data/backups/current_before_restore_<时间>.dat。
 *   4. 用临时数据替换 store->data，再调用 store_save。
 *   5. 只恢复当前账本数据，不切换账本名。
 * 参数: store 存储对象；backup_path 备份路径；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool store_restore_ledger(AppStore* store, const char* backup_path,
                          char* error, int error_size);

/**
 * 功能:
 *   1. 按当前二进制格式读取 legacy_path（magic + version + AppData）。
 *   2. 读成功后把旧文件复制到 data/backups/legacy_<时间>.dat。
 *   3. 把旧数据写入当前账本；失败不覆盖旧文件。
 * 参数: store 存储对象；legacy_path 旧存档路径；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool store_migrate_legacy_save(AppStore* store, const char* legacy_path,
                               char* error, int error_size);

/**
 * 功能: 返回当前账本名字符串。
 * 参数: store 存储对象；为 NULL 时返回空串
 * 返回值: 当前账本名
 */
const char* store_current_ledger(const AppStore* store);
