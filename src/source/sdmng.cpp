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
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "source/pgrace.h"
#endif

#ifndef VERSION_JP
short f_limitTbl[20] = {
    5, 15, 26, 38, 51, 11, 21, 36, 52, 69, 9, 19, 30, 42, 55, 15, 25, 40, 56, 73,
};
#endif

#ifdef VERSION_JP
#include "source/spcchar.h"

// NUL-separated lines
static char* saveSysMsgNOCARD =
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）が\0"
    "差されていません\0\0";
static char* saveSysMsgTYPE =
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）では\0"
    "ありません\0\0";
static char* saveSysMsgMEMFULL =
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）の\0"
    "空き容量が不足しています\0\0";
static char* saveSysMsgMEMFULL2 = "このゲームのデータをセーブするには\000６８５ＫＢ以上の空き容量が\0必要です。\0\0";
static char* saveSysMsgNOFORMAT =
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）が\0"
    "フォーマットされていません\0\0";
static char* saveSysMsgNOFORMAT2 =
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）を\0"
    "フォーマットしますか？\0\0";
static char* saveSysMsgSLOTSEL =
    "ＭＥＭＯＲＹ　ＣＡＲＤ差込口を\0"
    "選んでください\0\0\0";
static char* saveSysMsgLOADSEL = "ロードするデータを選んでください\0\0\0\0";
static char* saveSysMsgLOAD = "このデータをロードしますか？\0\0\0\0";
static char* saveSysMsgLOADING =
    "ロードしています\0"
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）を\0"
    "抜かないでください\0";
static char* saveSysMsgLOADEND = "データのロードが終了しました\0\0\0\0";
static char* saveSysMsgLOADERR = "データのロードに失敗しました\0\0\0\0";
static char* saveSysMsgSAVESEL = "セーブする場所を選んでください\0\0\0\0";
static char* saveSysMsgSAVE =
    "セーブしています\0"
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）を\0"
    "抜かないでください\0";
static char* saveSysMsgSAVEEND = "データのセーブが終了しました\0\0\0\0";
static char* saveSysMsgSAVEERR = "データのセーブに失敗しました\0\0\0\0";
static char* saveSysMsgNEWWRITE = "新しいデータを作成しますか？\0\0\0\0";
static char* saveSysMsgOVERWRITE =
    "上書きすると前のデータは消えて\0"
    "しまいます\0"
    "上書きしますか？\0\0";
static char* saveSysMsgFORMAT =
    "フォーマットしています\0"
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）を\0"
    "抜かないでください\0";
static char* saveSysMsgFORMATEND =
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）の\0"
    "フォーマットが終了しました\0\0";
static char* saveSysMsgFORMATERR = "フォーマットに失敗しました\0\0\0\0";
static char* saveSysMsgMKDIR =
    "セーブ領域を作成しています\0"
    "”ＰｌａｙＳｔａｔｉｏｎ　２”専用\0"
    "メモリーカード（８ＭＢ）を\0"
    "抜かないでください\0";
static char* saveSysMsgMKDIREND = "セーブ領域の作成が終了しました\0\0\0\0";
static char* saveSysMsgMKDIRERR = "セーブ領域の作成に失敗しました\0\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_10 =
    "上書きしようとしているデータは\0"
    "#RＶｏｌ．１クリアデータ#Wです\0"
    "Ｖｏｌ．２へ引継ぐのに必要です\0\0";
static char* saveSysMsgClrDataOVERWRITE_11 =
    "上書きすると#RＶｏｌ．１クリアデータ#W\0"
    "が#R失われてしまいます#W\0"
    "上書きしますか？\0\0";
static char* saveSysMsgClrDataOVERWRITE_20 =
    "上書きしようとしているデータは\0"
    "#RＶｏｌ．２クリアデータ#Wです\0"
    "Ｖｏｌ．３へ引継ぐのに必要です\0\0";
static char* saveSysMsgClrDataOVERWRITE_21 =
    "上書きすると#RＶｏｌ．２クリアデータ#W\0"
    "が#R失われてしまいます#W\0"
    "上書きしますか？\0\0";
static char* saveSysMsgClrDataOVERWRITE_30 =
    "上書きしようとしているデータは\0"
    "#RＶｏｌ．３クリアデータ#Wです\0"
    "Ｖｏｌ．４へ引継ぐのに必要です\0\0";
static char* saveSysMsgClrDataOVERWRITE_31 =
    "上書きすると#RＶｏｌ．３クリアデータ#W\0"
    "が#R失われてしまいます#W\0"
    "上書きしますか？\0\0";
static char* saveSysMsgClrDataOVERWRITE_40 =
    "上書きしようとしているデータは\0"
    "#RＶｏｌ．４クリアデータ#Wです\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_41 =
    "上書きすると#RＶｏｌ．４クリアデータ#W\0"
    "が#R失われてしまいます#W\0"
    "上書きしますか？\0\0";
static char* saveSysMsgNODIR =
    "このゲームのセーブ領域が\0"
    "作られていません\0"
    "作成しますか？\0\0";
static char* saveSysMsgNODIR_10 =
    "ドットハックＶｏｌ．１の\0"
    "セーブ領域が作られていません。\0"
    "（各Ｖｏｌ毎にセーブ領域が必要）\0\0";
static char* saveSysMsgNODIR_11 =
    "ドットハックＶｏｌ．１の\0"
    "セーブ領域を作りますか？\0\0\0";
static char* saveSysMsgNODIR_20 =
    "ドットハックＶｏｌ．２の\0"
    "セーブ領域が作られていません。\0"
    "（各Ｖｏｌ毎にセーブ領域が必要）\0\0";
static char* saveSysMsgNODIR_21 =
    "ドットハックＶｏｌ．２の\0"
    "セーブ領域を作りますか？\0\0\0";
static char* saveSysMsgNODIR_30 =
    "ドットハックＶｏｌ．３の\0"
    "セーブ領域が作られていません。\0"
    "（各Ｖｏｌ毎にセーブ領域が必要）\0\0";
static char* saveSysMsgNODIR_31 =
    "ドットハックＶｏｌ．３の\0"
    "セーブ領域を作りますか？\0\0\0";
static char* saveSysMsgNODIR_40 =
    "ドットハックＶｏｌ．４の\0"
    "セーブ領域が作られていません。\0"
    "（各Ｖｏｌ毎にセーブ領域が必要）\0\0";
static char* saveSysMsgNODIR_41 =
    "ドットハックＶｏｌ．４の\0"
    "セーブ領域を作りますか？\0\0\0";
static char* saveSysMsgNODIR_10_LD =
    "ドットハックＶｏｌ．１の\0"
    "データがありません。\0\0\0";
static char* saveSysMsgNODIR_20_LD =
    "ドットハックＶｏｌ．２の\0"
    "データがありません。\0\0\0";
static char* saveSysMsgNODIR_30_LD =
    "ドットハックＶｏｌ．３の\0"
    "データがありません。\0\0\0";
static char* saveSysMsgNODIR_40_LD =
    "ドットハックＶｏｌ．４の\0"
    "データがありません。\0\0\0";
