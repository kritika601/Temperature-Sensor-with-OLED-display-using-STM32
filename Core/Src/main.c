#include "main.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "ssd1306.h"

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
DMA_HandleTypeDef hdma_adc1;
I2C_HandleTypeDef hi2c1;
UART_HandleTypeDef huart2;
char uart_buffer[50];
char oled_buffer[20]; // Buffer for OLED display strings

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C1_Init(void);
uint32_t Read_ADC_Channel(uint32_t channel);
void draw_digit(int x, int y, int digit);
void draw_char_T(int x, int y);
void draw_char_H(int x, int y);
void draw_char_C(int x, int y);
void draw_char_percent(int x, int y);

/* === Read ADC channel with averaging === */
uint32_t Read_ADC_Channel(uint32_t channel) {
   ADC_ChannelConfTypeDef sConfig = {0};
   sConfig.Channel = channel;
   sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
   HAL_ADC_ConfigChannel(&hadc1, &sConfig);
   HAL_Delay(1);
   const int N = 16;
   uint32_t acc = 0;
   for (int i = 0; i < N; i++) {
       HAL_ADC_Start(&hadc1);
       HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
       acc += HAL_ADC_GetValue(&hadc1);
       HAL_ADC_Stop(&hadc1);
   }
   return acc / N;
}

/* === Simple character and digit drawing functions === */
void draw_digit(int x, int y, int digit) {
    switch(digit) {
        case 0:
            // Draw 0 (5x7 pixels)
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y, White);
                ssd1306_DrawPixel(x+i, y+6, White);
            }
            for(int i = 1; i < 6; i++) {
                ssd1306_DrawPixel(x, y+i, White);
                ssd1306_DrawPixel(x+4, y+i, White);
            }
            break;
        case 1:
            // Draw 1
            for(int i = 0; i < 7; i++) {
                ssd1306_DrawPixel(x+2, y+i, White);
            }
            ssd1306_DrawPixel(x+1, y+1, White);
            break;
        case 2:
            // Draw 2
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y, White);
                ssd1306_DrawPixel(x+i, y+3, White);
                ssd1306_DrawPixel(x+i, y+6, White);
            }
            ssd1306_DrawPixel(x+4, y+1, White);
            ssd1306_DrawPixel(x+4, y+2, White);
            ssd1306_DrawPixel(x, y+4, White);
            ssd1306_DrawPixel(x, y+5, White);
            break;
        case 3:
            // Draw 3
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y, White);
                ssd1306_DrawPixel(x+i, y+3, White);
                ssd1306_DrawPixel(x+i, y+6, White);
            }
            ssd1306_DrawPixel(x+4, y+1, White);
            ssd1306_DrawPixel(x+4, y+2, White);
            ssd1306_DrawPixel(x+4, y+4, White);
            ssd1306_DrawPixel(x+4, y+5, White);
            break;
        case 4:
            // Draw 4
            for(int i = 0; i < 4; i++) {
                ssd1306_DrawPixel(x, y+i, White);
                ssd1306_DrawPixel(x+4, y+i, White);
            }
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y+3, White);
            }
            for(int i = 4; i < 7; i++) {
                ssd1306_DrawPixel(x+4, y+i, White);
            }
            break;
        case 5:
            // Draw 5
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y, White);
                ssd1306_DrawPixel(x+i, y+3, White);
                ssd1306_DrawPixel(x+i, y+6, White);
            }
            ssd1306_DrawPixel(x, y+1, White);
            ssd1306_DrawPixel(x, y+2, White);
            ssd1306_DrawPixel(x+4, y+4, White);
            ssd1306_DrawPixel(x+4, y+5, White);
            break;
        case 6:
            // Draw 6
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y, White);
                ssd1306_DrawPixel(x+i, y+3, White);
                ssd1306_DrawPixel(x+i, y+6, White);
            }
            for(int i = 1; i < 6; i++) {
                ssd1306_DrawPixel(x, y+i, White);
            }
            ssd1306_DrawPixel(x+4, y+4, White);
            ssd1306_DrawPixel(x+4, y+5, White);
            break;
        case 7:
            // Draw 7
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y, White);
            }
            for(int i = 1; i < 7; i++) {
                ssd1306_DrawPixel(x+4, y+i, White);
            }
            break;
        case 8:
            // Draw 8
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y, White);
                ssd1306_DrawPixel(x+i, y+3, White);
                ssd1306_DrawPixel(x+i, y+6, White);
            }
            for(int i = 1; i < 6; i++) {
                ssd1306_DrawPixel(x, y+i, White);
                ssd1306_DrawPixel(x+4, y+i, White);
            }
            break;
        case 9:
            // Draw 9
            for(int i = 0; i < 5; i++) {
                ssd1306_DrawPixel(x+i, y, White);
                ssd1306_DrawPixel(x+i, y+3, White);
                ssd1306_DrawPixel(x+i, y+6, White);
            }
            ssd1306_DrawPixel(x, y+1, White);
            ssd1306_DrawPixel(x, y+2, White);
            for(int i = 1; i < 6; i++) {
                ssd1306_DrawPixel(x+4, y+i, White);
            }
            break;
    }
}

