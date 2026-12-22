#line 2 "D:\\usr\\RpgUS\\prog\\source\\srdata.cpp"
#include "source/srdata.h"

#ifdef VERSION_JP
ccSRData g_srDataTop[1];
ccSRData g_srDataHomePage[1];
#elif defined(VERSION_KR)
ccSRData g_srDataTop[1];
extern ccSRData g_srDataRadioActor6[11];
extern ccSRData g_srDataRadioActor7[9];
extern ccSRData g_srDataWebDesign[5];
ccSRData g_srDataHomePage[1];
#endif

#include "source/srdata_text.inc"
