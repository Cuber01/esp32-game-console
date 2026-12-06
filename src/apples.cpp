#include <stdio.h>
#include "esp_random.h"
#include "game.h"
#include "map.h"
#include "apples.h"
#include "graphics.h"
#include "snake.h"

Point CurrentApple = (Point){.x = -1, .y = -1};
int ApplesEaten = 0;

static bool isSnakeAt(int8_t x, int8_t y)
{
    for (std::size_t i = 0; i < SnakeParts.Size(); i++) {
        const Point& part = SnakeParts[i];
        if (part.x == x && part.y == y) {
            return true;
        }
    }
    return false;
}

Point calculateApplePos()
{
    int8_t apple_x = 0;
    int8_t apple_y = 0;
    do {
        apple_x = static_cast<int8_t>(esp_random() % MAP_WIDTH);
        apple_y = static_cast<int8_t>(esp_random() % MAP_HEIGHT);
    } while (isSnakeAt(apple_x, apple_y));

    assert(IsInBounds(apple_x, apple_y));
    return (Point){ .x = apple_x, .y = apple_y };
}

void createApple(Point applePos)
{
    CurrentApple = applePos;
}

void appleRemove()
{
    CurrentApple = (Point){.x = -1, .y = -1};
}
