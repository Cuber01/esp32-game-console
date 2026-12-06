#include "game.h"
#include "snake.h"

#include "fixed_circular_queue.h"
#include "map.h"
#include "controller.h"

FixedCircularQueue<Point, MAX_SNAKES> SnakeParts = FixedCircularQueue<Point, MAX_SNAKES>();
static InputKeys current_direction = INPUT_NONE;

bool snakeCollision(Point& nextPos);

void placeSnakeOnMap()
{
    for (std::size_t i = 0; i < SnakeParts.Size(); i++) {
        const Point& point = SnakeParts[i];
        mapSet(point.x, point.y, SNAKE_SYMBOL);
    }

    if (SnakeParts.Size() > 0) {
        const Point& head = SnakeParts.GetHead();
        mapSet(head.x, head.y, SNAKE_HEAD_SYMBOL);
    }
}

void snakeInit()
{
    SnakeParts = FixedCircularQueue<Point, MAX_SNAKES>();
    current_direction = INPUT_NONE;

    SnakeParts.PushHead((Point){.x = 1, .y = 3});
    SnakeParts.PushHead((Point){.x = 2, .y = 3});
    SnakeParts.PushHead((Point){.x = 3, .y = 3});
    SnakeParts.PushHead((Point){.x = 4, .y = 3});
    SnakeParts.PushHead((Point){.x = 5, .y = 3});
    SnakeParts.PushHead((Point){.x = 6, .y = 3});
    SnakeParts.PushHead((Point){.x = 7, .y = 3});
    SnakeParts.PushHead((Point){.x = 8, .y = 3});
}

void snakePerformMove(Point& nextPos, const int8_t x, const int8_t y) {
    nextPos.x += x;
    nextPos.y += y;
    if (nextPos.x == MAP_WIDTH) {
        nextPos.x = 0;
    }

    if (nextPos.y == MAP_HEIGHT) {
        nextPos.y = 0;
    }

    if (nextPos.y == -1) {
        nextPos.y = MAP_HEIGHT-1;
    }

    if (nextPos.x == -1) {
        nextPos.x = MAP_WIDTH - 1;
    }
}

void snakeMove(InputKeys direction, bool grow)
{


    Point nextPosition = SnakeParts.GetHead();

    // Fix for edge case bug that happens when starting the game
    if (current_direction == INPUT_NONE && direction == INPUT_LEFT) {
        direction = INPUT_NONE;
    }

    if     (direction == INPUT_NONE
        || (direction == INPUT_PRESS)
        || (direction == INPUT_RIGHT && current_direction == INPUT_LEFT)
        || (direction == INPUT_LEFT && current_direction == INPUT_RIGHT)
        || (direction == INPUT_FORWARD && current_direction == INPUT_BACKWARD)
        || (direction == INPUT_BACKWARD && current_direction == INPUT_FORWARD))
    {
        direction = current_direction;
    }

    switch (direction)
    {
        case INPUT_LEFT:
            snakePerformMove(nextPosition, -1, 0);
            break;
        case INPUT_RIGHT:
            snakePerformMove(nextPosition, 1, 0);
            break;
        case INPUT_FORWARD:
            snakePerformMove(nextPosition, 0, -1);
            break;
        case INPUT_BACKWARD:
            snakePerformMove(nextPosition, 0, 1);
            break;
        default:
            break;
    };

    if (direction != INPUT_NONE)
    {
        if (snakeCollision(nextPosition)) {
            EndGame();
        }

        SnakeParts.PushHead(nextPosition);

        if (!grow)
        {
            SnakeParts.PopTail();
        }

        current_direction = direction;
    }
}


bool snakeCollision(Point& nextPos)
{
    for (std::size_t i = 1; i < SnakeParts.Size(); i++) {
        const Point& part = SnakeParts[i];
        if (&part != &SnakeParts.GetHead() && nextPos.x == part.x && nextPos.y == part.y) {
            return true;
        }
    }

    return false;
}
