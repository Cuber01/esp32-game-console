#ifndef ESP32_GAME_CONSOLE_BUZZER_H
#define ESP32_GAME_CONSOLE_BUZZER_H
#include "driver/ledc.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

typedef struct {
    uint32_t FreqHz;
    uint32_t DurationMs;
} ToneStep;

typedef struct {
    const ToneStep *Steps;
    size_t Length;
} SoundEffect;

const ToneStep TONE_APPLE[] = {
    {1047, 80},  // C6
    {1319, 80},  // E6
    {1568, 160}  // G6
};

const SoundEffect SOUND_APPLE = {
    .Steps = TONE_APPLE,
    .Length = sizeof(TONE_APPLE) / sizeof(ToneStep)
};

const ToneStep TONE_DEATH[] = {
    {220, 120},
    {0,   40},   // Silence gap
    {180, 220}
};

const SoundEffect SOUND_DEATH = {
    .Steps = TONE_DEATH,
    .Length = sizeof(TONE_DEATH) / sizeof(ToneStep)
};

#define BUZZER_PIN 4

class Buzzer {
    esp_timer_handle_t soundTimer = nullptr;
    QueueHandle_t soundQueue = nullptr;

    static void stopSoundCallback(void *arg);

public:
    void Init();

    static void workerTask(void *pvParameters);
    void PlaySound(SoundEffect sfx);
};

#endif //ESP32_GAME_CONSOLE_BUZZER_H
