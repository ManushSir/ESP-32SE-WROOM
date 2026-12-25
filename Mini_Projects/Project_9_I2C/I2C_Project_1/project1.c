#include<stdio.h>
#include "freertos/FreeRTOS.h"
#include "driver/i2c_master.h"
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

# define GPIO_SDA GPIO_NUM_40 /* this is the Data */
# define GPIO_SCL GPIO_NUM_39 /* This is the clock */

void vTask_I2C(*pvParameters){
i2c_master_bus_handle_t bus;/*This is a data type provided by ESP-IDF.It represents a handle used to access an I2C master bus.bus is the variable name.*/
i2c_master_bus_config_t setting = {0};/*i2c_master_bus_config_t is a structure defined by ESP-IDF.
setting is the variable name.{0} initializes the structure's members to zero*/
setting.i2c_port = I2C_NUM_0;/*selects the I2C controller.Access the i2c_port member inside the config structure.
The ESP32-S3 has two I2C controllers:
I2C_NUM_0
I2C_NUM_1
I am selecting controller 0.*/
setting.sda_io_num = GPIO_SDA;/*The dot (.) is a C operator used to access a member of a structure.*/
setting.scl_io_num = GPIO_SCL;/*This selects the clock source used by the I2C controller.I2C_CLK_SRC_DEFAULT tells ESP-IDF to select the default clock source.*/
setting.clk_source = I2C_CLK_SRC_DEFAULT;
setting.glitch_ignore_cnt = 7;/*This configures the I2C hardware's glitch filter. A glitch is a very short, unwanted change in an electrical signal.The filter helps ignore short disturbances. 7 is a commonly used configuration value in ESP-IDF examples.It does not mean seven milliseconds.*/
setting.flags.enable_internal_pullup = true;/*This enables the ESP32-S3's internal pull-up resistors for the I2C pins.I2C signals need pull-up resistors because the bus uses open-drain signaling.For reliable communication, external pull-up resistors, such as 4.7 kΩ to 3.3V, are recommended.*/
ESP_ERROR_CHECK(i2c_new_master_bus(&config, &bus));/*&config:The & operator gives the memory address of config.The function reads your configuration from that address.
&bus :This gives the address of the bus variable.The function uses it to return the initialized bus handle.
ESP_ERROR_CHECK():This checks whether initialization succeeded. If an error occurs, it reports the error and aborts execution.*/
}

