// 本地存储实现（C 风格）；文件布局和实现步骤见 AppStore.h。
#include "AppStore.h"

#include <direct.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../controller/domain/GameRules.h"

#define STORE_VERSION 1
#define STORE_LEDGER_MAGIC "QJLDG01"
#define STORE_SETTINGS_MAGIC "QJSTG01"

typedef struct {
    char magic[8];
    int version;
} StoreHeader;

AppStore appStore;

static void store_set_error(char* error, int error_size, const char* message) {
    if (error != NULL && error_size > 0) {
        snprintf(error, (size_t)error_size, "%s", message);
    }
}

static void strip_newline(char* text) {
    size_t len = strlen(text);
    while (len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r')) {
        text[len - 1] = '\0';
        --len;
    }
}

static void ensure_dirs(void) {
    _mkdir(APP_STORE_DIR);
    _mkdir(APP_STORE_DIR "/backups");
}

static void ledger_path(int index, char* out, int out_size) {
    snprintf(out, (size_t)out_size, "%s/ledger_%d.dat", APP_STORE_DIR, index);
}

static void make_backup_path(const char* prefix, char* out, int out_size) {
    char timestamp[32];
    time_t now = time(NULL);
    struct tm local_time;
    localtime_s(&local_time, &now);
    strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", &local_time);
    snprintf(out, (size_t)out_size, "%s/backups/%s_%s.dat", APP_STORE_DIR, prefix, timestamp);
}

static bool copy_file(const char* source, const char* target) {
    FILE* in = fopen(source, "rb");
    FILE* out;
    char buffer[4096];
    size_t count;
    bool ok = true;
    if (in == NULL) {
        return false;
    }
    out = fopen(target, "wb");
    if (out == NULL) {
        fclose(in);
        return false;
    }
    while ((count = fread(buffer, 1, sizeof(buffer), in)) > 0) {
        if (fwrite(buffer, 1, count, out) != count) {
            ok = false;
            break;
        }
    }
    if (ferror(in)) {
        ok = false;
    }
    fclose(in);
    fclose(out);
    return ok;
}

static bool write_ledger_file(const char* path, const AppData* data,
                              char* error, int error_size) {
    StoreHeader header;
    FILE* file;
    memset(&header, 0, sizeof(header));
    strcpy(header.magic, STORE_LEDGER_MAGIC);
    header.version = STORE_VERSION;
    file = fopen(path, "wb");
    if (file == NULL) {
        store_set_error(error, error_size, "无法写入账本文件");
        return false;
    }
    if (fwrite(&header, sizeof(header), 1, file) != 1 ||
        fwrite(data, sizeof(*data), 1, file) != 1) {
        fclose(file);
        store_set_error(error, error_size, "账本写入失败");
        return false;
    }
    fclose(file);
    return true;
}

static bool read_ledger_file(const char* path, AppData* out,
                             char* error, int error_size, bool allow_missing = false) {
    StoreHeader header;
    FILE* file = fopen(path, "rb");
    if (file == NULL) {
        if (allow_missing && errno == ENOENT) {
            appdata_reset(out);
            return true;
        }
        store_set_error(error, error_size, "无法打开账本文件");
        return false;
    }
    if (fread(&header, sizeof(header), 1, file) != 1 ||
        memcmp(header.magic, STORE_LEDGER_MAGIC, 8) != 0 ||
        header.version != STORE_VERSION) {
        fclose(file);
        store_set_error(error, error_size, "账本文件损坏或版本不匹配");
        return false;
    }
    if (fread(out, sizeof(*out), 1, file) != 1) {
        fclose(file);
        store_set_error(error, error_size, "账本读取不完整");
        return false;
    }
    fclose(file);
    return true;
}

static bool write_settings_file(const AppStore* store, char* error, int error_size) {
    StoreHeader header;
    FILE* file;
    memset(&header, 0, sizeof(header));
    strcpy(header.magic, STORE_SETTINGS_MAGIC);
    header.version = STORE_VERSION;
    file = fopen(APP_STORE_DIR "/settings.dat", "wb");
    if (file == NULL) {
        store_set_error(error, error_size, "无法写入设置文件");
        return false;
    }
    if (fwrite(&header, sizeof(header), 1, file) != 1 ||
        fwrite(&store->settings, sizeof(store->settings), 1, file) != 1) {
        fclose(file);
        store_set_error(error, error_size, "设置写入失败");
        return false;
    }
    fclose(file);
    return true;
}

