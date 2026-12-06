#include "apples.h"
#include "game.h"
#include "map.h"
#include "screen_driver/Colors.h"
#include "screen_driver/ST7789.h"
#include <stdio.h>
#include <driver/gpio.h>

#include "Buzzer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


int frameDelay = 100;

ST7789 gfx = ST7789();

void renderFrame() {
    gfx.DrawText(0, 4, "APPLES: ");
    char applesBuffer[8];
    sprintf(applesBuffer, "%d", ApplesEaten);
    gfx.DrawText(72, 4, applesBuffer);

    gfx.DrawRect(0, MAP_BLOCK_SIZE, SCREEN_WIDTH, SCREEN_HEIGHT - MAP_BLOCK_SIZE, WHITE);
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            char cell = mapGet(x, y);
            if (cell == APPLE_SYMBOL) {
                gfx.DrawRect(x * MAP_BLOCK_SIZE, (y + 1) * MAP_BLOCK_SIZE, MAP_BLOCK_SIZE, MAP_BLOCK_SIZE, RED);
            } else if (cell == SNAKE_HEAD_SYMBOL) {
                gfx.DrawRect(x * MAP_BLOCK_SIZE, (y + 1) * MAP_BLOCK_SIZE, MAP_BLOCK_SIZE, MAP_BLOCK_SIZE, DARK_GREEN);
            } else if (cell == SNAKE_SYMBOL) {
                gfx.DrawRect(x * MAP_BLOCK_SIZE, (y + 1) * MAP_BLOCK_SIZE, MAP_BLOCK_SIZE, MAP_BLOCK_SIZE, GREEN);
            }
        }
    }
}

void mainInit() {
    printf("Hello! ST77xx TFT Test");
    gfx.Init(renderFrame);
    gameInit();
}

void mainLoop() {
    while (true) {
        gameLoop();
        gfx.Update();
        vTaskDelay(pdMS_TO_TICKS(frameDelay));
    }
}

extern "C" void app_main(void) {
    mainInit();
    while (true) {
        mainLoop();
    }
}


