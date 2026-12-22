#line 2 "D:\\usr\\RpgUS\\prog\\source\\stfroll.h"
#ifndef STFROLL_H
#define STFROLL_H

#ifdef VERSION_JP
void ccThStaffRoll(void* data);
#else
extern "C" void ccStartStaffRoll4();
#endif

#endif