static char* saveSysMsgDATA_BRK = "データが壊れています\0\0\0\0";
static char* saveSysMsgNOCARD_Boot = "”ＰｌａｙＳｔａｔｉｏｎ　２”専用メモリーカード（８ＭＢ）が\0差されていません。\0このゲームのデータをセーブするには６８５ＫＢ以上の空き容量が\0必要です。\0このままで開始しますか？\0";
static char* saveSysMsgMEMFULL_Boot = "”ＰｌａｙＳｔａｔｉｏｎ　２”専用メモリーカード（８ＭＢ）の\0空き容量が不足しています。\0このゲームのデータをセーブするには６８５ＫＢ以上の空き容量が\0必要です。\0このままで開始しますか？\0";
#elif defined(VERSION_KR)
// NUL-separated lines
static char* saveSysMsgNOCARD1 = "메모리 카드(PS2)가\0MEMORY CARD(메모리 카드) 슬롯 1에\0삽입되지 않았습니다\0\0";
static char* saveSysMsgNOCARD2 = "메모리 카드(PS2)가\0MEMORY CARD(메모리 카드) 슬롯 2에\0삽입되지 않았습니다\0\0";
static char* saveSysMsgTYPE = "전용 메모리 카드(PS2)가\0아닙니다\0\0\0";
static char* saveSysMsgMEMFULL = "메모리 카드(PS2)의\0빈 용량이 부족합니다\0\0\0";
static char* saveSysMsgMEMFULL2 = "이 게임의 데이터를 저장하기 위해서는\000７０９ＫＢ 이상의\0빈 용량이 필요합니다.\0\0";
static char* saveSysMsgNOFORMAT = "메모리 카드(PS2)가\0포맷되지 않았습니다\0\0\0";
static char* saveSysMsgNOFORMAT2 = "메모리 카드(PS2)를\0포맷하겠습니까?\0\0\0";
static char* saveSysMsgSLOTSEL = "MEMORY CARD(메모리 카드) 슬롯을\0선택해 주십시오\0\0\0";
static char* saveSysMsgLOADSEL = "불러올 데이터를 선택해주십시오\0\0\0\0";
static char* saveSysMsgLOAD = "이 데이터를 불러오겠습니까?\0\0\0\0";
static char* saveSysMsgLOADING1 = "불러오고 있습니다\0메모리 카드(PS2)를\0MEMORY CARD(메모리 카드) 슬롯 1에서\0빼지말아 주십시오\0";
static char* saveSysMsgLOADING2 = "불러오고 있습니다\0메모리 카드(PS2)를\0MEMORY CARD(메모리 카드) 슬롯 2에서\0빼지말아 주십시오\0";
static char* saveSysMsgLOADEND = "불러오기를 완료하였습니다\0\0\0\0";
static char* saveSysMsgLOADERR = "불러오기를 실패했습니다\0\0\0\0";
static char* saveSysMsgSAVESEL = "저장할 장소를 선택해주십시오\0\0\0\0";
static char* saveSysMsgSAVE1 = "저장하고 있습니다\0메모리 카드(PS2)를\0MEMORY CARD(메모리 카드) 슬롯 1에서\0빼지말아 주십시오\0";
static char* saveSysMsgSAVE2 = "저장하고 있습니다\0메모리 카드(PS2)를\0MEMORY CARD(메모리 카드) 슬롯 2에서\0빼지말아 주십시오\0";
static char* saveSysMsgSAVEEND = "데이터 저장을 완료하였습니다\0\0\0\0";
static char* saveSysMsgSAVEERR = "데이터 저장에 실패했습니다\0\0\0\0";
static char* saveSysMsgNEWWRITE = "새로운 데이터를 작성하겠습니까？\0\0\0\0";
static char* saveSysMsgOVERWRITE = "덮어쓰기 전의 데이터는\0사라져 버립니다\0덮어쓰겠습니까？\0\0";
static char* saveSysMsgFORMAT1 = "포맷하고 있습니다\0메모리 카드(PS2)를\0MEMORY CARD(메모리 카드) 슬롯 1에서\0빼지말아 주십시오\0";
static char* saveSysMsgFORMAT2 = "포맷하고 있습니다\0메모리 카드(PS2)를\0MEMORY CARD(메모리 카드) 슬롯 2에서\0빼지말아 주십시오\0";
static char* saveSysMsgFORMATEND = "메모리 카드(PS2)의 포맷을\0완료하였습니다\0\0\0";
static char* saveSysMsgFORMATERR = "포맷에 실패했습니다\0\0\0\0";
static char* saveSysMsgMKDIR1 = "저장영역을 작성하고 있습니다\0메모리 카드(PS2)를\0MEMORY CARD(메모리 카드) 슬롯 1에서\0빼지말아 주십시오\0";
static char* saveSysMsgMKDIR2 = "저장영역을 작성하고 있습니다\0메모리 카드(PS2)를\0MEMORY CARD(메모리 카드) 슬롯 2에서\0빼지말아 주십시오\0";
static char* saveSysMsgMKDIREND = "저장영역의 작성을 종료했습니다\0\0\0\0";
static char* saveSysMsgMKDIRERR = "저장영역의 작성에 실패했습니다\0\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_10 = "덮어쓰려고 하는 데이터는\0#RVol.1 클리어 데이터#W입니다\0Vol.2에 이어서 플레이할 때 \0필요합니다\0";
static char* saveSysMsgClrDataOVERWRITE_11 = "덮어쓰면 #RVol.1 클리어 데이터#W가\0#R사라져 버립니다#W\0덮어쓰겠습니까？\0\0";
static char* saveSysMsgClrDataOVERWRITE_20 = "덮어쓰려고 하는 데이터는\0#RVol.2 클리어 데이터#W입니다\0Vol.3에 이어서 플레이할 때 \0필요합니다\0";
static char* saveSysMsgClrDataOVERWRITE_21 = "덮어쓰면 #RVol.2 클리어 데이터#W가\0#R사라져 버립니다#W\0덮어쓰겠습니까？\0\0";
static char* saveSysMsgClrDataOVERWRITE_30 = "덮어쓰려고 하는 데이터는\0#RVol.3 클리어 데이터#W입니다\0Vol.4에 이어서 플레이할 때 \0필요합니다\0";
static char* saveSysMsgClrDataOVERWRITE_31 = "덮어쓰면 #RVol.3 클리어 데이터#W가\0#R사라져 버립니다#W\0덮어쓰겠습니까？\0\0";
static char* saveSysMsgClrDataOVERWRITE_40 = "덮어쓰려고 하는 데이터는\0#RVol.4 클리어 데이터#W입니다\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_41 = "덮어쓰면 #RVol.4 클리어 데이터#W가\0#R사라져 버립니다#W\0덮어쓰겠습니까？\0\0";
static char* saveSysMsgNODIR = "이 게임의 저장영역을\0만들지 않았습니다\0작성하겠습니까？\0\0";
static char* saveSysMsgNODIR_10 = ".hack Vol.1의\0저장영역을 만들지 않았습니다.\0（각 Vol마다 저장영역이 필요）\0\0";
static char* saveSysMsgNODIR_11 = ".hack Vol.1의\0저장영역을 만들겠습니까？\0\0\0";
static char* saveSysMsgNODIR_20 = ".hack Vol.2의\0저장영역을 만들지 않았습니다.\0（각 Vol마다 저장영역이 필요）\0\0";
static char* saveSysMsgNODIR_21 = ".hack Vol.2의\0저장영역을 작성하겠습니까？\0\0\0";
static char* saveSysMsgNODIR_30 = ".hack Vol.3의\0저장영역을 만들지 않았습니다,\0（각 Vol마다 저장영역이 필요）\0\0";
static char* saveSysMsgNODIR_31 = ".hack Vol.3의\0저장영역을 작성하겠습니까？\0\0\0";
static char* saveSysMsgNODIR_40 = ".hack Vol.4의\0저장영역을 만들지 않았습니다,\0（각 Vol마다 저장영역이 필요）\0\0";
static char* saveSysMsgNODIR_41 = ".hack Vol.4의\0저장영역을 작성하겠습니까？\0\0\0";
static char* saveSysMsgNODIR_10_LD = ".hack Vol.1의 데이터가 없습니다.\0\0\0\0";
static char* saveSysMsgNODIR_20_LD = ".hack Vol.2의 데이터가 없습니다.\0\0\0\0";
static char* saveSysMsgNODIR_30_LD = ".hack Vol.3의 데이터가 없습니다.\0\0\0\0";
static char* saveSysMsgNODIR_40_LD = ".hack Vol.4의 데이터가 없습니다.\0\0\0\0";
static char* saveSysMsgDATA_BRK = "데이터가 파손되어 있습니다\0\0\0\0";
static char* saveSysMsgNOCARD_Boot = "메모리 카드(PS2)가\0삽입되지 않았습니다.\0이 게임의 데이터를 저장하기 위해서는\000７０９ＫＢ 이상의 빈 용량이 필요합니다.\0이대로 시작하시겠습니까？\0";
static char* saveSysMsgMEMFULL_Boot = "메모리 카드(PS2)의\0빈 용량이 부족합니다.\0이 게임의 데이터를 저장하기 위해서는\000７０９ＫＢ 이상의 빈 용량이 필요합니다.\0이대로 시작하시겠습니까？\0";
#elif defined(VERSION_PAL)
#include "source/sdmng_text.inc"
#else

// NUL-separated lines
static char* saveSysMsgNOCARD1 = "memory card (8MB) (for\0PlayStation%E2) is not inserted\0in MEMORY CARD slot 1.\0\0";
static char* saveSysMsgNOCARD2 = "memory card (8MB) (for\0PlayStation%E2) is not inserted\0in MEMORY CARD slot 2.\0\0";
static char* saveSysMsgTYPE = "This is not a memory card (8MB)\0(for PlayStation%E2).\0\0\0";
static char* saveSysMsgMEMFULL = "There is not enough space on\0this memory card (8MB) (for\0PlayStation%E2).\0\0";
static char* saveSysMsgMEMFULL2 = "To save this game, at least\0"
                                  "685KB is needed.\0\0\0";
static char* saveSysMsgNOFORMAT = "This memory card (8MB) (for\0PlayStation%E2) is not formatted.\0\0\0";
static char* saveSysMsgNOFORMAT2 = "Format this memory card (8MB)\0(for PlayStation%E2)?\0\0\0";
static char* saveSysMsgSLOTSEL = "Select MEMORY CARD slot. \0\0\0\0";
static char* saveSysMsgLOADSEL = "Select data to load.\0\0\0\0";
static char* saveSysMsgLOAD = "Load this data?\0\0\0\0";
static char* saveSysMsgLOADING1 = "Loading....\0Do not remove memory card\0(8MB) (for PlayStation%E2)\0in MEMORY CARD slot 1.\0";
static char* saveSysMsgLOADING2 = "Loading....\0Do not remove memory card\0(8MB) (for PlayStation%E2)\0in MEMORY CARD slot 2.\0";
static char* saveSysMsgLOADEND = "Data loaded.\0\0\0\0";
static char* saveSysMsgLOADERR = "Load failed.\0\0\0\0";
static char* saveSysMsgSAVESEL = "Select a place to save.\0\0\0\0";
static char* saveSysMsgSAVE1 = "Saving....\0Do not remove memory card\0(8MB) (for PlayStation%E2)\0in MEMORY CARD slot 1.\0";
static char* saveSysMsgSAVE2 = "Saving....\0Do not remove memory card\0(8MB) (for PlayStation%E2)\0in MEMORY CARD slot 2.\0";
static char* saveSysMsgSAVEEND = "Data saved.\0\0\0\0";
static char* saveSysMsgSAVEERR = "Save failed.\0\0\0\0";
static char* saveSysMsgNEWWRITE = "Create new data?\0\0\0\0";
static char* saveSysMsgOVERWRITE = "Data already exists.\0Overwrite data?\0\0\0";
static char* saveSysMsgFORMAT1 = "Formatting....\0Do not remove memory card\0(8MB) (for PlayStation%E2)\0in MEMORY CARD slot 1.\0";
static char* saveSysMsgFORMAT2 = "Formatting....\0Do not remove memory card\0(8MB) (for PlayStation%E2)\0in MEMORY CARD slot 2.\0";
static char* saveSysMsgFORMATEND = "Formatted memory card (8MB)\0(for PlayStation%E2).\0\0\0";
static char* saveSysMsgFORMATERR = "Format failed.\0\0\0\0";
static char* saveSysMsgMKDIR1 = "Creating save data.\0Do not remove memory card\0(8MB) (for PlayStation%E2)\0in MEMORY CARD slot 1.\0";
static char* saveSysMsgMKDIR2 = "Creating save data.\0Do not remove memory card\0(8MB) (for PlayStation%E2)\0in MEMORY CARD slot 2.\0";
static char* saveSysMsgMKDIREND = "Save data created.\0\0\0\0";
static char* saveSysMsgMKDIRERR = "Data creation failed.\0\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_10 =
    "Data about to be overwritten is\0#R.hack//INFECTION Clear Data#W.\0This is required to transfer data\0to the next volume.\0";