static bool read_settings_file(AppSettings* settings, char* error, int error_size) {
    StoreHeader header;
    FILE* file = fopen(APP_STORE_DIR "/settings.dat", "rb");
    if (file == NULL) {
        if (errno != ENOENT) {
            store_set_error(error, error_size, "无法读取设置文件");
            return false;
        }
        appsettings_reset(settings);
        return true;
    }
    if (fread(&header, sizeof(header), 1, file) != 1 ||
        memcmp(header.magic, STORE_SETTINGS_MAGIC, 8) != 0 ||
        header.version != STORE_VERSION) {
        fclose(file);
        store_set_error(error, error_size, "设置文件损坏或版本不匹配");
        return false;
    }
    if (fread(settings, sizeof(*settings), 1, file) != 1) {
        fclose(file);
        store_set_error(error, error_size, "设置读取不完整");
        return false;
    }
    fclose(file);
    return true;
}

static void read_current_ledger(char* out, int out_size) {
    FILE* file = fopen(APP_STORE_DIR "/current.txt", "r");
    out[0] = '\0';
    if (file != NULL) {
        if (fgets(out, out_size, file) != NULL) {
            strip_newline(out);
        }
        fclose(file);
    }
    if (out[0] == '\0') {
        snprintf(out, (size_t)out_size, "%s", "访客");
    }
}

static int read_ledger_names(char names[][APP_LEDGER_NAME_SIZE], int max_names) {
    FILE* file = fopen(APP_STORE_DIR "/ledgers.txt", "r");
    int count = 0;
    if (file != NULL) {
        while (count < max_names && fgets(names[count], APP_LEDGER_NAME_SIZE, file) != NULL) {
            strip_newline(names[count]);
            if (names[count][0] != '\0') {
                ++count;
            }
        }
        fclose(file);
    }
    if (count == 0) {
        snprintf(names[0], APP_LEDGER_NAME_SIZE, "%s", "访客");
        count = 1;
    }
    if (strcmp(names[0], "访客") != 0) {
        int i;
        for (i = count; i > 0 && i < max_names; --i) {
            memcpy(names[i], names[i - 1], APP_LEDGER_NAME_SIZE);
        }
        snprintf(names[0], APP_LEDGER_NAME_SIZE, "%s", "访客");
        if (count < max_names) {
            ++count;
        }
    }
    return count;
}

static bool write_ledger_names(char names[][APP_LEDGER_NAME_SIZE], int count) {
    FILE* file = fopen(APP_STORE_DIR "/ledgers.txt", "w");
    int i;
    if (file == NULL) {
        return false;
    }
    for (i = 0; i < count; ++i) {
        fprintf(file, "%s\n", names[i]);
    }
    fclose(file);
    return true;
}

