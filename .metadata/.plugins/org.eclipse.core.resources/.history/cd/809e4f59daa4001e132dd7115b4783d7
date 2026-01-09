/*
 * port.c
 *
 *  Created on: Dec 10, 2023
 *      Author: z002m07j
 */

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "main.h"
#include "port.h"
#include "cmsis_os.h"

static hPortI2S_t portI2S2 , portI2S3;

I2S_HandleTypeDef hi2s2 , hi2s3;

//---------------------------------------------------------------------------------------
// portI2S2_Init()
// Inicializa el puerto I2S numero 2
// Parametros: -
//    Retorno: True si la inicialización fue exitosa / False si no lo fué
//---------------------------------------------------------------------------------------
bool portI2S2_Init()
{
  hi2s2.Instance = SPI2;
  hi2s2.Init.Mode = I2S_MODE_MASTER_RX;
  hi2s2.Init.Standard = I2S_STANDARD_MSB;
  hi2s2.Init.DataFormat = I2S_DATAFORMAT_24B;
  hi2s2.Init.MCLKOutput = I2S_MCLKOUTPUT_ENABLE;
  hi2s2.Init.AudioFreq = I2S_AUDIOFREQ_44K;
  hi2s2.Init.CPOL = I2S_CPOL_LOW;
  hi2s2.Init.ClockSource = I2S_CLOCK_PLL;
  hi2s2.Init.FullDuplexMode = I2S_FULLDUPLEXMODE_DISABLE;
  if (HAL_I2S_Init(&hi2s2) != HAL_OK)
  {
	return false;
  }
  else
  {
	portI2S2.hi2s = hi2s2;
    portI2S2.enable = true;
    HAL_NVIC_EnableIRQ(SPI2_IRQn);
    return true;
  }
}

//---------------------------------------------------------------------------------------
// portI2S2_DeInit()
// Desinicializa el puerto I2S numero 2
// Parametros: -
//    Retorno: True si la desinicialización fue exitosa / False si no lo fué
//---------------------------------------------------------------------------------------
bool portI2S2_DeInit()
{
  return true;
}

//---------------------------------------------------------------------------------------
// portI2S3_Init()
// Inicializa el puerto I2S numero 3
// Parametros: -
//    Retorno: True si la inicialización fue exitosa / False si no lo fué
//---------------------------------------------------------------------------------------
bool portI2S3_Init()
{
  hi2s3.Instance = SPI3;
  hi2s3.Init.Mode = I2S_MODE_MASTER_TX;
  hi2s3.Init.Standard = I2S_STANDARD_MSB;
  hi2s3.Init.DataFormat = I2S_DATAFORMAT_24B;
  hi2s3.Init.MCLKOutput = I2S_MCLKOUTPUT_ENABLE;
  hi2s3.Init.AudioFreq = I2S_AUDIOFREQ_44K;
  hi2s3.Init.CPOL = I2S_CPOL_LOW;
  hi2s3.Init.ClockSource = I2S_CLOCK_PLL;
  hi2s3.Init.FullDuplexMode = I2S_FULLDUPLEXMODE_DISABLE;
  if (HAL_I2S_Init(&hi2s3) != HAL_OK)
  {
    return false;
  }
  else
  {
	portI2S3.hi2s = hi2s3;
    portI2S3.enable = true;
    return true;
  }
}

//---------------------------------------------------------------------------------------
// portI2S3_DeInit()
// Desinicializa el puerto I2S numero 3
// Parametros: -
//    Retorno: True si la desinicialización fue exitosa / False si no lo fué
//---------------------------------------------------------------------------------------
bool portI2S3_DeInit()
{
  return true;
}

//---------------------------------------------------------------------------------------
// HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s)
// ISR puerto I2S - Recepcion de datos completada
// Parametros: handle del puerto (puntero)
//    Retorno: -
//---------------------------------------------------------------------------------------
void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  portI2S2.enable = true;
  bufferRX_SetFlagNewData();
}

//---------------------------------------------------------------------------------------
// HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
// ISR puerto I2S - Transmisión de datos completada
// Parametros: handle del puerto (puntero)
//    Retorno: -
//---------------------------------------------------------------------------------------
void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  portI2S3.enable = true;
}

//---------------------------------------------------------------------------------------
// portI2S_Receive(uint32_t *pData, uint16_t len)
// Funcion que recibe datos del puerto I2S2 (No bloqueante)
// Parametros: puntero al vector que recibe los datos y largo de los datos
//    Retorno: -
//---------------------------------------------------------------------------------------
void portI2S_Receive(uint32_t *pData, uint16_t len)
{
  if(portI2S2.enable)
  {
	HAL_StatusTypeDef status = HAL_I2S_Receive_IT(&hi2s2, (uint16_t*)pData, len);
	switch(status)
	{
	  case HAL_OK:
	  // OK
	  portI2S2.enable = false;
	  break;
	  case HAL_ERROR:
	  // Error
	  break;
	  case HAL_BUSY:
	  // Busy
	  break;
	  case HAL_TIMEOUT:
	  // TimeOut
	  break;
	  default:
	  // Unknow Error
	  break;
	}
  }
}

//---------------------------------------------------------------------------------------
// portI2S_Transmit(uint32_t *pData, uint16_t len)
// Funcion que transmite datos al puerto I2S3 (No bloqueante)
// Parametros: puntero al vector que contiene los datos a transmitir y largo de los datos
//    Retorno: -
//---------------------------------------------------------------------------------------
void portI2S_Transmit(uint32_t *pData, uint16_t len)
{
  if(portI2S3.enable)
  {
	// HAL_GPIO_WritePin(portSPI_.CE_gpio, portSPI_.CE_Pin, GPIO_PIN_SET);
	HAL_StatusTypeDef status = HAL_I2S_Transmit_IT(&hi2s3, pData, len);
	switch(status)
    {
	  case HAL_OK:
		// OK
		portI2S3.enable = false;
	  break;
	  case HAL_ERROR:
		// Error
	  break;
	  case HAL_BUSY:
		// Busy
	  break;
	  case HAL_TIMEOUT:
		// TimeOut
	  break;
	  default:
		// Unknow Error
	  break;
	}
  }
}

