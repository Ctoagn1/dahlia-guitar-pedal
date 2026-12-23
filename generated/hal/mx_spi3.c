/**
  ******************************************************************************
  * @file           : mx_spi3.c
  * @brief          : SPI3 Peripheral initialization
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the mx_stm32c5xx_hal_drivers_license.md file
  * in the same directory as the generated code.
  * If no mx_stm32c5xx_hal_drivers_license.md file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "mx_spi3.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private functions prototype------------------------------------------------*/
/* Exported variables by reference--------------------------------------------*/
static hal_i2s_handle_t hSPI3;
static hal_dma_node_t DMA_Node_SPI3_TX;
static hal_dma_node_t DMA_Node_SPI3_RX;
static hal_dma_handle_t hLPDMA1_CH0;
static hal_dma_handle_t hLPDMA1_CH1;
/******************************************************************************/
/* Exported functions for I2S in HAL layer */
/******************************************************************************/
hal_i2s_handle_t *mx_spi3_i2s_init(void)
{
  hal_i2s_slave_config_t i2s_config;

  if (HAL_I2S_Init(&hSPI3, HAL_I2S3) != HAL_OK)
  {
    return NULL;
  }

  HAL_RCC_SPI3_EnableClock();

  if (HAL_RCC_SPI3_SetKernelClkSource(HAL_RCC_SPI3_CLK_SRC_PCLK1) != HAL_OK)
  {
    return NULL;
  }

  i2s_config.mode = HAL_I2S_MODE_SLAVE_FULL_DUPLEX;
  i2s_config.standard = HAL_I2S_STANDARD_PHILIPS;
  i2s_config.data_format = HAL_I2S_DATA_FORMAT_32_BIT;
  i2s_config.clock_polarity = HAL_I2S_CLOCK_POLARITY_LOW;
  i2s_config.bit_order = HAL_I2S_MSB_FIRST;

  if (HAL_I2S_SLAVE_SetConfig(&hSPI3, &i2s_config) != HAL_OK)
  {
    return NULL;
  }

  if (HAL_I2S_SetFifoThreshold(&hSPI3, HAL_I2S_FIFO_THRESHOLD_1_DATA) != HAL_OK)
  {
    return NULL;
  }

  if (HAL_I2S_EnableIOSwap(&hSPI3) != HAL_OK)
  {
    return NULL;
  }

  /* ### SPI3 GPIO Configuration ########################### */
  /* GPIO Clocks activation */
  HAL_RCC_GPIOA_EnableClock();

  HAL_RCC_GPIOB_EnableClock();

  hal_gpio_config_t  gpio_config;

  /**
    [GPIO Pin] ------> [Signal Name]

       PA3     ------>   I2S3_SDO
    **/
  gpio_config.mode        = HAL_GPIO_MODE_ALTERNATE;
  gpio_config.output_type = HAL_GPIO_OUTPUT_PUSHPULL;
  gpio_config.pull        = HAL_GPIO_PULL_NO;
  gpio_config.speed       = HAL_GPIO_SPEED_FREQ_LOW;
  gpio_config.alternate   = HAL_GPIO_AF_6;
  HAL_GPIO_Init(HAL_GPIOA, HAL_GPIO_PIN_3, &gpio_config);

  /**
    [GPIO Pin] ------> [Signal Name]

       PA15    ------>   I2S3_WS
    **/
  gpio_config.mode        = HAL_GPIO_MODE_ALTERNATE;
  gpio_config.output_type = HAL_GPIO_OUTPUT_PUSHPULL;
  gpio_config.pull        = HAL_GPIO_PULL_UP;
  gpio_config.speed       = HAL_GPIO_SPEED_FREQ_LOW;
  gpio_config.alternate   = HAL_GPIO_AF_6;
  HAL_GPIO_Init(HAL_GPIOA, HAL_GPIO_PIN_15, &gpio_config);

  /**
    [GPIO Pin] ------> [Signal Name]

       PB1     ------>   I2S3_CK
    **/
  gpio_config.mode        = HAL_GPIO_MODE_ALTERNATE;
  gpio_config.output_type = HAL_GPIO_OUTPUT_PUSHPULL;
  gpio_config.pull        = HAL_GPIO_PULL_NO;
  gpio_config.speed       = HAL_GPIO_SPEED_FREQ_LOW;
  gpio_config.alternate   = HAL_GPIO_AF_4;
  HAL_GPIO_Init(HAL_GPIOB, HAL_GPIO_PIN_1, &gpio_config);

  /**
    [GPIO Pin] ------> [Signal Name]

       PB0     ------>   I2S3_SDI
    **/
  gpio_config.mode        = HAL_GPIO_MODE_ALTERNATE;
  gpio_config.output_type = HAL_GPIO_OUTPUT_PUSHPULL;
  gpio_config.pull        = HAL_GPIO_PULL_NO;
  gpio_config.speed       = HAL_GPIO_SPEED_FREQ_LOW;
  gpio_config.alternate   = HAL_GPIO_AF_5;
  HAL_GPIO_Init(HAL_GPIOB, HAL_GPIO_PIN_0, &gpio_config);

  /* Configure the DMA TX */

  if (HAL_DMA_Init(&hLPDMA1_CH0, HAL_LPDMA1_CH0) != HAL_OK)
  {
    return NULL;
  }

  HAL_RCC_LPDMA1_EnableClock();

  hal_dma_direct_xfer_config_t xfer_cfg_spi3_tx_dma;
  xfer_cfg_spi3_tx_dma.request         = HAL_LPDMA1_REQUEST_SPI3_TX;
  xfer_cfg_spi3_tx_dma.direction       = HAL_DMA_DIRECTION_MEMORY_TO_PERIPH;
  xfer_cfg_spi3_tx_dma.src_inc         = HAL_DMA_SRC_ADDR_INCREMENTED;
  xfer_cfg_spi3_tx_dma.dest_inc        = HAL_DMA_DEST_ADDR_FIXED;
  xfer_cfg_spi3_tx_dma.src_data_width  = HAL_DMA_SRC_DATA_WIDTH_WORD;
  xfer_cfg_spi3_tx_dma.dest_data_width = HAL_DMA_DEST_DATA_WIDTH_WORD;
  xfer_cfg_spi3_tx_dma.priority        = HAL_DMA_PRIORITY_LOW_WEIGHT_LOW;

  if (HAL_DMA_SetConfigPeriphLinkedListCircularXfer(&hLPDMA1_CH0, &DMA_Node_SPI3_TX, &xfer_cfg_spi3_tx_dma) != HAL_OK)
  {
    return NULL;
  }

  /* Enable the interruption for LPDMA1_CH0 */
  HAL_CORTEX_NVIC_SetPriority(LPDMA1_CH0_IRQn, HAL_CORTEX_NVIC_PREEMP_PRIORITY_0, HAL_CORTEX_NVIC_SUB_PRIORITY_0);
  HAL_CORTEX_NVIC_EnableIRQ(LPDMA1_CH0_IRQn);

  /* Link the Transmit DMA handle to the I2S handle */
  if (HAL_I2S_SetTxDMA(&hSPI3, &hLPDMA1_CH0) != HAL_OK)
  {
    return NULL;
  }

  /* Configure the DMA RX */

  if (HAL_DMA_Init(&hLPDMA1_CH1, HAL_LPDMA1_CH1) != HAL_OK)
  {
    return NULL;
  }

  HAL_RCC_LPDMA1_EnableClock();

  hal_dma_direct_xfer_config_t xfer_cfg_spi3_rx_dma;
  xfer_cfg_spi3_rx_dma.request         = HAL_LPDMA1_REQUEST_SPI3_RX;
  xfer_cfg_spi3_rx_dma.direction       = HAL_DMA_DIRECTION_PERIPH_TO_MEMORY;
  xfer_cfg_spi3_rx_dma.src_inc         = HAL_DMA_SRC_ADDR_FIXED;
  xfer_cfg_spi3_rx_dma.dest_inc        = HAL_DMA_DEST_ADDR_INCREMENTED;
  xfer_cfg_spi3_rx_dma.src_data_width  = HAL_DMA_SRC_DATA_WIDTH_WORD;
  xfer_cfg_spi3_rx_dma.dest_data_width = HAL_DMA_DEST_DATA_WIDTH_WORD;
  xfer_cfg_spi3_rx_dma.priority        = HAL_DMA_PRIORITY_LOW_WEIGHT_LOW;

  if (HAL_DMA_SetConfigPeriphLinkedListCircularXfer(&hLPDMA1_CH1, &DMA_Node_SPI3_RX, &xfer_cfg_spi3_rx_dma) != HAL_OK)
  {
    return NULL;
  }

  /* Enable the interruption for LPDMA1_CH1 */
  HAL_CORTEX_NVIC_SetPriority(LPDMA1_CH1_IRQn, HAL_CORTEX_NVIC_PREEMP_PRIORITY_0, HAL_CORTEX_NVIC_SUB_PRIORITY_0);
  HAL_CORTEX_NVIC_EnableIRQ(LPDMA1_CH1_IRQn);

  /* Link the Receive DMA handle to the I2S handle */
  if (HAL_I2S_SetRxDMA(&hSPI3, &hLPDMA1_CH1) != HAL_OK)
  {
    return NULL;
  }

  return &hSPI3;
}

