#include "game.h"

#include <FreeRTOSConfig.h>
#include <portmacro.h>

#include "controller.h"
#include "apples.h"
#include "Buzzer.h"
#include "snake.h"
#include "map.h"

GameState gameState = GAME_STATE_START;
int frameCounter = 0;

Buzzer sfx = Buzzer();

void handleInput(char input, bool grow);
void draw()
{
    if (IsInBounds(CurrentApple)) {
        mapSet(CurrentApple.x, CurrentApple.y, APPLE_SYMBOL);
    }
    placeSnakeOnMap();
}

void updateRunning(InputKeys input)
{
    mapClear();

    const Point& head = SnakeParts.GetHead();
    bool grow = false;

    if (CurrentApple.x == head.x && CurrentApple.y == head.y) {
        ApplesEaten += 1;
        sfx.PlaySound(SOUND_APPLE, SOUND_PRIORITY_NORMAL);
        appleRemove();
        createApple(calculateApplePos());
        grow = true;
    } else {
        sfx.PlaySound(frameCounter % 2 == 0 ? SOUND_STEP_RIGHT : SOUND_STEP_LEFT, SOUND_PRIORITY_LOW);
    }

    frameCounter = (frameCounter + 1) % 10;

    snakeMove(input, grow);

    draw();
}

void gameReset()
{
    ApplesEaten = 0;
    frameCounter = 0;
    mapClear();
    snakeInit();
    createApple(calculateApplePos());
    gameState = GAME_STATE_START;
}

void gameLoop()
{
    InputKeys key = ControllerGetLastKeyPressed();
    switch (gameState) {
        case GAME_STATE_START: {
            draw();

            if (key != INPUT_NONE && key != INPUT_PRESS) {
                gameState = GAME_STATE_RUNNING;
                updateRunning(key);
            }

            break;
        }

        case GAME_STATE_RUNNING: {
            updateRunning(key);
            break;
        }

        case GAME_STATE_DIED: {
            if (key == INPUT_PRESS) {
                gameReset();
            }
            break;
        }
    }
}

void gameInit()
{
    sfx.Init();
    ControllerInit();
    gameReset();
}

void EndGame() {
    gameState = GAME_STATE_DIED;
    sfx.PlaySound(SOUND_DEATH, SOUND_PRIORITY_HIGH);
}




