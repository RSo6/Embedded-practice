
/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

#include <stdio.h>

#include "ssd1306.h"
#include "ssd1306_fonts.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define AHT10_ADDRESS          (0x38U << 1)
#define AHT10_INIT_CMD         0xE1U
#define AHT10_MEASURE_CMD      0xACU
#define AHT10_TIMEOUT_MS       100U
#define AHT10_MEASURE_WAIT_MS  80U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */
static HAL_StatusTypeDef AHT10_Init(void);
static HAL_StatusTypeDef AHT10_Read(float *temperature, float *humidity);
static void DisplayMeasurements(float temperature, float humidity);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
  ssd1306_Init();

  if (AHT10_Init() != HAL_OK)
  {
      ssd1306_Fill(Black);
      ssd1306_SetCursor(0, 20);
      ssd1306_WriteString("AHT10 ERROR", Font_7x10, White);
      ssd1306_UpdateScreen();

      Error_Handler();
  }

  // ssd1306_SetCursor(1,15);
  // ret_val = ssd1306_WriteString("Mitsubishi", Font_11x18, White);
  // ssd1306_SetCursor(1,35);
  // ret_val = ssd1306_WriteString("Evolution", Font_11x18, White);
  // ssd1306_UpdateScreen();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    float temperature;
    float humidity;

    if (AHT10_Read(&temperature, &humidity) == HAL_OK)
    {
        DisplayMeasurements(temperature, humidity);
    }
    else
    {
        ssd1306_Fill(Black);
        ssd1306_SetCursor(0, 20);
        ssd1306_WriteString("SENSOR ERROR", Font_7x10, White);
        ssd1306_UpdateScreen();
    }

    HAL_Delay(1000);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 400000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
