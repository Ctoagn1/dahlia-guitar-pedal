/**
  ******************************************************************************
  * file           : main.c
  * brief          : Main program body
  *                  Calls target system initialization then loop in main.
  ******************************************************************************
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32c5xx_hal_gpio.h"
#include "stm32c5xx_hal_i2c.h"
#include "mx_i2c1.h"
#include "mx_spi3.h"
#include "stm32c5xx_hal_i2s.h"
#include <stdint.h>
#include <math.h>

#define TABLE_LEN 48
static int32_t sine[TABLE_LEN];
static uint32_t phase = 0;


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define PCM_ADDR (0x46 << 1)
#define FRAMES 32
#define HALF_BYTES (FRAMES*2)
#define TOTAL_BYTES (FRAMES*4)
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private functions prototype -----------------------------------------------*/

/**
  * brief:  The application entry point.
  * retval: none but we specify int to comply with C99 standard
  */

static volatile int ready = -1; 
static int32_t rx[TOTAL_BYTES], tx[TOTAL_BYTES];
static int pcm3060_write (hal_i2c_handle_t *handle, uint8_t reg, uint8_t data){
  return HAL_I2C_MASTER_MemWrite(handle, PCM_ADDR, reg, HAL_I2C_MEM_ADDR_8BIT, &data, 1, 100);
}

static int pcm3060_read (hal_i2c_handle_t *handle, uint8_t reg, uint8_t* data){
  return HAL_I2C_MASTER_MemRead(handle, PCM_ADDR, reg, HAL_I2C_MEM_ADDR_8BIT, data, 1, 100);
}

int main(void)
{

  if (mx_system_init() != SYSTEM_OK)
  {
    return (-1);
  }
  else
  {
    for (int n = 0; n < TABLE_LEN; n++) {
      sine[n] = (int32_t)(214000000.0f * sinf(6.2831853f * n / TABLE_LEN));
    }

    hal_i2s_handle_t* hi2s3 = mx_spi3_i2s_gethandle();

    HAL_GPIO_WritePin(HAL_GPIOB, HAL_GPIO_PIN_4, HAL_GPIO_PIN_SET ); //disable reset
    hal_i2c_handle_t* hi2c1 = mx_i2c1_i2c_gethandle();
    if( pcm3060_write(hi2c1, 67, 0b00100000) != HAL_OK) while (1); //make DAC master
    if( pcm3060_write(hi2c1, 64, 0b11000001) != HAL_OK) while (1); //enable DAC/ADC
    
    uint8_t conf1, conf2;
    pcm3060_read(hi2c1, 67, &conf1);
    pcm3060_read(hi2c1, 64, &conf2);
    
    if(HAL_I2S_TransmitReceive_DMA(hi2s3, tx, rx, 128) != HAL_OK) while (1);
    


      
      
    while (1) {

      if (ready >= 0) {
        int start = ready;
        ready = -1;
        ///*
        for (int i = start; i < start + HALF_BYTES; i++) {
          tx[i] = rx[i];              // bypass; effects go here
        }
        //*/
        /*
        for (int i = start; i < start + HALF_BYTES; i += 2) {
          tx[i]     = sine[phase];   // left
          tx[i + 1] = sine[phase];   // right
          phase = (phase + 1) % TABLE_LEN;
        }
        */
      }
      HAL_GPIO_WritePin(HAL_GPIOB, HAL_GPIO_PIN_2, HAL_GPIO_ReadPin(HAL_GPIOA, HAL_GPIO_PIN_5)); 
    }
  }
} /* end main */

void HAL_I2S_TxRxHalfCpltCallback(hal_i2s_handle_t *hi2s){
  ready = 0;
}
void HAL_I2S_TxRxCpltCallback(hal_i2s_handle_t *hi2s){
  ready = HALF_BYTES;
}