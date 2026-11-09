/*
 * File:   func_main.c
 * Author: T00904
 *
 * Created on 2026年2月23日, 下午 2:19
 */

#include "mcc_generated_files/LINDrivers/lin_slave.h"
#include "mcc_generated_files/eusart1.h"
#include "mcc_generated_files/pin_manager.h"
#include "mcc_generated_files/tmr0.h"


#include "func_main.h"
#include "uart_rx_guard.h"

// void Clear_No_Call_Warning(void);

// 消除未呼叫警告 假裝有使用這些函數
void Clear_No_Call_Warning(void) {
  uint8_t i = 0U;
  if (i == 1U) {
    PIN_MANAGER_IOC();
  } else if (i == 2U) {
    TMR0_StartTimer();
    TMR0_StopTimer();
    TMR0_ReadTimer();
    TMR0_WriteTimer(0U);
    TMR0_Reload(0U);
  } else if (i == 3U) {
    EUSART1_is_tx_done();
    EUSART1_is_tx_ready();
  } else if (i == 4U) {

  }
}

// 初始化軟體相關的變數和狀態
void software_Initialize(void) {
  Clear_No_Call_Warning();
  /*
   * main.c 中 SYSTEM_Initialize() 已經先完成 EUSART 初始化；
   * 此時尚未開啟全域中斷，適合替換 callback。
   */
  UART_RX_GuardInitialize();
}

void func_main(void) {
      if (UART_RX_GuardRecoverOverflow())
    {
        /*
         * 讓下一次 LIN_handler() 立即進入 LIN_RX_ERROR，
         * 放棄目前不完整的 LIN frame。
         */
        LIN_stopTimer();
    }
}