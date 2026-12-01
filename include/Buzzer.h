//
// Created by cubeq on 12/1/26.
//

#ifndef ESP32_GAME_CONSOLE_BUZZER_H
#define ESP32_GAME_CONSOLE_BUZZER_H
#include "driver/ledc.h"
#include "esp_timer.h"

#define BUZZER_PIN 4

class Buzzer {
    esp_timer_handle_t soundTimer = nullptr;
    static void stopSoundCallback(void *arg);
    void playSound(uint32_t freqHz, uint32_t durationMs);
public:
    void Init();
    void PlayAppleSound();
    void PlayDeathSound();
};

#endif //ESP32_GAME_CONSOLE_BUZZER_H
