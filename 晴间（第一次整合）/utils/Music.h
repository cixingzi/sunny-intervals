#pragma once

#include "AppStore.h"

/**
 * 功能:
 *   1. 检查 store 是否为空。
 *   2. music_enabled 为 true 且 music_path 非空时，用 MCI 打开并循环播放 WAV/MP3。
 *   3. 其他情况停止并关闭 MCI 音乐设备。
 * 参数: store 存储对象
 * 返回值: void
 */
void music_sync(const AppStore* store);
