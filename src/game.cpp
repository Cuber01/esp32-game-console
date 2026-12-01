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
   placeSnakeOnMap();
   mapSet(CurrentApple.x, CurrentApple.y, APPLE_SYMBOL);
}


void updateRunning(InputKeys input)
{
    mapClear();

    Point& snakePostition = SnakeParts.GetHead();
    bool grow = false;

    if (CurrentApple.x == snakePostition.x && CurrentApple.y == snakePostition.y) {
        ApplesEaten += 1;
        sfx.PlaySound(SOUND_APPLE);
        appleRemove();
        createApple(calculateApplePos());
        grow = true;
    } else {
        sfx.PlaySound(frameCounter % 2 == 0 ? SOUND_STEP_RIGHT : SOUND_STEP_LEFT);
    }

    frameCounter++;
    if (frameCounter == 10) {
        frameCounter = 0;
    }

    snakeMove(input, grow);

    draw();
}

void gameLoop()
{
    InputKeys key = ControllerGetLastKeyPressed();
    switch (gameState) {
        case GAME_STATE_START: {
            draw();

            if (key != INPUT_NONE) {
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
                // RESTART GAME
            }
            break;
        }
    }
}

void gameInit()
{
    sfx.Init();
    ControllerInit();
    snakeInit();
    createApple(calculateApplePos());
}

void EndGame() {
    gameState = GAME_STATE_DIED;
    sfx.PlaySound(SOUND_DEATH);
}




