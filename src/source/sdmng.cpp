#line 2 "D:\\usr\\RpgUS\\prog\\source\\sdmng.cpp"
#include "source/sdmng.h"
#include "source/ccSaveData.h"
#include "source/gamectrl.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/charitem.h"
#include "source/chartbl.h"
#include "system/system.h"
#include "string.h"
#include "stdlib.h"
#include "source/mcard.h"
#include "system/thread.h"
#include "system/sysmem.h"
#include "source/camera.h"
#include "source/common.h"
#include "system/font.h"
#include "source/walltbl.h"
#include "source/wavetbl.h"
#include "source/message.h"
#include "source/fetbl.h"
#include "source/menumsg.h"
#include "source/msgtbl.h"
#include "source/itemtbl.h"
#include "source/pgrace.h"

short f_limitTbl[20] = {
    5, 15, 26, 38, 51, 11, 21, 36, 52, 69, 9, 19, 30, 42, 55, 15, 25, 40, 56, 73,
};

// NUL-separated lines
static char* saveSysMsgNOCARD =
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xAA\0"
    "\x8D\xB7\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\0\0";
static char* saveSysMsgTYPE =
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xC5\x82\xCD\0"
    "\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\0\0";
static char* saveSysMsgMEMFULL =
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xCC\0"
    "\x8B\xF3\x82\xAB\x97\x65\x97\xCA\x82\xAA\x95\x73\x91\xAB\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\0\0";
static char* saveSysMsgMEMFULL2 =
    "\x82\xB1\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xF0\x83\x5A\x81\x5B\x83\x75\x82\xB7\x82\xE9\x82\xC9\x82\xCD\0"
    "\x82\x55\x82\x57\x82\x52\x82\x6A\x82\x61\x88\xC8\x8F\xE3\x82\xCC\x8B\xF3\x82\xAB\x97\x65\x97\xCA\x82\xAA\0"
    "\x95\x4B\x97\x76\x82\xC5\x82\xB7\x81\x42\0\0";
static char* saveSysMsgNOFORMAT =
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xAA\0"
    "\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\0\0";
static char* saveSysMsgNOFORMAT2 =
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xF0\0"
    "\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0";
static char* saveSysMsgSLOTSEL =
    "\x82\x6C\x82\x64\x82\x6C\x82\x6E\x82\x71\x82\x78\x81\x40\x82\x62\x82\x60\x82\x71\x82\x63\x8D\xB7\x8D\x9E\x8C\xFB\x82\xF0\0"
    "\x91\x49\x82\xF1\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\0\0\0";
static char* saveSysMsgLOADSEL = "\x83\x8D\x81\x5B\x83\x68\x82\xB7\x82\xE9\x83\x66\x81\x5B\x83\x5E\x82\xF0\x91\x49\x82\xF1\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\0\0\0\0";
static char* saveSysMsgLOAD = "\x82\xB1\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xF0\x83\x8D\x81\x5B\x83\x68\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0\0\0";
static char* saveSysMsgLOADING =
    "\x83\x8D\x81\x5B\x83\x68\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\0"
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xF0\0"
    "\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\0";
static char* saveSysMsgLOADEND = "\x83\x66\x81\x5B\x83\x5E\x82\xCC\x83\x8D\x81\x5B\x83\x68\x82\xAA\x8F\x49\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\0\0\0\0";
static char* saveSysMsgLOADERR = "\x83\x66\x81\x5B\x83\x5E\x82\xCC\x83\x8D\x81\x5B\x83\x68\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\0\0\0\0";
static char* saveSysMsgSAVESEL = "\x83\x5A\x81\x5B\x83\x75\x82\xB7\x82\xE9\x8F\xEA\x8F\x8A\x82\xF0\x91\x49\x82\xF1\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\0\0\0\0";
static char* saveSysMsgSAVE =
    "\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\0"
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xF0\0"
    "\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\0";
static char* saveSysMsgSAVEEND = "\x83\x66\x81\x5B\x83\x5E\x82\xCC\x83\x5A\x81\x5B\x83\x75\x82\xAA\x8F\x49\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\0\0\0\0";
static char* saveSysMsgSAVEERR = "\x83\x66\x81\x5B\x83\x5E\x82\xCC\x83\x5A\x81\x5B\x83\x75\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\0\0\0\0";
static char* saveSysMsgNEWWRITE = "\x90\x56\x82\xB5\x82\xA2\x83\x66\x81\x5B\x83\x5E\x82\xF0\x8D\xEC\x90\xAC\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0\0\0";
static char* saveSysMsgOVERWRITE =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB7\x82\xE9\x82\xC6\x91\x4F\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xCD\x8F\xC1\x82\xA6\x82\xC4\0"
    "\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7\0"
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0";
static char* saveSysMsgFORMAT =
    "\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\0"
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xF0\0"
    "\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\0";
static char* saveSysMsgFORMATEND =
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xCC\0"
    "\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xAA\x8F\x49\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\0\0";
static char* saveSysMsgFORMATERR = "\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\0\0\0\0";
static char* saveSysMsgMKDIR =
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xF0\x8D\xEC\x90\xAC\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\0"
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\0"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xF0\0"
    "\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\0";
static char* saveSysMsgMKDIREND = "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xCC\x8D\xEC\x90\xAC\x82\xAA\x8F\x49\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\0\0\0\0";
static char* saveSysMsgMKDIRERR = "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xCC\x8D\xEC\x90\xAC\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\0\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_10 =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xE6\x82\xA4\x82\xC6\x82\xB5\x82\xC4\x82\xA2\x82\xE9\x83\x66\x81\x5B\x83\x5E\x82\xCD\0"
    "#R\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x50\x83\x4E\x83\x8A\x83\x41\x83\x66\x81\x5B\x83\x5E#W\x82\xC5\x82\xB7\0"
    "\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x51\x82\xD6\x88\xF8\x8C\x70\x82\xAE\x82\xCC\x82\xC9\x95\x4B\x97\x76\x82\xC5\x82\xB7\0\0";
static char* saveSysMsgClrDataOVERWRITE_11 =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB7\x82\xE9\x82\xC6#R\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x50\x83\x4E\x83\x8A\x83\x41\x83\x66\x81\x5B\x83\x5E#W\0"
    "\x82\xAA#R\x8E\xB8\x82\xED\x82\xEA\x82\xC4\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7#W\0"
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0";
static char* saveSysMsgClrDataOVERWRITE_20 =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xE6\x82\xA4\x82\xC6\x82\xB5\x82\xC4\x82\xA2\x82\xE9\x83\x66\x81\x5B\x83\x5E\x82\xCD\0"
    "#R\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x51\x83\x4E\x83\x8A\x83\x41\x83\x66\x81\x5B\x83\x5E#W\x82\xC5\x82\xB7\0"
    "\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x52\x82\xD6\x88\xF8\x8C\x70\x82\xAE\x82\xCC\x82\xC9\x95\x4B\x97\x76\x82\xC5\x82\xB7\0\0";
static char* saveSysMsgClrDataOVERWRITE_21 =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB7\x82\xE9\x82\xC6#R\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x51\x83\x4E\x83\x8A\x83\x41\x83\x66\x81\x5B\x83\x5E#W\0"
    "\x82\xAA#R\x8E\xB8\x82\xED\x82\xEA\x82\xC4\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7#W\0"
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0";
static char* saveSysMsgClrDataOVERWRITE_30 =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xE6\x82\xA4\x82\xC6\x82\xB5\x82\xC4\x82\xA2\x82\xE9\x83\x66\x81\x5B\x83\x5E\x82\xCD\0"
    "#R\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x52\x83\x4E\x83\x8A\x83\x41\x83\x66\x81\x5B\x83\x5E#W\x82\xC5\x82\xB7\0"
    "\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x53\x82\xD6\x88\xF8\x8C\x70\x82\xAE\x82\xCC\x82\xC9\x95\x4B\x97\x76\x82\xC5\x82\xB7\0\0";
static char* saveSysMsgClrDataOVERWRITE_31 =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB7\x82\xE9\x82\xC6#R\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x52\x83\x4E\x83\x8A\x83\x41\x83\x66\x81\x5B\x83\x5E#W\0"
    "\x82\xAA#R\x8E\xB8\x82\xED\x82\xEA\x82\xC4\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7#W\0"
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0";
static char* saveSysMsgClrDataOVERWRITE_40 =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xE6\x82\xA4\x82\xC6\x82\xB5\x82\xC4\x82\xA2\x82\xE9\x83\x66\x81\x5B\x83\x5E\x82\xCD\0"
    "#R\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x53\x83\x4E\x83\x8A\x83\x41\x83\x66\x81\x5B\x83\x5E#W\x82\xC5\x82\xB7\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_41 =
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB7\x82\xE9\x82\xC6#R\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x53\x83\x4E\x83\x8A\x83\x41\x83\x66\x81\x5B\x83\x5E#W\0"
    "\x82\xAA#R\x8E\xB8\x82\xED\x82\xEA\x82\xC4\x82\xB5\x82\xDC\x82\xA2\x82\xDC\x82\xB7#W\0"
    "\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0";
static char* saveSysMsgNODIR =
    "\x82\xB1\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\0"
    "\x8D\xEC\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\0"
    "\x8D\xEC\x90\xAC\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0";
static char* saveSysMsgNODIR_10 =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x50\x82\xCC\0"
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\x8D\xEC\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42\0"
    "\x81\x69\x8A\x65\x82\x75\x82\x8F\x82\x8C\x96\x88\x82\xC9\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\x95\x4B\x97\x76\x81\x6A\0\0";
static char* saveSysMsgNODIR_11 =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x50\x82\xCC\0"
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xF0\x8D\xEC\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0\0";
static char* saveSysMsgNODIR_20 =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x51\x82\xCC\0"
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\x8D\xEC\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42\0"
    "\x81\x69\x8A\x65\x82\x75\x82\x8F\x82\x8C\x96\x88\x82\xC9\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\x95\x4B\x97\x76\x81\x6A\0\0";
static char* saveSysMsgNODIR_21 =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x51\x82\xCC\0"
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xF0\x8D\xEC\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0\0";
static char* saveSysMsgNODIR_30 =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x52\x82\xCC\0"
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\x8D\xEC\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42\0"
    "\x81\x69\x8A\x65\x82\x75\x82\x8F\x82\x8C\x96\x88\x82\xC9\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\x95\x4B\x97\x76\x81\x6A\0\0";
static char* saveSysMsgNODIR_31 =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x52\x82\xCC\0"
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xF0\x8D\xEC\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0\0";
static char* saveSysMsgNODIR_40 =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x53\x82\xCC\0"
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\x8D\xEC\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42\0"
    "\x81\x69\x8A\x65\x82\x75\x82\x8F\x82\x8C\x96\x88\x82\xC9\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xAA\x95\x4B\x97\x76\x81\x6A\0\0";
static char* saveSysMsgNODIR_41 =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x53\x82\xCC\0"
    "\x83\x5A\x81\x5B\x83\x75\x97\xCC\x88\xE6\x82\xF0\x8D\xEC\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48\0\0\0";
static char* saveSysMsgNODIR_10_LD =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x50\x82\xCC\0"
    "\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42\0\0\0";
static char* saveSysMsgNODIR_20_LD =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x51\x82\xCC\0"
    "\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42\0\0\0";
static char* saveSysMsgNODIR_30_LD =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x52\x82\xCC\0"
    "\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42\0\0\0";
static char* saveSysMsgNODIR_40_LD =
    "\x83\x68\x83\x62\x83\x67\x83\x6E\x83\x62\x83\x4E\x82\x75\x82\x8F\x82\x8C\x81\x44\x82\x53\x82\xCC\0"
    "\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x42\0\0\0";
