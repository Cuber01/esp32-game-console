#ifndef ESP32_GAME_CONSOLE_BUZZER_H
#define ESP32_GAME_CONSOLE_BUZZER_H
#include <atomic>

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
    uint8_t priority;
} SoundEffect;

const ToneStep TONE_APPLE[] = {
    {1047, 80},  // C6
    {1319, 80},  // E6
    {1568, 160}  // G6
};

const SoundEffect SOUND_APPLE = {
    .Steps = TONE_APPLE,
    .Length = sizeof(TONE_APPLE) / sizeof(ToneStep),
    .priority = 1
};

const ToneStep TONE_DEATH[] = {
    {220, 120},
    {0,   40},   // Silence gap
    {180, 220}
};

const SoundEffect SOUND_DEATH = {
    .Steps = TONE_DEATH,
    .Length = sizeof(TONE_DEATH) / sizeof(ToneStep),
    .priority = 2
};

const ToneStep TONE_STEP_LEFT[] = {
    {480, 12}
};
const ToneStep TONE_STEP_RIGHT[] = {
    {540, 12}
};

const SoundEffect SOUND_STEP_LEFT  = {
    .Steps = TONE_STEP_LEFT,
    .Length = 1,
    .priority = 0
};

const SoundEffect SOUND_STEP_RIGHT = {
    .Steps = TONE_STEP_RIGHT,
    .Length = 1,
    .priority = 0
};

#define BUZZER_PIN 4

enum SoundPriority : uint8_t {
    SOUND_PRIORITY_LOW    = 0,
    SOUND_PRIORITY_NORMAL = 1,
    SOUND_PRIORITY_HIGH   = 2
};

class Buzzer {
public:
    void Init();
    void PlaySound(SoundEffect sfx, SoundPriority priority);

private:
    static void stopSoundCallback(void *arg);
    static void workerTask(void *pvParameters);

    esp_timer_handle_t soundTimer = nullptr;
    QueueHandle_t soundQueue = nullptr;
    std::atomic<bool> isPlaying{false};
    std::atomic<uint8_t> activePriority{SOUND_PRIORITY_LOW};
};

#endif //ESP32_GAME_CONSOLE_BUZZER_H
