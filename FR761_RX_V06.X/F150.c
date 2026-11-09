/*
 * File:   F150.c
 * Author: T00904
 *
 * Created on 2026年3月2日, 上午 9:42
 */

#include "gpio.h"
#include <stdbool.h>
#include <stdint.h>

typedef uint8_t CarControlMode_t;
typedef uint8_t CarStatus_t;
enum CarControlMode {
  eOffDayP = 0x09,
  eOffDayN = 0x29,
  eParkDayP = 0x0A,
  eParkDayN = 0x2A,
  eLobeamDayP = 0x0B,
  eLobeamDayN = 0x2B,
  eAutoDayP = 0x0C,
  eAutoDayN = 0x4C,
  eOffNightP = 0x11,
  eOffNightN = 0x31,
  eParkNightP = 0x12,
  eParkNightN = 0x32,
  eLobeamNightP = 0x13,
  eLobeamNightN = 0x33,
  eAutoNightP = 0x94,
  eAutoNightN = 0xB4
};

enum CarStatus {
  eEngineON = 0x024,
  eEngineStart = 0x28,
  eDoorLock = 0x01,
  eDoorUnLock = 0x11,
  eTimeOut = 0x31,
};

// 遠燈bit6,超車bit7
// #define HIGH_BEAM_MASK ((uint8_t)0x40U)
// // 左方向
// #define mTURN_LEFT 0B00010000 // 0x10 data[1]
// // 右方向
// #define mTURN_RIGHT 0B00100000 // 0x20 data[1]
#define HIBESM_MASK ((uint8_t)0xC0U)


void func_F150(const uint8_t *data) {
  CarControlMode_t ContorlMode = data[2];
  CarStatus_t ControlStatus = data[0];

  if ((ControlStatus & 0x0F) == 0x04) {// for KD
    // 0x24 0x80 or 0x24 0x40 or 0x24 0xC0
    if ((data[1] & HIBESM_MASK) != 0U) {
      HIBEAM_ON();
    }

    switch (ContorlMode) {
    case eOffDayP:
      // POS OFF
      DRL_POS_OFF();
      break;

    case eOffDayN:
      // POS OFF
      DRL_POS_OFF();
      break;

    case eOffNightP:
      // POS OFF
      DRL_POS_OFF();
      break;

    case eOffNightN:
      // POS OFF
      DRL_POS_OFF();
      break;

    case eParkDayP:
      // POS ON
      POS_ON();
      break;

    case eParkDayN:
      // POS ON
      POS_ON();
      break;

    case eParkNightP:
      // POS ON
      POS_ON();
      break;

    case eParkNightN:
      // POS ON
      POS_ON();
      break;

    case eAutoDayP:
      // POS OFF
      DRL_POS_OFF();
      break;

    case eAutoDayN:
      // DRL ON
      DRL_ON();
      break;

    case eAutoNightP:
      // POS ON
      POS_ON();
      break;

    case eAutoNightN:
      // POS ON
      POS_ON();
      break;

    case eLobeamDayP:
      // POS ON
      POS_ON();
      break;

    case eLobeamDayN:
      // POS ON
      POS_ON();
      break;

    case eLobeamNightP:
      // POS ON
      POS_ON();
      break;

    case eLobeamNightN:
      // POS ON
      POS_ON();
      break;

    default:
      // 無法識別的資料，維持原本的狀態
      break;
    }

  } else if ((ControlStatus == 0x01) && ((data[1] & 0x0F) == 0x08)) { // for KD 01 X8
    // car lock信號(01 08) LED OFF.
    DRL_POS_OFF();
    HIBEAM_OFF();
  } else if ((ControlStatus == 0x31) && ((data[1] & 0x0F) == 0x08)) { // for KD 31 X8
    // car engine off+time out(31 08) LED OFF.
    DRL_POS_OFF();
    HIBEAM_OFF();
  } else if ((ControlStatus == 0x11) && ((data[1] & 0x0F) == 0x08)) { // for KD 11 X8
    // car unlock信號(11 09)+time out(11 08) LED OFF.
    DRL_POS_OFF();
    HIBEAM_OFF();
  } else {
    // 無法識別的資料，維持原本的狀態
  }

  // 只管Byte1,其它的資料不管
  if ((data[1] & HIBESM_MASK) == 0U) {
    HIBEAM_OFF();
  }
}