static char* saveSysMsgDATA_BRK = "\x83\x66\x81\x5B\x83\x5E\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\0\0\0\0";
static char* saveSysMsgNOCARD_Boot =
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xAA\0"
    "\x8D\xB7\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42\0"
    "\x82\xB1\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xF0\x83\x5A\x81\x5B\x83\x75\x82\xB7\x82\xE9\x82\xC9\x82\xCD\x82\x55\x82\x57\x82\x52\x82\x6A\x82\x61\x88\xC8\x8F\xE3\x82\xCC\x8B\xF3\x82\xAB\x97\x65\x97\xCA\x82\xAA\0"
    "\x95\x4B\x97\x76\x82\xC5\x82\xB7\x81\x42\0"
    "\x82\xB1\x82\xCC\x82\xDC\x82\xDC\x82\xC5\x8A\x4A\x8E\x6E\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0";
static char* saveSysMsgMEMFULL_Boot =
    "\x81\x68\x82\x6F\x82\x8C\x82\x81\x82\x99\x82\x72\x82\x94\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E\x81\x40\x82\x51\x81\x68\x90\xEA\x97\x70\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x81\x69\x82\x57\x82\x6C\x82\x61\x81\x6A\x82\xCC\0"
    "\x8B\xF3\x82\xAB\x97\x65\x97\xCA\x82\xAA\x95\x73\x91\xAB\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42\0"
    "\x82\xB1\x82\xCC\x83\x51\x81\x5B\x83\x80\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xF0\x83\x5A\x81\x5B\x83\x75\x82\xB7\x82\xE9\x82\xC9\x82\xCD\x82\x55\x82\x57\x82\x52\x82\x6A\x82\x61\x88\xC8\x8F\xE3\x82\xCC\x8B\xF3\x82\xAB\x97\x65\x97\xCA\x82\xAA\0"
    "\x95\x4B\x97\x76\x82\xC5\x82\xB7\x81\x42\0"
    "\x82\xB1\x82\xCC\x82\xDC\x82\xDC\x82\xC5\x8A\x4A\x8E\x6E\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48\0";

// Indexed by message number
static char* saveSysMsg[58] = {
    0,
    0,
    0,
    0,
    0,
    saveSysMsgNOCARD,
    saveSysMsgTYPE,
    saveSysMsgMEMFULL,
    saveSysMsgMEMFULL2,
    saveSysMsgNOFORMAT,
    saveSysMsgNOFORMAT2,
    saveSysMsgNODIR,
    saveSysMsgSLOTSEL,
    0,
    0,
    saveSysMsgLOADSEL,
    saveSysMsgLOAD,
    saveSysMsgLOAD,
    saveSysMsgLOADING,
    saveSysMsgLOADING,
    saveSysMsgLOADEND,
    saveSysMsgLOADERR,
    saveSysMsgSAVESEL,
    saveSysMsgSAVE,
    saveSysMsgSAVEEND,
    saveSysMsgSAVEERR,
    saveSysMsgNEWWRITE,
    saveSysMsgOVERWRITE,
    saveSysMsgFORMAT,
    saveSysMsgFORMATEND,
    saveSysMsgFORMATERR,
    saveSysMsgMKDIR,
    saveSysMsgMKDIREND,
    saveSysMsgMKDIRERR,
    saveSysMsgNOCARD_Boot,
    saveSysMsgMEMFULL_Boot,
    saveSysMsgClrDataOVERWRITE_10,
    saveSysMsgClrDataOVERWRITE_11,
    saveSysMsgClrDataOVERWRITE_20,
    saveSysMsgClrDataOVERWRITE_21,
    saveSysMsgClrDataOVERWRITE_30,
    saveSysMsgClrDataOVERWRITE_31,
    saveSysMsgClrDataOVERWRITE_40,
    saveSysMsgClrDataOVERWRITE_41,
    saveSysMsgNODIR_10,
    saveSysMsgNODIR_11,
    saveSysMsgNODIR_20,
    saveSysMsgNODIR_21,
    saveSysMsgNODIR_30,
    saveSysMsgNODIR_31,
    saveSysMsgNODIR_40,
    saveSysMsgNODIR_41,
    saveSysMsgNOFORMAT,
    saveSysMsgNODIR_10_LD,
    saveSysMsgNODIR_20_LD,
    saveSysMsgNODIR_30_LD,
    saveSysMsgNODIR_40_LD,
    saveSysMsgDATA_BRK,
};

ccSaveSys* saveSys;

static void ccThSaveSys(ccTscb*);

static void ccThSaveSys(ccTscb* tscb)
{
    tscb->name = "SAVE SYS";
    while (1) {
        tscb->Breath(1);
        saveSys->MainProccess();
    }
}

// FAKEMATCH
static double DroppedDouble(double a, double b)
{
    return a + b;
}

ccSaveSys::ccSaveSys()
{
    InitInfo();

    port = 0;
    fileNum = 0;
    result = 4;
    proccess = 1;
    operate = 0;
    tscb = 0;
}

void ccSaveSys::InitInfo()
{
    int i;

    for (i = 0; i < 12; i++) {
        info[i].status = 0;
        info[i].level = 0;
        info[i].clearFlag = 0;
        info[i].parodyFlag = 0;
        info[i].sum = 0;
        info[i].playtime = 0;

        infoPrev[i].status = 0;
        infoPrev[i].level = 0;
        infoPrev[i].clearFlag = 0;
        infoPrev[i].parodyFlag = 0;
        infoPrev[i].sum = 0;
        infoPrev[i].playtime = 0;
    }
}

int ccSaveSys::CheckRightInfo(ccSaveDataInfo* inf)
{
    int ret;
    int i;

    ret = 1;

    for (i = 0; i < 12; i++) {
        switch (inf[i].status) {
        default:
            ret = 0;
            break;
        case 0:
            if (inf[i].level || inf[i].clearFlag || inf[i].parodyFlag || inf[i].sum || inf[i].playtime) {
                ret = 0;
            }
            break;
        case 1:
            if (inf[i].level < 0 || inf[i].level > 99 || inf[i].clearFlag < 0 || inf[i].clearFlag > 4 || inf[i].parodyFlag < 0 || inf[i].parodyFlag > 1
                || inf[i].playtime < 0 || inf[i].playtime > 215999940) {
                ret = 0;
            }
            break;
        }
        if (!ret) {
            break;
        }
    }

    return ret;
}

void ccSaveSys::StartReq(int op)
{
    tscb = ccStartThread(ccThSaveSys, 20, 0x1000);
    result = 4;
    proccess = 0;
    operate = op;
}

void ccSaveSys::EndReq()
{
    if (tscb) {
        ccDeleteThread(tscb);
        tscb = 0;
    }
}

void ccSaveSys::SlotSelectReq()
{
    proccess = 2;
    result = 12;
}

void ccSaveSys::LoadInfoReq(int pn)
{
    InitInfo();

    proccess = 3;
    result = 4;
    port = pn;
    if (operate == 2) {
        operate = 1;
    }
}

void ccSaveSys::LoadInfoPrevReq(int pn)
{
    InitInfo();

    proccess = 4;
    result = 4;
    operate = 2;
    port = pn;
}

void ccSaveSys::LoadSelectReq()
{
    proccess = 5;
    result = 15;
}

void ccSaveSys::LoadDataReq(int fn)
{
    proccess = 6;
    result = 4;
    fileNum = fn;
    if (operate == 2) {
        operate = 1;
    }
}

void ccSaveSys::LoadDataPrevReq(int fn)
{
    proccess = 7;
    result = 4;
    fileNum = fn;
    operate = 2;
}

void ccSaveSys::SaveSelectReq()
{
    proccess = 10;
    result = 22;
}

void ccSaveSys::SaveDataReq(int fn)
{
    proccess = 11;
    result = 4;
    fileNum = fn;
}

void ccSaveSys::BootCheckReq()
{
    proccess = 16;
    result = 4;
}

void ccSaveSys::BootCheckProccess()
{
    int pr;
    int chk0;
    int chk1;
    pr = 0;
    while (1) {
        ccBreathThread(1);

        if (result == 1) {
            break;
        }

        switch (pr) {
        case 0:

            chk0 = ccMc->CheckPort(0, 0);
            if (chk0 != 3 && chk0 != 1 && chk0 != 0) {
                proccess = 1;
                result = 1;
            }
            pr++;
            break;

        case 1:

            chk1 = ccMc->CheckPort(1, 0);
            if (chk1 != 3 && chk1 != 1 && chk1 != 0) {
                proccess = 1;
                result = 1;
            }
            pr++;
            break;
        case 2:
            if (chk0 == 3) {
                result = 0x8023;
            }
            else if (chk1 == 3) {
                result = 0x8023;
            }
            else if (chk0 == 1 || chk0 == 0) {
                result = 0x8022;
            }
            else if (chk1 == 1 || chk1 == 0) {
                result = 0x8022;
            }
            pr = 0;
            break;
        }
    }
}

