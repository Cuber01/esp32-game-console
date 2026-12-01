#ifndef GAME_CONSOLE_GAME_H
#define GAME_CONSOLE_GAME_H

typedef struct
{
    int x;
    int y;
} Point;

enum GameState {
    GAME_STATE_START,
    GAME_STATE_RUNNING,
    GAME_STATE_DIED
};

void gameLoop();
void gameInit();
void EndGame();

#endif // GAME_CONSOLE_GAME_H
