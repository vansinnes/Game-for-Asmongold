
#include <cassert>
#include <cmath>
#include <cstdio>
#include "Paint.h"
using namespace blast;
FILE *trace = nullptr;

void advance(Run &g, int held, int taps = 0, float aimX = 560, float aimY = 242)
{
    if (trace)
        std::fprintf(trace, "%d %d %.5f %.5f %d %.1f %.1f\n", held, taps, aimX, aimY, g.stage, g.x, g.y);
    g.update(dt, held, taps, aimX, aimY);
    g.render();
    assert(g.count > 0 && g.count < 2400);
}
void controls()
{
    Run g;
    advance(g, 0, Confirm);
    assert(g.mode == Running);
    advance(g, Left | Cut, Cut, 270, g.y - 22);
    assert(g.vx < 0 && g.face == 1 && g.slash > 0);
    advance(g, 0, Back);
    assert(g.mode == Paused);
    float px = g.x;
    advance(g, Right);
    assert(g.x == px);
    advance(g, 0, Back);
    g.start();
    for (int i = 0; i < 50; ++i)
        advance(g, Jump, i ? 0 : Jump);
    assert(g.y < 200 && g.air == 1);
    advance(g, Jump, Jump);
    assert(g.vy < 0 && !g.air);
    advance(g, Right, Dodge);
    assert(g.dash > 0);
    g.start();
    g.ne = 0;
    while (g.floorId == 0)
        advance(g, Right);
    advance(g, Right | Jump, Jump);
    assert(g.vy < 0 && g.air == 1);
    g.start();
    g.y = 264;
    g.vy = 220;
    g.floorId = -1;
    g.air = 0;
    for (int i = 0; i < 6; ++i)
        advance(g, Jump, i ? 0 : Jump);
    assert(g.vy < 0 && g.air == 1);
    for (int i = 0; i < 8; i++)
    {
        advance(g, 0);
        g.start();
        float dx = std::cos(i * pi / 4) * 56, dy = std::sin(i * pi / 4) * 56;
        g.shots[0] = {g.x + dx, g.y - 22 + dy, 0, 0, 2};
        g.shots[1] = {g.x - dx, g.y - 22 - dy, 0, 0, 2};
        advance(g, Cut, Cut, g.x + dx, g.y - 22 + dy);
        assert(g.shots[0].ttl <= 0 && g.shots[1].ttl > 0);
    }
    g.start();
    g.x = g.plats[7].x + 24;
    g.y = g.plats[7].y;
    advance(g, 0);
    assert(g.save == 7);
    g.y = 416;
    advance(g, 0);
    assert(g.mode == Dead);
    for (int i = 0; i < 50; i++)
        advance(g, 0);
    advance(g, 0, Confirm);
    assert(g.mode == Running && g.hp == 5 && g.floorId == 7);
}
bool route(Run &g, int takeoff, int second)
{
    int launched = -1, from = 0;
    for (int i = 0; i < 14000 && g.mode == Running; ++i)
    {
        auto q = g.plats[from];
        int hold = Cut, tap = 0;
        if (g.floorId >= 0)
        {
            from = g.floorId;
            launched = -1;
            q = g.plats[from];

            hold |= Right;
            if (from < g.np - 1 && g.x >= q.x + q.w - takeoff)
            {
                tap = Jump;
                launched = i;
            }
        }
        if (launched >= 0)
        {
            hold |= Jump;
            auto next = g.plats[from + 1];
            float target = next.x + ((next.type == 1 || next.type == 4) ? 94 : next.w * .34f);
            if (i - launched == second)
                tap = Jump;
            if (next.x - q.x - q.w >= 270 && i - launched == second + 46)
                tap = Dodge;
            if (g.x < target - 5)
                hold |= Right;
            if (g.x > target + 9)
                hold |= Left;
        }
        float a = g.x + 145, b = g.y - 22, dist = 10000;
        for (int j = 0; j < g.ne; j++)
        {
            auto v = g.enemies[j];
            if (!v.hp)
                continue;
            float dx = v.x - g.x, dy = v.y - g.y;
            if (dx * dx + dy * dy < dist)
            {
                a = v.x;
                b = v.y - 21;
                dist = dx * dx + dy * dy;
            }
        }
        if (g.y < b + 6 && dist > 1500)
            b = g.y - 6;
        advance(g, hold, tap, a - g.cam, b);
    }
    return g.mode == Cleared;
}
int main(int argc, char **argv)
{
    controls();
    if (argc == 2)
    {
        trace = std::fopen(argv[1], "w");
        assert(trace);
    }
    Run g;
    advance(g, 0, Confirm);
    for (int i = 0; i < 3; i++)
    {
        const bool cleared = route(g, 9, i == 1 ? 40 : 44);
        assert(cleared);
        printf("Stage %d cleared with %d hp and %d total kills\n", i + 1, g.hp, g.kills);
        for (int t = 0; t < 45; t++)
            advance(g, 0);
        advance(g, 0, Confirm);
        assert(g.stage == i + 1);
    }
    for (int t = 0; t < 9000 && g.mode == Running; ++t)
    {
        auto boss = g.enemies[0];
        float dx = boss.x - g.x;
        int action = Cut;
        if (mag(dx) > 76)
            action |= dx > 0 ? Right : Left;
        int dodge = (boss.attack > 0 && boss.pattern % 3 == 1 && mag(dx) < 122) ? Dodge : 0;
        advance(g, action, dodge, boss.x, boss.y - 42);
    }
    printf("Boss mode %d hp=%d enemy=%d score=%d\n", g.mode, g.hp, g.enemies[0].hp, g.score);
    assert(g.mode == Won);
    if (trace)
        std::fclose(trace);
}