// Whether a memory card holds clear data of this volume or a later one
int ccSaveSys::ClearFlagCheck()
{
    ccSaveDataInfo infoTemp[12];
    int port;
    int i;

    for (port = 0; port < 2; port++) {
        if (ccMc->CheckPort(port, 0) < 0) {
            if (ccMc->ReadSys(port, 0, infoTemp, sizeof(infoTemp), volumeNum) != 5) {
                if (CheckRightInfo(infoTemp)) {
                    for (i = 0; i < 12; i++) {
                        if (infoTemp[i].clearFlag >= volumeNum) {
                            return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}

static inline void SlotChecksum(unsigned short& sum, const void* data, int size)
{
    sum = 0;
    for (int i = 0; i < size; i++) {
        sum += *(unsigned char*)((spointer)data + i);
    }
}

void ccSaveSys::MainProccess()
{
    int chk;
    int ret;
    ccSaveDataInfo infoTemp[12];
    ccSaveDataInfo* info;
    ccSaveData* sd;
    int vol;
    unsigned short sum0;
    if (proccess == 0) {
        return;
    }
    // The game is paused around every memory card access
    if (proccess == 16) {
        BootCheckProccess();
        return;
    }

    if (proccess == 2) {
        return;
    }
    if (result & 0x2000) {
        return;
    }
    if (!(result & 0xFFF)) {
        return;
    }
    if ((result & 0xFFF) == 1) {
        return;
    }
    chk = ccMc->CheckPort(port, 0);
    if (chk == 0) {
        result = 0x2005;
        proccess = 1;
        return;
    }

    if (GetProccess() == 2) {
        return;
    }
    if (result & 0x2000) {
        return;
    }
    if (!(result & 0xFFF)) {
        return;
    }
    if ((result & 0xFFF) == 1) {
        return;
    }
    if (proccess == 1) {
        return;
    }
    if (!(result & 0x3000) && !(result & 0x8000)) {
        if ((result & 0xFFF) != 0 && (result & 0xFFF) != 0x1C && (result & 0xFFF) != 0x1F) {
            if (chk >= 0) {
                switch (chk) {
                case 1:
                    result = 0x2006;
                    proccess = 1;
                    return;
                case 3:
                    if (operate == 2) {
                        break;
                    }
                    if (operate == 1) {
                        switch (volumeNum) {
                        default:
                            result = 0x1035;
                            break;
                        case 2:
                            result = 0x1036;
                            break;
                        case 3:
                            result = 0x1037;
                            break;
                        case 4:
                            result = 0x1038;
                            break;
                        }
                        proccess = 1;
                        return;
                    }
                    result = 0x2007;
                    proccess = 1;
                    return;
                case 2:

                    if (operate == 1 || operate == 2) {
                        result = 0x1034;
                        proccess = 1;
                    }
                    else {
                        result = 0x1009;
                        proccess = 1;
                    }
                    return;
                case 4:
                    if (operate == 2) {
                        break;
                    }
                    if (operate == 1) {
                        switch (volumeNum) {
                        default:
                            result = 0x1035;
                            break;
                        case 2:
                            result = 0x1036;
                            break;
                        case 3:
                            result = 0x1037;
                            break;
                        case 4:
                            result = 0x1038;
                            break;
                        }
                        proccess = 1;
                        return;
                    }

                    switch (volumeNum) {
                    default:
                        result = 0x102C;
                        break;
                    case 2:
                        result = 0x102E;
                        break;
                    case 3:
                        result = 0x1030;
                        break;
                    case 4:
                        result = 0x1032;
                        break;
                    }
                    proccess = 1;
                    return;
                }
            }
        }
    }

    memset(infoTemp, -1, sizeof(infoTemp));

    switch (proccess) {
    case 3:

        proccess = 1;

        info = infoTemp;

        if ((ret = ccMc->ReadSys(port, 0, info, sizeof(infoTemp), volumeNum)) == 5) {
            if (operate == 1 || operate == 2) {
                switch (volumeNum) {
                default:
                    result = 0x1035;
                    break;
                case 2:
                    result = 0x1036;
                    break;
                case 3:
                    result = 0x1037;
                    break;
                case 4:
                    result = 0x1038;
                    break;
                }
            }
            else {
                switch (volumeNum) {
                default:
                    result = 0x102C;
                    break;
                case 2:
                    result = 0x102E;
                    break;
                case 3:
                    result = 0x1030;
                    break;
                case 4:
                    result = 0x1032;
                    break;
                }
            }
        }
        else if (saveSys->CheckRightInfo(info)) {
            info = saveSys->GetInfo(0);
            for (int i = 0; i < 12; i++) {
                info[i] = infoTemp[i];
            }
            result = 1;
        }
        else {
            result = 1;
        }
        break;
    case 4:

        proccess = 1;

        info = infoTemp;
        vol = volumeNum - 1;
        if (vol <= 0 || vol > 3) {
            vol = 1;
        }

        if ((ret = ccMc->ReadSys(port, 0, info, sizeof(infoTemp), vol)) == 5) {
            if (operate == 1 || operate == 2) {
                switch (vol) {
                default:
                    result = 0x1035;
                    break;
                case 2:
                    result = 0x1036;
                    break;
                case 3:
                    result = 0x1037;
                    break;
                case 4:
                    result = 0x1038;
                    break;
                }
            }
            else {
                switch (vol) {
                default:
                    result = 0x102C;
                    break;
                case 2:
                    result = 0x102E;
                    break;
                case 3:
                    result = 0x1030;
                    break;
                case 4:
                    result = 0x1032;
                    break;
                }
            }
        }
        else if (saveSys->CheckRightInfo(info)) {
            info = saveSys->GetInfoPrev(0);
            for (int i = 0; i < 12; i++) {
                info[i] = infoTemp[i];
            }
            result = 1;
        }
        else {
            result = 1;
        }
        break;
    case 6:

        proccess = 1;

        result = 0x8010;
        break;
    case 7:

        proccess = 1;

        result = 0x8011;
        break;
    case 8:

        proccess = 1;

        if (game) {
            game->gameCntStop = 1;
        }
        result = 0x10012;

        sd = (ccSaveData*)ccMalloc(SAVE_SLOT_BYTES);
        if ((ret = ccMc->DataRead(port, 0, fileNum, sd, SAVE_SLOT_BYTES, volumeNum)) == 5) {
            result = 0x2015;
        }
        else {
            info = saveSys->GetInfo(fileNum);
            SlotChecksum(sum0, sd, SAVE_SLOT_BYTES);
            unsigned short sum1 = info->sum;
            if (sum1 == sum0) {
                *saveData = *sd;
                *saveDataEx = *(ccSaveDataEx*)(sd + 1);
                result = 0x2014;
            }
            else {
                result = 0x2039;
            }
        }

        ccFree(sd);
        if (game) {
            game->gameCntStop = 0;
        }
        break;
    case 9:

        proccess = 1;

        if (game) {
            game->gameCntStop = 1;
        }
        result = 0x10012;

        sd = (ccSaveData*)ccMalloc(sizeof(ccSaveData));
        vol = volumeNum - 1;
        if (vol <= 0 || vol > 3) {
            vol = 1;
        }

        if ((ret = ccMc->DataRead(port, 0, fileNum, sd, sizeof(ccSaveData), vol)) == 5) {
            result = 0x2015;
        }
        else {
            info = saveSys->GetInfoPrev(fileNum);
            SlotChecksum(sum0, sd, sizeof(ccSaveData));
            unsigned short sum1 = info->sum;
            if (sum1 == sum0) {
                *saveData = *sd;
                result = 0x2014;
            }
            else {
                result = 0x2039;
            }
        }

        ccFree(sd);
        if (game) {
            game->gameCntStop = 0;
        }
        break;
    case 11:

        proccess = 1;

        info = saveSys->GetInfo(fileNum);
        if (info->status) {
            if (info->clearFlag < volumeNum || info->clearFlag == saveData->clearFlag) {
                result = 0x801B;
            }
            else {
                switch (volumeNum) {
                case 1:
                    result = 0x1024;
                    break;
                case 2:
                    result = 0x1026;
                    break;
                case 3:
                    result = 0x1028;
                    break;
                case 4:
                    result = 0x102A;
                    break;
                }
            }
        }
        else {
            result = 0x801A;
        }
        break;
    case 12:
    case 13: {
        proccess = 1;

        if (game) {
            game->gameCntStop = 1;
        }
        result = 0x10017;

        sd = (ccSaveData*)ccMalloc(SAVE_SLOT_BYTES);
        *sd = *saveData;
        *(ccSaveDataEx*)(sd + 1) = *saveDataEx;

        SlotChecksum(sum0, sd, SAVE_SLOT_BYTES);

        info = saveSys->GetInfo(fileNum);
        info->status = 1;
        info->level = saveData->GetSpcParam(0)->base.level;
        strcpy(info->name, saveData->GetSpcParam(0)->base.name);
        info->playtime = saveData->playTime;
        info->clearFlag = saveData->clearFlag;
        info->parodyFlag = saveData->parodyFlag;
        info->sum = sum0;

        info = saveSys->GetInfo(0);
        if (ccMc->SaveSys(port, 0, info, sizeof(infoTemp)) == 6) {
            result = 0x2019;
        }
        else {
            if (ccMc->DataWrite(port, 0, fileNum, sd, SAVE_SLOT_BYTES) == 6) {
                result = 0x2019;
            }
            else {
                result = 0x1018;
            }
        }
        ccFree(sd);
        if (game) {
            game->gameCntStop = 0;
        }
        break;
    }
    case 14:

        proccess = 1;

        if (ccMc->Format(port, 0) == 8) {
            result = 0x201E;
        }
        else {
            result = 0x101D;
        }
        break;
    case 15: {
        int mkdirres;

        proccess = 1;

        mkdirres = ccMc->MakeDir(port, 0);
        if (mkdirres == 9 || mkdirres == 6) {
            result = 0x2021;
            break;
        }
        InitInfo();
        info = saveSys->GetInfo(0);
        if (ccMc->SaveSys(port, 0, info, sizeof(infoTemp)) == 5) {
            result = 0x2021;
        }
        else {
            result = 0x1020;
        }
        break;
    }
    }
}

void ccSaveSys::NextProccess(int sel)
{
    switch (result & 0xFFF) {
    case 0x5:
    case 0x6:
    case 0x15:
    case 0x19:
    case 0x1E:
    case 0x21:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
        result = 0;
        proccess = 1;
        return;
    case 0x7:
        result = 0x2008;
        proccess = 1;
        return;
    case 0x8:
        result = 0;
        proccess = 1;
        return;
    case 0x9:
        result = 0x800A;
        proccess = 1;
        return;
    case 0xA:
        if (sel == 0) {
            result = 0;
            proccess = 1;
            return;
        }
        result = 0x1001C;
        proccess = 0xE;

        return;
    case 0x1D:
        result = 2;
        proccess = 1;
        return;
    case 0x2C:

        result = 0x802D;
        proccess = 1;
        return;
    case 0x2E:
        result = 0x802F;
        proccess = 1;
        return;
    case 0x30:
        result = 0x8031;
        proccess = 1;
        return;
    case 0x32:
        result = 0x8033;
        proccess = 1;
        return;
    case 0x2D:
    case 0x2F:
    case 0x31:
    case 0x33:
        if (sel == 0) {
            result = 0;
            proccess = 1;
            return;
        }
        result = 0x1001F;
        proccess = 0xF;

        return;
    case 0x20:
        result = 2;
        proccess = 1;
        return;
    case 0x1A:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 0xC;

        return;
    case 0x1B:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 0xD;

        return;
    case 0x10:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 8;

        return;
    case 0x11:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 9;

        return;
    case 0x22:
    case 0x23:
        if (sel == 0) {
            // FAKEMATCH
            sel = 0;

            return;
        }
        result = 1;
        proccess = 1;

        return;
    case 0x24:

        result = 0x8025;
        proccess = 1;
        return;
    case 0x26:
        result = 0x8027;
        proccess = 1;
        return;
    case 0x28:
        result = 0x8029;
        proccess = 1;
        return;
    case 0x2A:
        result = 0x802B;
        proccess = 1;
        return;
    case 0x25:
    case 0x27:
    case 0x29:
    case 0x2B:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 0xD;

        return;
    default:

        result = 1;
        return;
    }
}

char* ccSaveSys::GetMessage(int pn)
{
    char* str;

    str = saveSysMsg[pn & 0xFFF];
    return str;
}

ccSaveData::ccSaveData()
{
    char* sdc;
    int i;
    saveDataEx = new ccSaveDataEx;
    sdc = (char*)this;
    for (i = 0; i < sizeof(ccSaveData); i++) {
        sdc[i] = 0;
    }
    Init(0);
}

ccSaveData::~ccSaveData()
{
    delete saveDataEx;
    saveDataEx = 0;
}

ccSaveData* saveData;
ccSaveDataEx* saveDataEx;
static char ccsNameList[21][32];
static char spcNameList[20][24];

void ccSaveData::Init(int flag)
{
    int i;
    int j;
    ccItemList* il;
    short* sl;
    GROWTH_PARAM* g;
    plRealName[0] = 0;
    il = plItemList;
    for (j = 0; j < 99; j++) {
        il->id = -1;
        il->category = -1;
        il->num = 0;
        il++;
    }
    for (j = 0; j < 320; j++) {
        impItemList[j] = 0;
    }
    for (i = 0; i < 21; i++) {
        il = GetItemList(i);
        for (j = 0; j < 40; j++) {
            il->id = -1;
            il->category = -1;
            il->num = 0;
            il++;
        }
        sl = GetSkillList(i);
        for (j = 0; j < 20; j++) {
            *sl = -1;
            sl++;
        }
    }
    partyMemberFlag = 0;
    partyMemberCall = 0x3FFFE;
    partyMemberExp = 0;
    partyMemberSave = 0;
    townMoveFlag = 1;
    lastTown = 0;
    assignPADaction = 0x20;
    assignPADpersonal = 0x10;
    assignPADchat = 0x80;
    assignPADoption = 0x800;
    assignPADmap = 0x100;
    assignPADok = 0x20;
    assignPADcancel = 0x40;
    assignPADcamIn = 8;
    assignPADcamOut = 2;
    assignPADcamReset = 4;
    assignPADcamMode = 1;
    newGameFlag = 0;
    if (!flag) {
        camType = 0;
        vibration = 1;
        screenX = 0;
        screenY = 0;
        mainVol = ccSnd->GetMainVol();
        seVol = SeVolOf(ccSnd);
        bgmVol = BgmVolOf(ccSnd);
        output = ccSnd->GetOutputMode();
        drainDemo = 1;
    }
    playTime = 0;
    clearFlag = 0;
    parodyFlag = 0;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            gateList[i][j] = 0;
            gateListMark[i][j] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 64; j++) {
            gateOrderList[i][j] = -1;
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 20; j++) {
            gateRecord[i][j] = -1;
        }
    }
    for (i = 0; i < 15; i++) {
        wordList[i] = 0;
    }
    for (i = 0; i < 512; i++) {
        eventFlag[i] = 0;
    }
    for (i = 0; i < 80; i++) {
        eventStatus[i] = 0;
    }
    for (i = 0; i < 160; i++) {
        for (j = 0; j < 6; j++) {
            eventEntry[i][j] = -1;
        }
    }
    dtWallpaper = ORIGINAL_WALL_1;
    for (i = 0; i < 3; i++) {
        dtWallpaperList[i] = 0;
    }
    dtBgm = MAX_WAVE_NUM;
    for (i = 0; i < 3; i++) {
        dtBgmList[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        dtStrList[i] = 0;
    }
    for (i = 0; i < 512; i++) {
        mailList[i] = 0;
        mailOrderList[i] = -1;
    }
    for (i = 0; i < 128; i++) {
        webnewsList[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        for (j = 0; j < 48; j++) {
            bbsList[i][j] = 0;
        }
    }
    fountainNum = 0;
    for (i = 0; i < 100; i++) {
        fountainRecord[i] = -1;
    }
    for (i = 0; i < 32; i++) {
        areaBan[i][0] = -1;
        areaBan[i][1] = -1;
        areaBan[i][2] = -1;
        areaBan[i][3] = -1;
    }
    // Retail clears 32 entries; only five declared
    for (i = 0; i < 32; i++) {
        protectArea[i] = 0;
    }
    erosion = 0;
    crisis = 0;
    tactics = 7;
    plcol = 0;
    for (i = 0; i < 5; i++) {
        g = &growth[i];
        g->level = 0;
        g->size = 0;
        g->smell = 0;
        g->crooked = 0;
        g->cruel = 0;
        g->iq = 0;
        g->pure = 0;
        g->type[0] = g->type[1] = g->type[2] = 0;
        g->foodNum = -1;
    }
    for (i = 0; i < 21; i++) {
        SetTalkNum(i, 0);
    }
    timeIdolRank = -1;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 2; j++) {
            strcpy(timeIdolRankStr[i][j], timeIdolRankDefStr[i * 2 + j]);
        }
    }
    for (i = 0; i < 8; i++) {
        hyProccess[i][0] = 0;
        hyProccess[i][1] = 0;
        hyProccess[i][2] = 0;
        hyProccess[i][3] = 0;
    }
    hyItem = 0;
    drainCount = 0;
    drainEvolution = 0;
    areaCount = 0;
    circleCount = 0;
    circleCompleteFieldCount = 0;
    circleCompleteDungeonCount = 0;
    for (i = 1; i < 21; i++) {
        SetTradeCount(4, i, -1);
    }
    for (i = 30; i <= 65; i++) {
        SetTradeCount(8, i, -1);
    }
    for (i = 66; i <= 79; i++) {
        SetTradeCount(8, i, -1);
    }
    SetTradeCount(8, 181, -1);
    SetTradeCount(8, 180, -1);
    SetTradeCount(8, 182, -1);
    SetTradeCount(8, 183, -1);
    SetTradeCount(8, 121, -1);
    SetTradeCount(8, 120, -1);
    for (i = 0; i < 313; i++) {
        enemyKillCount[i] = 0;
        enemyKillArea[i][0] = -1;
        enemyKillArea[i][1] = -1;
        enemyKillArea[i][2] = -1;
        enemyKillArea[i][3] = -1;
    }
    // Retail starts at 0, clearing the int before partyTime
    for (i = 0; i < 20; i++) {
        SetPartyTime(i, 0);
    }
    for (i = 0; i < 20; i++) {
        SetSpcPresent(i, 0);
    }
    itemBoxCount = 0;
    itemObjCount = 0;
    symbolCount = 0;
    for (i = 0; i < 20; i++) {
        pucciFoodCount[i] = 0;
    }
    itemIdolCount = 0;
    fountainCount[0] = 0;
    fountainCount[1] = 0;
    for (i = 0; i < 9; i++) {
        inuCount[i] = 0;
    }
    mapMode[0] = 0;
    mapMode[1] = 0;
    mapMode[2] = 0;
    if (!flag) {
    }
    cameraMode = 3;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            pgRaceResultTown[i][j].time = 0;
            pgRaceResultTown[i][j].npcNum = 0;
            pgRacePrize[i][j] = 0;
        }
    }
    saveDataEx->ClearFlag();
}

void ccSaveData::NewGame(int f)
{
    int i;
    int j;
    ccSpcParamData* s;
    ccSpcParam* d;
    ccCharBaseParam* base;
    char* nl;
    for (i = 0; i < 21; i++) {
        s = &charTbl[i];

        d = GetSpcParam(i);

        d->base = s->base;
        d->maxHP = s->maxHP;
        d->maxSP = s->maxSP;

        d->elm = s->elm;
        d->equipment = s->equipment;
        d->velocity = s->velocity;
        d->job = s->job;

        d->friendship = s->friendship;
        base = &d->base;

        if (i == 0) {
            nl = plName;
        }
        else {
            nl = spcNameList[i - 1];
        }
        if (base->name) {
            for (j = 0; j < 20; j++) {
                if (!(nl[j] = base->name[j])) {
                    break;
                }
            }
        }
        else {
            nl[0] = 0;
        }
        base->name = nl;

        nl = ccsNameList[i];
        if (s->base.ccsname) {
            for (j = 0; j < 32; j++) {
                if (!(nl[j] = base->ccsname[j])) {
                    break;
                }
            }
        }
        else {
            nl[0] = 0;
        }
        base->ccsname = nl;

        if (!f && !i && parodyFlag) {
            switch (volumeNum) {
            default:
                base->level = 20;
                break;
            case 2:
                base->level = 50;
                break;
            case 3:
                base->level = 70;
                break;
            case 4:
                base->level = 90;
                break;
            }
        }
    }

    ccResetPlayTime();

    SetDefaultWord();

    InitTradeItem();

    // A new game starts with one important item 5
    if (!f) {
        AddItem(0, 15, 5, 1);
    }
    if (!f) {
        AddItem(0, 15, 0x46, 1);
    }
    if (!f) {
        AddItem(0, 15, 0x11D, 1);
        webnewsList[19] = 3;
        webnewsList[20] = 3;
        webnewsList[21] = 3;
        webnewsList[22] = 3;
        mailList[57] = 0;
        mailList[56] = 0;
        mailList[58] = 0;
        mailList[59] = 0;
        mailList[60] = 0;
        mailList[62] = 0;
        mailList[63] = 0;
    }

    setCameraCtrlType(camType);

    ccPad::actuaterSw = vibration;

    ccSys->SetDisplayOffset(screenX, screenY);

    SetSoundEnv();
}

void ccSaveData::LoadGame()
{
    int i;
    ccCharBaseParam* base;
    ccSpcParamData* s;
    char* nl;
    int j;
    for (i = 0; i < 21; i++) {
        base = &GetSpcParam(i)->base;
        if (i == 0) {
            base->name = plName;
        }
        else {
            base->name = spcNameList[i - 1];
        }

        s = &charTbl[i];

        nl = ccsNameList[i];
        if (s->base.ccsname) {
            for (j = 0; j < 32; j++) {
                if (!(nl[j] = s->base.ccsname[j])) {
                    break;
                }
            }
        }
        else {
            nl[0] = 0;
        }
        base->ccsname = nl;

        GetSpcParam(i)->velocity = s->velocity;
    }

    SetDefaultWord();

    setCameraCtrlType(camType);

    ccPad::actuaterSw = vibration;

    ccSys->SetDisplayOffset(screenX, screenY);

    SetSoundEnv();
}

void ccSaveData::ConvGame()
{
    int i;
    int j;
    ccSpcParamData* s;
    ccSpcParam* d;
    ccItemList* il;
    short* sl;
    for (i = 1; i < 21; i++) {
        if (!(partyMemberFlag & (1 << i))) {
            s = &charTbl[i];
            d = GetSpcParam(i);
            d->base = s->base;
            d->maxHP = s->maxHP;
            d->maxSP = s->maxSP;
            d->elm = s->elm;
            d->equipment = s->equipment;
            d->velocity = s->velocity;
            d->job = s->job;
            d->friendship = s->friendship;
            il = GetItemList(i);
            for (j = 0; j < 40; j++) {
                il->id = -1;
                il->category = -1;
                il->num = 0;
                il++;
            }
            sl = GetSkillList(i);
            for (j = 0; j < 20; j++) {
                *sl = -1;
                sl++;
            }
        }
    }
    LoadGame();
    saveData->InitTradeItem();
    newGameFlag = 2;
}

void ccSaveData::SetDefaultWord()
{
    if (volumeNum > 0) {
        SetWordFlag(this, 116);
        SetWordFlag(this, 117);
        SetWordFlag(this, 118);
        SetWordFlag(this, 119);
        SetWordFlag(this, 120);
        SetWordFlag(this, 121);
        SetWordFlag(this, 122);
        SetWordFlag(this, 123);
        SetWordFlag(this, 124);
        SetWordFlag(this, 125);
        SetWordFlag(this, 126);
        SetWordFlag(this, 127);
        SetWordFlag(this, 128);
        SetWordFlag(this, 129);
        SetWordFlag(this, 131);

        SetWordFlag(this, 132);
        SetWordFlag(this, 133);
        SetWordFlag(this, 134);
        SetWordFlag(this, 135);
        SetWordFlag(this, 136);
        SetWordFlag(this, 137);
        SetWordFlag(this, 138);
        SetWordFlag(this, 139);
        SetWordFlag(this, 140);
        SetWordFlag(this, 141);
        SetWordFlag(this, 142);
        SetWordFlag(this, 143);
        SetWordFlag(this, 144);

        SetWordFlag(this, 146);
        SetWordFlag(this, 147);
        SetWordFlag(this, 148);
    }

    if (volumeNum >= 2) {
        SetWordFlag(this, 119);
        SetWordFlag(this, 137);
        SetWordFlag(this, 149);

        SetWordFlag(this, 161);
        SetWordFlag(this, 162);
        SetWordFlag(this, 163);
        SetWordFlag(this, 164);
        SetWordFlag(this, 165);
        SetWordFlag(this, 166);
        SetWordFlag(this, 167);
        SetWordFlag(this, 168);
        SetWordFlag(this, 169);
        SetWordFlag(this, 170);
        SetWordFlag(this, 171);
        SetWordFlag(this, 172);

        SetWordFlag(this, 176);
        SetWordFlag(this, 177);
        SetWordFlag(this, 178);
        SetWordFlag(this, 179);
        SetWordFlag(this, 180);
        SetWordFlag(this, 181);
        SetWordFlag(this, 182);
        SetWordFlag(this, 183);
        SetWordFlag(this, 184);
        SetWordFlag(this, 185);
        SetWordFlag(this, 186);
        SetWordFlag(this, 187);
        SetWordFlag(this, 188);

        SetWordFlag(this, 191);
        SetWordFlag(this, 192);
        SetWordFlag(this, 193);
        SetWordFlag(this, 194);
        SetWordFlag(this, 195);
        SetWordFlag(this, 196);
        SetWordFlag(this, 197);
        SetWordFlag(this, 198);
        SetWordFlag(this, 199);
    }

    if (volumeNum >= 3) {
        SetWordFlag(this, 162);
        SetWordFlag(this, 190);
        SetWordFlag(this, 205);

        SetWordFlag(this, 206);
        SetWordFlag(this, 207);
        SetWordFlag(this, 208);
        SetWordFlag(this, 209);
        SetWordFlag(this, 210);
        SetWordFlag(this, 211);
        SetWordFlag(this, 212);
        SetWordFlag(this, 213);
        SetWordFlag(this, 214);
        SetWordFlag(this, 215);
        SetWordFlag(this, 216);
        SetWordFlag(this, 217);
        SetWordFlag(this, 218);
        SetWordFlag(this, 219);

        SetWordFlag(this, 221);
        SetWordFlag(this, 222);
        SetWordFlag(this, 223);
        SetWordFlag(this, 224);
        SetWordFlag(this, 225);
        SetWordFlag(this, 226);
        SetWordFlag(this, 227);
        SetWordFlag(this, 228);
        SetWordFlag(this, 229);
        SetWordFlag(this, 230);
        SetWordFlag(this, 231);
        SetWordFlag(this, 232);

        SetWordFlag(this, 236);
        SetWordFlag(this, 237);
        SetWordFlag(this, 238);
        SetWordFlag(this, 239);
        SetWordFlag(this, 240);
        SetWordFlag(this, 241);
        SetWordFlag(this, 242);
        SetWordFlag(this, 243);
    }

    if (volumeNum >= 4) {
        SetWordFlag(this, 48);
        SetWordFlag(this, 222);
        SetWordFlag(this, 250);

        SetWordFlag(this, 251);
        SetWordFlag(this, 252);
        SetWordFlag(this, 253);
        SetWordFlag(this, 254);
        SetWordFlag(this, 255);
        SetWordFlag(this, 256);
        SetWordFlag(this, 257);
        SetWordFlag(this, 258);
        SetWordFlag(this, 259);
        SetWordFlag(this, 260);
        SetWordFlag(this, 261);
        SetWordFlag(this, 262);
        SetWordFlag(this, 263);

        SetWordFlag(this, 266);
        SetWordFlag(this, 267);
        SetWordFlag(this, 268);
        SetWordFlag(this, 269);
        SetWordFlag(this, 270);
        SetWordFlag(this, 271);
        SetWordFlag(this, 272);
        SetWordFlag(this, 273);
        SetWordFlag(this, 274);
        SetWordFlag(this, 275);
        SetWordFlag(this, 276);
        SetWordFlag(this, 277);

        SetWordFlag(this, 281);
        SetWordFlag(this, 282);
        SetWordFlag(this, 283);
        SetWordFlag(this, 284);
        SetWordFlag(this, 285);
        SetWordFlag(this, 286);
        SetWordFlag(this, 287);
        SetWordFlag(this, 288);
        SetWordFlag(this, 289);
        SetWordFlag(this, 290);
        SetWordFlag(this, 291);
        SetWordFlag(this, 292);
        SetWordFlag(this, 293);
        SetWordFlag(this, 294);
        SetWordFlag(this, 295);
    }
}

void ccSaveData::InitSpcParam()
{
    int i;
    int j;
    ccItemList* il1;
    ccSpcParam* spc;
    ccItemList* il;
    if (newGameFlag == 0 || newGameFlag == 2) {
        for (i = 1; i < 21; i++) {
            if (newGameFlag == 0 || !(partyMemberFlag & (1 << i)) || i == 2) {
                ChangeEquipment(i, ccGetJobWeaponCategory(GetSpcParam(i)->job), -1);
                ChangeEquipment(i, 6, -1);
                ChangeEquipment(i, 7, -1);
                ChangeEquipment(i, 8, -1);
                ChangeEquipment(i, 9, -1);

                il1 = spcDefaultItemList[i];
                spc = GetSpcParam(i); // unused
                for (j = 0; j < 10; j++) {
                    if (il1->category >= 0) {
                        AddItem(i, il1->category, il1->id, il1->num);
                    }
                    il1++;
                }
            }
        }
    }

    if (newGameFlag == 0) {
        spc = GetSpcParam(0);

        ChangeEquipment(0, ccGetJobWeaponCategory(spc->job), -1);
        ChangeEquipment(0, 6, -1);
        ChangeEquipment(0, 7, -1);
        ChangeEquipment(0, 8, -1);
        ChangeEquipment(0, 9, -1);

        il = playerDefaultItemList;

        for (i = 0; i < 24; i++) {
            AddItem(0, il->category, il->id, il->num);
            il++;
        }

        il = playerDefaultImportantItemList;

        for (i = 0; i < 24; i++) {
            AddItem(0, il->category, il->id, il->num);
            il++;
        }

        if (parodyFlag) {
            switch (volumeNum) {
            default:
                GetSpcParam(0)->base.level = 1;
                ccSetLevelParam(GetSpcParam(0), 20);
                break;
            case 2:
                GetSpcParam(0)->base.level = 30;
                ccSetLevelParam(GetSpcParam(0), 50);
                break;
            case 3:
                GetSpcParam(0)->base.level = 50;
                ccSetLevelParam(GetSpcParam(0), 70);
                break;
            case 4:
                GetSpcParam(0)->base.level = 70;
                ccSetLevelParam(GetSpcParam(0), 90);
                break;
            }
            AddItem(0, 15, 0, 50);
            AddItem(0, 15, 1, 50);
            AddItem(0, 15, 2, 50);
            AddItem(0, 15, 3, 50);
            AddItem(0, 15, 4, 50);
            AddItem(0, 15, 5, 50);
            AddItem(0, 15, 6, 50);
            AddItem(0, 15, 7, 50);
            AddItem(0, 15, 8, 50);
            AddItem(0, 15, 9, 50);
            AddItem(0, 15, 10, 50);
            AddItem(0, 15, 11, 50);
        }
    }
}

void ccSaveData::SetSpcBaseMsg()
{
    int i;
    ccCharBaseParam* base;

    for (i = 1; i < 21; i++) {
        base = &GetSpcParam(i)->base;
        base->msg = spcMsgTbl[i];
    }
}

void ccSaveData::SetSpcItemTown()
{
    int i;
    for (i = 1; i < 21; i++) {
        if ((partyMemberFlag & (1 << i)) && (partyMemberCall & (1 << i))) {
            int j;
            ccItemList* il;
            ccItemList* il0;
            ccItemList* il1;
            ccSpcParam* spc;
            int mn;
            int dn;
            int vp;
            int vpn;
            il0 = GetItemList(i);

            il1 = spcDefaultItemList[i];
            spc = GetSpcParam(i);

            mn = 0;
            il = il0;
            for (j = 0; j < 40; j++) {
                if (il->category >= 0) {
                    mn++;
                }

                il++;
            }

            if (mn - 20 > 0) {
                dn = 0;
                while (mn - 20 > dn) {
                    int j;
                    vp = 9999999;
                    vpn = -1;
                    il = il0;
                    for (j = 0; j < 40; j++, il++) {
                        if (il->category >= 0) {
                            if (il->category == 10 && il->id >= 0 && il->id <= 5) {
                                continue;
                            }

                            if (il->category == 10 && il->id >= 18 && il->id <= 23) {
                                continue;
                            }

                            if (il->category == 13 && il->id == 1) {
                                continue;
                            }

                            if (i == 1) {
                                if (il->category == 14 && il->id == 10) {
                                    continue;
                                }
                            }
                            int vpr;

                            vpr = ccGetItemPrice(il->category, il->id);
                            if (vp >= vpr) {
                                vp = vpr;
                                vpn = j;
                            }
                        }
                    }
                    if (vpn >= 0) {
                        il = saveData->GetItemList(i) + vpn;
                        int pr;
                        pr = spc->base.gold + il->num * vp / 2;
                        if (pr > 9999999) {
                            pr = 9999999;
                        }
                        spc->base.gold = pr;
                        saveData->DelItem(i, il->category, il->id, il->num);
                    }
                    else {
                        break;
                    }
                    dn++;
                }
            }

            for (j = 0; j < 10; j++) {
                if (il1->category >= 0) {
                    int pr;
                    int n;
                    pr = 0;
                    n = GetItemNum(i, il1->category, il1->id);
                    if (n < il1->num) {
                        pr = (il1->num - n) * ccGetItemPrice(il1->category, il1->id);
                        AddItem(i, il1->category, il1->id, il1->num - n);
                    }
                    pr = spc->base.gold - pr;
                    if (pr < 0) {
                        pr = 0;
                    }
                    spc->base.gold = pr;
                }
                il1++;
            }
        }
    }
}

void ccSaveData::InitTradeItem()
{
    ccItemList* il;
    ccTradeList* tl;
    for (int i = 1; i < 21; i++) {
        int j;
        il = GetSpcTradeList(i - 1);
        tl = spcDefTradeList[i - 1];
        for (j = 0; j < 16; j++) {
            *il = tl->lst;
            tl++;
            il++;
        }
    }

    for (int i = 0; i < 54; i++) {
        int j;
        if (i >= 48) {
            il = saveDataEx->GetNpcTradeList(i - 48);
            tl = npcDefTradeList[i];
        }
        else {
            il = npcTradeList[i];
            tl = npcDefTradeList[i];
        }

        for (j = 0; j < 16; j++) {
            *il = tl->lst;
            tl++;
            il++;
        }
    }

    for (int i = 0; i < 24; i++) {
        int j;
        for (j = 0; j < 3; j++) { // Retail tests list 0 for all three
            if (tpcTradeList[i][0][0].category >= 0) {
                tpcTradeListSW[i][j] = 1;
            }
            else {
                tpcTradeListSW[i][j] = 0;
            }
        }
    }
}

void ccSaveData::SetTradeItemTown()
{
    ccItemList* il;
    ccTradeList* tl;
    ccItemList* ilt;

    for (int i = 1; i < 21; i++) {
        int j;
        il = GetSpcTradeList(i - 1);
        tl = spcDefTradeList[i - 1];
        for (j = 0; j < 16; j++) {
            if (tl->sw) {
                *il = tl->lst;
            }
            tl++;
            il++;
        }
    }

    for (int i = 0; i < 54; i++) {
        int j;
        if (i >= 48) {
            il = saveDataEx->GetNpcTradeList(i - 48);
            tl = npcDefTradeList[i];
        }
        else {
            il = npcTradeList[i];
            tl = npcDefTradeList[i];
        }

        ilt = il;
        for (j = 0; j < 15; j++) {
            if (tl->sw) {
                *il = tl->lst;
            }
            tl++;
            il++;
        }

        if (rand() & 1) {
            int ca;
            int id;
            int im;
            short* fe;
            short* fe0;
            int j;
            ca = rand() % 10;
            id = 0;
            im = 0;
            fe = 0;
            fe0 = 0;
            switch (ca) {
            case 0:
                id = GetSpcParam(0)->equipment.weapon;
                fe = feTbl1;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case 1:
                id = GetSpcParam(0)->equipment.weapon;
                fe = feTbl2;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case 3:
                id = GetSpcParam(0)->equipment.weapon;
                fe = feTbl4;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case 4:
                id = GetSpcParam(0)->equipment.weapon;
                fe = feTbl5;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case 5:
                id = GetSpcParam(0)->equipment.weapon;
                fe = feTbl6;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 10];
                break;
            case 2:
                id = GetSpcParam(0)->equipment.weapon;
                fe = feTbl3;
                fe0 = feTbl1;
                im = f_limitTbl[game->server + 15];
                break;
            case 6:
                id = GetSpcParam(0)->equipment.head;
                fe = feTblH;
                fe0 = feTblH;
                im = f_limitTbl[game->server + 10];
                break;
            case 7:
                id = GetSpcParam(0)->equipment.body;
                fe = feTblA;
                fe0 = feTblA;
                im = f_limitTbl[game->server + 10];
                break;
            case 8:
                id = GetSpcParam(0)->equipment.arm;
                fe = feTblG;
                fe0 = feTblG;
                im = f_limitTbl[game->server + 10];
                break;
            case 9:
                id = GetSpcParam(0)->equipment.leg;
                fe = feTblB;
                fe0 = feTblB;
                im = f_limitTbl[game->server + 10];
                break;
            }
            if (im) {
                for (j = 0; j < im; j++) {
                    if (id == fe0[j]) {
                        j += rand() % 4 - 1;
                        if (j > im) {
                            j = im;
                        }
                        else if (j < 0) {
                            j = 0;
                        }
                        id = fe[j];
                        im = 0;
                        break;
                    }
                }
                if (im == 0) {
                    int j;
                    im = 0;
                    for (j = 0; j < 15; j++) {
                        if (ilt->category == ca && ilt->id == id) {
                            im++;
                            break;
                        }
                        ilt++;
                    }
                    if (!im) {
                        il->category = ca;
                        il->id = id;
                        il->num = 1;
                    }
                }
            }
        }
    }
}

int ccCheckSkillCount(ccEquipment* eq, int sn, ccSpcParam* d)
{
    ccEquipmentParam* eqp;
    int ret;
    int i;
    ret = 0;

    if (sn != -1) {
        eqp = ccGetEquipHeadParam(eq->head);
        for (i = 0; i < 3; i++) {
            if (eqp->skillID[i] == sn) {
                ret++;
            }
        }
        eqp = ccGetEquipBodyParam(eq->body);
        for (i = 0; i < 3; i++) {
            if (eqp->skillID[i] == sn) {
                ret++;
            }
        }
        eqp = ccGetEquipArmParam(eq->arm);
        for (i = 0; i < 3; i++) {
            if (eqp->skillID[i] == sn) {
                ret++;
            }
        }
        eqp = ccGetEquipLegParam(eq->leg);
        for (i = 0; i < 3; i++) {
            if (eqp->skillID[i] == sn) {
                ret++;
            }
        }
        switch (d->job) {
        case 0:
            eqp = ccGetEquipWeapon1Param(eq->weapon);
            break;
        case 1:
            eqp = ccGetEquipWeapon2Param(eq->weapon);
            break;
        case 2:
            eqp = ccGetEquipWeapon3Param(eq->weapon);
            break;
        case 3:
            eqp = ccGetEquipWeapon4Param(eq->weapon);
            break;
        case 4:
            eqp = ccGetEquipWeapon5Param(eq->weapon);
            break;
        case 5:
            eqp = ccGetEquipWeapon6Param(eq->weapon);
            break;
        default:
            eqp = 0;
            break;
        }
        if (eqp) {
            for (i = 0; i < 3; i++) {
                if (eqp->skillID[i] == sn) {
                    ret++;
                }
            }
        }
    }
    return ret;
}

int ccSaveData::GetEquipmentNum(int id, int type)
{
    ccSpcParam* d = GetSpcParam(id);
    ccEquipment* eq = &d->equipment;
    return ccGetEquipmentNum(eq, type);
}

int ccGetEquipmentNum(ccEquipment* eq, int type)
{
    int e;

    e = -1;

    switch (type) {
    case 6:
        e = eq->head;
        break;
    case 7:
        e = eq->body;
        break;
    case 8:
        e = eq->arm;
        break;
    case 9:
        e = eq->leg;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        e = eq->weapon;
        break;
    }
    return e;
}

void ccSaveData::ChangeEquipment(int id, int type, int e)
{
    ccSpcParam* d = GetSpcParam(id);
    ccEquipment* eq = &d->equipment;
    ccChangeEquipment(eq, GetSkillList(id), type, e, d);
}

void ccChangeEquipment(ccEquipment* eq, short* sl, int type, int e, ccSpcParam* d)
{
    ccEquipmentParam* eqp;
    int i;
    int j;
    short list[3];

    if (e != -1) {
        eqp = ccGetEquipParam(type, ccGetEquipmentNum(eq, type));
        for (i = 0; i < 3; i++) {
            if (ccCheckSkillCount(eq, eqp->skillID[i], d) < 2) {
                list[i] = eqp->skillID[i];
            }
            else {
                list[i] = -1;
            }
        }
        for (i = 0; i < 3; i++) {
            if (list[i] != -1) {
                for (j = 0; j < 20; j++) {
                    if (sl[j] == list[i]) {
                        sl[j] = -1;
                        break;
                    }
                }
            }
        }

        switch (type) {
        case 6:
            eq->head = e;
            break;
        case 7:
            eq->body = e;
            break;
        case 8:
            eq->arm = e;
            break;
        case 9:
            eq->leg = e;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            eq->weapon = e;
            break;
        }
    }
    else {
        e = ccGetEquipmentNum(eq, type);
    }

    eqp = ccGetEquipParam(type, e);
    for (i = 0; i < 3; i++) {
        if (eqp->skillID[i] != -1) {
            ccAddSkill(sl, eqp->skillID[i]);
        }
    }

    if (eq->head == 60 && eq->body == 60 && eq->arm == 60 && eq->leg == 60) {
        ccAddSkill(sl, 291);
    }

    else if (eq->head == 61 && eq->body == 61 && eq->arm == 61 && eq->leg == 61) {
        ccAddSkill(sl, 292);
    }

    else if (eq->head == 62 && eq->body == 62 && eq->arm == 62 && eq->leg == 62) {
        ccAddSkill(sl, 293);
    }

    else if (eq->head == 63 && eq->body == 63 && eq->arm == 63 && eq->leg == 63) {
        ccAddSkill(sl, 294);
    }
    else {
        ccDelSkill(sl, 291);

        ccDelSkill(sl, 292);

        ccDelSkill(sl, 293);

        ccDelSkill(sl, 294);
    }

    if (eq->head == 68 && eq->body == 67 && eq->arm == 66 && eq->leg == 67 && eq->weapon == 8) {
        ccAddSkill(sl, 289);
    }
    else {
        ccDelSkill(sl, 289);
    }
}

void ccSaveData::AddSkill(int pid, int n)
{
    ccAddSkill(GetSkillList(pid), n);
}

void ccAddSkill(short* sl, int n)
{
    short sls[20];
    int ix;
    if (n >= 2 && n < 6) {
        n = 2;
    }

    ix = -1;
    for (int i = 0; i < 20; i++) {
        if (n == sl[i]) {
            return;
        }

        if (ix < 0 && sl[i] == -1) {
            ix = i;
        }

        sls[i] = sl[i];
    }

    if (ix >= 0) {
        sl[ix] = n;
        sls[ix] = n;
    }

    for (int i = 0; i < 20; i++) {
        int j;
        n = 304;
        ix = -1;
        for (j = 0; j < 20; j++) {
            if (sls[j] >= 0 && sls[j] < n) {
                n = sls[j];
                ix = j;
            }
        }
        if (n == 304) {
            n = -1;
        }
        else {
            sls[ix] = -1;
        }
        sl[i] = n;
    }
}

void ccDelSkill(short* sl, int n)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (n == sl[i]) {
            sl[i] = -1;
        }
    }
}

// Category, item ID
static short addItemCategoryTbl[15][2] = {
    { 10, 24 }, { 13, 3 }, { 11, 72 }, { 12, 34 }, { 14, 22 }, { 0, 83 }, { 1, 77 }, { 2, 97 },
    { 3, 76 },  { 4, 74 }, { 5, 77 },  { 6, 69 },  { 7, 68 },  { 8, 67 }, { 9, 68 },
};

void ccSaveData::AddItem(int pid, int ca, int iid, int n)
{
    ccItemList* il0;
    ccItemList* il1;
    ccItemList ils[40];
    if (pid == 0 && ca == 15) {
        n += impItemList[iid];
        if (n > 99) {
            n = 99;
        }
        impItemList[iid] = n;
    }
    else {
        il0 = GetItemList(pid);
        il1 = 0;

        for (int i = 0; i < 40; i++) {
            ils[i] = *il0;
            if (il0->id == iid && il0->category == ca) {
                il1 = &ils[i];
            }
            else if (!il1 && il0->id < 0) {
                il1 = &ils[i];
            }
            il0->category = -1;
            il0->id = -1;
            il0->num = 0;
            il0++;
        }

        if (il1) {
            int in;
            il1->id = iid;
            il1->category = ca;
            in = il1->num;
            in += n;
            if (in > 99) {
                in = 99;
            }
            il1->num = in;
        }

        il0 = GetItemList(pid);

        for (int c = 0; c < 15; c++) {
            ca = addItemCategoryTbl[c][0];

            for (int i = 0; i < 40; i++) {
                int ix;
                iid = addItemCategoryTbl[c][1];
                ix = -1;
                for (int j = 0; j < 40; j++) {
                    if (ca == ils[j].category) {
                        if (ils[j].id < iid) {
                            iid = ils[j].id;
                            n = ils[j].num;
                            ix = j;
                        }
                    }
                }

                if (ix >= 0) {
                    ils[ix].category = -1;
                    ils[ix].id = -1;
                    ils[ix].num = 0;
                    for (int j = 0; j < 40; j++) {
                        if (il0[j].id < 0) {
                            il0[j].category = ca;
                            il0[j].id = iid;
                            il0[j].num = n;
                            break;
                        }
                    }
                }
                else {
                    break;
                }
            }
        }
    }
}

int ccSaveData::GetItemNum(int pid, int ca, int iid)
{
    int ret;
    ccItemList* il;
    int i;

    ret = 0;
    if (pid == 0 && ca == 15) {
        ret = impItemList[iid];
    }
    else {
        il = GetItemList(pid);
        for (i = 0; i < 40; i++) {
            if (il->id == iid && il->category == ca) {
                ret = il->num;
                break;
            }
            il++;
        }
    }
    return ret;
}

int ccSaveData::GetItemSlot(int pid)
{
    int ret;
    ccItemList* il;
    int i;

    ret = -1;

    il = GetItemList(pid);
    for (i = 0; i < 40; i++) {
        if (il->id < 0 && il->category < 0) {
            ret = i;
            break;
        }
        il++;
    }
    return ret;
}

int ccSaveData::GetPlItemSlot()
{
    int ret;
    ccItemList* il;
    int i;

    ret = -1;

    il = plItemList;
    for (i = 0; i < 99; i++) {
        if (il->id < 0 && il->category < 0) {
            ret = i;
            break;
        }
        il++;
    }
    return ret;
}

void ccSaveData::DelItem(int pid, int ca, int iid, int n)
{
    int n0;
    ccItemList* il;
    int i;

    if (pid == 0 && ca == 15) {
        n0 = impItemList[iid];
        n0 -= n;
        if (n0 < 0) {
            n0 = 0;
        }
        impItemList[iid] = n0;
    }
    else {
        il = GetItemList(pid);
        for (i = 0; i < 40; i++) {
            if (il->id == iid && il->category == ca) {
                if (il->num > n) {
                    il->num -= n;
                }
                else {
                    il->id = -1;
                    il->category = -1;
                    il->num = 0;
                }
                break;
            }
            il++;
        }
    }
}

void ccSaveData::AddPlItem(int ca, int iid, int n)
{
    ccItemList* il0;
    ccItemList* il1;
    ccItemList ils[99];
    il0 = plItemList;
    il1 = 0;

    for (int i = 0; i < 99; i++) {
        ils[i] = *il0;
        if (il0->id == iid && il0->category == ca) {
            il1 = &ils[i];
        }
        else if (!il1 && il0->id < 0) {
            il1 = &ils[i];
        }
        il0->category = -1;
        il0->id = -1;
        il0->num = 0;
        il0++;
    }

    if (il1) {
        il1->id = iid;
        il1->category = ca;
        il1->num += n;
        if (il1->num > 99) {
            il1->num = 99;
        }
    }

    il0 = plItemList;

    for (int c = 0; c < 15; c++) {
        ca = addItemCategoryTbl[c][0];

        for (int i = 0; i < 99; i++) {
            int ix;
            iid = addItemCategoryTbl[c][1];
            ix = -1;
            for (int j = 0; j < 99; j++) {
                if (ca == ils[j].category) {
                    if (ils[j].id < iid) {
                        iid = ils[j].id;
                        n = ils[j].num;
                        ix = j;
                    }
                }
            }

            if (ix >= 0) {
                ils[ix].category = -1;
                ils[ix].id = -1;
                ils[ix].num = 0;
                for (int j = 0; j < 99; j++) {
                    if (il0[j].id < 0) {
                        il0[j].category = ca;
                        il0[j].id = iid;
                        il0[j].num = n;
                        break;
                    }
                }
            }
            else {
                break;
            }
        }
    }
}

void ccSaveData::DelPlItem(int ca, int iid, int n)
{
    ccItemList* il;
    int i;

    il = plItemList;
    for (i = 0; i < 99; i++) {
        if (il->id == iid && il->category == ca) {
            if (il->num > n) {
                il->num -= n;
            }
            else {
                il->id = -1;
                il->category = -1;
                il->num = 0;
            }
            break;
        }
        il++;
    }
}

int ccSaveData::GetPlItemNum(int ca, int iid)
{
    int ret;
    ccItemList* il;
    int i;

    ret = 0;
    il = plItemList;
    for (i = 0; i < 99; i++) {
        if (il->id == iid && il->category == ca) {
            ret = il->num;
            break;
        }
        il++;
    }
    return ret;
}

void ccSaveData::AddFriendship(int sid, int num)
{
    int lim[5] = { 1000, 250, 500, 750, 1000 };
    ccSpcParam* d;
    d = GetSpcParam(sid);
    d->friendship += num;
    if (d->friendship < 0) {
        d->friendship = 0;
    }
    else if (d->friendship > lim[volumeNum]) {
        d->friendship = lim[volumeNum];
    }
}

void ccSaveData::DelSpcTradeList(int pid, int n)
{
    ccItemList* il;

    il = &GetSpcTradeList(pid)[n];
    il->category = -1;
    il->id = -1;
    il->num = 0;
}

void ccSaveData::DelNpcTradeList(int pid, int n)
{
    ccItemList* il;

    il = &GetNpcTradeList(pid)[n];
    il->category = -1;
    il->id = -1;
    il->num = 0;
}

void ccSaveData::CheckWriteBbs(int& t, int& m)
{
    int tn;
    int mn;

    t = -1;
    m = -1;
    for (tn = 0; tn < 128; tn++) {
        for (mn = 0; mn < 48; mn++) {
            if (bbsList[tn][mn] == 7) {
                t = tn;
                m = mn;
                return;
            }
        }
    }
}

int ccSaveData::CheckEventEntry(int num)
{
    int ret;
    int fn;

    ret = 0;
    fn = game->GetField();
    if (fn) {
        if (fn < 161) {
            if (num / 32 < 6) {
                ret = eventEntry[fn - 1][num / 32] & (1 << (num % 32));
                if (ret) {
                    ret = 1;
                }
            }
        }
    }

    return ret;
}

void ccSaveData::ClearEventEntry(int num)
{
    int fn;

    fn = game->GetField();
    if (fn) {
        if (fn < 161) {
            if (num / 32 < 6) {
                eventEntry[fn - 1][num / 32] &= ~(1 << (num % 32));
            }
        }
    }
}

void ccSaveData::SetGateList(int t, int n)
{
    int i;

    gateList[t][n / 32] |= 1 << (n % 32);

    for (i = 0; i < 64; i++) {
        if (gateOrderList[t][i] == n) {
            gateOrderList[t][i] = -1;
        }
    }

    for (i = 63; i > 0; i--) {
        gateOrderList[t][i] = gateOrderList[t][i - 1];
    }
    gateOrderList[t][0] = n;
}

void ccSaveData::SetGateRecord(int t, int n)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (gateRecord[t][i] == n) {
            return;
        }
    }

    for (i = 19; i > 0; i--) {
        gateRecord[t][i] = gateRecord[t][i - 1];
    }
    gateRecord[t][0] = n;
}

int ccSaveData::CheckFountain(int w)
{
    int ret;
    int i;

    w |= game->server << 29;

    ret = 0;
    for (i = 0; i < 100; i++) {
        if (fountainRecord[i] == w) {
            ret = 1;
            break;
        }
    }
    return ret;
}

void ccSaveData::SetFountain(int w)
{
    if (!CheckFountain(w)) {
        fountainRecord[fountainNum] = w | (game->GetServer() << 29);
        fountainNum++;
        if (fountainNum >= 100) {
            fountainNum = 0;
        }
    }
}

int ccSaveData::CheckAreaBan(int field, int dungeon, int floor, int block)
{
    int ret;
    int i;

    ret = 0;

    for (i = 0; i < 32; i++) {
        if (areaBan[i][0] == field && areaBan[i][1] == dungeon && areaBan[i][2] == floor && areaBan[i][3] == block) {
            ret = 1;
            break;
        }
    }

    return ret;
}

void ccSaveData::SetAreaBan(int field, int dungeon, int floor, int block)
{
    for (int i = 0; i < 32; i++) {
        if (areaBan[i][0] == field && areaBan[i][1] == dungeon && areaBan[i][2] == floor && areaBan[i][3] == block) {
            return;
        }
    }

    for (int i = 0; i < 32; i++) {
        if (areaBan[i][0] == -1 && areaBan[i][1] == -1 && areaBan[i][2] == -1 && areaBan[i][3] == -1) {
            areaBan[i][0] = field;
            areaBan[i][1] = dungeon;
            areaBan[i][2] = floor;
            areaBan[i][3] = block;
            break;
        }
    }
}

void ccSaveData::ClearAreaBan(int field, int dungeon, int floor, int block)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (areaBan[i][0] == field && areaBan[i][1] == dungeon && areaBan[i][2] == floor && areaBan[i][3] == block) {
            areaBan[i][0] = -1;
            areaBan[i][1] = -1;
            areaBan[i][2] = -1;
            areaBan[i][3] = -1;
        }
    }
}

void ccSaveData::SetSoundEnv()
{
    ccSetMainVol(mainVol);
    ccSetBgmVol(bgmVol);
    ccSetSeVol(seVol);
    ccSetOutputMode(output);
}

int ccSaveData::CheckTradeCount(int charType, int id)
{
    int ret;

    ret = -1;
    if (charType & 4) {
        if (id >= 18) {
            ret = saveDataEx->pcTradeCount[id - 18];
        }
        else {
            ret = pcTradeCount[id - 1];
        }
    }
    else if (charType & 0x18) {
        if (id >= 30 && id < 66) {
            ret = pcTradeCount[id - 13];
        }
        else if (id >= 66 && id < 80) {
            ret = pcTradeCount[id - 13];
        }
        else if (id == 181) {
            ret = saveDataEx->pcTradeCount[3];
        }
        else if (id == 180) {
            ret = saveDataEx->pcTradeCount[4];
        }
        else if (id == 182) {
            ret = saveDataEx->pcTradeCount[5];
        }
        else if (id == 183) {
            ret = saveDataEx->pcTradeCount[6];
        }
        else if (id == 121) {
            ret = saveDataEx->pcTradeCount[7];
        }
        else if (id == 120) {
            ret = saveDataEx->pcTradeCount[8];
        }
    }
    return ret;
}

void ccSaveData::SetTradeCount(int charType, int id, int n)
{
    if (charType & 4) {
        if (id >= 18) {
            saveDataEx->pcTradeCount[id - 18] = n;
        }
        else {
            pcTradeCount[id - 1] = n;
        }
    }
    else if (charType & 0x18) {
        if (id >= 30 && id < 66) {
            pcTradeCount[id - 13] = n;
        }
        else if (id >= 66 && id < 80) {
            pcTradeCount[id - 13] = n;
        }
        else if (id == 181) {
            saveDataEx->pcTradeCount[3] = n;
        }
        else if (id == 180) {
            saveDataEx->pcTradeCount[4] = n;
        }
        else if (id == 182) {
            saveDataEx->pcTradeCount[5] = n;
        }
        else if (id == 183) {
            saveDataEx->pcTradeCount[6] = n;
        }
        else if (id == 121) {
            saveDataEx->pcTradeCount[7] = n;
        }
        else if (id == 120) {
            saveDataEx->pcTradeCount[8] = n;
        }
    }
}

void ccSaveData::AddTradeCount(int charType, int id)
{
    int idn;

    if (charType & 4) {
        if (id >= 18) {
            saveDataEx->AddTradeCount(id - 18);
        }
        else {
            pcTradeCount[id - 1]++;
            if (pcTradeCount[id - 1] > 99) {
                pcTradeCount[id - 1] = 99;
            }
        }
    }
    else if (charType & 0x18) {
        if (id >= 30 && id < 66) {
            idn = id - 13;
            pcTradeCount[idn]++;
            if (pcTradeCount[idn] > 99) {
                pcTradeCount[idn] = 99;
            }
        }
        else if (id >= 66 && id < 80) {
            idn = id - 13;
            pcTradeCount[idn]++;
            if (pcTradeCount[idn] > 99) {
                pcTradeCount[idn] = 99;
            }
        }
        else if (id == 181) {
            saveDataEx->AddTradeCount(3);
        }
        else if (id == 180) {
            saveDataEx->AddTradeCount(4);
        }
        else if (id == 182) {
            saveDataEx->AddTradeCount(5);
        }
        else if (id == 183) {
            saveDataEx->AddTradeCount(6);
        }
        else if (id == 121) {
            saveDataEx->AddTradeCount(7);
        }
        else if (id == 120) {
            saveDataEx->AddTradeCount(8);
        }
    }
}

extern "C" int fptosi(float value);

void ccSaveData::AddLvErosion(int n, float f)
{
    int erosionTbl[16] = { 7, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 20 };

    if (n < -5) {
        n = -5;
    }
    else if (n > 10) {
        n = 10;
    }

    n = erosionTbl[static_cast<int>(n + 5)];
    f *= n;
    erosion += fptosi(f);
    if (erosion > 100) {
        erosion = 100;
    }
}

void ccSaveData::SetTimeIdolRank(int r, char* n, char* t)
{
    int ro;
    int i;
    if (r < 0 || r > 4) {
        return;
    }

    if (r != (ro = GetTimeIdolRank())) {
        if (ro < 0) {
            ro = 4;
        }
        timeIdolRank = r;

        for (i = ro; i > r; i--) {
            strcpy(timeIdolRankStr[i][0], timeIdolRankStr[i - 1][0]);
            strcpy(timeIdolRankStr[i][1], timeIdolRankStr[i - 1][1]);
        }
    }
    strcpy(timeIdolRankStr[r][0], n);
    strcpy(timeIdolRankStr[r][1], t);
}

int ccSaveData::CheckTimeIdolRankIn(int t)
{
    int ret;
    int i;
    char* strt;
    int h;
    int m;
    int s;
    int tt;
    ret = -1;
    for (i = 0; i < 5; i++) {
        strt = timeIdolRankStr[i][1];
        h = sjis2dec(strt);

        m = sjis2dec(strt + 6);

        s = sjis2dec(strt + 12);

        tt = h * 216000 + m * 3600 + s * 60;
        if (tt > t) {
            ret = i;
            break;
        }
    }
    return ret;
}

int ccSaveData::CheckMail(int num)
{
    int ret;

    ret = mailList[num];
    if (ret == 1) {
        mailList[num] = 2;
    }
    return ret;
}

void ccSaveData::NewMail(int num)
{
    for (int i = 0; i < 512; i++) {
        if (mailOrderList[i] == num) {
            return;
        }
    }

    mailList[num] = 1;
    for (int i = 0; i < 512; i++) {
        if (mailOrderList[i] < 0) {
            mailOrderList[i] = num;
            break;
        }
    }
}

void ccSaveData::ReadNewMail(int num)
{
    for (int i = 0; i < 512; i++) {
        if (mailOrderList[i] == num) {
            return;
        }
    }

    mailList[num] = 4;
    for (int i = 0; i < 512; i++) {
        if (mailOrderList[i] < 0) {
            mailOrderList[i] = num;
            break;
        }
    }
}