void mx_spi3_i2s_deinit(void)
{
  (void)HAL_I2S_DeInit(&hSPI3);

  HAL_RCC_SPI3_Reset();

  HAL_RCC_SPI3_DisableClock();

  /* De-initialize all GPIOA pins associated with SPI3 */
  HAL_GPIO_DeInit(HAL_GPIOA, HAL_GPIO_PIN_3 | HAL_GPIO_PIN_15);

  /* De-initialize all GPIOB pins associated with SPI3 */
  HAL_GPIO_DeInit(HAL_GPIOB, HAL_GPIO_PIN_0 | HAL_GPIO_PIN_1);

  /* De-initialize the DMA channel */
  HAL_DMA_DeInit(&hLPDMA1_CH0);

  /* Disable the interruption for DMA */
  HAL_CORTEX_NVIC_DisableIRQ(LPDMA1_CH0_IRQn);

  /* De-initialize the DMA channel */
  HAL_DMA_DeInit(&hLPDMA1_CH1);

  /* Disable the interruption for DMA */
  HAL_CORTEX_NVIC_DisableIRQ(LPDMA1_CH1_IRQn);
 }

hal_i2s_handle_t *mx_spi3_i2s_gethandle(void)
{
  return &hSPI3;
}

/******************************************************************************/
/*                      LPDMA1 channel0 global interrupt                      */
/******************************************************************************/
void LPDMA1_CH0_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hLPDMA1_CH0);
}

/******************************************************************************/
/*                      LPDMA1 channel1 global interrupt                      */
/******************************************************************************/
void LPDMA1_CH1_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hLPDMA1_CH1);
}
