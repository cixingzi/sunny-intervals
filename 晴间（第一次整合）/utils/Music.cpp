// 背景音乐播放（C 风格）；函数说明见 Music.h。
#include "Music.h"
#include <mmsystem.h>
#include <cstring>
#pragma comment(lib, "winmm.lib")

void music_sync(const AppStore* store)
{
    if (store == nullptr)
    {
        PlaySoundW(NULL, NULL, 0);
        return;
    }

    if (store->music_enabled &&
        store->music_path != nullptr &&
        store->music_path[0] != '\0')
    {
        int wlen = MultiByteToWideChar(CP_UTF8, 0,
            store->music_path, -1, NULL, 0);
        if (wlen > 0)
        {
            wchar_t* wpath = new wchar_t[wlen];
            MultiByteToWideChar(CP_UTF8, 0, store->music_path, -1, wpath, wlen);
            // 循环 + 异步，避免卡死
            PlaySoundW(wpath, NULL, SND_FILENAME | SND_LOOP | SND_ASYNC);
            delete[] wpath;
        }
    }
    else
    {
        PlaySoundW(NULL, NULL, 0);
    }

    (void)store;
}
