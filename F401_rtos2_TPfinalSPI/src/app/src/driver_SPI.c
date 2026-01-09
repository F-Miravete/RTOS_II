/*
 * driver_SPI.c
 *
 *  Created on: Dec 8, 2023
 *      Author: z002m07j
 */


#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "main.h"
#include "cmsis_os.h"
#include "string.h"
#include "driver_SPI.h"

#define TX_BUFFER_SIZE 			(8)
#define TX_USER_LEN_            (tx_.user->len)
#define TX_USER_AVAILABLE_SIZE_ (TX_BUFFER_SIZE - TX_USER_LEN_)

/********************** internal data declaration ****************************/
typedef struct
{
  uint8_t buffer[TX_BUFFER_SIZE];
  size_t len;
  bool enable;
} swapbuffer_t_;

typedef struct
{
  swapbuffer_t_ *user;
  swapbuffer_t_ *periph;
  swapbuffer_t_ swapbuffer[2];
  uint32_t timeout;
  bool error;
  bool busy;
} driver_t_;

typedef struct
{
  uint8_t buffer[RX_BUFFER_SIZE];
  size_t len;
  bool enable;
  bool busy;
} driveRX_t_;

/********************** internal data definition *****************************/

static driver_t_ tx_;
static driveRX_t_ rx_;

/********************** external data definition *****************************/

extern SPI_HandleTypeDef hspi3;

/********************** internal functions definition ************************/

// ---------------------------------------------------------------------------
// Captura de Callbacks del perifericdo SPI
// ---------------------------------------------------------------------------

void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
  // Manejo de errores
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	tx_.periph->enable = true;
	tx_.periph->len = 0;
	//HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
}

void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
	rx_.enable = true;
	rx_.len = 0;
	HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
	rx_.busy = true;
}

// ---------------------------------------------------------------------------
// Funciones de Inicializacion para Driver SPI
// ---------------------------------------------------------------------------

static void swapbuffer_init_(swapbuffer_t_ *swapbuffer)
{
  swapbuffer->enable = true;
  swapbuffer->len = 0;
}

static void tx_init_(void)
{
  tx_.user = &(tx_.swapbuffer[0]);
  swapbuffer_init_(tx_.user);

  tx_.periph = &(tx_.swapbuffer[1]);
  swapbuffer_init_(tx_.periph);

  tx_.timeout = 0;
}

static void rx_init_(void)
{
  // nada
}

// ---------------------------------------------------------------------------
// Funcion de Swapeo de buffers USER <-> PERIPH (para TX/RX)
// ---------------------------------------------------------------------------
static bool swap_buffers_(driver_t_ drive)
{
  if(0 == drive.periph->len)
  {
    swapbuffer_t_ *aux = drive.user;
    drive.user = drive.periph;
    drive.periph = aux;
    return true;
  }
  return false;
}

/*****************************************************************************
 *
 * TRANSMIT / RECEIVE - DRIVE
 *
 *****************************************************************************/

// ---------------------------------------------------------------------------
// Funcion de Recepcion de datos por SPI
// ---------------------------------------------------------------------------
static void rx_receive_buffer_(void)
{
  if(rx_.enable && (0 < rx_.len) && (!rx_.busy))
  {
	HAL_StatusTypeDef satus = HAL_SPI_Receive_IT(&hspi3, (uint8_t*)rx_.buffer, rx_.len);
    switch (satus) {
      case HAL_OK:
    	  rx_.enable = false;
        break;
      case HAL_ERROR:
      case HAL_BUSY:
      case HAL_TIMEOUT:
      default:
        // Manejo de errores
        break;
    }
  }
}

// ---------------------------------------------------------------------------
// Funcion de Transmision de datos por SPI
// ---------------------------------------------------------------------------
static void tx_send_buffer_(void)
{
  if(tx_.periph->enable && (0 < tx_.periph->len))
  {
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);
	HAL_StatusTypeDef satus = HAL_SPI_Transmit_IT(&hspi3, tx_.periph->buffer, tx_.periph->len);
    switch (satus) {
      case HAL_OK:
    	  tx_.periph->enable = false;
    	  tx_.busy = false;
    	  rx_receive_buffer_();
        break;
      case HAL_ERROR:
      case HAL_BUSY:
      case HAL_TIMEOUT:
      default:
        // Manejo de errores       driver_uart_tx_error_callback();
        break;
    }
  }
}

