/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdbool.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
// Variables globales pour l'état de la recherche
uint8_t ROM_NO[8];
uint8_t LastDiscrepancy;
uint8_t LastFamilyDiscrepancy;
bool LastDeviceFlag;

uint8_t buffer[8];
uint8_t Temp_LSB=0,Temp_MSB=0, count_remain =0 , count_per_c =0 ;
int16_t Temp_read;
float  Temperature;
uint8_t data[9];
uint8_t addr[8];
float celsius;
uint8_t check =2 ;


#define DS18B20_PIN GPIO_PIN_15
#define DS18B20_PORT GPIOD

GPIO_InitTypeDef GPIO_InitStruct;


////////////////////////////////////////////////////////////////////////////////////////////////
void HAL_DelayMs(uint32_t Delay)
{
  uint32_t wait = Delay;

  /* Add a freq to guarantee minimum wait */
  TIM1->CNT=0;
  while(TIM1->CNT < wait)
  {
  }
}

//////////////////////////////////////////////////////////////////////////////////////////////
void gpio_set_output (void)
{
  GPIO_InitStruct.Pin = DS18B20_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(DS18B20_PORT, &GPIO_InitStruct);
}
//////////////////////////////////////////////////////////////////////////////////////////////
void gpio_set_input (void)
{
  GPIO_InitStruct.Pin = DS18B20_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(DS18B20_PORT, &GPIO_InitStruct);
}

//////////////////////////////////////////////////////////////////////////////////////////////
uint8_t reset(void)
	{
		uint8_t r=0;  // Variable pour stocker le résultat
		uint8_t retries = 125; // Nombre maximal de tentatives pour attendre que la ligne soit haute
		uint8_t f =0;
		    // Désactiver les interruptions pour éviter les interférences
		__disable_irq();

		    // Configurer la broche comme entrée pour vérifier l'état de la ligne
		gpio_set_input();

		    // Attendre que la ligne soit haute
		do {
			 f = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15);
		     if (--retries == 0) return 10; // Retourner 0 si les tentatives sont épuisées
		     HAL_DelayMs(2); // Attendre 2 microsecondes entre les vérifications
		    }
		while (f==0); // Lire l'état de la broche

		    // Mettre la broche à l'état bas pour initier le reset
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_RESET);

		    // Configurer la broche comme sortie
		gpio_set_output();

			// Attendre 480 microsecondes pour maintenir l'état bas
		HAL_DelayMs(480);

		    // Configurer la broche comme entrée pour permettre la réponse du dispositif
		gpio_set_input();

		    // Attendre 70 microsecondes pour que le dispositif puisse répondre
		HAL_DelayMs(70);

	        // Attendre que la ligne soit haute
	    do {
	    	 if (--retries == 0) return 20; // Retourner 0 si les tentatives sont épuisées
	    	 HAL_DelayMs(2); // Attendre 2 microsecondes entre les vérifications
	    	}
	    while (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == GPIO_PIN_SET); // Lire l'état de la broche

			// Lire la réponse du dispositif (0 si le dispositif est présent, 1 sinon)

			// Réactiver les interruptions
		__enable_irq();

			// Attendre 410 microsecondes avant de retourner le résultat
		HAL_DelayMs(410);

		return r; // Retourner le résultat du test de présence*/

	}





///////////////////////////////////////////////////////////////////////////////////////////////
void write(uint8_t v, uint8_t power ) {
    uint8_t bitMask;

    // Parcourt chaque bit de l'octet 'v'
    for (bitMask = 0x01; bitMask; bitMask <<= 1) {
        write_bit((bitMask & v) ? 1 : 0);
    }

    // Si power n'est pas demandé, libérer la ligne 1-Wire
    if (!power) {
        __disable_irq();  // Désactive les interruptions globales

        // Configurer la broche comme entrée (laisser flotter)
        gpio_set_output();  // Met GPIO_PIN_14 en entrée

        // Mettre la broche à l'état bas
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 0);

        __enable_irq();  // Réactive les interruptions globales
    }
}





void write_bit(uint8_t v) {
    if (v & 1) {  // Si le bit 'v' est 1
        __disable_irq();  // Désactiver les interruptions
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 0);  // Mettre la broche à l'état bas

        gpio_set_output();

        HAL_DelayMs(10);  // Maintenir l'état bas pendant 10 microsecondes
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 1);  // Mettre la broche à l'état haut
        __enable_irq();  // Activer les interruptions
        HAL_DelayMs(55);  // Attendre 55 microsecondes
    } else {  // Si le bit 'v' est 0
        __disable_irq();  // Désactiver les interruptions
       HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 0);  // Mettre la broche à l'état bas

       gpio_set_output();

       HAL_DelayMs(65);  // Maintenir l'état bas pendant 65 microsecondes
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 1);  // Mettre la broche à l'état haut
        __enable_irq();  // Activer les interruptions
        HAL_DelayMs(5);  // Attendre 5 microsecondes
    }
}