void draw_char_T(int x, int y) {
    // Draw T (5x7 pixels)
    for(int i = 0; i < 5; i++) {
        ssd1306_DrawPixel(x+i, y, White);
    }
    for(int i = 1; i < 7; i++) {
        ssd1306_DrawPixel(x+2, y+i, White);
    }
}

void draw_char_H(int x, int y) {
    // Draw H (5x7 pixels)
    for(int i = 0; i < 7; i++) {
        ssd1306_DrawPixel(x, y+i, White);
        ssd1306_DrawPixel(x+4, y+i, White);
    }
    for(int i = 1; i < 4; i++) {
        ssd1306_DrawPixel(x+i, y+3, White);
    }
}

void draw_char_C(int x, int y) {
    // Draw C (5x7 pixels)
    for(int i = 1; i < 4; i++) {
        ssd1306_DrawPixel(x+i, y, White);
        ssd1306_DrawPixel(x+i, y+6, White);
    }
    for(int i = 1; i < 6; i++) {
        ssd1306_DrawPixel(x, y+i, White);
    }
    ssd1306_DrawPixel(x+4, y+1, White);
    ssd1306_DrawPixel(x+4, y+5, White);
}

void draw_char_percent(int x, int y) {
    // Draw % symbol (5x7 pixels)
    ssd1306_DrawPixel(x, y, White);
    ssd1306_DrawPixel(x+1, y, White);
    ssd1306_DrawPixel(x, y+1, White);
    ssd1306_DrawPixel(x+1, y+1, White);

    ssd1306_DrawPixel(x+3, y+5, White);
    ssd1306_DrawPixel(x+4, y+5, White);
    ssd1306_DrawPixel(x+3, y+6, White);
    ssd1306_DrawPixel(x+4, y+6, White);

    for(int i = 0; i < 7; i++) {
        ssd1306_DrawPixel(x+4-i, y+i, White);
    }
}

