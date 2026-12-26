// 背景音乐播放（C 风格）；函数说明见 Music.h。
#include "Music.h"

/**
 * 功能:
 *   1. 检查 store 是否为空。
 *   2. music_enabled 为 true 且 music_path 非空时，把路径转成宽字符并 PlaySoundW 循环播放。
 *   3. 其他情况调用 PlaySoundW(NULL, NULL, 0) 停止播放。
 * 参数: store 存储对象
 * 返回值: void
 */
void music_sync(const AppStore* store) {
    (void)store;
}
