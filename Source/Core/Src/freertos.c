/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "board.h"
#include "usart.h"
#include "can.h"
#include "spi.h"
#include "cmsis_os2.h"
#include "msg.h"
#include "gpio.h"
#include "i2c.h"
#include "rbuff.h"
#include "app_spi.h"
#include "app_acc.h"
#include "ethernet.h"
#include "app_rs232.h"
#include "UsrCmdlnp.h"
#include "dgns.h"
#include "tcms.h"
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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for rs232 */
osThreadId_t rs232Handle;
const osThreadAttr_t rs232_attributes = {
  .name = "rs232",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for ethernet_rx */
osThreadId_t ethernet_rxHandle;
const osThreadAttr_t ethernet_rx_attributes = {
  .name = "ethernet_rx",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow1,
};
/* Definitions for tcms_tx */
osThreadId_t tcms_txHandle;
const osThreadAttr_t tcms_tx_attributes = {
  .name = "tcms_tx",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for spi_tx */
osThreadId_t spi_txHandle;
const osThreadAttr_t spi_tx_attributes = {
  .name = "spi_tx",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for spi_rx */
osThreadId_t spi_rxHandle;
const osThreadAttr_t spi_rx_attributes = {
  .name = "spi_rx",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for can1_tx */
osThreadId_t can1_txHandle;
const osThreadAttr_t can1_tx_attributes = {
  .name = "can1_tx",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow1,
};
/* Definitions for can1_rx */
osThreadId_t can1_rxHandle;
const osThreadAttr_t can1_rx_attributes = {
  .name = "can1_rx",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow1,
};
/* Definitions for dec_can_tx */
osThreadId_t dec_can_txHandle;
const osThreadAttr_t dec_can_tx_attributes = {
  .name = "dec_can_tx",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for can2_rx */
osThreadId_t can2_rxHandle;
const osThreadAttr_t can2_rx_attributes = {
  .name = "can2_rx",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for temper_rx */
osThreadId_t temper_rxHandle;
const osThreadAttr_t temper_rx_attributes = {
  .name = "temper_rx",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for uart6 */
osThreadId_t uart6Handle;
const osThreadAttr_t uart6_attributes = {
  .name = "uart6",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for dgns_tx */
osThreadId_t dgns_txHandle;
const osThreadAttr_t dgns_tx_attributes = {
  .name = "dgns_tx",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for can_MsgQueue */
osMessageQueueId_t can_MsgQueueHandle;
const osMessageQueueAttr_t can_MsgQueue_attributes = {
  .name = "can_MsgQueue"
};
#if 1
/* Definitions for can_MsgQueue */
osMessageQueueId_t can_dec_MsgQueueHandle;
const osMessageQueueAttr_t can_dec_MsgQueue_attributes = {
  .name = "can_dec_MsgQueue"
};
#endif
/* Definitions for tcms_MsgQueue */
osMessageQueueId_t tcms_MsgQueueHandle;
const osMessageQueueAttr_t tcms_MsgQueue_attributes = {
  .name = "tcms_MsgQueue"
};
/* Definitions for dgns_MsgQueue */
osMessageQueueId_t dgns_MsgQueueHandle;
const osMessageQueueAttr_t dgns_MsgQueue_attributes = {
  .name = "dgns_MsgQueue"
};
/* Definitions for WDT_100ms_timer */
osTimerId_t WDT_100ms_timerHandle;
const osTimerAttr_t WDT_100ms_timer_attributes = {
  .name = "WDT_100ms_timer"
};
/* Definitions for POWER_MONITOR_timer */
osTimerId_t POWER_MONITOR_timerHandle;
const osTimerAttr_t POWER_MONITOR_timer_attributes = {
  .name = "POWER_MONITOR_timer"
};
/* Definitions for DEBUG_TIMER */
osTimerId_t DEBUG_TIMERHandle;
const osTimerAttr_t DEBUG_TIMER_attributes = {
  .name = "DEBUG_TIMER"
};
#if (ACC_ADD)
/* Definitions for DEBUG_TIMER */
osTimerId_t ACC_TIMERHandle;
const osTimerAttr_t ACC_TIMER_attributes = {
  .name = "ACC_TIMER"
};
#endif
/* Definitions for Spi_Mutex */
osMutexId_t Spi_MutexHandle;
const osMutexAttr_t Spi_Mutex_attributes = {
  .name = "Spi_Mutex"
};
/* Definitions for Eth_Mutex */
osMutexId_t Eth_MutexHandle;
const osMutexAttr_t Eth_Mutex_attributes = {
  .name = "Eth_Mutex"
};
/* Definitions for Can_Mutex */
osMutexId_t Can_MutexHandle;
const osMutexAttr_t Can_Mutex_attributes = {
  .name = "Can_Mutex"
};
/* Definitions for bs_can_Rx */
osSemaphoreId_t bs_can_RxHandle;
const osSemaphoreAttr_t bs_can_Rx_attributes = {
  .name = "bs_can_Rx"
};
/* Definitions for bs_spi_buf */
osSemaphoreId_t bs_spi_bufHandle;
const osSemaphoreAttr_t bs_spi_buf_attributes = {
  .name = "bs_spi_buf"
};
/* Definitions for spi_rx_evt */
osEventFlagsId_t spi_rx_evtHandle;
const osEventFlagsAttr_t spi_rx_evt_attributes = {
  .name = "spi_rx_evt"
};
/* Definitions for spi_tx_evt */
osEventFlagsId_t spi_tx_evtHandle;
const osEventFlagsAttr_t spi_tx_evt_attributes = {
  .name = "spi_tx_evt"
};
/* Definitions for uart6_evt */
osEventFlagsId_t uart6_evtHandle;
const osEventFlagsAttr_t uart6_evt_attributes = {
  .name = "uart6_evt"
};
/* Definitions for dbg_evt */
osEventFlagsId_t dbg_evtHandle;
const osEventFlagsAttr_t dbg_evt_attributes = {
  .name = "dbg_evt"
};
/* Definitions for log_evt */
osEventFlagsId_t log_evtHandle;
const osEventFlagsAttr_t log_evt_attributes = {
  .name = "log_evt"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void st_rs232(void *argument);
void st_ethernet_rx(void *argument);
void st_tcms_tx(void *argument);
void st_spi_tx(void *argument);
void st_spi_rx(void *argument);
void st_can1_tx(void *argument);
void st_can1_rx(void *argument);
void st_dec_can_tx(void *argument);
void st_can2_rx(void *argument);
void st_temper_rx(void *argument);
void st_uart6(void *argument);
void st_dgns_tx(void *argument);
void WDT_100ms_Callback(void *argument);
void POWER_MONITOR_Callback(void *argument);
void DEBUG_Callback(void *argument);
#if (ACC_ADD)
void ACC_Callback(void *argument);
#endif

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of Spi_Mutex */
  Spi_MutexHandle = osMutexNew(&Spi_Mutex_attributes);

  /* creation of Eth_Mutex */
  Eth_MutexHandle = osMutexNew(&Eth_Mutex_attributes);

  /* creation of Can_Mutex */
  Can_MutexHandle = osMutexNew(&Can_Mutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of bs_can_Rx */
  bs_can_RxHandle = osSemaphoreNew(1, 1, &bs_can_Rx_attributes);

  /* creation of bs_spi_buf */
  bs_spi_bufHandle = osSemaphoreNew(1, 1, &bs_spi_buf_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* Create the timer(s) */
  /* creation of WDT_100ms_timer */
  WDT_100ms_timerHandle = osTimerNew(WDT_100ms_Callback, osTimerPeriodic, NULL, &WDT_100ms_timer_attributes);

  /* creation of POWER_MONITOR_timer */
  POWER_MONITOR_timerHandle = osTimerNew(POWER_MONITOR_Callback, osTimerPeriodic, NULL, &POWER_MONITOR_timer_attributes);

  /* creation of DEBUG_TIMER */
  DEBUG_TIMERHandle = osTimerNew(DEBUG_Callback, osTimerPeriodic, NULL, &DEBUG_TIMER_attributes);
#if (ACC_ADD)
  /* creation of ACC_TIMER */
  ACC_TIMERHandle = osTimerNew(ACC_Callback, osTimerPeriodic, NULL, &ACC_TIMER_attributes);
#endif
  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  osTimerStart(WDT_100ms_timerHandle, 100);
  osTimerStart(POWER_MONITOR_timerHandle, 100);
  osTimerStart(DEBUG_TIMERHandle, 1);
#if (ACC_ADD)
  osTimerStart(ACC_TIMERHandle, 50);
#endif
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of can_MsgQueue */
  can_MsgQueueHandle = osMessageQueueNew (3, 256, &can_MsgQueue_attributes);

  /* creation of can_MsgQueue */
  can_dec_MsgQueueHandle = osMessageQueueNew (3, 256, &can_dec_MsgQueue_attributes);

  /* creation of tcms_MsgQueue */
  tcms_MsgQueueHandle = osMessageQueueNew (3, 256, &tcms_MsgQueue_attributes);

  /* creation of dgns_MsgQueue */
  dgns_MsgQueueHandle = osMessageQueueNew (3, 512, &dgns_MsgQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of rs232 */
  rs232Handle = osThreadNew(st_rs232, NULL, &rs232_attributes);

  /* creation of ethernet_rx */
  ethernet_rxHandle = osThreadNew(st_ethernet_rx, NULL, &ethernet_rx_attributes);

  /* creation of tcms_tx */
  tcms_txHandle = osThreadNew(st_tcms_tx, NULL, &tcms_tx_attributes);

  /* creation of spi_tx */
  spi_txHandle = osThreadNew(st_spi_tx, NULL, &spi_tx_attributes);

  /* creation of spi_rx */
  spi_rxHandle = osThreadNew(st_spi_rx, NULL, &spi_rx_attributes);

  /* creation of can1_tx */
  can1_txHandle = osThreadNew(st_can1_tx, NULL, &can1_tx_attributes);

  /* creation of can1_rx */
  can1_rxHandle = osThreadNew(st_can1_rx, NULL, &can1_rx_attributes);

  /* creation of dec_can_tx */
  dec_can_txHandle = osThreadNew(st_dec_can_tx, NULL, &dec_can_tx_attributes);

  /* creation of can2_rx */
  can2_rxHandle = osThreadNew(st_can2_rx, NULL, &can2_rx_attributes);

  /* creation of temper_rx */
  temper_rxHandle = osThreadNew(st_temper_rx, NULL, &temper_rx_attributes);

  /* creation of uart6 */
//  uart6Handle = osThreadNew(st_uart6, NULL, &uart6_attributes);

  /* creation of dgns_tx */
//  dgns_txHandle = osThreadNew(st_dgns_tx, NULL, &dgns_tx_attributes);


  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* creation of spi_rx_evt */
  spi_rx_evtHandle = osEventFlagsNew(&spi_rx_evt_attributes);

  /* creation of spi_tx_evt */
  spi_tx_evtHandle = osEventFlagsNew(&spi_tx_evt_attributes);

  /* creation of uart6_evt */
  uart6_evtHandle = osEventFlagsNew(&uart6_evt_attributes);

  /* creation of dbg_evt */
  dbg_evtHandle = osEventFlagsNew(&dbg_evt_attributes);

  /* creation of log_evt */
  log_evtHandle = osEventFlagsNew(&log_evt_attributes);

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_st_rs232 */
/**
  * @brief  Function implementing the rs232 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_st_rs232 */
void st_rs232(void *argument)
{
  /* USER CODE BEGIN st_rs232 */
  /* Infinite loop */
  rs232_task_process();
  /* USER CODE END st_rs232 */
}

/* USER CODE BEGIN Header_st_ethernet_rx */
/**
* @brief Function implementing the ethernet_rx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_ethernet_rx */
void st_ethernet_rx(void *argument)
{
  /* USER CODE BEGIN st_ethernet_rx */
  /* Infinite loop */
  ethernet_rx_proc();

  /* USER CODE END st_ethernet_rx */
}

/* USER CODE BEGIN Header_st_tcms_tx */
/**
* @brief Function implementing the tcms_tx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_tcms_tx */
void st_tcms_tx(void *argument)
{
  /* USER CODE BEGIN st_tcms_tx */
  /* Infinite loop */
  tcms_tx_proc();
  /* USER CODE END st_tcms_tx */
}

/* USER CODE BEGIN Header_st_spi_tx */
/**
* @brief Function implementing the spi_tx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_spi_tx */
void st_spi_tx(void *argument)
{
  /* USER CODE BEGIN st_spi_tx */
  /* Infinite loop */
  spi_tx_proc();
  /* USER CODE END st_spi_tx */
}

/* USER CODE BEGIN Header_st_spi_rx */
/**
* @brief Function implementing the spi_rx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_spi_rx */
void st_spi_rx(void *argument)
{
  /* USER CODE BEGIN st_spi_rx */
  /* Infinite loop */
  spi_rx_proc();
  /* USER CODE END st_spi_rx */
}

/* USER CODE BEGIN Header_st_can1_tx */
/**
* @brief Function implementing the can1_tx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_can1_tx */
void st_can1_tx(void *argument)
{
  /* USER CODE BEGIN st_can1_tx */
  /* Infinite loop */
  can1_tx_proc();
  /* USER CODE END st_can1_tx */
}

/* USER CODE BEGIN Header_st_can1_rx */
/**
* @brief Function implementing the can1_rx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_can1_rx */
void st_can1_rx(void *argument)
{
  /* USER CODE BEGIN st_can1_rx */
  /* Infinite loop */
  can1_rx_proc();
  /* USER CODE END st_can1_rx */
}

/* USER CODE BEGIN Header_st_dec_can_tx */
/**
* @brief Function implementing the dec_can_tx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_dec_can_tx */
void st_dec_can_tx(void *argument)
{
  /* USER CODE BEGIN st_dec_can_tx */
  /* Infinite loop */
  dec_can_tx_proc();

  /* USER CODE END st_dec_can_tx */
}

/* USER CODE BEGIN Header_st_can2_rx */
/**
* @brief Function implementing the can2_rx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_can2_rx */
void st_can2_rx(void *argument)
{
  /* USER CODE BEGIN st_can2_rx */
  /* Infinite loop */
  	can2_rx_proc();

  /* USER CODE END st_can2_rx */
}

/* USER CODE BEGIN Header_st_temper_rx */
/**
* @brief Function implementing the temper_rx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_temper_rx */
void st_temper_rx(void *argument)
{
  /* USER CODE BEGIN st_temper_rx */
  /* Infinite loop */
  	temp_proc();

  /* USER CODE END st_temper_rx */
}

/* USER CODE BEGIN Header_st_uart6 */
/**
* @brief Function implementing the uart6 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_uart6 */
void st_uart6(void *argument)
{
  /* USER CODE BEGIN st_uart6 */
  /* Infinite loop */
  Acc_proc();
  /* USER CODE END st_uart6 */
}

/* USER CODE BEGIN Header_st_dgns_tx */
/**
* @brief Function implementing the dgns_tx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_st_dgns_tx */
void st_dgns_tx(void *argument)
{
  /* USER CODE BEGIN st_dgns_tx */
  /* Infinite loop */
  //test dgns_tx Annotation Processing...
  //dgns_tx_proc();
  /* USER CODE END st_dgns_tx */
}

/* WDT_100ms_Callback function */
void WDT_100ms_Callback(void *argument)
{
  /* USER CODE BEGIN WDT_100ms_Callback */
  HAL_GPIO_TogglePin(CPU_RUN_LED_GPIO_Port, CPU_RUN_LED_Pin);
  HAL_GPIO_TogglePin(WDI_GPIO_Port, WDI_Pin);
  /* USER CODE END WDT_100ms_Callback */
}

/* POWER_MONITOR_Callback function */
void POWER_MONITOR_Callback(void *argument)
{
  /* USER CODE BEGIN POWER_MONITOR_Callback */
  Check_Voltage();
  /* USER CODE END POWER_MONITOR_Callback */
}

/* DEBUG_Callback function */
void DEBUG_Callback(void *argument)
{
  /* USER CODE BEGIN DEBUG_Callback */
  DBGRevTimeOut(); 
  
  /* USER CODE END DEBUG_Callback */
}

#if (ACC_ADD)
/* DEBUG_Callback function */
void ACC_Callback(void *argument)
{
  /* USER CODE BEGIN DEBUG_Callback */
  if(Com_Id_Setting_Flag == ATC1_COM_ID)
  {
  	osEventFlagsSet(uart6_evtHandle, ACC_TX_EVT);
  }
  
  /* USER CODE END DEBUG_Callback */
}
#endif
/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