int main(void)
{
 HAL_Init();
 SystemClock_Config();
 MX_GPIO_Init();
 MX_DMA_Init();
 MX_USART2_UART_Init();
 MX_ADC1_Init();
 MX_I2C1_Init();

 HAL_ADCEx_Calibration_Start(&hadc1);

 // Test UART first
 sprintf(uart_buffer, "Starting...\r\n");
 HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);

 // Test I2C communication first
 HAL_StatusTypeDef i2c_result = HAL_I2C_IsDeviceReady(&hi2c1, 0x3C<<1, 3, 100);
 sprintf(uart_buffer, "I2C 0x3C Ready: %d\r\n", i2c_result);
 HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);

 // Try alternative address
 i2c_result = HAL_I2C_IsDeviceReady(&hi2c1, 0x3D<<1, 3, 100);
 sprintf(uart_buffer, "I2C 0x3D Ready: %d\r\n", i2c_result);
 HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);

 // Scan for I2C devices
 sprintf(uart_buffer, "Scanning I2C...\r\n");
 HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);
 for(uint8_t addr = 1; addr < 128; addr++) {
     if(HAL_I2C_IsDeviceReady(&hi2c1, addr<<1, 1, 10) == HAL_OK) {
         sprintf(uart_buffer, "Found device at 0x%02X\r\n", addr);
         HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);
     }
 }

 // Test OLED initialization
 uint8_t oled_status = ssd1306_Init(&hi2c1);
 sprintf(uart_buffer, "OLED Init: %d\r\n", oled_status);
 HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);

 if(oled_status == 0) {
     // OLED working - display simple startup pattern
     sprintf(uart_buffer, "OLED Ready - Starting display...\r\n");
     HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);

     ssd1306_Fill(Black);
     // Simple startup indication with pixels
     for(int i = 20; i < 108; i++) {
         ssd1306_DrawPixel(i, 30, White);
         ssd1306_DrawPixel(i, 31, White);
         ssd1306_DrawPixel(i, 32, White);
     }
     ssd1306_UpdateScreen(&hi2c1);
     HAL_Delay(1000); // Show startup indication for 1 second
 } else {
     sprintf(uart_buffer, "OLED Init Failed!\r\n");
     HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);
 }

 while (1)
 {
     // === Read Temperature from PA0 ===
     uint32_t adc_temp = Read_ADC_Channel(ADC_CHANNEL_0);
     float Vt = (adc_temp * 3.3f) / 4095.0f;
     float Rfix = 10000.0f;
     float Vcc = 5.0f;
     float Rntc = ((Vcc - Vt) / Vt) * Rfix;
     float Beta = 3950.0f;
     float R0 = 10000.0f;
     float T0 = 298.15f;
     float tempK = 1.0f / ( (1.0f/T0) + (1.0f/Beta) * logf(Rntc/R0) );
     float tempC_f = tempK - 273.15f;
     int temp_int = (int)tempC_f;
     int temp_dec = (int)((tempC_f - temp_int) * 10);
     if (temp_dec < 0) temp_dec = -temp_dec;

     // === Read Humidity from PA1 ===
     uint32_t adc_hum = Read_ADC_Channel(ADC_CHANNEL_1);
     float Vh = (adc_hum * 3.3f) / 4095.0f;
     float humidity = (Vh - 0.8f) * (100.0f / (3.9f - 0.8f));
     if (humidity < 0) humidity = 0;
     if (humidity > 100) humidity = 100;
     int hum_int = (int)humidity;
     int hum_dec = (int)((humidity - hum_int) * 10);

     // === Print to UART ===
     sprintf(uart_buffer, "T:%d.%d H:%d.%d ADC_T:%lu ADC_H:%lu\r\n",
             temp_int, temp_dec, hum_int, hum_dec, adc_temp, adc_hum);
     HAL_UART_Transmit(&huart2, (uint8_t*)uart_buffer, strlen(uart_buffer), HAL_MAX_DELAY);

     // === Simple OLED Display with Custom Number Display ===
     if(oled_status == 0) {
         ssd1306_Fill(Black);

         // Display Temperature using pixel patterns for numbers
         // T: at position (5, 10)
         draw_char_T(5, 10);
         ssd1306_DrawPixel(15, 15, White); // Colon
         ssd1306_DrawPixel(15, 17, White);

         // Display temperature digits
         draw_digit(20, 10, temp_int / 10); // Tens digit
         draw_digit(28, 10, temp_int % 10); // Units digit
         ssd1306_DrawPixel(36, 18, White); // Decimal point
         draw_digit(40, 10, temp_dec); // Decimal digit

         // Display "C" for Celsius
         draw_char_C(50, 10);

         // Display Humidity H: at position (5, 35)
         draw_char_H(5, 35);
         ssd1306_DrawPixel(15, 40, White); // Colon
         ssd1306_DrawPixel(15, 42, White);

         // Display humidity digits
         draw_digit(20, 35, hum_int / 10); // Tens digit
         draw_digit(28, 35, hum_int % 10); // Units digit
         ssd1306_DrawPixel(36, 43, White); // Decimal point
         draw_digit(40, 35, hum_dec); // Decimal digit

         // Display "%" for percent
         draw_char_percent(50, 35);

         ssd1306_UpdateScreen(&hi2c1);
     }

     HAL_Delay(1000);
 }
}

