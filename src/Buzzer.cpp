#include "Buzzer.h"
#include "driver/ledc.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>
#include "freertos/queue.h"

void Buzzer::stopSoundCallback(void *arg)
{
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}

void Buzzer::Init() {
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,
        .duty_resolution  = LEDC_TIMER_10_BIT,
        .timer_num        = LEDC_TIMER_0,
        .freq_hz          = 1000,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    // 2. Przypisanie timera do kanału i pinu GPIO 4
    ledc_channel_config_t ledc_channel = {
        .gpio_num       = BUZZER_PIN,
        .speed_mode     = LEDC_LOW_SPEED_MODE,
        .channel        = LEDC_CHANNEL_0,
        .intr_type      = LEDC_INTR_DISABLE,
        .timer_sel      = LEDC_TIMER_0,
        .duty           = 0, // DUTY = HOW LONG SQUARE FUNCTION STAYS HIGH
        .hpoint         = 0
    };
    ledc_channel_config(&ledc_channel);

    const esp_timer_create_args_t timer_args = {
        .callback = &Buzzer::stopSoundCallback,
        .name     = "sound_stop"
    };
    esp_timer_create(&timer_args, &soundTimer);

    soundQueue = xQueueCreate(4, sizeof(SoundEffect));
    xTaskCreate(&Buzzer::workerTask, "BuzzerTask", 2048, this, 5, nullptr);
}

void Buzzer::PlaySound(SoundEffect sfx, SoundPriority priority) {
    if (isPlaying && priority < activePriority) {
        return;
    }

    if (priority > activePriority) {
        xQueueReset(soundQueue);
    }

    activePriority = priority;
    isPlaying = true;
    xQueueSend(soundQueue, &sfx, 0);
}

void Buzzer::workerTask(void *pvParameters) {
    Buzzer *self = static_cast<Buzzer *>(pvParameters);
    SoundEffect currentSfx;

    while (true) {
        if (xQueueReceive(self->soundQueue, &currentSfx, portMAX_DELAY) == pdTRUE) {
            for (size_t index = 0; index < currentSfx.Length; index++) {
                // If a valid new sound arrived, stop playing the current one
                if (uxQueueMessagesWaiting(self->soundQueue) > 0) {
                    break;
                }

                uint32_t freq = currentSfx.Steps[index].FreqHz;
                uint32_t dur  = currentSfx.Steps[index].DurationMs;

                if (freq == 0) {
                    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
                } else {
                    ledc_set_freq(LEDC_LOW_SPEED_MODE, LEDC_TIMER_0, freq);
                    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 512);
                }
                ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);

                vTaskDelay(pdMS_TO_TICKS(dur));
            }

            if (uxQueueMessagesWaiting(self->soundQueue) == 0) {
                ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
                ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
                self->isPlaying = false;
                self->activePriority = SOUND_PRIORITY_LOW;
            }
        }
    }
}