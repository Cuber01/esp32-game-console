#include "Buzzer.h"
#include "driver/ledc.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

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
        .duty           = 0,
        .hpoint         = 0
    };
    ledc_channel_config(&ledc_channel);

    const esp_timer_create_args_t timer_args = {
        .callback = &Buzzer::stopSoundCallback,
        .name     = "sound_stop"
    };
    esp_timer_create(&timer_args, &soundTimer);
}

void Buzzer::PlayAppleSound() {
    playSound(1000, 200);
}

void Buzzer::PlayDeathSound() {
    playSound(2000, 200);
}


void Buzzer::playSound(uint32_t freqHz, uint32_t durationMs) {
    esp_timer_stop(soundTimer);

    ledc_set_freq(LEDC_LOW_SPEED_MODE, LEDC_TIMER_0, freqHz);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 512);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);

    // esp_timer takes microseconds, so multiply ms by 1000
    esp_timer_start_once(soundTimer, (uint64_t)durationMs * 1000);
}