#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include <FreeRTOSConfig.h>
#include "driver/ledc.h"
#include "esp_adc/adc_oneshot.h"
#include "freertos/idf_additions.h"
#include "driver/gpio.h"
#include "hal/adc_types.h"
#include <stdbool.h>
#include <unistd.h>
# define LED 48
# define GPIO_OUTPUTone GPIO_NUM_17
# define GPIO_OUTPUTtwo GPIO_NUM_12
# define GPIO_PWM GPIO_NUM_18
# define ADC_ONE ADC_CHANNEL_0
volatile int Duty=0;

void vTaskReadPin(void *pvParameters)
{
	adc_oneshot_unit_handle_t Pinread;
	adc_oneshot_unit_init_cfg_t config =
	{
		.unit_id = ADC_UNIT_1, 
	};
	
	adc_oneshot_new_unit( &config,&Pinread);
	
	adc_oneshot_chan_cfg_t channel_config={
		.atten = ADC_ATTEN_DB_12,
		.bitwidth = ADC_BITWIDTH_12,
	};
	
	adc_oneshot_config_channel(Pinread, ADC_ONE, &channel_config);
	
	while(1)
	{
		int read_pot;
		int width = 4095;
		adc_oneshot_read(Pinread,ADC_ONE,&read_pot);
		float read_volt = (read_pot*3.3)/width;
		Duty = read_pot;
		printf("\nPotentiometer = %d \t The potentiometer Voltage = %0.1fVolt \t Duty = %d\n", read_pot,read_volt,Duty);
        vTaskDelay(pdMS_TO_TICKS(500));	
	}
}

void vTaskBrightness(void *pvParameters)
{
	ledc_timer_config_t timer =
	    {
	        .speed_mode = LEDC_LOW_SPEED_MODE,
	        .timer_num = LEDC_TIMER_0,
	        .duty_resolution = LEDC_TIMER_12_BIT,
	        .freq_hz = 5000,
	        .clk_cfg = LEDC_AUTO_CLK
	    };

	    ledc_timer_config(&timer);

	    ledc_channel_config_t channel =
	    {
	        .gpio_num = GPIO_PWM,
	        .speed_mode = LEDC_LOW_SPEED_MODE,
	        .channel = LEDC_CHANNEL_0,
	        .timer_sel = LEDC_TIMER_0,
	        .duty = 0,
	        .hpoint = 0
	    };

	    ledc_channel_config(&channel);

	    while(1)
	    {
	        ledc_set_duty(
	            LEDC_LOW_SPEED_MODE,
	            LEDC_CHANNEL_0,
	            Duty);

	        ledc_update_duty(
	            LEDC_LOW_SPEED_MODE,
	            LEDC_CHANNEL_0);

	        vTaskDelay(pdMS_TO_TICKS(20));
	    }
}

void app_main(void)
{
	xTaskCreatePinnedToCore(vTaskReadPin,"Task to read potentiometer",4096,NULL,3,NULL,1);
	xTaskCreatePinnedToCore(vTaskBrightness,"PWM LED",4096,NULL,3,NULL,0);
}

