// 背景音乐播放（C 风格）；函数说明见 Music.h。
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>

#include "Music.h"

#pragma comment(lib, "winmm.lib")

static void music_close(void) {
    mciSendStringW(L"stop qjbgm", NULL, 0, NULL);
    mciSendStringW(L"close qjbgm", NULL, 0, NULL);
}

void music_sync(const AppStore* store) {
    wchar_t widePath[APP_PATH_SIZE];
    wchar_t command[1024];

    music_close();
    if (store == NULL ||
        !store->settings.music_enabled ||
        store->settings.music_path[0] == '\0') {
        return;
    }
    if (MultiByteToWideChar(CP_UTF8, 0, store->settings.music_path, -1,
                            widePath, APP_PATH_SIZE) <= 0) {
        return;
    }

    swprintf_s(command, 1024, L"open \"%s\" alias qjbgm", widePath);
    if (mciSendStringW(command, NULL, 0, NULL) != 0) {
        swprintf_s(command, 1024, L"open \"%s\" type mpegvideo alias qjbgm", widePath);
        if (mciSendStringW(command, NULL, 0, NULL) != 0) {
            swprintf_s(command, 1024, L"open \"%s\" type waveaudio alias qjbgm", widePath);
            if (mciSendStringW(command, NULL, 0, NULL) != 0) {
                return;
            }
        }
    }
    if (mciSendStringW(L"play qjbgm repeat", NULL, 0, NULL) != 0) {
        music_close();
    }
}