/**
 * @brief System Clock Configuration
 */
void SystemClock_Config(void)
{
 RCC_OscInitTypeDef RCC_OscInitStruct = {0};
 RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
 __HAL_FLASH_SET_LATENCY(FLASH_LATENCY_0);

 RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
 RCC_OscInitStruct.HSIState = RCC_HSI_ON;
 RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV4;
 RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
 if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
 {
   Error_Handler();
 }

 RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1;
 RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
 RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
 RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV1;
 RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV1;
 if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
 {
   Error_Handler();
 }
}

static void MX_ADC1_Init(void)
{
 ADC_ChannelConfTypeDef sConfig = {0};

 hadc1.Instance = ADC1;
 hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
 hadc1.Init.Resolution = ADC_RESOLUTION_12B;
 hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
 hadc1.Init.ScanConvMode = ADC_SCAN_SEQ_FIXED;
 hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
 hadc1.Init.LowPowerAutoWait = DISABLE;
 hadc1.Init.LowPowerAutoPowerOff = DISABLE;
 hadc1.Init.ContinuousConvMode = ENABLE;
 hadc1.Init.NbrOfConversion = 2;
 hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
 hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
 hadc1.Init.DMAContinuousRequests = ENABLE;
 hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
 hadc1.Init.SamplingTimeCommon1 = ADC_SAMPLETIME_160CYCLES_5;
 hadc1.Init.OversamplingMode = DISABLE;
 hadc1.Init.TriggerFrequencyMode = ADC_TRIGGER_FREQ_HIGH;
 if (HAL_ADC_Init(&hadc1) != HAL_OK)
 {
   Error_Handler();
 }

 sConfig.Channel = ADC_CHANNEL_0;
 sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
 if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
 {
   Error_Handler();
 }

 sConfig.Channel = ADC_CHANNEL_1;
 if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
 {
   Error_Handler();
 }
}

static void MX_I2C1_Init(void)
{
 hi2c1.Instance = I2C1;
 hi2c1.Init.Timing = 0x00402D41;
 hi2c1.Init.OwnAddress1 = 0;
 hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
 hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
 hi2c1.Init.OwnAddress2 = 0;
 hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
 hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
 hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
 if (HAL_I2C_Init(&hi2c1) != HAL_OK)
 {
   Error_Handler();
 }

 if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
 {
   Error_Handler();
 }

 if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
 {
   Error_Handler();
 }
}

static void MX_USART2_UART_Init(void)
{
 huart2.Instance = USART2;
 huart2.Init.BaudRate = 115200;
 huart2.Init.WordLength = UART_WORDLENGTH_8B;
 huart2.Init.StopBits = UART_STOPBITS_1;
 huart2.Init.Parity = UART_PARITY_NONE;
 huart2.Init.Mode = UART_MODE_TX_RX;
 huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
 huart2.Init.OverSampling = UART_OVERSAMPLING_16;
 huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
 huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
 huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
 if (HAL_UART_Init(&huart2) != HAL_OK)
 {
   Error_Handler();
 }
}

static void MX_DMA_Init(void)
{
 __HAL_RCC_DMA1_CLK_ENABLE();
 HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 0, 0);
 HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);
}

static void MX_GPIO_Init(void)
{
 __HAL_RCC_GPIOA_CLK_ENABLE();
 __HAL_RCC_GPIOB_CLK_ENABLE();
}

void Error_Handler(void)
{
 __disable_irq();
 while (1)
 {
 }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif
