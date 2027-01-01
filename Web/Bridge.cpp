#include "Paint.h"
extern "C"
{
    void *memset(void *ptr, int c, unsigned n)
    {
        auto p = (volatile unsigned char *)ptr;
        while (n--)
            *p++ = c;
        return ptr;
    }
    void *memcpy(void *dst, const void *src, unsigned n)
    {
        auto p = (volatile unsigned char *)dst;
        auto s = (const unsigned char *)src;
        while (n--)
            *p++ = *s++;
        return dst;
    }
    blast::Run game;
    int tick(float dt, int keys, int taps, float mx, float my)
    {
        game.update(dt, keys, taps, mx, my);
        game.render();
        return game.count;
    }
    blast::Quad *commands()
    {
        return game.list;
    }
    int mode()
    {
        return game.mode;
    }
    int audioFlags()
    {
        int f = game.sounds | (game.muted ? 65536 : 0);
        game.sounds = 0;
        return f;
    }
    int expand()
    {
        bool f = game.fullscreen;
        game.fullscreen = false;
        return f;
    }
}