static char* saveSysMsgClrDataOVERWRITE_11 = "Saving will result in loss of\0#R.hack//INFECTION Clear Data#W.\0Overwrite data?\0\0";
static char* saveSysMsgClrDataOVERWRITE_20 = "Data about to be overwritten is\0#R.hack//MUTATION Clear Data#W.\0This is required to transfer data\0to the next volume.\0";
static char* saveSysMsgClrDataOVERWRITE_21 = "Saving will result in loss of\0#R.hack//MUTATION Clear Data#W.\0Overwrite data?\0\0";
static char* saveSysMsgClrDataOVERWRITE_30 = "Data about to be overwritten is\0#R.hack//OUTBREAK Clear Data#W.\0This is required to transfer data\0to the next volume.\0";
static char* saveSysMsgClrDataOVERWRITE_31 = "Saving will result in loss of\0#R.hack//OUTBREAK Clear Data#W.\0Overwrite data?\0\0";
static char* saveSysMsgClrDataOVERWRITE_40 = "Data about to be overwritten is\0#R.hack//QUARANTINE Clear Data#W.\0\0\0";
static char* saveSysMsgClrDataOVERWRITE_41 = "Saving will result in loss of\0#R.hack//QUARANTINE Clear Data#W.\0Overwrite data?\0\0";
static char* saveSysMsgNODIR = "There is no saved data for this\0game. Create new save data?\0\0\0";
static char* saveSysMsgNODIR_10 = "There is no saved data for\0.hack//INFECTION (each volume\0requires its own saved data).\0\0";
static char* saveSysMsgNODIR_11 = "Create new save data for\0.hack//INFECTION?\0\0\0";
static char* saveSysMsgNODIR_20 = "There is no saved data for\0.hack//MUTATION (each volume\0requires its own saved data).\0\0";
static char* saveSysMsgNODIR_21 = "Create new save data for\0.hack//MUTATION?\0\0\0";
static char* saveSysMsgNODIR_30 = "There is no saved data for\0.hack//OUTBREAK. (each volume\0requires its own saved data).\0\0";
static char* saveSysMsgNODIR_31 = "Create new save data for\0.hack//OUTBREAK?\0\0\0";
static char* saveSysMsgNODIR_40 = "There is no saved data for\0.hack//QUARANTINE (each volume\0requires its own saved data).\0\0";
static char* saveSysMsgNODIR_41 = "Create new save data for\0.hack//QUARANTINE?\0\0\0";
static char* saveSysMsgNODIR_10_LD = "There is no .hack//INFECTION\0saved data.\0\0\0";
static char* saveSysMsgNODIR_20_LD = "There is no .hack//MUTATION\0saved data.\0\0\0";
static char* saveSysMsgNODIR_30_LD = "There is no .hack//OUTBREAK\0saved data.\0\0\0";
static char* saveSysMsgNODIR_40_LD = "There is no .hack//QUARANTINE\0saved data.\0\0\0";
static char* saveSysMsgDATA_BRK = "Data is corrupted.\0\0\0\0";
static char* saveSysMsgNOCARD_Boot = "memory card (8MB) (for PlayStation%E2) is not\0inserted. At least 685KB is needed to\0save this game.\0Start the game anyway?\0";
static char* saveSysMsgMEMFULL_Boot =
    "There is not enough space in this memory card\0(8MB) (for PlayStation%E2). At least 685KB\0is needed to save this game.\0Start the game anyway?\0";
#endif

// Indexed by message number
static char* saveSysMsg[] = {
    0,
    0,
    0,
    0,
    0,
#ifdef VERSION_JP
    saveSysMsgNOCARD,
#else
    saveSysMsgNOCARD1,
    saveSysMsgNOCARD2,
#endif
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
#ifdef VERSION_JP
    saveSysMsgLOADING,
    saveSysMsgLOADING,
#else
    saveSysMsgLOADING1,
    saveSysMsgLOADING2,
    saveSysMsgLOADING1,
    saveSysMsgLOADING2,
#endif
    saveSysMsgLOADEND,
    saveSysMsgLOADERR,
    saveSysMsgSAVESEL,
#ifdef VERSION_JP
    saveSysMsgSAVE,
#else
    saveSysMsgSAVE1,
    saveSysMsgSAVE2,
#endif
    saveSysMsgSAVEEND,
    saveSysMsgSAVEERR,
    saveSysMsgNEWWRITE,
    saveSysMsgOVERWRITE,
#ifdef VERSION_JP
    saveSysMsgFORMAT,
#else
    saveSysMsgFORMAT1,
    saveSysMsgFORMAT2,
#endif
    saveSysMsgFORMATEND,
    saveSysMsgFORMATERR,
#ifdef VERSION_JP
    saveSysMsgMKDIR,
#else
    saveSysMsgMKDIR1,
    saveSysMsgMKDIR2,
#endif
    saveSysMsgMKDIREND,
    saveSysMsgMKDIRERR,
    saveSysMsgNOCARD_Boot,
    saveSysMsgMEMFULL_Boot,
#ifdef VERSION_PAL
    saveSysMsgMEMFULL_Boot_1,
    saveSysMsgMEMFULL_Boot_2,
#endif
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
typedef char check_size_saveSysMsg[sizeof(saveSysMsg) / sizeof(saveSysMsg[0]) == SAVE_MESSAGE_COUNT ? 1 : -1];

#ifdef VERSION_PAL
const slong LOAD_WAIT = 6;
static slong loadWait;
#endif

ccSaveSys* saveSys;
#ifdef VERSION_PAL
slong volumeClearFlag; // Clear data found for at least one volume.
slong bootCheckEndFlag;
#endif

static void ccThSaveSys(ccTscb* tscb);

static void ccThSaveSys(ccTscb* tscb)
{
    tscb->name = "SAVE SYS";
    while (1) {
        tscb->Breath(1);
        saveSys->MainProccess();
    }
}

#ifdef VERSION_US
#pragma stale_helper_args(a0, a1)
#endif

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    game->pauseFlag = 0;
#endif
}

void ccSaveSys::SlotSelectReq()
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    game->pauseFlag = 0;
#endif
    proccess = 2;
    result = SAVE_SELECT_CARD;
}

void ccSaveSys::LoadInfoReq(int pn)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    game->pauseFlag = 1;
#endif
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
    result = SAVE_SELECT_LOAD;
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
    result = SAVE_SELECT_WRITE;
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