// Enters time into the course's three best times; returns the rank (1 to 3), 4 within 30 of
// the third, or 0
int ccSaveData::SetPgRaceResult(int course, short time, short no)
{
    int ret;
    int d;
    pgRaceResult* rank;
    int t;
    pgRaceResultTbl* def;
    int i;
    int j;

    ret = 0;
    t = 0;
    d = 0;
    rank = pgRaceResultTown[course - 1];
    def = ccGetPgRaceResultTbl(course);
    for (i = 0; i < 3; i++) {
        if (rank[i].time == 0) {
            t = def[d].time;
            d++;
        }
        else {
            t = rank[i].time;
        }

        if (time < t) {
            for (j = 2; j > i; j--) {
                rank[j] = rank[j - 1];
            }

            rank[i].time = time;
            rank[i].npcNum = no;
            ret = i + 1;
            break;
        }
    }

    if (!ret && time - 30 < t) {
        ret = 4;
    }

    return ret;
}

ccItemList* ccSaveData::GetItemList(int n)
{
    if (n >= 18) {
        return saveDataEx->GetItemList(n - 18);
    }

    return itemList[n];
}

ccItemList* ccSaveData::GetSpcTradeList(int n)
{
    if (n + 1 >= 18) {
        return saveDataEx->GetSpcTradeList(n - 17);
    }

    return spcTradeList[n];
}

// Mutation's new NPCs follow the 48 of Infection
int ccSaveData::GetNpcTradeIndex(int n)
{
    if (n >= 145 && n < 154) {
        n -= 109;
    }
    else if (n == 181) {
        n = 48;
    }
    else if (n == 180) {
        n = 49;
    }
    else if (n == 182) {
        n = 50;
    }
    else if (n == 183) {
        n = 51;
    }
    else if (n == 121) {
        n = 52;
    }
    else if (n == 120) {
        n = 53;
    }
    else {
        n -= 30;
    }

    return n;
}

ccItemList* ccSaveData::GetNpcTradeList(int n)
{
    n = GetNpcTradeIndex(n);
    if (n >= 48) {
        return saveDataEx->GetNpcTradeList(n - 48);
    }

    return npcTradeList[n];
}

short* ccSaveData::GetSkillList(int n)
{
    if (n >= 18) {
        return saveDataEx->GetSkillList(n - 18);
    }

    return skillList[n];
}

int ccSaveData::GetTalkNum(int id)
{
    if (id >= 18) {
        return saveDataEx->talkNum[id - 18];
    }

    return talkNum[id];
}

void ccSaveData::SetTalkNum(int id, int n)
{
    if (id >= 18) {
        saveDataEx->talkNum[id - 18] = n;
    }
    else {
        talkNum[id] = n;
    }
}

int ccSaveData::GetPartyTime(int id)
{
    if (id >= 18) {
        return saveDataEx->partyTime[id - 18];
    }

    return partyTime[id - 1];
}

void ccSaveData::SetPartyTime(int id, int t)
{
    if (id >= 18) {
        saveDataEx->partyTime[id - 18] = t;
    }
    else {
        partyTime[id - 1] = t;
    }
}

// Frames, up to 999:59:59
inline void ccSaveDataEx::UpdatePartyTime(int n)
{
    partyTime[n] += ccSys->GetFrameRate();
    if (partyTime[n] > 215999940) {
        partyTime[n] = 215999940;
    }
}

void ccSaveData::UpdatePartyTime(int id)
{
    if (id >= 18) {
        saveDataEx->UpdatePartyTime(id - 18);
    }
    else {
        partyTime[id - 1] += ccSys->GetFrameRate();
        if (partyTime[id - 1] > 215999940) {
            partyTime[id - 1] = 215999940;
        }
    }
}

int ccSaveData::GetSpcPresent(int id)
{
    if (id >= 18) {
        return saveDataEx->spcPresent[id - 18];
    }

    return spcPresent[id - 1];
}

void ccSaveData::SetSpcPresent(int id, int n)
{
    if (id >= 18) {
        saveDataEx->spcPresent[id - 18] = n;
    }
    else {
        spcPresent[id - 1] = n;
    }
}

void ccSaveData::AddSpcPresent(int id, int n)
{
    if (id >= 18) {
        saveDataEx->AddSpcPresent(id - 18, n);
    }
    else {
        spcPresent[id - 1] += n;
        if (spcPresent[id - 1] > 9999999) {
            spcPresent[id - 1] = 9999999;
        }
    }
}

ccSpcParam* ccSaveData::GetSpcParam(int n)
{
    if (n >= 18) {
        return saveDataEx->GetSpcParam(n - 18);
    }

    return &spcParam[n];
}

ccSaveDataEx::ccSaveDataEx()
{
    char* sdc;
    int i;

    sdc = (char*)this;
    for (i = 0; i < sizeof(ccSaveDataEx); i++) {
        sdc[i] = 0;
    }
}

int ccSaveDataEx::GetFlagIndex(int id)
{
    int ret;

    ret = -1;
    switch (id) {
    case 0:
        ret = 0;
        break;
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    case 4:
        ret = 4;
        break;
    case 5:
        ret = 5;
        break;
    case 6:
        ret = 6;
        break;
    case 7:
        ret = 7;
        break;
    case 8:
        ret = 8;
        break;
    case 9:
        ret = 9;
        break;
    case 11:
        ret = 10;
        break;
    case 14:
        ret = 12;
        break;
    case -2:
        ret = 13;
        break;
    case -3:
        ret = 14;
        break;
    case -4:
        ret = 15;
        break;
    }

    return ret;
}

void ccSaveDataEx::ClearFlag()
{
    int i;
    int j;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            flag[i][j] = 0;
        }
    }
}

void ccSaveDataEx::SetFlag(int id, int n)
{
    int ix;

    ix = GetFlagIndex(id);
    if (ix >= 0) {
        flag[ix][n / 32] |= 1 << (n % 32);
    }
}

int ccSaveDataEx::CheckFlag(int id, int n)
{
    int ret;
    int ix;

    ret = 0;
    ix = GetFlagIndex(id);
    if (ix >= 0) {
        ret = flag[ix][n / 32] & (1 << (n % 32));
    }

    return ret;
}

char* ccGetItemName(int category, int id)
{
    char* str;
    str = 0;
    switch (category) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        str = ccGetEquipParam(category, id)->name;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        str = ccGetItemParam((category << 16) + (id & 0xFFFF))->name;
        break;
    }
    return str;
}

char* ccGetItemName(ccItemList* il)
{
    return ccGetItemName(il->category, il->id);
}

char* ccGetItemComment(int category, int id)
{
    char* str;
    str = 0;
    switch (category) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        str = ccGetEquipParam(category, id)->str;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        str = ccGetItemParam((category << 16) + (id & 0xFFFF))->str;
        break;
    }
    return str;
}

int ccGetItemIcon(int category, int id)
{
    int ret;

    switch (category) {
    case 6:
        ret = 9;
        break;
    case 7:
        ret = 12;
        break;
    case 8:
        ret = 11;
        break;
    case 9:
        ret = 13;
        break;
    case 0:
        ret = 0;
        break;
    case 1:
        ret = 3;
        break;
    case 2:
        ret = 5;
        break;
    case 3:
        ret = 6;
        break;
    case 4:
        ret = 7;
        break;
    case 5:
        ret = 1;
        break;
    case 10:
        ret = 14;
        break;
    case 11:
        ret = 15;
        break;
    case 12:
        ret = 16;
        break;
    case 13:
        ret = 17;
        break;
    case 14:
        ret = 17;
        break;
    case 15:
        ret = 8;
        break;
    }
    return ret;
}

int ccGetItemIcon(ccItemList* il)
{
    return ccGetItemIcon(il->category, il->id);
}

int ccGetItemPrice(int category, int id)
{
    int r;
    r = 0;
    switch (category) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        r = ccGetEquipParam(category, id)->price;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        r = ccGetItemParam((category << 16) + (id & 0xFFFF))->price;
        break;
    }
    return r;
}

int ccGetItemPrice(ccItemList* il)
{
    return ccGetItemPrice(il->category, il->id);
}

int ccGetItemTradeRate(short* tbl, int category, int id)
{
    int ret;
    ccEquipmentParam* ep;
    ret = 10;
    switch (category) {
    case 10:
        ret = tbl[0];
        break;
    case 11:
        ret = tbl[1];
        break;
    case 12:
        ret = tbl[2];
        break;
    case 13:
        ret = tbl[3];
        break;
    case 14:
        ret = tbl[4];
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        ep = ccGetEquipParam(category, id);
        if (ep) {
            switch (ep->level) {
            case 1:
                ret = tbl[5];
                break;
            case 2:
                ret = tbl[6];
                break;
            case 3:
                ret = tbl[7];
                break;
            }
        }
        break;
    case 0:
        ret = tbl[8];
        break;
    case 1:
        ret = tbl[9];
        break;
    case 2:
        ret = tbl[10];
        break;
    case 3:
        ret = tbl[11];
        break;
    case 4:
        ret = tbl[12];
        break;
    case 5:
        ret = tbl[13];
        break;
    }

    return ret;
}

int ccGetItemEditCode(int code)
{
    int hi;
    int low;
    ccItemParam* ip;
    ccEquipmentParam* ep;
    int ipn;

    hi = code >> 24;
    low = code & 0xFFFFFF;
    ip = 0;
    ep = 0;
    ipn = 0;

    switch (hi) {
    case 'R':
        hi = 10;
        ip = ccGetItemParam(10 << 16);
        ep = 0;
        ipn = RecoveryItemCount;
        break;
    case 'D':
        hi = 11;
        ip = ccGetItemParam(11 << 16);
        ep = 0;
        ipn = SpellItemCount;
        break;
    case 'U':
        hi = 12;
        ip = ccGetItemParam(12 << 16);
        ep = 0;
        ipn = UpgradeItemCount;
        break;
    case 'X':
        hi = 13;
        ip = ccGetItemParam(13 << 16);
        ep = 0;
        ipn = ToolItemCount;
        break;
    case 'T':
        hi = 14;
        ip = ccGetItemParam(14 << 16);
        ep = 0;
        ipn = TreasureItemCount;
        break;
    case 'E':
        hi = 15;
        ip = ccGetItemParam(15 << 16);
        ep = 0;
        ipn = EventItemCount;
        break;
    case 'G':
        hi = 8;

        ep = ccGetEquipParam(8 << 16);
        ipn = 67;
        break;
    case 'B':
        hi = 9;

        ep = ccGetEquipParam(9 << 16);
        ipn = 68;
        break;
    case 'H':
        hi = 6;

        ep = ccGetEquipParam(6 << 16);
        ipn = 69;
        break;
    case 'A':
        hi = 7;

        ep = ccGetEquipParam(7 << 16);
        ipn = 68;
        break;
    case '1':
        hi = 0;

        ep = ccGetEquipParam(0 << 16);
        ipn = 83;
        break;
    case '2':
        hi = 1;

        ep = ccGetEquipParam(1 << 16);
        ipn = 77;
        break;
    case '3':
        hi = 2;

        ep = ccGetEquipParam(2 << 16);
        ipn = 97;
        break;
    case '4':
        hi = 3;

        ep = ccGetEquipParam(3 << 16);
        ipn = 76;
        break;
    case '5':
        hi = 4;

        ep = ccGetEquipParam(4 << 16);
        ipn = 74;
        break;
    case '6':
        hi = 5;

        ep = ccGetEquipParam(5 << 16);
        ipn = 77;
        break;
    }

    if (ip) {
        for (int i = 0; i < ipn; i++) {
            if (ip->code == code) {
                low = i;
                break;
            }
            ip++;
        }
    }
    else if (ep) {
        for (int i = 0; i < ipn; i++) {
            if (ep->code == code) {
                low = i;
                break;
            }
            ep++;
        }
    }
    else {
        hi = 0;
        low = 0;
    }

    code = (hi << 16) | low;
    return code;
}