// ---------------------------------------------------------------------------
// Funcion de Escritura al buffers de USUARIO (para transmision)
// ---------------------------------------------------------------------------
static void tx_write_buffer_(uint8_t *buffer, size_t size)
{
  vPortEnterCritical();
  memcpy(tx_.user->buffer + tx_.user->len, buffer, size);
  tx_.user->len += size;
  vPortExitCritical();
}

// ---------------------------------------------------------------------------
// Funcion Gestion transmision
// ---------------------------------------------------------------------------
static size_t tx_write_(uint8_t *buffer, size_t size, bool allow_swap)
{
  //size_t available_size = TX_USER_AVAILABLE_SIZE_;
  size_t size_to_transfer = 0;

  if((NULL == buffer) || (0 == size))
  {
    return size_to_transfer;
  }
  taskENTER_CRITICAL();
  if(tx_.busy)
  {
	return -1;
  }
  else
  {
	tx_.busy = true;
  }
  taskEXIT_CRITICAL();
  if (0 == TX_USER_AVAILABLE_SIZE_)
  {
    if(allow_swap)
    {
      if(swap_buffers_(tx_))
      {
        size_to_transfer = tx_write_(buffer, size, false);
      }
    }
  }
  else
  {
    if (size <= TX_USER_AVAILABLE_SIZE_)
    {
      tx_write_buffer_(buffer, size);
      size_to_transfer += size;
    }
    else
    {
      size_to_transfer += TX_USER_AVAILABLE_SIZE_;
      tx_write_buffer_(buffer, TX_USER_AVAILABLE_SIZE_);
      size -= size_to_transfer;
      if(allow_swap)
      {
        if(swap_buffers_(tx_))
        {
          size_to_transfer += tx_write_(buffer + size_to_transfer, size, false);
        }
      }
    }
  }

  return size_to_transfer;
}

// ---------------------------------------------------------------------------
// Funcion Transmision por TimeOut
// ---------------------------------------------------------------------------
static void tx_tick_(void)
{
  if(0 < tx_.timeout)
  {
    tx_.timeout--;
  }
  else
  {
    tx_send_buffer_();
    if(0 < tx_.user->len)
    {
      tx_.timeout = 10;
    }
  }
}

// ---------------------------------------------------------------------------
// Escritura a BUFFER de Transmision
// ---------------------------------------------------------------------------
size_t driverSPI_tx_(uint8_t *buffer, size_t size)
{
  return tx_write_(buffer, size, false);
}

// ---------------------------------------------------------------------------
// Funcion de Lectura de datos del buffer de recepcion SPI
// ---------------------------------------------------------------------------
static void rx_read_(uint8_t *buffer, size_t size)
{
	memcpy(buffer, (uint8_t*)rx_.buffer, size);
	rx_.busy = false;
}


/********************** external functions definition ************************/

// ---- MANEJO de ERRORES
__weak void driverSPI_error_callback(void)
{
  return;
}

// ---- INICIALIZACION
void driverSPI_init(void)
{
  tx_init_();
  rx_init_();
}

// ---- TRANSMISION
void driverSPI_tx_tick()
{
  tx_tick_();
}

// ---- AVISO NUEVOS DATOS POR SPI
bool driverSPI_rx_end(void)
{
	return rx_.busy;
}

// ---- LECTURA BUFFER DE RECEPCION
void driverSPI_rx_buffer(uint8_t *buffer, size_t size)
{
	rx_read_(buffer, size);
}

// ---- COMANDO LECTURA FLASH MEMORY
size_t drverSPI_readMemory(uint8_t *command, size_t size)
{
	if(size <= 0 || size > RX_BUFFER_SIZE)
	{
		return -1;
	}
	rx_.len = size;
	driverSPI_tx_(command, (size_t)strlen(command));
	return rx_.len;
}

/********************** end of file ******************************************/
