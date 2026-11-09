# 1 "F150.c"
# 1 "<built-in>" 1
# 1 "<built-in>" 3
# 295 "<built-in>" 3
# 1 "<command line>" 1
# 1 "<built-in>" 2
# 1 "C:/Users/t00904/.mchp_packs/Microchip/PIC16F1xxxx_DFP/1.5.133/xc8\\pic\\include/language_support.h" 1 3
# 2 "<built-in>" 2
# 1 "F150.c" 2







# 1 "./gpio.h" 1
# 12 "./gpio.h"
extern void HIBEAM_ON(void) ;
extern void HIBEAM_OFF(void) ;
extern void DRL_ON(void) ;
extern void POS_ON(void) ;
extern void DRL_POS_OFF(void) ;
# 9 "F150.c" 2
# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdbool.h" 1 3
# 10 "F150.c" 2
# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 1 3



# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/musl_xc8.h" 1 3
# 5 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 2 3
# 26 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 3
# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 1 3
# 133 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef unsigned short uintptr_t;
# 148 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef short intptr_t;
# 164 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef signed char int8_t;




typedef short int16_t;




typedef __int24 int24_t;




typedef long int32_t;





typedef long long int64_t;
# 194 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef long long intmax_t;





typedef unsigned char uint8_t;




typedef unsigned short uint16_t;




typedef __uint24 uint24_t;




typedef unsigned long uint32_t;





typedef unsigned long long uint64_t;
# 235 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/alltypes.h" 3
typedef unsigned long long uintmax_t;
# 27 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 2 3

typedef int8_t int_fast8_t;

typedef int64_t int_fast64_t;


typedef int8_t int_least8_t;
typedef int16_t int_least16_t;

typedef int24_t int_least24_t;
typedef int24_t int_fast24_t;

typedef int32_t int_least32_t;

typedef int64_t int_least64_t;


typedef uint8_t uint_fast8_t;

typedef uint64_t uint_fast64_t;


typedef uint8_t uint_least8_t;
typedef uint16_t uint_least16_t;

typedef uint24_t uint_least24_t;
typedef uint24_t uint_fast24_t;

typedef uint32_t uint_least32_t;

typedef uint64_t uint_least64_t;
# 148 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 3
# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/bits/stdint.h" 1 3
typedef int16_t int_fast16_t;
typedef int32_t int_fast32_t;
typedef uint16_t uint_fast16_t;
typedef uint32_t uint_fast32_t;
# 149 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include\\c99/stdint.h" 2 3
# 11 "F150.c" 2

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
# 50 "F150.c"
void func_F150(const uint8_t *data) {
  CarControlMode_t ContorlMode = data[2];
  CarStatus_t ControlStatus = data[0];

  if ((ControlStatus & 0x0F) == 0x04) {

    if ((data[1] & ((uint8_t)0xC0U)) != 0U) {
      HIBEAM_ON();
    }

    switch (ContorlMode) {
    case eOffDayP:

      DRL_POS_OFF();
      break;

    case eOffDayN:

      DRL_POS_OFF();
      break;

    case eOffNightP:

      DRL_POS_OFF();
      break;

    case eOffNightN:

      DRL_POS_OFF();
      break;

    case eParkDayP:

      POS_ON();
      break;

    case eParkDayN:

      POS_ON();
      break;

    case eParkNightP:

      POS_ON();
      break;

    case eParkNightN:

      POS_ON();
      break;

    case eAutoDayP:

      DRL_POS_OFF();
      break;

    case eAutoDayN:

      DRL_ON();
      break;

    case eAutoNightP:

      POS_ON();
      break;

    case eAutoNightN:

      POS_ON();
      break;

    case eLobeamDayP:

      POS_ON();
      break;

    case eLobeamDayN:

      POS_ON();
      break;

    case eLobeamNightP:

      POS_ON();
      break;

    case eLobeamNightN:

      POS_ON();
      break;

    default:

      break;
    }

  } else if ((ControlStatus == 0x01) && ((data[1] & 0x0F) == 0x08)) {

    DRL_POS_OFF();
    HIBEAM_OFF();
  } else if ((ControlStatus == 0x31) && ((data[1] & 0x0F) == 0x08)) {

    DRL_POS_OFF();
    HIBEAM_OFF();
  } else if ((ControlStatus == 0x11) && ((data[1] & 0x0F) == 0x08)) {

    DRL_POS_OFF();
    HIBEAM_OFF();
  } else {

  }


  if ((data[1] & ((uint8_t)0xC0U)) == 0U) {
    HIBEAM_OFF();
  }
}
