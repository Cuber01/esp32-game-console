#include <cstdio>

#include "map.h"

#include "game.h"

char Map[MAP_HEIGHT][MAP_WIDTH];

void mapClear()
{
    for (int i = 0; i < MAP_HEIGHT; i++)
    {
        for (int j = 0; j < MAP_WIDTH; j++)
        {
            Map[i][j] = GROUND_SYMBOL;
        }
    }
}

void mapSet(int8_t x, int8_t y, char value)
{
    assert(IsInBounds(x, y));
    Map[y][x] = value;
}

char mapGetDefault(int8_t x, int8_t y, char defaultVal) {
    if (IsInBounds(x, y)) {
        return Map[y][x];
    }
    return defaultVal;
}

char mapGet(int8_t x, int8_t y)
{
    assert(IsInBounds(x, y));
    return Map[y][x];
}

bool IsInBounds(int8_t x, int8_t y)
{
    return (x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT);
}

bool IsInBounds(Point p)
{
    return IsInBounds(p.x, p.y);
}
