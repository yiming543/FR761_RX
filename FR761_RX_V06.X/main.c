/**
  Generated Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This is the main file generated using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  Description:
    This header file provides implementations for driver APIs for all modules
  selected in the GUI. Generation Information : Product Revision  :  PIC10 /
  PIC12 / PIC16 / PIC18 MCUs - 1.81.8 Device            :  PIC16F15213 Driver
  Version    :  2.00
*/

// 20251114 V01 CS:3EFF
// 輸出:HiBeam/DRL/POS

// 20251217 V02 CS:C5DF
// 修正接收功能.
// 新增LED OFF信號.

// 20260302 V03 CS:
// 將一些功能都做成獨立檔案方便之後修改
// 1. func_main.c: 主程式，包含軟體初始化和主迴圈
// 2. gpio.c/h: GPIO相關的函數和定義
// 3. F150.c/h: F150相關的函數和定義
// 4. 修正MCC產生的LIN驅動程式，一些資料轉換的警告。(明確的資料轉型)

//20260313 V04 CS:4AF9(5BA1)
//修正RX接收不穩定問題.
//修正為F150信號,外加ranger 2024 lock/unlock
//OFF mode:可以接收超車信號

//20260903 V05 CS:69BB
//依據最近量測信號更新程式(LampControl_t)
//修正引擎熄火LED沒有熄滅問題.

//20261022 V06 CS:C9DB
//原本time out(31 08) LED OFF.
//新增lock信號(01 08) LED OFF.
//(data[1] & 0xC0) HiBeam off
//(data[0]==0x24)&&(data[1] & 0xC0) HiBeam on
//新增uart_rx_guard.c 和 uart_rx_guard.h 避免UART接收溢位造成錯誤。
//未處理斷訊的情況，斷訊保持最後狀態
//開啟watch dog 2秒.



#include "func_main.h"
#include "mcc_generated_files/LINDrivers/lin_slave.h"
#include "mcc_generated_files/mcc.h"

/*
                         Main application
 */
int main(void) {
  // initialize the device
  SYSTEM_Initialize();
  software_Initialize();

  // When using interrupts, you need to set the Global and Peripheral Interrupt
  // Enable bits Use the following macros to:

  // Enable the Global Interrupts
  INTERRUPT_GlobalInterruptEnable();

  // Enable the Peripheral Interrupts
  INTERRUPT_PeripheralInterruptEnable();

  while (1) {
    // Add your application code
    CLRWDT();
    LIN_handler();
    func_main();
  }
  // return 0;
}
/**
 End of File
*/