void strongPull(){
	  GPIO_InitTypeDef GPIO_InitStruct = {0};

	  GPIO_InitStruct.Pin = GPIO_PIN_8;
	  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	  GPIO_InitStruct.Pull = GPIO_NOPULL;
	  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8,1);
	  HAL_Delay(750);
	  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
	  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	  HAL_Delay(1);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////
uint8_t read() {
    uint8_t bitMask;
    uint8_t r = 0;

    for (bitMask = 0x01; bitMask; bitMask <<= 1) {
        if (read_bit()) r |= bitMask;
    }
    return r;
}

int read_bit(void) {
	uint8_t bit;

    // Désactiver les interruptions
    __disable_irq();

    // Configurer la broche comme sortie et la mettre à LOW
    gpio_set_output();
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_RESET);
    HAL_DelayMs(3); // Délai pour stabiliser la broche à LOW

    // Configurer la broche comme entrée (laisser flotter)
    gpio_set_input();// Configurer GPIO_PIN_14 comme entrée

    HAL_DelayMs(10); // Attendre que le capteur réponde

    // Lire l'état de la broche
     bit =HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15);

    // Réactiver les interruptions
    __enable_irq();

    // Délai supplémentaire pour stabiliser le bus
    HAL_DelayMs(53);

    // Retourner la valeur lue
    return bit;
}
//////////////////////////////////////////////////////////////////////////////////////////////////
void OneWire_Select(uint8_t rom[8]) {
    // Envoyer la commande "Match ROM" (0x55) pour sélectionner un dispositif spécifique
	write(0x55,0);

    // Envoyer les 8 octets de l'adresse ROM
    for (uint8_t i = 0; i < 8; i++) {
    	write(rom[i],0);
    }
}
void OneWire_skip()
{
    write(0xCC,0);           // Skip ROM
}
///////////////////////////////////////////////////////////////////////////////////////////////////


void OneWire_ResetSearch(void) {
    // Réinitialiser l'état de recherche
    LastDiscrepancy = 0;
    LastDeviceFlag = false;
    LastFamilyDiscrepancy = 0;
    for (int i = 7; i >= 0; i--) {
        ROM_NO[i] = 0;
    }
}