static HAL_StatusTypeDef AHT10_Init(void)
{
    uint8_t status;
    uint8_t init_cmd[3] = {AHT10_INIT_CMD, 0x08, 0x00};

    // Check whether the sensor responds to its I2C address
    if (HAL_I2C_IsDeviceReady(&hi2c1, AHT10_ADDRESS,
                              3, AHT10_TIMEOUT_MS) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // Allow the sensor to power up
    HAL_Delay(40);

    // Read sensor status
    if (HAL_I2C_Master_Receive(&hi2c1, AHT10_ADDRESS,
                               &status, 1, AHT10_TIMEOUT_MS) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // Bit 3 indicates whether calibration is enabled
    if (!(status & 0x08U))
    {
        if (HAL_I2C_Master_Transmit(&hi2c1, AHT10_ADDRESS,
                                    init_cmd, 3, AHT10_TIMEOUT_MS) != HAL_OK)
        {
            return HAL_ERROR;
        }

        HAL_Delay(10);

        if (HAL_I2C_Master_Receive(&hi2c1, AHT10_ADDRESS,
                                   &status, 1, AHT10_TIMEOUT_MS) != HAL_OK)
        {
            return HAL_ERROR;
        }

        if (!(status & 0x08U))
        {
            return HAL_ERROR;
        }
    }

    return HAL_OK;
}


static HAL_StatusTypeDef AHT10_Read(float *temperature, float *humidity)
{
    uint8_t measure_cmd[3] = {AHT10_MEASURE_CMD, 0x33, 0x00};
    uint8_t data[6];

    if (temperature == NULL || humidity == NULL)
    {
        return HAL_ERROR;
    }

    // Start measurement
    if (HAL_I2C_Master_Transmit(&hi2c1, AHT10_ADDRESS,
                                measure_cmd, 3, AHT10_TIMEOUT_MS) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // Wait for measurement conversion
    HAL_Delay(AHT10_MEASURE_WAIT_MS);

    // Read measurement data
    uint8_t attempt;

    for (attempt = 0; attempt < 5; attempt++)
    {
        if (HAL_I2C_Master_Receive(&hi2c1, AHT10_ADDRESS,
                                   data, 6, AHT10_TIMEOUT_MS) != HAL_OK)
        {
            return HAL_ERROR;
        }

        // Bit 7 = 1 means sensor is still measuring
        if (!(data[0] & 0x80U))
        {
            break;
        }

        HAL_Delay(10);
    }

    if (data[0] & 0x80U)
    {
        return HAL_BUSY;
    }

    // Reconstruct 20-bit humidity value
    uint32_t raw_humidity =
        ((uint32_t)data[1] << 12) |
        ((uint32_t)data[2] << 4)  |
        ((uint32_t)data[3] >> 4);

    // Reconstruct 20-bit temperature value
    uint32_t raw_temperature =
        (((uint32_t)data[3] & 0x0FU) << 16) |
        ((uint32_t)data[4] << 8) |
        (uint32_t)data[5];

    // Convert raw values into physical units
    *humidity = ((float)raw_humidity * 100.0f) / 1048576.0f;

    *temperature = ((float)raw_temperature * 200.0f) / 1048576.0f - 50.0f;

    return HAL_OK;
}



static void DisplayMeasurements(float temperature, float humidity)
{
    char temp_text[24];
    char hum_text[24];

    // 12x16 thermometer icon
    static const uint16_t thermometer_icon[20] = {
        0x07E0,
        0x0810,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x0990,
        0x1998,
        0x300C,
        0x300C,
        0x1818,
        0x0FF0,
        0x07E0
    };

    // 12x16 humidity icon
    static const uint16_t humidity_icon[16] = {
        0x060,
        0x0F0,
        0x1F8,
        0x3FC,
        0x3FC,
        0x7FE,
        0x7FE,
        0x7FE,
        0x7FE,
        0x7FE,
        0x7FE,
        0x3FC,
        0x3FC,
        0x1F8,
        0x0F0,
        0x060
    };

    int32_t temp_x10 = (int32_t)(temperature * 10.0f +
                                 (temperature >= 0 ? 0.5f : -0.5f));

    int32_t hum_x10 = (int32_t)(humidity * 10.0f + 0.5f);

    if (temp_x10 < 0)
    {
        snprintf(temp_text, sizeof(temp_text),
                 "-%ld.%01ld C",
                 (long)(-temp_x10 / 10),
                 (long)(-temp_x10 % 10));
    }
    else
    {
        snprintf(temp_text, sizeof(temp_text),
                 "%ld.%01ld C",
                 (long)(temp_x10 / 10),
                 (long)(temp_x10 % 10));
    }

    snprintf(hum_text, sizeof(hum_text),
             "%ld.%01ld%%",
             (long)(hum_x10 / 10),
             (long)(hum_x10 % 10));

    ssd1306_Fill(Black);

    // Draw thermometer icon
    // Draw thermometer icon
    for (uint8_t y = 0; y < 20; y++)
    {
        for (uint8_t x = 0; x < 16; x++)
        {
            if (thermometer_icon[y] & (0x8000U >> x))
            {
                ssd1306_DrawPixel(x + 1, y + 16, White);
            }
        }
    }

    // Draw humidity icon
    for (uint8_t y = 0; y < 16; y++)
    {
        for (uint8_t x = 0; x < 12; x++)
        {
            if (humidity_icon[y] & (0x0800U >> x))
            {
                ssd1306_DrawPixel(x + 2, y + 41, White);
            }
        }
    }

    // Temperature row
    ssd1306_SetCursor(20, 20);
    ssd1306_WriteString("TEMP:", Font_7x10, White);

    ssd1306_SetCursor(58, 20);
    ssd1306_WriteString(temp_text, Font_7x10, White);

    // Humidity row
    ssd1306_SetCursor(18, 44);
    ssd1306_WriteString("HUM:", Font_7x10, White);

    ssd1306_SetCursor(58, 44);
    ssd1306_WriteString(hum_text, Font_7x10, White);

    ssd1306_UpdateScreen();
}


/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and the source line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