#ifdef VERSION_PAL
// Looks for clear data on a card
#pragma dont_inline on
static int ccCheckVolumeClear(long portNum)
{
    ccSaveDataInfo infoTemp[12];
    ccSaveDataInfo* info;
    int i;

    memset(infoTemp, -1, sizeof(infoTemp));
    info = infoTemp;
    if (ccMc->ReadSys(portNum, 0, info, sizeof(infoTemp), volumeNum) != 5) {
        if (saveSys->CheckRightInfo(info)) {
            for (i = 0; i < 12; i++) {
                if (infoTemp[i].clearFlag) {
                    volumeClearFlag = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}
#pragma dont_inline reset
#endif

void ccSaveSys::BootCheckProccess()
{
    int pr;
#ifdef VERSION_PAL
    int ok;
#endif
    int chk0;
    int chk1;
    pr = 0;
#ifdef VERSION_PAL
    ok = 0;
#endif
    while (1) {
        ccBreathThread(1);

        if (result == 1) {
            break;
        }

        switch (pr) {
        case 0:

            chk0 = ccMc->CheckPort(0, 0);
#ifdef VERSION_PAL
            ok = 0;
#endif
            if (chk0 != 3 && chk0 != 1 && chk0 != 0) {
#ifdef VERSION_PAL
                if (!volumeClearFlag && !ccCheckVolumeClear(0)) {
                    ok = 1; // the other card may still hold clear data
                }
                else {
                    proccess = 1;
                    result = 1;
                }
#else
                proccess = 1;
                result = 1;
#endif
            }
            pr++;
            break;

        case 1:

            chk1 = ccMc->CheckPort(1, 0);
            if (chk1 != 3 && chk1 != 1 && chk1 != 0) {
#ifdef VERSION_PAL
                if (!volumeClearFlag) {
                    ccCheckVolumeClear(1);
                }
#endif
                proccess = 1;
                result = 1;
            }

#ifdef VERSION_PAL
            if (ok == 1) {
                proccess = 1;
                result = 1;
            }
#endif
            pr++;
            break;
        case 2:
#ifdef VERSION_PAL
            if (chk0 == 3 && chk1 == 3) {
                result = 0x8000 | SAVE_BOOT_CARD_FULL;
            }
            else if (chk0 == 3) {
                result = 0x8000 | SAVE_BOOT_CARD_FULL_1;
            }
#else
            if (chk0 == 3) {
                result = 0x8000 | SAVE_BOOT_CARD_FULL;
            }
#endif
            else if (chk1 == 3) {
#ifdef VERSION_PAL
                result = 0x8000 | SAVE_BOOT_CARD_FULL_2;
#else
                result = 0x8000 | SAVE_BOOT_CARD_FULL;
#endif
            }
            else if (chk0 == 1 || chk0 == 0) {
                result = 0x8000 | SAVE_BOOT_NO_CARD;
            }
            else if (chk1 == 1 || chk1 == 0) {
                result = 0x8000 | SAVE_BOOT_NO_CARD;
            }
            pr = 0;
            break;
        }
    }

#ifdef VERSION_PAL
    bootCheckEndFlag = 1;
#endif
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
// Whether a memory card holds clear data of this volume or a later one
int ccSaveSys::ClearFlagCheck()
{
    ccSaveDataInfo inf[12];
    int pn;
    int i;

    for (pn = 0; pn < 2; pn++) {
        if (ccMc->CheckPort(pn, 0) < 0) {
            if (ccMc->ReadSys(pn, 0, inf, sizeof(inf), volumeNum) != 5) {
                if (CheckRightInfo(inf)) {
                    for (i = 0; i < 12; i++) {
                        if (inf[i].clearFlag >= volumeNum) {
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
    const unsigned char* sdc = static_cast<const unsigned char*>(data);
    sum = 0;
    for (int i = 0; i < size; i++) {
        sum += sdc[i];
    }
}
#else
static inline void SlotChecksum(unsigned short& sum, const void* data, int size)
{
    const unsigned char* sdc = static_cast<const unsigned char*>(data);
    sum = 0;
    for (int i = 0; i < size; i++) {
        sum += sdc[i];
    }
}

#ifdef VERSION_JP
int ccSaveSys::ClearFlagCheck()
{
    ccSaveDataInfo inf[12];
    int pn;
    int i;

    for (pn = 0; pn < 2; pn++) {
        if (ccMc->CheckPort(pn, 0) < 0) {
            if (ccMc->ReadSys(pn, 0, inf, sizeof(inf), volumeNum) != 5) {
                if (CheckRightInfo(inf)) {
                    for (i = 0; i < 12; i++) {
                        if (inf[i].clearFlag >= volumeNum) {
                            return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}
#endif
#endif

#if defined(VERSION_JP) || defined(VERSION_US)
static const int SAVE_READ_RESULT = 0x2000 | SAVE_READ_DONE;
#else
static const int SAVE_READ_RESULT = 0x1000 | SAVE_READ_DONE;
#endif

static inline void MissingLoadMessage(int& result, const int& volume)
{
    switch (volume) {
    default:
        result = 0x1000 | SAVE_LOAD_MISSING_INFECTION;
        break;
    case 2:
        result = 0x1000 | SAVE_LOAD_MISSING_MUTATION;
        break;
    case 3:
        result = 0x1000 | SAVE_LOAD_MISSING_OUTBREAK;
        break;
    case 4:
        result = 0x1000 | SAVE_LOAD_MISSING_QUARANTINE;
        break;
    }
}

static inline void MissingSaveMessage(int& result, const int& volume)
{
    switch (volume) {
    default:
        result = 0x1000 | SAVE_MISSING_INFECTION;
        break;
    case 2:
        result = 0x1000 | SAVE_MISSING_MUTATION;
        break;
    case 3:
        result = 0x1000 | SAVE_MISSING_OUTBREAK;
        break;
    case 4:
        result = 0x1000 | SAVE_MISSING_QUARANTINE;
        break;
    }
}

void ccSaveSys::MainProccess()
{
    int chk;
    int ret;
    ccSaveDataInfo infoTemp[12];
    ccSaveDataInfo* info;
#ifdef VERSION_KR
    unsigned char* sd;
#else
    ccSaveData* sd;
#endif
    int vol;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    unsigned short sum0;
#endif
    if (proccess == 0) {
        return;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    // The game is paused around every memory card access
    if (proccess == 16) {
        SetPauseFlag(1, game);
        BootCheckProccess();
        SetPauseFlag(0, game);
        return;
    }
#else
    if (proccess == 16) {
        BootCheckProccess();
        return;
    }
#endif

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if ((result & 0xFFF) == SAVE_READ_DONE) {
        return;
    }
#endif
    chk = ccMc->CheckPort(port, 0);
    if (chk == 0) {
#ifdef VERSION_JP
        result = 0x2000 | SAVE_NO_CARD_1;
#else
        if (port == 0) {
            result = 0x2000 | SAVE_NO_CARD_1;
        }
        else {
            result = 0x2000 | SAVE_NO_CARD_2;
        }
#endif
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
        const int message = result & 0xFFF;
#ifdef VERSION_JP
        if (message != 0 && message != SAVE_FORMATTING_1 && message != SAVE_CREATING_DIRECTORY_1) {
#else
        if (message != 0 && message != SAVE_FORMATTING_1 && message != SAVE_FORMATTING_2 && message != SAVE_CREATING_DIRECTORY_1 && message != SAVE_CREATING_DIRECTORY_2) {
#endif
            if (chk >= 0) {
                switch (chk) {
                case 1:
                    result = 0x2000 | SAVE_WRONG_CARD;
                    proccess = 1;
                    return;
                case 3:
                    if (operate == 2) {
                        break;
                    }
                    if (operate == 1) {
                        MissingLoadMessage(result, volumeNum);
                        proccess = 1;
                        return;
                    }
                    result = 0x2000 | SAVE_CARD_FULL;
                    proccess = 1;
                    return;
                case 2:
                    if (operate == 1 || operate == 2) {
                        result = 0x1000 | SAVE_LOAD_UNFORMATTED;
                        proccess = 1;
                    }
                    else {
                        result = 0x1000 | SAVE_UNFORMATTED;
                        proccess = 1;
                    }
                    return;
                case 4:
                    if (operate == 2) {
                        break;
                    }
                    if (operate == 1) {
                        MissingLoadMessage(result, volumeNum);
                        proccess = 1;
                        return;
                    }

                    MissingSaveMessage(result, volumeNum);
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
                MissingLoadMessage(result, volumeNum);
            }
            else {
                MissingSaveMessage(result, volumeNum);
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
                MissingLoadMessage(result, vol);
            }
            else {
                MissingSaveMessage(result, vol);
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

        result = 0x8000 | SAVE_CONFIRM_LOAD;
        break;
    case 7:
        proccess = 1;

        result = 0x8000 | SAVE_CONFIRM_IMPORT;
        break;
    case 8:
#ifndef VERSION_PAL
        proccess = 1;
#endif

        if (game) {
            game->gameCntStop = 1;
        }

#ifdef VERSION_JP
        result = 0x10000 | SAVE_READING_1;

        sd = (ccSaveData*)ccMalloc(sizeof(ccSaveData));
        if ((ret = ccMc->DataRead(port, 0, fileNum, sd, sizeof(ccSaveData), volumeNum)) == 5) {
            result = 0x2000 | SAVE_READ_FAILED;
        }
#elif defined(VERSION_US)
        if (port == 0) {
            result = 0x10000 | SAVE_READING_1;
        }
        else {
            result = 0x10000 | SAVE_READING_2;
        }

        sd = (ccSaveData*)ccMalloc(sizeof(ccSaveData));
        if ((ret = ccMc->DataRead(port, 0, fileNum, sd, sizeof(ccSaveData), volumeNum)) == 5) {
            result = 0x2000 | SAVE_READ_FAILED;
        }
#else
        if (port == 0) {
            result = 0x10000 | SAVE_READING_1;
        }
        else {
            result = 0x10000 | SAVE_READING_2;
        }

#ifdef VERSION_KR
        sd = static_cast<unsigned char*>(ccMalloc(SAVE_SLOT_BYTES));
#else
        // The message shows for a few frames before the card is read
        if (loadWait < 0 || loadWait > LOAD_WAIT) {
            loadWait = 1;
        }
        if (loadWait == 0) {
            loadWait = LOAD_WAIT;
            return;
        }
        loadWait--;
        if (loadWait > 0) {
            return;
        }

        proccess = 1;

        sd = (ccSaveData*)ccMalloc(SAVE_SLOT_BYTES);
#endif
        if ((ret = ccMc->DataRead(port, 0, fileNum, sd, SAVE_SLOT_BYTES, volumeNum)) == 5) {
            result = 0x2000 | SAVE_READ_FAILED;
        }
#endif
        else {
#if defined(VERSION_US) || defined(VERSION_JP)
            unsigned short sum0;
#endif
            info = saveSys->GetInfo(fileNum);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            SlotChecksum(sum0, sd, SAVE_SLOT_BYTES);
#else
            SlotChecksum(sum0, sd, sizeof(ccSaveData));
#endif
            unsigned short sum1 = info->sum;
            if (sum1 == sum0) {
#ifdef VERSION_KR
                *saveData = *reinterpret_cast<ccSaveData*>(sd);
                *saveData4 = *reinterpret_cast<ccSaveData4*>(sd + sizeof(ccSaveData));
#else
                *saveData = *sd;
#ifdef VERSION_PAL
                *saveData4 = *(ccSaveData4*)(sd + 1);
#endif
#endif
                result = SAVE_READ_RESULT;
            }
            else {
                result = 0x2000 | SAVE_DATA_CORRUPT;
            }
        }

        ccFree(sd);
        if (game) {
            game->gameCntStop = 0;
        }

#ifdef VERSION_PAL
        if (!saveData->voice && !volumeClearFlag) {
            saveData->voice = 1;
        }
#endif
        break;
    case 9:
        proccess = 1;

        if (game) {
            game->gameCntStop = 1;
        }

#ifdef VERSION_JP
        result = 0x10000 | SAVE_READING_1;

        sd = (ccSaveData*)ccMalloc(sizeof(ccSaveData));
#else
        if (port == 0) {
            result = 0x10000 | SAVE_READING_1;
        }
        else {
            result = 0x10000 | SAVE_READING_2;
        }

#ifdef VERSION_KR
        sd = static_cast<unsigned char*>(ccMalloc(SAVE_SLOT_BYTES));
#elif defined(VERSION_PAL)
        sd = (ccSaveData*)ccMalloc(SAVE_SLOT_BYTES);
#else
        sd = (ccSaveData*)ccMalloc(sizeof(ccSaveData));
#endif
#endif
        vol = volumeNum - 1;
        if (vol <= 0 || vol > 3) {
            vol = 1;
        }

#if defined(VERSION_JP) || defined(VERSION_US)
        if ((ret = ccMc->DataRead(port, 0, fileNum, sd, sizeof(ccSaveData), vol)) == 5) {
            result = 0x2000 | SAVE_READ_FAILED;
        }
#else
        if ((ret = ccMc->DataRead(port, 0, fileNum, sd, SAVE_SLOT_BYTES, vol)) == 5) {
            result = 0x2000 | SAVE_READ_FAILED;
        }
#endif
        else {
#if defined(VERSION_US) || defined(VERSION_JP)
            unsigned short sum0;
#endif
            info = saveSys->GetInfoPrev(fileNum);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            SlotChecksum(sum0, sd, SAVE_SLOT_BYTES);
#else
            SlotChecksum(sum0, sd, sizeof(ccSaveData));
#endif
            unsigned short sum1 = info->sum;
            if (sum1 == sum0) {
#ifdef VERSION_KR
                *saveData = *reinterpret_cast<ccSaveData*>(sd);
                *saveData4 = *reinterpret_cast<ccSaveData4*>(sd + sizeof(ccSaveData));
#else
                *saveData = *sd;
#ifdef VERSION_PAL
                *saveData4 = *(ccSaveData4*)(sd + 1);
#endif
#endif
                result = SAVE_READ_RESULT;
            }
            else {
                result = 0x2000 | SAVE_DATA_CORRUPT;
            }
        }

        ccFree(sd);
        if (game) {
            game->gameCntStop = 0;
        }

#ifdef VERSION_PAL
        if (!saveData->voice) {
            volumeClearFlag = 1;
        }
#endif
        break;
    case 11:
        proccess = 1;

        info = saveSys->GetInfo(fileNum);
        if (info->status) {
            if (info->clearFlag < volumeNum || info->clearFlag == saveData->clearFlag) {
                result = 0x8000 | SAVE_CONFIRM_OVERWRITE;
            }
            else {
                switch (volumeNum) {
                case 1:
                    result = 0x1000 | SAVE_WARN_CLEAR_INFECTION;
                    break;
                case 2:
                    result = 0x1000 | SAVE_WARN_CLEAR_MUTATION;
                    break;
                case 3:
                    result = 0x1000 | SAVE_WARN_CLEAR_OUTBREAK;
                    break;
                case 4:
                    result = 0x1000 | SAVE_WARN_CLEAR_QUARANTINE;
                    break;
                }
            }
        }
        else {
            result = 0x8000 | SAVE_CONFIRM_NEW;
        }
        break;
    case 12:
    case 13: {
#if defined(VERSION_US) || defined(VERSION_JP)
        unsigned short sum0;
        unsigned char* sdc;
        int im;
        int i;
#endif
        proccess = 1;

        if (game) {
            game->gameCntStop = 1;
        }

#ifdef VERSION_KR
        if (port == 0) {
            result = 0x10000 | SAVE_WRITING_1;
        }
        else {
            result = 0x10000 | SAVE_WRITING_2;
        }

        sd = static_cast<unsigned char*>(ccMalloc(SAVE_SLOT_BYTES));
        *reinterpret_cast<ccSaveData*>(sd) = *saveData;
        *reinterpret_cast<ccSaveData4*>(sd + sizeof(ccSaveData)) = *saveData4;

        SlotChecksum(sum0, sd, SAVE_SLOT_BYTES);
#elif defined(VERSION_PAL)
        if (port == 0) {
            result = 0x10000 | SAVE_WRITING_1;
        }
        else {
            result = 0x10000 | SAVE_WRITING_2;
        }

        sd = (ccSaveData*)ccMalloc(SAVE_SLOT_BYTES);
        *sd = *saveData;
        *(ccSaveData4*)(sd + 1) = *saveData4;

        SlotChecksum(sum0, sd, SAVE_SLOT_BYTES);
#else
#ifdef VERSION_JP
        result = 0x10000 | SAVE_WRITING_1;
#else
        if (port == 0) {
            result = 0x10000 | SAVE_WRITING_1;
        }
        else {
            result = 0x10000 | SAVE_WRITING_2;
        }
#endif

        sum0 = 0;
        sdc = (unsigned char*)saveData;

        for (i = 0; i < (int)sizeof(ccSaveData); i++) {
            im = sdc[i];
            sum0 += im;
        }
#endif

        info = saveSys->GetInfo(fileNum);
        info->status = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        info->level = saveData->GetSpcParam(0)->base.level;
        strcpy(info->name, saveData->GetSpcParam(0)->base.name);
#else
        info->level = saveData->spcParam[0].base.level;
        strcpy(info->name, saveData->spcParam[0].base.name);
#endif
        info->playtime = saveData->playTime;
        info->clearFlag = saveData->clearFlag;
        info->parodyFlag = saveData->parodyFlag;
        info->sum = sum0;

        info = saveSys->GetInfo(0);
        if (ccMc->SaveSys(port, 0, info, sizeof(infoTemp)) == 6) {
            result = 0x2000 | SAVE_WRITE_FAILED;
        }
        else {
#if defined(VERSION_JP) || defined(VERSION_US)
            sd = saveData;
            if (ccMc->DataWrite(port, 0, fileNum, sd, sizeof(ccSaveData)) == 6) {
                result = 0x2000 | SAVE_WRITE_FAILED;
            }
#else
            if (ccMc->DataWrite(port, 0, fileNum, sd, SAVE_SLOT_BYTES) == 6) {
                result = 0x2000 | SAVE_WRITE_FAILED;
            }
#endif
            else {
                result = 0x1000 | SAVE_WRITE_DONE;
            }
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        ccFree(sd);
#endif
        if (game) {
            game->gameCntStop = 0;
        }
        break;
    }
    case 14:
        proccess = 1;

        if (ccMc->Format(port, 0) == 8) {
            result = 0x2000 | SAVE_FORMAT_FAILED;
        }
        else {
            result = 0x1000 | SAVE_CARD_FORMATTED;
        }
        break;
    case 15: {
#ifndef VERSION_JP
        int mkdirres;
#endif
        proccess = 1;

#ifdef VERSION_JP
        if (ccMc->MakeDir(port, 0) == 9) {
#else
        mkdirres = ccMc->MakeDir(port, 0);
        if (mkdirres == 9 || mkdirres == 6) {
#endif
            result = 0x2000 | SAVE_DIRECTORY_FAILED;
            break;
        }

#if defined(VERSION_JP) || defined(VERSION_US)
        InitInfo();
        info = saveSys->GetInfo(0);
        if (ccMc->SaveSys(port, 0, info, sizeof(infoTemp)) == 5) {
            result = 0x2000 | SAVE_DIRECTORY_FAILED;
        }
        else {
            result = 0x1000 | SAVE_DIRECTORY_CREATED;
        }
#else
        result = 0x1000 | SAVE_DIRECTORY_CREATED;
#endif
        break;
    }
    }
}

void ccSaveSys::NextProccess(int sel)
{
    switch (result & 0xFFF) {
    case SAVE_NO_CARD_1:
    case 0x6:
#ifndef VERSION_JP
    case SAVE_WRONG_CARD:
#endif
    case SAVE_READ_FAILED:
    case SAVE_WRITE_FAILED:
    case SAVE_FORMAT_FAILED:
    case SAVE_DIRECTORY_FAILED:
    case SAVE_LOAD_UNFORMATTED:
    case SAVE_LOAD_MISSING_INFECTION:
    case SAVE_LOAD_MISSING_MUTATION:
    case SAVE_LOAD_MISSING_OUTBREAK:
    case SAVE_LOAD_MISSING_QUARANTINE:
    case SAVE_DATA_CORRUPT:
        result = 0;
        proccess = 1;
        return;
    case SAVE_CARD_FULL:
        result = 0x2000 | SAVE_SPACE_REQUIRED;
        proccess = 1;
        return;
    case SAVE_SPACE_REQUIRED:
        result = 0;
        proccess = 1;
        return;
    case SAVE_UNFORMATTED:
        result = 0x8000 | SAVE_CONFIRM_FORMAT;
        proccess = 1;
        return;
    case SAVE_CONFIRM_FORMAT:
        if (sel == 0) {
            result = 0;
            proccess = 1;
            return;
        }

#ifdef VERSION_JP
        result = 0x10000 | SAVE_FORMATTING_1;
#else
        if (port == 0) {
            result = 0x10000 | SAVE_FORMATTING_1;
        }
        else {
            result = 0x10000 | SAVE_FORMATTING_2;
        }
#endif
        proccess = 0xE;
        return;
    case SAVE_CARD_FORMATTED:
        result = 2;
        proccess = 1;
        return;
    case SAVE_MISSING_INFECTION:
        result = 0x8000 | SAVE_CREATE_INFECTION;
        proccess = 1;
        return;
    case SAVE_MISSING_MUTATION:
        result = 0x8000 | SAVE_CREATE_MUTATION;
        proccess = 1;
        return;
    case SAVE_MISSING_OUTBREAK:
        result = 0x8000 | SAVE_CREATE_OUTBREAK;
        proccess = 1;
        return;
    case SAVE_MISSING_QUARANTINE:
        result = 0x8000 | SAVE_CREATE_QUARANTINE;
        proccess = 1;
        return;
    case SAVE_CREATE_INFECTION:
    case SAVE_CREATE_MUTATION:
    case SAVE_CREATE_OUTBREAK:
    case SAVE_CREATE_QUARANTINE:
        if (sel == 0) {
            result = 0;
            proccess = 1;
            return;
        }

#ifdef VERSION_JP
        result = 0x10000 | SAVE_CREATING_DIRECTORY_1;
#else
        if (port == 0) {
            result = 0x10000 | SAVE_CREATING_DIRECTORY_1;
        }
        else {
            result = 0x10000 | SAVE_CREATING_DIRECTORY_2;
        }
#endif
        proccess = 0xF;
        return;
    case SAVE_DIRECTORY_CREATED:
        result = 2;
        proccess = 1;
        return;
    case SAVE_CONFIRM_NEW:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 0xC;
        return;
    case SAVE_CONFIRM_OVERWRITE:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 0xD;
        return;
    case SAVE_CONFIRM_LOAD:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 8;
        return;
    case SAVE_CONFIRM_IMPORT:
        if (sel == 0) {
            result = 1;
            proccess = 1;
            return;
        }
        result = 4;
        proccess = 9;
        return;
    case SAVE_BOOT_NO_CARD:
    case SAVE_BOOT_CARD_FULL:
#ifdef VERSION_PAL
    case SAVE_BOOT_CARD_FULL_1:
    case SAVE_BOOT_CARD_FULL_2:
#endif
        if (sel == 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
            // FAKEMATCH
            sel = 0;
#endif

            return;
        }
        result = 1;
        proccess = 1;
        return;
    case SAVE_WARN_CLEAR_INFECTION:
        result = 0x8000 | SAVE_OVERWRITE_CLEAR_INFECTION;
        proccess = 1;
        return;
    case SAVE_WARN_CLEAR_MUTATION:
        result = 0x8000 | SAVE_OVERWRITE_CLEAR_MUTATION;
        proccess = 1;
        return;
    case SAVE_WARN_CLEAR_OUTBREAK:
        result = 0x8000 | SAVE_OVERWRITE_CLEAR_OUTBREAK;
        proccess = 1;
        return;
    case SAVE_WARN_CLEAR_QUARANTINE:
        result = 0x8000 | SAVE_OVERWRITE_CLEAR_QUARANTINE;
        proccess = 1;
        return;
    case SAVE_OVERWRITE_CLEAR_INFECTION:
    case SAVE_OVERWRITE_CLEAR_MUTATION:
    case SAVE_OVERWRITE_CLEAR_OUTBREAK:
    case SAVE_OVERWRITE_CLEAR_QUARANTINE:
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

#ifdef VERSION_PAL
    if ((pn & 0xFFF) == SAVE_LOAD_UNFORMATTED) {
        str = saveSysMsgSlot[0][saveSys->port];
    }
    else if ((pn & 0xFFF) == SAVE_CARD_FULL) {
        str = saveSysMsgSlot[1][saveSys->port];
    }
    else {
        str = saveSysMsg[pn & 0xFFF];
    }
#else
    str = saveSysMsg[pn & 0xFFF];
#endif
    return str;
}

ccSaveData::ccSaveData()
{
    char* sdc;
    int i;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    saveData4 = new ccSaveData4;
#endif
    sdc = (char*)this;
    for (i = 0; i < sizeof(ccSaveData); i++) {
        sdc[i] = 0;
    }

#ifdef VERSION_JP
    Init();
#else
    Init(0);
#endif
}

ccSaveData::~ccSaveData()
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    delete saveData4;
    saveData4 = 0;
#endif
}

ccSaveData* saveData;
#if defined(VERSION_KR) || defined(VERSION_PAL)
ccSaveData4* saveData4;
static char ccsNameList[21][32];
static char spcNameList[20][24];
#else
static char ccsNameList[18][32];
static char spcNameList[17][24];
#endif

#ifdef VERSION_JP
void ccSaveData::Init()
#else
void ccSaveData::Init(int flag)
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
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
#else
    for (i = 0; i < 18; i++) {
        il = itemList[i];
        for (j = 0; j < 40; j++) {
            il->id = -1;
            il->category = -1;
            il->num = 0;
            il++;
        }

        sl = skillList[i];
        for (j = 0; j < 20; j++) {
            *sl = -1;
            sl++;
        }
    }
#endif

    partyMemberFlag = 0;

#ifdef VERSION_JP
    partyMemberCall = 0;
#else
    partyMemberCall = 0x3FFFE;
#endif

    partyMemberExp = 0;

    partyMemberSave = 0;

    townMoveFlag = 1;

    lastTown = 0;

#if defined(VERSION_JP) || defined(VERSION_KR)
    assignPADaction = 0x20;
#else
    assignPADaction = 0x40;
#endif
    assignPADpersonal = 0x10;
    assignPADchat = 0x80;

    assignPADoption = 0x800;
    assignPADmap = 0x100;

#if defined(VERSION_JP) || defined(VERSION_KR)
    assignPADok = 0x20;
    assignPADcancel = 0x40;
#else
    assignPADok = 0x40;
    assignPADcancel = 0x20;
#endif

    assignPADcamIn = 8;
    assignPADcamOut = 2;
    assignPADcamReset = 4;
    assignPADcamMode = 1;

#ifdef VERSION_JP
    camType = 0;
    vibration = 1;
#endif

    newGameFlag = 0;

#ifdef VERSION_JP
    screenX = 0;
    screenY = 0;

    mainVol = ccSnd->GetMainVol();
    seVol = SeVolOf(ccSnd);
    bgmVol = BgmVolOf(ccSnd);
    output = ccSnd->GetOutputMode();

    drainDemo = 1;
#else
    if (!flag) {
        camType = 0;
        vibration = 1;
#ifdef VERSION_KR
        voice = 0;
#else
        voice = 1;
#endif

        screenX = 0;
        screenY = 0;

        mainVol = ccSnd->GetMainVol();
        seVol = SeVolOf(ccSnd);
        bgmVol = BgmVolOf(ccSnd);
        output = ccSnd->GetOutputMode();

        drainDemo = 1;
    }
#endif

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

#ifdef VERSION_JP
    dtWallpaper = MAX_WALL_NUM;
#else
    dtWallpaper = ORIGINAL_WALL_1;
#endif
    for (i = 0; i < 3; i++) {
        dtWallpaperList[i] = 0;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    dtBgm = Default_WAVE_NUM;
#else
    dtBgm = MAX_WAVE_NUM;
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    for (i = 0; i < 21; i++) {
        SetTalkNum(i, 0);
    }
#else
    for (i = 0; i < 18; i++) {
        talkNum[i] = 0;
    }
#endif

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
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
#else
    for (i = 0; i < 77; i++) {
        pcTradeCount[i] = -1;
    }
#endif

    for (i = 0; i < 313; i++) {
        enemyKillCount[i] = 0;
        enemyKillArea[i][0] = -1;
        enemyKillArea[i][1] = -1;
        enemyKillArea[i][2] = -1;
        enemyKillArea[i][3] = -1;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    // Retail starts at 0, clearing the int before partyTime
    for (i = 0; i < 20; i++) {
        SetPartyTime(i, 0);
    }
    for (i = 0; i < 20; i++) {
        SetSpcPresent(i, 0);
    }
#else
    for (i = 0; i < 17; i++) {
        partyTime[i] = 0;
    }

    for (i = 0; i < 17; i++) {
        spcPresent[i] = 0;
    }
#endif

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

#ifndef VERSION_JP
    mapMode[0] = 0;
    mapMode[1] = 0;
    mapMode[2] = 0;

    if (!flag) {
        strWinMode = 1;
    }

    cameraMode = 3;
#ifndef VERSION_US
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            pgRaceResultTown[i][j].time = 0;
            pgRaceResultTown[i][j].pgid = 0;
            pgRacePrize[i][j] = 0;
        }
    }
    saveData4->InitItemComplete();
#endif
#endif
}

#ifdef VERSION_JP
void ccSaveData::NewGame()
#else
void ccSaveData::NewGame(int f)
#endif
{
    int i;
    int j;
    ccSpcParamData* s;
    ccSpcParam* d;
    ccCharBaseParam* base;
    char* nl;

#if defined(VERSION_KR) || defined(VERSION_PAL)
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
#else
    for (i = 0; i < 18; i++) {
        s = &charTbl[i];

        d = &spcParam[i];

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

#ifdef VERSION_JP
        if (!i && parodyFlag) {
            switch (volumeNum) {
            default:
                base->level = 20;
                break;
            case 2:
                base->level = 50;
                break;
            case 3:
                base->level = 80;
                break;
            case 4:
                base->level = 99;
                break;
            }
        }
#else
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
#endif
    }
#endif

    ccResetPlayTime();

#ifdef VERSION_JP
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
#else
    SetDefaultWord();
#endif

    InitTradeItem();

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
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
#else
    for (i = 0; i < 18; i++) {
        base = &spcParam[i].base;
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

#ifdef VERSION_US
        spcParam[i].velocity = s->velocity;
#endif
    }

#ifdef VERSION_US
    SetDefaultWord();
#endif
#endif

    setCameraCtrlType(camType);

    ccPad::actuaterSw = vibration;

    ccSys->SetDisplayOffset(screenX, screenY);

    SetSoundEnv();
}

#ifndef VERSION_JP
void ccSaveData::ConvGame()
{
    int i;
    int j;
    ccSpcParamData* s;
    ccSpcParam* d;
    ccItemList* il;
    short* sl;

#ifdef VERSION_US
    for (i = 1; i < 18; i++) {
        if (!(partyMemberFlag & (1 << i))) {
            s = &charTbl[i];
            d = &spcParam[i];

            d->base = s->base;
            d->maxHP = s->maxHP;
            d->maxSP = s->maxSP;
            d->elm = s->elm;
            d->equipment = s->equipment;
            d->velocity = s->velocity;
            d->job = s->job;
            d->friendship = s->friendship;

            il = itemList[i];
            for (j = 0; j < 40; j++) {
                il->id = -1;
                il->category = -1;
                il->num = 0;
                il++;
            }

            sl = skillList[i];
            for (j = 0; j < 20; j++) {
                *sl = -1;
                sl++;
            }
        }
    }
#else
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
#endif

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
#endif

void ccSaveData::InitSpcParam()
{
    int i;
#ifdef VERSION_JP
    ccCharBaseParam* base;
    ccItemList* il;
#else
    int j;
#endif
    ccItemList* il1;
    ccSpcParam* spc;
#ifdef VERSION_JP
    int j;
    for (i = 0; i < 18; i++) {
        spc = ccGetCharParam(i);
        ChangeEquipment(i, ccGetJobWeaponCategory(spc->job), -1);
        ChangeEquipment(i, 6, -1);
        ChangeEquipment(i, 7, -1);
        ChangeEquipment(i, 8, -1);
        ChangeEquipment(i, 9, -1);
    }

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

    for (i = 1; i < 18; i++) {
        il1 = spcDefaultItemList[i];

        for (j = 0; j < 10; j++) {
            if (il1->category >= 0) {
                AddItem(i, il1->category, il1->id, il1->num);
            }
            il1++;
        }
    }

    if (parodyFlag) {
        spcParam[0].base.level = 1;
        switch (volumeNum) {
        default:
            ccSetLevelParam(&spcParam[0], 20);
            break;
        case 2:
            ccSetLevelParam(&spcParam[0], 50);
            break;
        case 3:
            ccSetLevelParam(&spcParam[0], 80);
            break;
        case 4:
            ccSetLevelParam(&spcParam[0], 99);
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
#else
    ccItemList* il;
    if (newGameFlag == 0 || newGameFlag == 2) {
#ifdef VERSION_US
        for (i = 1; i < 18; i++) {
            if (newGameFlag == 0 || !(partyMemberFlag & (1 << i))) {
                ChangeEquipment(i, ccGetJobWeaponCategory(spcParam[i].job), -1);
                ChangeEquipment(i, 6, -1);
                ChangeEquipment(i, 7, -1);
                ChangeEquipment(i, 8, -1);
                ChangeEquipment(i, 9, -1);

                il1 = spcDefaultItemList[i];

                for (j = 0; j < 10; j++) {
                    if (il1->category >= 0) {
                        AddItem(i, il1->category, il1->id, il1->num);
                    }
                    il1++;
                }
            }
        }
#else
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
#endif
    }

    if (newGameFlag == 0) {
#ifdef VERSION_US
        spc = &spcParam[0];
#else
        spc = GetSpcParam(0);
#endif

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
#ifdef VERSION_US
                spcParam[0].base.level = 1;
                ccSetLevelParam(&spcParam[0], 20);
#else
                GetSpcParam(0)->base.level = 1;
                ccSetLevelParam(GetSpcParam(0), 20);
#endif
                break;
            case 2:
#ifdef VERSION_US
                spcParam[0].base.level = 30;
                ccSetLevelParam(&spcParam[0], 50);
#else
                GetSpcParam(0)->base.level = 30;
                ccSetLevelParam(GetSpcParam(0), 50);
#endif
                break;
            case 3:
#ifdef VERSION_US
                spcParam[0].base.level = 50;
                ccSetLevelParam(&spcParam[0], 70);
#else
                GetSpcParam(0)->base.level = 50;
                ccSetLevelParam(GetSpcParam(0), 70);
#endif
                break;
            case 4:
#ifdef VERSION_US
                spcParam[0].base.level = 70;
                ccSetLevelParam(&spcParam[0], 90);
#else
                GetSpcParam(0)->base.level = 70;
                ccSetLevelParam(GetSpcParam(0), 90);
#endif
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
#endif
}

void ccSaveData::SetSpcBaseMsg()
{
    int i;
    ccCharBaseParam* base;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    for (i = 1; i < 21; i++) {
        base = &GetSpcParam(i)->base;
        base->msg = spcMsgTbl[i];
    }
#else
    for (i = 1; i < 18; i++) {
        base = &spcParam[i].base;
        base->msg = spcMsgTbl[i];
    }
#endif
}

void ccSaveData::SetSpcItemTown()
{
    int i;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    for (i = 1; i < 21; i++) {
#else
    for (i = 1; i < 18; i++) {
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
            il0 = GetItemList(i);
#else
            il0 = itemList[i];
#endif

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

#ifndef VERSION_JP
                            if (il->category == 10 && il->id >= 18 && il->id <= 23) {
                                continue;
                            }

                            if (il->category == 13 && il->id == 1) {
                                continue;
                            }
#endif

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
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        il = saveData->GetItemList(i) + vpn;
#else
                        il = (ccItemList*)saveData->itemList[i] + vpn;
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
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
            il = saveData4->GetNpcTradeList(i - 48);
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
#else
    for (int i = 1; i < 18; i++) {
        ccItemList* il;
        ccTradeList* tl;
        int j;
        il = spcTradeList[i - 1];
        tl = spcDefTradeList[i - 1];
        for (j = 0; j < 16; j++) {
            *il = tl->lst;
            tl++;
            il++;
        }
    }

    for (int i = 0; i < 48; i++) {
        ccItemList* il;
        ccTradeList* tl;
        int j;
        il = npcTradeList[i];
        tl = npcDefTradeList[i];
        for (j = 0; j < 16; j++) {
            *il = tl->lst;
            tl++;
            il++;
        }
    }
#endif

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
#if defined(VERSION_US) || defined(VERSION_JP)
    for (int i = 1; i < 18; i++) {
        ccItemList* il;
        ccTradeList* tl;
        int j;
        il = spcTradeList[i - 1];
#else
    ccItemList* il;
    ccTradeList* tl;
    ccItemList* ilt;

    for (int i = 1; i < 21; i++) {
        int j;
        il = GetSpcTradeList(i - 1);
#endif
        tl = spcDefTradeList[i - 1];
        for (j = 0; j < 16; j++) {
            if (tl->sw) {
                *il = tl->lst;
            }
            tl++;
            il++;
        }
    }

#if defined(VERSION_US) || defined(VERSION_JP)
    for (int i = 0; i < 48; i++) {
        ccItemList* il;
        ccTradeList* tl;
        int j;
        il = npcTradeList[i];
        tl = npcDefTradeList[i];
#else
    for (int i = 0; i < 54; i++) {
        int j;
        if (i >= 48) {
            il = saveData4->GetNpcTradeList(i - 48);
            tl = npcDefTradeList[i];
        }
        else {
            il = npcTradeList[i];
            tl = npcDefTradeList[i];
        }

        ilt = il;
#endif
#ifdef VERSION_JP
        for (j = 0; j < 16; j++) {
#else
        for (j = 0; j < 15; j++) {
#endif
            if (tl->sw) {
                *il = tl->lst;
            }
            tl++;
            il++;
        }
#ifndef VERSION_JP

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
#ifdef VERSION_US
                    ccItemList* ilt;
#endif
                    int j;
                    im = 0;
#ifdef VERSION_US
                    ilt = npcTradeList[i];
#endif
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
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccSpcParam* d = GetSpcParam(id);
#else
    ccSpcParam* d = &spcParam[id];
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccSpcParam* d = GetSpcParam(id);
    ccEquipment* eq = &d->equipment;
    ccChangeEquipment(eq, GetSkillList(id), type, e, d);
#else
    ccSpcParam* d = &spcParam[id];
    ccEquipment* eq = &d->equipment;
    ccChangeEquipment(eq, skillList[id], type, e, d);
#endif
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

#ifndef VERSION_JP
    if (eq->head == 68 && eq->body == 67 && eq->arm == 66 && eq->leg == 67 && eq->weapon == 8) {
        ccAddSkill(sl, 289);
    }
    else {
        ccDelSkill(sl, 289);
    }
#endif
}

void ccSaveData::AddSkill(int pid, int n)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccAddSkill(GetSkillList(pid), n);
#else
    ccAddSkill(skillList[pid], n);
#endif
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
#ifdef VERSION_JP
    { 10, 23 },
    { 13, 3 },
    { 11, 72 },
    { 12, 30 },
    { 14, 22 },
    { 0, 76 },
    { 1, 69 },
    { 2, 90 },
    { 3, 68 },
    { 4, 67 },
    { 5, 68 },
    { 6, 68 },
    { 7, 67 },
    { 8, 66 },
    { 9, 67 },
#elif defined(VERSION_US)
    { 10, 24 }, { 13, 3 }, { 11, 72 }, { 12, 34 }, { 14, 22 }, { 0, 82 }, { 1, 77 }, { 2, 97 },
    { 3, 75 },  { 4, 74 }, { 5, 76 },  { 6, 69 },  { 7, 68 },  { 8, 67 }, { 9, 68 },
#else
    { 10, 24 }, { 13, 3 }, { 11, 72 }, { 12, 34 }, { 14, 22 }, { 0, 83 }, { 1, 77 }, { 2, 97 },
    { 3, 76 },  { 4, 74 }, { 5, 77 },  { 6, 69 },  { 7, 68 },  { 8, 67 }, { 9, 68 },
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
        il0 = GetItemList(pid);
#else
        il0 = itemList[pid];
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
        il0 = GetItemList(pid);
#else
        il0 = itemList[pid];
#endif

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
#if defined(VERSION_KR) || defined(VERSION_PAL)
        il = GetItemList(pid);
#else
        il = itemList[pid];
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    il = GetItemList(pid);
#else
    il = itemList[pid];
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
        il = GetItemList(pid);
#else
        il = itemList[pid];
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    d = GetSpcParam(sid);
#else
    d = &spcParam[sid];
#endif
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    il = &GetSpcTradeList(pid)[n];
#else
    il = &spcTradeList[pid][n];
#endif
    il->category = -1;
    il->id = -1;
    il->num = 0;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
void ccSaveData::DelNpcTradeList(int id, int n)
{
    ccItemList* il;

    il = &GetNpcTradeList(id)[n];
    il->category = -1;
    il->id = -1;
    il->num = 0;
}
#else
void ccSaveData::DelNpcTradeList(int pid, int n)
{
    ccItemList* il;

    il = &npcTradeList[pid][n];
    il->category = -1;
    il->id = -1;
    il->num = 0;
}
#endif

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
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (id >= 18) {
            ret = saveData4->pcTradeCount[id - 18];
        }
        else {
            ret = pcTradeCount[id - 1];
        }
#else
        ret = pcTradeCount[id - 1];
#endif
    }
    else if (charType & 0x18) {
        if (id >= 30 && id < 66) {
            ret = pcTradeCount[id - 13];
        }
        else if (id >= 66 && id < 80) {
            ret = pcTradeCount[id - 13];
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        else if (id == 181) {
            ret = saveData4->pcTradeCount[3];
        }
        else if (id == 180) {
            ret = saveData4->pcTradeCount[4];
        }
        else if (id == 182) {
            ret = saveData4->pcTradeCount[5];
        }
        else if (id == 183) {
            ret = saveData4->pcTradeCount[6];
        }
        else if (id == 121) {
            ret = saveData4->pcTradeCount[7];
        }
        else if (id == 120) {
            ret = saveData4->pcTradeCount[8];
        }
#endif
    }
    return ret;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
void ccSaveData::SetTradeCount(int charType, int id, int n)
{
    if (charType & 4) {
        if (id >= 18) {
            saveData4->pcTradeCount[id - 18] = n;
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
            saveData4->pcTradeCount[3] = n;
        }
        else if (id == 180) {
            saveData4->pcTradeCount[4] = n;
        }
        else if (id == 182) {
            saveData4->pcTradeCount[5] = n;
        }
        else if (id == 183) {
            saveData4->pcTradeCount[6] = n;
        }
        else if (id == 121) {
            saveData4->pcTradeCount[7] = n;
        }
        else if (id == 120) {
            saveData4->pcTradeCount[8] = n;
        }
    }
}
#endif

void ccSaveData::AddTradeCount(int charType, int id)
{
    int idn;

#if defined(VERSION_US) || defined(VERSION_JP)
    idn = 0;
#endif
    if (charType & 4) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (id >= 18) {
            saveData4->AddTradeCount(id - 18);
        }
        else {
            pcTradeCount[id - 1]++;
            if (pcTradeCount[id - 1] > 99) {
                pcTradeCount[id - 1] = 99;
            }
        }
#else
        idn = id - 1;
#endif
    }
    else if (charType & 0x18) {
        if (id >= 30 && id < 66) {
            idn = id - 13;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            pcTradeCount[idn]++;
            if (pcTradeCount[idn] > 99) {
                pcTradeCount[idn] = 99;
            }
#endif
        }
        else if (id >= 66 && id < 80) {
            idn = id - 13;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            pcTradeCount[idn]++;
            if (pcTradeCount[idn] > 99) {
                pcTradeCount[idn] = 99;
            }
#endif
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        else if (id == 181) {
            saveData4->AddTradeCount(3);
        }
        else if (id == 180) {
            saveData4->AddTradeCount(4);
        }
        else if (id == 182) {
            saveData4->AddTradeCount(5);
        }
        else if (id == 183) {
            saveData4->AddTradeCount(6);
        }
        else if (id == 121) {
            saveData4->AddTradeCount(7);
        }
        else if (id == 120) {
            saveData4->AddTradeCount(8);
        }
#endif
    }

#if defined(VERSION_US) || defined(VERSION_JP)
    pcTradeCount[idn]++;
    if (pcTradeCount[idn] > 99) {
        pcTradeCount[idn] = 99;
    }
#endif
}

void ccSaveData::AddLvErosion(int n, float f)
{
#ifdef VERSION_JP
    int erosionTbl[16] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20 };
#else
    int erosionTbl[16] = { 7, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 20 };
#endif

    if (n < -5) {
        n = -5;
    }
    else if (n > 10) {
        n = 10;
    }

    n = erosionTbl[static_cast<int>(n + 5)];
    f *= n;
    erosion += static_cast<short>(static_cast<int>(f));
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

#if defined(VERSION_JP) || defined(VERSION_KR)
        m = sjis2dec(strt + 6);

        s = sjis2dec(strt + 12);
#else
        m = sjis2dec(strt + 3);

        s = sjis2dec(strt + 6);
#endif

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
// Ranks 1 to 3 update the records. A tie or less than 30 ticks behind third returns 4.
int ccSaveData::SetPgRaceResult(int tn, short time, short pgid)
{
    int ret;
    int rtime;
    int drn;
    pgRaceResult* pgr;
    pgRaceResultTbl* pgrt;
    int i;
    int j;

    ret = 0;
    rtime = 0;
    drn = 0;
    pgr = pgRaceResultTown[tn - 1];
    pgrt = ccGetPgRaceResultTbl(tn);
    for (i = 0; i < 3; i++) {
        if (pgr[i].time == 0) {
            rtime = pgrt[drn].time;
            drn++;
        }
        else {
            rtime = pgr[i].time;
        }

        if (time < rtime) {
            for (j = 2; j > i; j--) {
                pgr[j] = pgr[j - 1];
            }

            pgr[i].time = time;
            pgr[i].pgid = pgid;
            ret = i + 1;
            break;
        }
    }

    if (!ret && time - 30 < rtime) {
        ret = 4;
    }

    return ret;
}

ccItemList* ccSaveData::GetItemList(int id)
{
    ccItemList* il;
    if (id >= 18) {
        il = saveData4->GetItemList(id - 18);
    }
    else {
        il = itemList[id];
    }
    return il;
}

ccItemList* ccSaveData::GetSpcTradeList(int id)
{
    ccItemList* il;
    if (id + 1 >= 18) {
        il = saveData4->GetSpcTradeList(id - 17);
    }
    else {
        il = spcTradeList[id];
    }
    return il;
}

int ccSaveData::GetNpcTradeListIndex(int id)
{
    if (id >= 145 && id < 154) {
        id -= 109;
    }
    else if (id == 181) {
        id = 48;
    }
    else if (id == 180) {
        id = 49;
    }
    else if (id == 182) {
        id = 50;
    }
    else if (id == 183) {
        id = 51;
    }
    else if (id == 121) {
        id = 52;
    }
    else if (id == 120) {
        id = 53;
    }
    else {
        id -= 30;
    }

    return id;
}

ccItemList* ccSaveData::GetNpcTradeList(int id)
{
    ccItemList* il;
    id = GetNpcTradeListIndex(id);
    if (id >= 48) {
        il = saveData4->GetNpcTradeList(id - 48);
    }
    else {
        il = npcTradeList[id];
    }
    return il;
}

short* ccSaveData::GetSkillList(int id)
{
    short* sl;
    if (id >= 18) {
        sl = saveData4->GetSkillList(id - 18);
    }
    else {
        sl = skillList[id];
    }
    return sl;
}

static inline int GetTalkNumEx(ccSaveData4* ex, int n)
{
    return ex->talkNum[n];
}

int ccSaveData::CheckTalkNum(int id)
{
    int tn;
    if (id >= 18) {
        tn = GetTalkNumEx(saveData4, id - 18);
    }
    else {
        tn = talkNum[id];
    }
    return tn;
}

void ccSaveData::SetTalkNum(int id, int n)
{
    if (id >= 18) {
        saveData4->talkNum[id - 18] = n;
    }
    else {
        talkNum[id] = n;
    }
}

static inline int GetPartyTimeEx(ccSaveData4* ex, int n)
{
    return ex->partyTime[n];
}

int ccSaveData::CheckPartyTime(int id)
{
    int pt;
    if (id >= 18) {
        pt = GetPartyTimeEx(saveData4, id - 18);
    }
    else {
        pt = partyTime[id - 1];
    }
    return pt;
}

void ccSaveData::SetPartyTime(int id, int n)
{
    if (id >= 18) {
        saveData4->partyTime[id - 18] = n;
    }
    else {
        partyTime[id - 1] = n;
    }
}

// Frames, up to 999:59:59
inline void ccSaveData4::UpdatePartyTime(int n)
{
    partyTime[n] += ccSys->GetFrameRate();
    if (partyTime[n] > 215999940) {
        partyTime[n] = 215999940;
    }
}

void ccSaveData::AddPartyTime(int id)
{
    if (id >= 18) {
        saveData4->UpdatePartyTime(id - 18);
    }
    else {
        partyTime[id - 1] += ccSys->GetFrameRate();
        if (partyTime[id - 1] > 215999940) {
            partyTime[id - 1] = 215999940;
        }
    }
}

static inline int GetSpcPresentEx(ccSaveData4* ex, int n)
{
    return ex->spcPresent[n];
}

int ccSaveData::CheckSpcPresent(int id)
{
    int pt;
    if (id >= 18) {
        pt = GetSpcPresentEx(saveData4, id - 18);
    }
    else {
        pt = spcPresent[id - 1];
    }
    return pt;
}

void ccSaveData::SetSpcPresent(int id, int n)
{
    if (id >= 18) {
        saveData4->spcPresent[id - 18] = n;
    }
    else {
        spcPresent[id - 1] = n;
    }
}

void ccSaveData::AddSpcPresent(int id, int n)
{
    if (id >= 18) {
        saveData4->AddSpcPresent(id - 18, n);
    }
    else {
        spcPresent[id - 1] += n;
        if (spcPresent[id - 1] > 9999999) {
            spcPresent[id - 1] = 9999999;
        }
    }
}

ccSpcParam* ccSaveData::GetSpcParam(int id)
{
    ccSpcParam* spc;
    if (id >= 18) {
        spc = saveData4->GetSpcParam(id - 18);
    }
    else {
        spc = &spcParam[id];
    }
    return spc;
}

ccSaveData4::ccSaveData4()
{
    char* sdc;
    int i;

    sdc = (char*)this;
    for (i = 0; i < sizeof(ccSaveData4); i++) {
        sdc[i] = 0;
    }
}

int ccSaveData4::GetItemCompleteIndex(int category)
{
    int cn;

    cn = -1;
    switch (category) {
    case 0:
        cn = 0;
        break;
    case 1:
        cn = 1;
        break;
    case 2:
        cn = 2;
        break;
    case 3:
        cn = 3;
        break;
    case 4:
        cn = 4;
        break;
    case 5:
        cn = 5;
        break;
    case 6:
        cn = 6;
        break;
    case 7:
        cn = 7;
        break;
    case 8:
        cn = 8;
        break;
    case 9:
        cn = 9;
        break;
    case 11:
        cn = 10;
        break;
    case 14:
        cn = 12;
        break;
    case -2:
        cn = 13;
        break;
    case -3:
        cn = 14;
        break;
    case -4:
        cn = 15;
        break;
    }

    return cn;
}

void ccSaveData4::InitItemComplete()
{
    int i;
    int j;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            itemComplete[i][j] = 0;
        }
    }
}

void ccSaveData4::SetItemComplete(int ca, int id)
{
    int cn;

    cn = GetItemCompleteIndex(ca);
    if (cn >= 0) {
        itemComplete[cn][id / 32] |= 1 << (id % 32);
    }
}

int ccSaveData4::CheckItemComplete(int ca, int id)
{
    int ret;
    int cn;

    ret = 0;
    cn = GetItemCompleteIndex(ca);
    if (cn >= 0) {
        ret = itemComplete[cn][id / 32] & (1 << (id % 32));
    }

    return ret;
}
#endif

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
#ifdef VERSION_JP
        ipn = 66;
#else
        ipn = 67;
#endif
        break;
    case 'B':
        hi = 9;

        ep = ccGetEquipParam(9 << 16);
#ifdef VERSION_JP
        ipn = 67;
#else
        ipn = 68;
#endif
        break;
    case 'H':
        hi = 6;

        ep = ccGetEquipParam(6 << 16);
#ifdef VERSION_JP
        ipn = 68;
#else
        ipn = 69;
#endif
        break;
    case 'A':
        hi = 7;

        ep = ccGetEquipParam(7 << 16);
#ifdef VERSION_JP
        ipn = 67;
#else
        ipn = 68;
#endif
        break;
    case '1':
        hi = 0;

        ep = ccGetEquipParam(0 << 16);
#ifdef VERSION_JP
        ipn = 76;
#elif defined(VERSION_US)
        ipn = 82;
#else
        ipn = 83;
#endif
        break;
    case '2':
        hi = 1;

        ep = ccGetEquipParam(1 << 16);
#ifdef VERSION_JP
        ipn = 69;
#else
        ipn = 77;
#endif
        break;
    case '3':
        hi = 2;

        ep = ccGetEquipParam(2 << 16);
#ifdef VERSION_JP
        ipn = 90;
#else
        ipn = 97;
#endif
        break;
    case '4':
        hi = 3;

        ep = ccGetEquipParam(3 << 16);
#ifdef VERSION_JP
        ipn = 68;
#elif defined(VERSION_US)
        ipn = 75;
#else
        ipn = 76;
#endif
        break;
    case '5':
        hi = 4;

        ep = ccGetEquipParam(4 << 16);
#ifdef VERSION_JP
        ipn = 67;
#else
        ipn = 74;
#endif
        break;
    case '6':
        hi = 5;

        ep = ccGetEquipParam(5 << 16);
#ifdef VERSION_JP
        ipn = 68;
#elif defined(VERSION_US)
        ipn = 76;
#else
        ipn = 77;
#endif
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