static int find_ledger_index(const char* name) {
    char names[APP_STORE_MAX_LEDGERS][APP_LEDGER_NAME_SIZE];
    int count = read_ledger_names(names, APP_STORE_MAX_LEDGERS);
    int i;
    for (i = 0; i < count; ++i) {
        if (strcmp(names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

/**
 * 功能:
 *   1. 调用 appdata_reset(&store->data)：把 AppData 全部清零，并把
 *      next_task_id、next_schedule_id、next_time_record_id、next_note_id 都设为 1。
 *   2. 调用 appsettings_reset(&store->settings)：theme = THEME_CLEAR_SKY（0，晴空），
 *      background_path = ""，music_path = ""，music_enabled = false。
 *   3. 把 store->current_ledger 写成字符串 "访客"（即写入字符 '访'、'客'、'\0'）。
 * 参数: store 要初始化的存储对象
 * 返回值: void
 */
void store_init(AppStore* store) {
    if (store == NULL) {
        return;
    }
    memset(store, 0, sizeof(*store));
    appdata_reset(&store->data);
    appsettings_reset(&store->settings);
    snprintf(store->current_ledger, sizeof(store->current_ledger), "%s", "访客");
}

/**
 * 功能: 返回当前账本名字符串。
 * 参数: store 存储对象；为 NULL 时返回空串
 * 返回值: 当前账本名
 */
const char* store_current_ledger(const AppStore* store) {
    return store != NULL ? store->current_ledger : "";
}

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
bool store_load(AppStore* store, char* error, int error_size) {
    static AppData temporary;
    char current[APP_LEDGER_NAME_SIZE];
    char path[256];
    int index;
    if (store == NULL) {
        store_set_error(error, error_size, "存储对象为空");
        return false;
    }
    ensure_dirs();
    read_current_ledger(current, sizeof(current));
    index = find_ledger_index(current);
    if (index < 0) {
        store_set_error(error, error_size, "当前账本不存在");
        return false;
    }
    ledger_path(index, path, sizeof(path));
    if (!read_ledger_file(path, &temporary, error, error_size, index == 0)) {
        return false;
    }
    AppSettings settings;
    if (!read_settings_file(&settings, error, error_size)) {
        return false;
    }
    store->data = temporary;
    store->settings = settings;
    snprintf(store->current_ledger, sizeof(store->current_ledger), "%s", current);
    return true;
}

/**
 * 功能:
 *   1. 找到 current_ledger 在账本列表中的编号。
 *   2. 把 store->data 写入 data/ledger_<编号>.dat。
 *   3. 写失败时把原因写入 error。
 * 参数: store 当前存储对象；error 错误缓冲区；error_size 缓冲区大小
 * 返回值: 成功 true，失败 false
 */
bool store_save(AppStore* store, char* error, int error_size) {
    char path[256];
    int index;
    if (store == NULL) {
        store_set_error(error, error_size, "存储对象为空");
        return false;
    }
    ensure_dirs();
    index = find_ledger_index(store->current_ledger);
    if (index < 0) {
        store_set_error(error, error_size, "当前账本不存在");
        return false;
    }
    ledger_path(index, path, sizeof(path));
    return write_ledger_file(path, &store->data, error, error_size);
}

/**
 * 功能:
 *   1. 把 store->settings 写入 data/settings.dat。
 *   2. 只写设置，不写账本；失败时把原因写入 error。
 * 参数: store 当前存储对象；error 错误缓冲区；error_size 缓冲区大小
 * 返回值: 成功 true，失败 false
 */
bool store_save_settings(AppStore* store, char* error, int error_size) {
    if (store == NULL) {
        store_set_error(error, error_size, "存储对象为空");
        return false;
    }
    ensure_dirs();
    return write_settings_file(store, error, error_size);
}

/**
 * 功能:
 *   1. 读 data/ledgers.txt 得到账本名列表。
 *   2. out[0] 固定复制字符串 "访客"；out[1..] 按 data/ledgers.txt 顺序复制命名账本。
 *   3. 最多复制 max_out 条，返回实际数量。
 * 参数: store 存储对象；out 输出二维字符数组；max_out 最多输出条数
 * 返回值: 实际写入的账本名数量
 */
int store_list_ledgers(AppStore* store, char out[][APP_LEDGER_NAME_SIZE], int max_out) {
    char names[APP_STORE_MAX_LEDGERS][APP_LEDGER_NAME_SIZE];
    int count;
    int i;
    (void)store;
    if (out == NULL || max_out <= 0) {
        return 0;
    }
    count = read_ledger_names(names, APP_STORE_MAX_LEDGERS);
    if (count > max_out) {
        count = max_out;
    }
    for (i = 0; i < count; ++i) {
        memcpy(out[i], names[i], APP_LEDGER_NAME_SIZE);
    }
    return count;
}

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
                         char* error, int error_size) {
    char names[APP_STORE_MAX_LEDGERS][APP_LEDGER_NAME_SIZE];
    char path[256];
    AppData new_data;
    int count;
    int i;
    if (store == NULL || name == NULL || !gr_is_valid_ledger_name(name)) {
        store_set_error(error, error_size, "账本名不合法");
        return false;
    }
    ensure_dirs();
    count = read_ledger_names(names, APP_STORE_MAX_LEDGERS);
    for (i = 0; i < count; ++i) {
        if (strcmp(names[i], name) == 0) {
            store_set_error(error, error_size, "账本已存在");
            return false;
        }
    }
    if (count >= APP_STORE_MAX_LEDGERS) {
        store_set_error(error, error_size, "最多创建 8 个命名账本");
        return false;
    }
    if (copy_current) {
        new_data = store->data;
    } else {
        appdata_reset(&new_data);
    }
    ledger_path(count, path, sizeof(path));
    if (!write_ledger_file(path, &new_data, error, error_size)) {
        return false;
    }
    snprintf(names[count], APP_LEDGER_NAME_SIZE, "%s", name);
    ++count;
    if (!write_ledger_names(names, count)) {
        store_set_error(error, error_size, "账本列表写入失败");
        return false;
    }
    return true;
}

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
bool store_switch_ledger(AppStore* store, const char* name, char* error, int error_size) {
    static AppData temporary;
    char path[256];
    int index;
    if (store == NULL || name == NULL) {
        store_set_error(error, error_size, "账本名为空");
        return false;
    }
    if (strcmp(store->current_ledger, name) == 0) {
        return true;
    }
    ensure_dirs();
    index = find_ledger_index(name);
    if (index < 0) {
        store_set_error(error, error_size, "目标账本不存在");
        return false;
    }
    if (!store_save(store, error, error_size)) {
        return false;
    }
    ledger_path(index, path, sizeof(path));
    if (!read_ledger_file(path, &temporary, error, error_size)) {
        return false;
    }
    store->data = temporary;
    snprintf(store->current_ledger, sizeof(store->current_ledger), "%s", name);
    {
        FILE* file = fopen(APP_STORE_DIR "/current.txt", "w");
        if (file == NULL) {
            store_set_error(error, error_size, "当前账本记录写入失败");
            return false;
        }
        fprintf(file, "%s\n", name);
        fclose(file);
    }
    return true;
}

/**
 * 功能:
 *   1. 先调用 store_save 保存当前账本。
 *   2. 把当前 ledger_<编号>.dat 复制到 data/backups/ledger_<编号>_<时间>.dat。
 *   3. 把完整备份路径写入 out_path。
 * 参数: store 存储对象；out_path 备份路径输出；out_size 缓冲区大小；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool store_backup_ledger(AppStore* store, char* out_path, int out_size,
                         char* error, int error_size) {
    char source[256];
    char target[256];
    char prefix[64];
    int index;
    if (store == NULL || out_path == NULL || out_size <= 0) {
        store_set_error(error, error_size, "备份参数为空");
        return false;
    }
    index = find_ledger_index(store->current_ledger);
    if (index < 0) {
        store_set_error(error, error_size, "当前账本不存在");
        return false;
    }
    if (!store_save(store, error, error_size)) {
        return false;
    }
    ledger_path(index, source, sizeof(source));
    snprintf(prefix, sizeof(prefix), "ledger_%d", index);
    make_backup_path(prefix, target, sizeof(target));
    if (!copy_file(source, target)) {
        store_set_error(error, error_size, "备份文件复制失败");
        return false;
    }
    snprintf(out_path, (size_t)out_size, "%s", target);
    return true;
}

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
                          char* error, int error_size) {
    static AppData temporary;
    char current_path[256];
    char current_backup[256];
    int index;
    if (store == NULL || backup_path == NULL) {
        store_set_error(error, error_size, "恢复参数为空");
        return false;
    }
    if (!read_ledger_file(backup_path, &temporary, error, error_size)) {
        return false;
    }
    index = find_ledger_index(store->current_ledger);
    if (index < 0) {
        store_set_error(error, error_size, "当前账本不存在");
        return false;
    }
    if (!store_save(store, error, error_size)) {
        return false;
    }
    ledger_path(index, current_path, sizeof(current_path));
    make_backup_path("current_before_restore", current_backup, sizeof(current_backup));
    if (!copy_file(current_path, current_backup)) {
        store_set_error(error, error_size, "恢复前备份当前账本失败");
        return false;
    }
    store->data = temporary;
    return store_save(store, error, error_size);
}

/**
 * 功能:
 *   1. 按当前二进制格式读取 legacy_path（magic + version + AppData）。
 *   2. 读成功后把旧文件复制到 data/backups/legacy_<时间>.dat。
 *   3. 把旧数据写入当前账本；失败不覆盖旧文件。
 * 参数: store 存储对象；legacy_path 旧存档路径；error/error_size 错误信息
 * 返回值: 成功 true，失败 false
 */
bool store_migrate_legacy_save(AppStore* store, const char* legacy_path,
                               char* error, int error_size) {
    static AppData temporary;
    char backup[256];
    if (store == NULL || legacy_path == NULL) {
        store_set_error(error, error_size, "旧存档参数为空");
        return false;
    }
    if (!read_ledger_file(legacy_path, &temporary, error, error_size)) {
        store_set_error(error, error_size, "旧存档无法识别");
        return false;
    }
    make_backup_path("legacy", backup, sizeof(backup));
    if (!copy_file(legacy_path, backup)) {
        store_set_error(error, error_size, "旧存档副本保存失败");
        return false;
    }
    store->data = temporary;
    return store_save(store, error, error_size);
}
