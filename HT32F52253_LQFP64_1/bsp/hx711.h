#ifndef __HX711_H__
#define __HX711_H__
#include "config.h"
void Init_HX711pin(void);
u32 HX711_Read(void);
void Get_Maopi(void);
void Get_Weight(void);
#endif

