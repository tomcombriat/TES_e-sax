#ifndef _read_shift_
#define _read_shift_

#include "config.h"


/*
      Combriat 2018, 2019, 2020, 2026
      This file is part of the OS embedded in the e-sax - TES
      This code is under GPL3

      
      This is the include file for the the shift registers
*/




uint32_t read_shift_regs()
{
  digitalWrite(SR_LOAD_PIN, LOW);
  digitalWrite(SR_LOAD_PIN, HIGH);
  uint32_t srRes = 0;
  for (byte i = 0; i < N_SHIFT_REG; i++) srRes += SR_SPI.transfer(0) << (8 * i);
  return srRes;
}


#endif
