#include<stdio.h>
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
# define GPIO_SDA GPIO_NUM_40
# define GPIO_SCL GPIO_NUM_39 # This is the clock