bool OneWire_Search(uint8_t *newAddr, bool search_mode) {
    uint8_t id_bit_number;
    uint8_t last_zero, rom_byte_number;
    bool search_result;
    uint8_t id_bit, cmp_id_bit;

    uint8_t rom_byte_mask, search_direction;

    // Initialisation pour la recherche
    id_bit_number = 1;
    last_zero = 0;
    rom_byte_number = 0;
    rom_byte_mask = 1;
    search_result = false;

    // Si le dernier appel n'était pas le dernier
    if (!LastDeviceFlag) {
        // Réinitialisation du 1-Wire
        if (!reset()) {
            // Réinitialiser la recherche
            LastDiscrepancy = 0;
            LastDeviceFlag = false;
            LastFamilyDiscrepancy = 0;
            return false;
        }

        // Émettre la commande de recherche
        if (search_mode == true) {
            write(0xF0,0);  // NORMAL SEARCH
        } else {
            write(0xEC,0);  // CONDITIONAL SEARCH
        }

        // Boucle pour effectuer la recherche
        do {
            // Lire un bit et son complément
            id_bit = read_bit();
            cmp_id_bit = read_bit();

            // Vérifier l'absence de dispositifs sur le bus 1-Wire
            if ((id_bit == 1) && (cmp_id_bit == 1)) {
                break;
            } else {
                // Tous les dispositifs couplés ont 0 ou 1
                if (id_bit != cmp_id_bit) {
                    search_direction = id_bit;  // Valeur du bit pour la recherche
                } else {
                    // Si cette divergence est avant la dernière divergence
                    // sur un "next" précédent, choisir la même que la dernière fois
                    if (id_bit_number < LastDiscrepancy) {
                        search_direction = ((ROM_NO[rom_byte_number] & rom_byte_mask) > 0);
                    } else {
                        // Si égal à la dernière, choisir 1, sinon choisir 0
                        search_direction = (id_bit_number == LastDiscrepancy);
                    }
                    // Si 0 a été choisi, enregistrer sa position dans last_zero
                    if (search_direction == 0) {
                        last_zero = id_bit_number;

                        // Vérifier la dernière divergence dans la famille
                        if (last_zero < 9)
                            LastFamilyDiscrepancy = last_zero;
                    }
                }

                // Définir ou effacer le bit dans le ROM byte rom_byte_number
                // avec le masque rom_byte_mask
                if (search_direction == 1)
                    ROM_NO[rom_byte_number] |= rom_byte_mask;
                else
                    ROM_NO[rom_byte_number] &= ~rom_byte_mask;

                // Écrire la direction de recherche du numéro de série
                write_bit(search_direction);

                // Incrémenter le compteur d'octets id_bit_number
                // et décaler le masque rom_byte_mask
                id_bit_number++;
                rom_byte_mask <<= 1;

                // Si le masque est 0, passer au nouvel octet du numéro de série rom_byte_number et réinitialiser le masque
                if (rom_byte_mask == 0) {
                    rom_byte_number++;
                    rom_byte_mask = 1;
                }
            }
        } while (rom_byte_number < 8);  // Boucle jusqu'à la fin des 8 octets ROM

        // Si la recherche a réussi
        if (!(id_bit_number < 65)) {
            // Recherche réussie, donc définir LastDiscrepancy, LastDeviceFlag, et search_result
            LastDiscrepancy = last_zero;

            // Vérifier le dernier dispositif
            if (LastDiscrepancy == 0) {
                LastDeviceFlag = true;
            }
            search_result = true;
        }
    }

    // Si aucun dispositif trouvé, réinitialiser les compteurs pour que la prochaine "search" soit comme une première
    if (!search_result || !ROM_NO[0]) {
        LastDiscrepancy = 0;
        LastDeviceFlag = false;
        LastFamilyDiscrepancy = 0;
        search_result = false;
    } else {
        for (int i = 0; i < 8; i++) newAddr[i] = ROM_NO[i];
    }
    return search_result;
}
///////////////////////////////////////////////////////////////////////////////////////////////////
float ReadTemperature(void) {
   	     check=reset();
	    //ds.select(addr);
	    OneWire_skip();
	    write(0x44, 0);        // Démarre la conversion
	    gpio_set_output();
	    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_SET);
	    strongPull() ;// Temps d'attente pour la conversion


	    check=reset();
	    //ds.select(addr);
	    OneWire_skip();
	    write(0xBE,0);         // Lire le scratchpad

	    for (int i = 0; i < 9; i++) {  // Lecture des 9 octets
	      data[i] = read();
	    }
	    gpio_set_input();
	    int16_t raw = (data[1] << 8) | data[0];  // Conversion des données
	    raw = raw << 3;  // Résolution par défaut de 9 bits
	    if (data[7] == 0x10) {  // Correction si nécessaire
	      raw = (raw & 0xFFF0) + 12 - data[6];
	    }

	    celsius = (float)raw / 16.0;

    return celsius;  // Retourner la température en Celsius
}




//////////////////////////////////////////////////////////////////////////////////////////////////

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
  MX_TIM1_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start(&htim1);


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

	    //float temperature = ReadTemperature();  // Lire la température
	  	  	check=reset();
	 	    //ds.select(addr);
	 	    OneWire_skip();
	 	    write(0x44, 0);        // Démarre la conversion
	 	    gpio_set_output();
	 	    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_SET);
	 	    strongPull() ;// Temps d'attente pour la conversion


	 	    check=reset();
	 	    //ds.select(addr);
	 	    OneWire_skip();
	 	    write(0xBE,0);         // Lire le scratchpad

	 	    for (int i = 0; i < 9; i++) {  // Lecture des 9 octets
	 	      data[i] = read();
	 	    }
	 	    gpio_set_input();
	 	    int16_t raw = (data[1] << 8) | data[0];  // Conversion des données
	 	    raw = raw << 3;  // Résolution par défaut de 9 bits
	 	    if (data[7] == 0x10) {  // Correction si nécessaire
	 	      raw = (raw & 0xFFF0) + 12 - data[6];
	 	    }

	 	    celsius = (float)raw / 16.0;


		char x[20];
	    sprintf(x, "temp= %d \n", (int)celsius);

	    HAL_UART_Transmit(&huart2, &x, sizeof(x), HAL_MAX_DELAY);

	    HAL_Delay(500);


	    if (celsius <= 37){

	    	 HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 0);
	    }
	    else
	    {
	    	 HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 1);
	    }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV4;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 84;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 10000;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC9 */
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PA8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
    GPIO_InitStruct.Pin = GPIO_PIN_15;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
