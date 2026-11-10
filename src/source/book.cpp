#include "include_asm.h"
#include "source/book.h"
#include "source/enetable.h"
#include "source/menu.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"
#include "string.h"

extern char* hiddenName;
extern ccSprite* menuWin; // source/menuwin.cpp


int book01CountLimit[6] = { 50, 150000, 100, 300000, 150, 450000 };
int book02CountLimit[9] = { 400, 10, 15, 800, 20, 35, 1200, 30, 55 };
int book03CountLimit[6] = { 20, 10, 30, 25, 50, 35 };
int book04CountLimit[3] = { 80, 160, 240 };
int book05CountLimit[3] = { 50000, 120000, 200000 };
int book06CountLimit[9] = { 300, 200, 15, 700, 600, 35, 1100, 1000, 55 };
int book07CountLimit[9] = { 10, 10, 30, 25, 25, 70, 40, 40, 100 };
int book08CountLimit[3] = { 50, 110, 170 };
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", bookServer);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", countStopMsg);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookCounterStopHelpMsg);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp11);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp21);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp22);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp61);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp62);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp71);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp72);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp81);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp82);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg11);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg21);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg22);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg31);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg30_comp);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg31_comp);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg4);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg40_comp);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg5);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg61);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg62);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg7);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg71);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg72);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg81);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookItemMsg81_comp);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", bookItemList);
// Three layout values per book type.
int BookOfs[24] = {
    80, 18, 4,
    80, 21, 5,
    40, 19, 12,
    40, 19, 13,
    40, 19, 13,
    80, 23, 5,
    80, 18, 7,
    80, 12, 4,
};
BOOKITEM Book10Item[22] = {
    { 10, 1, 0 },
    { 20, 1, 1 },
    { 30, 1, 2 },
    { 40, 1, 3 },
    { 50, 1, 4 },
    { 60, 1, 5 },
    { 70, 1, 6 },
    { 80, 1, 7 },
    { 90, 1, 8 },
    { 100, 1, 8 },
    { 110, 1, 8 },
    { 120, 1, 8 },
    { 130, 1, 8 },
    { 140, 1, 8 },
    { 150, 1, 8 },
    { 160, 1, 8 },
    { 170, 1, 8 },
    { 180, 1, 8 },
    { 190, 1, 8 },
    { 200, 1, 8 },
    { 210, 1, 8 },
    { -1, -1, -1 },
};
BOOKITEM Book11Item[12] = {
    { 50000, 1, 0 },
    { 100000, 1, 0 },
    { 150000, 1, 0 },
    { 200000, 1, 0 },
    { 250000, 1, 0 },
    { 300000, 1, 0 },
    { 350000, 1, 0 },
    { 400000, 1, 0 },
    { 450000, 1, 0 },
    { 500000, 1, 0 },
    { 600000, 1, 0 },
    { -1, -1, -1 },
};
BOOKITEM Book20Item[21] = {
    { 50, 1, 0 },
    { 100, 1, 0 },
    { 150, 1, 0 },
    { 200, 1, 0 },
    { 300, 1, 0 },
    { 400, 1, 0 },
    { 450, 1, 0 },
    { 500, 1, 0 },
    { 550, 1, 0 },
    { 600, 1, 0 },
    { 700, 1, 0 },
    { 800, 1, 0 },
    { 900, 1, 0 },
    { 1000, 1, 0 },
    { 1100, 1, 0 },
    { 1200, 1, 0 },
    { 1400, 1, 0 },
    { 1500, 1, 0 },
    { 1600, 1, 0 },
    { 1700, 1, 0 },
    { -1, -1, -1 },
};
BOOKITEM Book21Item[9] = {
    { 5, 1, 0 },
    { 10, 1, 0 },
    { 15, 1, 0 },
    { 20, 1, 0 },
    { 25, 1, 0 },
    { 30, 1, 0 },
    { 35, 1, 0 },
    { 40, 1, 0 },
    { -1, -1, -1 },
};
BOOKITEM Book22Item[9] = {
    { 10, 1, 0 },
    { 15, 1, 0 },
    { 25, 1, 0 },
    { 35, 1, 0 },
    { 45, 1, 0 },
    { 55, 1, 0 },
    { 65, 1, 0 },
    { 75, 1, 0 },
    { -1, -1, -1 },
};
BOOKITEM Book30Item[7] = {
    { 20, 0, 786433 },
    { 30, 0, 786434 },
    { 40, 0, 786435 },
    { 50, 0, 786436 },
    { 60, 0, 786437 },
    { 999999999, 0, 786456 },
    { -1, -1, -1 },
};
BOOKITEM Book32Item[2] = {
    { 999999999, 0, 786456 },
    { -1, -1, -1 },
};
BOOKITEM Book31Item[12] = {
    { 5, 0, 786444 },
    { 10, 0, 786445 },
    { 15, 0, 786446 },
    { 20, 0, 786447 },
    { 25, 0, 786448 },
    { 30, 0, 786449 },
    { 35, 0, 786444 },
    { 40, 0, 786445 },
    { 45, 0, 786446 },
    { 50, 0, 786447 },
    { 999999999, 0, 786457 },
    { -1, -1, -1 },
};
BOOKITEM Book33Item[2] = {
    { 999999999, 0, 786457 },
    { -1, -1, -1 },
};
BOOKITEM Book40Item[8] = {
    { 40, 0, 786438 },
    { 80, 0, 786439 },
    { 120, 0, 786440 },
    { 160, 0, 786441 },
    { 200, 0, 786442 },
    { 240, 0, 786443 },
    { 280, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book41Item[2] = {
    { 999999999, 0, 786461 },
    { -1, -1, -1 },
};
BOOKITEM Book50Item[10] = {
    { 20000, 0, 786438 },
    { 50000, 0, 786439 },
    { 80000, 0, 786440 },
    { 120000, 0, 786441 },
    { 150000, 0, 786442 },
    { 200000, 0, 786443 },
    { 250000, 0, 786460 },
    { 300000, 0, 786460 },
    { 350000, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book60Item[16] = {
    { 50, 0, 786438 },
    { 150, 0, 786439 },
    { 300, 0, 786440 },
    { 400, 0, 786441 },
    { 500, 0, 786442 },
    { 600, 0, 786443 },
    { 700, 0, 786460 },
    { 800, 0, 786460 },
    { 900, 0, 786460 },
    { 1000, 0, 786460 },
    { 1100, 0, 786460 },
    { 1200, 0, 786460 },
    { 1300, 0, 786460 },
    { 1400, 0, 786460 },
    { 1500, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book61Item[16] = {
    { 50, 0, 786438 },
    { 100, 0, 786439 },
    { 200, 0, 786440 },
    { 300, 0, 786441 },
    { 400, 0, 786442 },
    { 500, 0, 786443 },
    { 600, 0, 786460 },
    { 700, 0, 786460 },
    { 800, 0, 786460 },
    { 900, 0, 786460 },
    { 1000, 0, 786460 },
    { 1100, 0, 786460 },
    { 1200, 0, 786460 },
    { 1300, 0, 786460 },
    { 1400, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book62Item[10] = {
    { 5, 0, 786438 },
    { 15, 0, 786439 },
    { 25, 0, 786440 },
    { 35, 0, 786441 },
    { 45, 0, 786442 },
    { 55, 0, 786443 },
    { 65, 0, 786460 },
    { 75, 0, 786460 },
    { 85, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book70Item[11] = {
    { 5, 0, 786438 },
    { 10, 0, 786439 },
    { 15, 0, 786440 },
    { 20, 0, 786441 },
    { 25, 0, 786442 },
    { 30, 0, 786443 },
    { 40, 0, 786460 },
    { 45, 0, 786460 },
    { 50, 0, 786460 },
    { 55, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book71Item[11] = {
    { 5, 0, 786438 },
    { 10, 0, 786439 },
    { 15, 0, 786440 },
    { 20, 0, 786441 },
    { 25, 0, 786442 },
    { 30, 0, 786443 },
    { 40, 0, 786460 },
    { 45, 0, 786460 },
    { 50, 0, 786460 },
    { 55, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book72Item[16] = {
    { 5, 0, 786438 },
    { 10, 0, 786439 },
    { 20, 0, 786440 },
    { 30, 0, 786441 },
    { 40, 0, 786442 },
    { 50, 0, 786443 },
    { 60, 0, 786460 },
    { 70, 0, 786460 },
    { 80, 0, 786460 },
    { 90, 0, 786460 },
    { 100, 0, 786460 },
    { 110, 0, 786460 },
    { 120, 0, 786460 },
    { 130, 0, 786460 },
    { 140, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book80Item[2] = {
    { 999999999, 0, 786456 },
    { -1, -1, -1 },
};
BOOKITEM Book81Item[11] = {
    { 50, 0, 786438 },
    { 70, 0, 786439 },
    { 90, 0, 786440 },
    { 110, 0, 786441 },
    { 130, 0, 786442 },
    { 150, 0, 786443 },
    { 170, 0, 786460 },
    { 190, 0, 786460 },
    { 210, 0, 786460 },
    { 230, 0, 786460 },
    { -1, -1, -1 },
};
BOOKITEM Book82Item[2] = {
    { 999999999, 0, 786438 },
    { -1, -1, -1 },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", BookHelp40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5345);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", SetCharInfo__FP8CHARINFO);
static void SetCharInfo(CHARINFO* charinfo);
// Writes num as four digits, blanking leading zeros.
static void itoa(char* s0, int num)
{
    int flag;
    int i;

    flag = 0;
    i = 0;
    s0[i] = num / 1000 + '0';
    if (s0[i] != '0') {
        flag = 1;
        i++;
    }
    else {
        s0[i] = ' ';
        i++;
    }
    s0[i] = num % 1000 / 100 + '0';
    if (flag == 1) {
        i++;
    }
    else if (s0[i] != '0') {
        flag = 1;
        i++;
    }
    else {
        s0[i] = ' ';
        i++;
    }
    s0[i] = num % 1000 % 100 / 10 + '0';
    if (flag == 1) {
        i++;
    }
    else if (s0[i] != '0') {
        flag = 1;
        i++;
    }
    else {
        s0[i] = ' ';
        i++;
    }
    s0[i] = num % 1000 % 100 % 10 + '0';
    i++;
    s0[i] = 0;
}
// Writes num with up to four digits, dropping leading zeros.
static void itoa_ns(char* s0, int num)
{
    int flag;
    int i;

    flag = 0;
    i = 0;
    s0[i] = num / 1000 + '0';
    if (s0[i] != '0') {
        flag = 1;
        i++;
    }
    s0[i] = num % 1000 / 100 + '0';
    if (flag == 1) {
        i++;
    }
    else if (s0[i] != '0') {
        flag = 1;
        i++;
    }
    s0[i] = num % 1000 % 100 / 10 + '0';
    if (flag == 1) {
        i++;
    }
    else if (s0[i] != '0') {
        flag = 1;
        i++;
    }
    s0[i] = num % 1000 % 100 % 10 + '0';
    i++;
    s0[i] = 0;
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit992_6A4038);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit993_6A4050);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit994_6A4070);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit995_6A4078);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit996_6A4080);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit997_6A4090);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit998_6A40B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit999_6A40D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1000_6A40F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1001_6A4100);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1002_6A4110);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1003_6A4128);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1004_6A4130);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1005_6A4148);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1006_6A4158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1007_6A4160);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1008_6A4170);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1009_6A4178);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1010_6A4190);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1011_6A41B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1012_6A41C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1013_6A41D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1014_6A41E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1015_6A41F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1016_6A4210);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1017_6A4230);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1018_6A4240);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1019_6A4248);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1020_6A4250);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1021_6A4258);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1022_6A4260);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1023_6A4268);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1024_6A4270);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1025_6A4278);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1026_6A4280);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1027_6A4290);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1028_6A42B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1029_6A42E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1030_6A4310);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1031_6A4328);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1032_6A4330);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1033_6A4338);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1034_6A4340);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1035_6A4348);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1036_6A4350);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1037_6A4360);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1038_6A4380);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1039_6A43A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1040_6A43B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1041_6A43C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1042_6A43D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1043_6A43E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1044_6A43E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1045_6A4400);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1046_6A4420);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1047_6A4440);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1048_6A4460);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1049_6A4470);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1050_6A4490);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1051_6A44B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1052_6A44D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1053_6A44F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1054_6A4508);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1055_6A4510);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1056_6A4520);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1057_6A4530);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1058_6A4548);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1059_6A4550);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1060_6A4560);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1061_6A4580);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1062_6A4598);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1063_6A45A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1064_6A45B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1065_6A45C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1066_6A45D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1067_6A45E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1068_6A45F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1069_6A4610);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1070_6A4630);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1071_6A4640);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1072_6A4660);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1073_6A4670);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1074_6A4678);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1075_6A4690);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1076_6A46B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1077_6A46D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1078_6A46F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1079_6A4710);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1080_6A4730);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1081_6A4750);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1082_6A4770);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1083_6A4790);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1084_6A47B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1085_6A47E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1086_6A4800);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1087_6A4820);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1088_6A4840);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1089_6A4860);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1090_6A4870);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1091_6A48A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1092_6A48C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1093_6A48F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1094_6A4910);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1095_6A4930);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1096_6A4950);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1097_6A4970);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1098_6A4990);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1099_6A49A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1100_6A49B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1101_6A49D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1102_6A4A00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1103_6A4A20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1104_6A4A40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1105_6A4A60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1106_6A4A90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1107_6A4AB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1108_6A4AD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1109_6A4B00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1110_6A4B30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1111_6A4B50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1112_6A4B70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1113_6A4B90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1114_6A4BA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1115_6A4BD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1116_6A4BF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1117_6A4C10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1118_6A4C30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1119_6A4C50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1120_6A4C80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1121_6A4CA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1122_6A4CC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1123_6A4CE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1124_6A4D10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1125_6A4D30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1126_6A4D40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1127_6A4D60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1128_6A4D88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1587_6A4D98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit1592_6A4DA8);
// Clamps val to the current volume's count limit for this book and flags the overflow.
int BOOK::CheckBookLimit(int idx, int val)
{
    int vol;

    countOver = 0;
    vol = volumeNum;
    if (!vol) {
        vol = 1;
    }
    vol--;
    if (vol != 4) {
        switch (type) {
        case 0:
            if (book01CountLimit[vol * 2 + idx] < val) {
                countOver = 1;
                return book01CountLimit[vol * 2 + idx];
            }
            break;
        case 1:
            if (book02CountLimit[vol * 3 + idx] < val) {
                countOver = 1;
                return book02CountLimit[vol * 3 + idx];
            }
            break;
        case 2:
            if (book03CountLimit[vol * 2 + idx] < val) {
                countOver = 1;
                return book03CountLimit[vol * 2 + idx];
            }
            break;
        case 3:
            if (book04CountLimit[vol + idx] < val) {
                countOver = 1;
                return book04CountLimit[vol + idx];
            }
            break;
        case 4:
            if (book05CountLimit[vol + idx] < val) {
                countOver = 1;
                return book05CountLimit[vol + idx];
            }
            break;
        case 5:
            if (book06CountLimit[vol * 3 + idx] < val) {
                countOver = 1;
                return book06CountLimit[vol * 3 + idx];
            }
            break;
        case 6:
            if (book07CountLimit[vol * 3 + idx] < val) {
                countOver = 1;
                return book07CountLimit[vol * 3 + idx];
            }
            break;
        case 7:
            if (book08CountLimit[vol + idx] < val) {
                countOver = 1;
                return book08CountLimit[vol + idx];
            }
            break;
        }
    }
    return val;
}
// Inferred inline API; the name is ours.
static inline void SetLayer(ccSprite* s, ccLayer* l)
{
    s->layer = l;
}

// Inferred inline API; the name is ours.
static inline void OnCtrl(ccSprite* s, int f)
{
    s->ctrl |= f;
}

// Inferred inline counterpart of SetCharInfo; the name is ours.
static inline void SetEnemyInfo(ENEMYINFO* enemyinfo)
{
    int i;
    ENEMYINFO* info;

    info = enemyinfo;
    for (i = 0; i < 303; i++) {
        strcpy(info->name, enemyTbl[i].param.base.name);
        info->killCnt = saveData->enemyKillCount[i];
        if (!info->killCnt) {
            strcpy(info->name, hiddenName);
        }
        info++;
    }
}

BOOK::BOOK(int t)
{
    int i;

    type = t;
    exit = 0;
    msgDispFlag = 0;
    sel = 0;
    scrollTop = 0;
    isSubWinOpen = 0;
    wait = 15;
    helpDisp = 1;
    keyWait = 0;
    cancelFlag = 0;
    bg = new ccMask(10, 10);
    SetLayer(bg, ccMenu->menuLayer);
    bg->SetTex("str8800e", "TEX_x800bac1", 1);
    win = new ccMenuWindow();
    win->SetPrim(0x100, 0);
    SetLayer(win, ccMenu->menuLayer);
    win->SetType(1);
    buttonLayer = new ccLayer(0xF3, 0);
    {
        ccLayer* layer = buttonLayer;
        float x = 0.0f;
        float width = 512.0f;
        float centerX = 256.0f;
        float scaleY = 0.85714287f;
        float y = x;

        layer->SetFrame(x, y, width, 384.0f, centerX, 192.0f, 1.0f, scaleY);
    }
    button = new ccMenuWindow();
    button->SetPrim(0x100, 0);
    SetLayer(button, buttonLayer);
    button->SetType(1);
    title = ccInitKanji(32, 2);
    OnCtrl(title, 0x10);
    SetLayer(title, ccMenu->menuLayer);
    for (i = 0; i < 140; i++) {
        msg[i] = ccInitKanji(16, 0);
        OnCtrl(msg[i], 0x10);
        SetLayer(msg[i], ccMenu->menuLayer);
    }
    SetCharInfo(charData);
    SetEnemyInfo(enemyData);
    switch (type) {
    case 2:
        selMax = 2;
        scrollInfo.pageIndexNum = 7;
        scrollInfo.allIndexNum = 67;
        scrollInfo.pageIndex = 0;
        scrollInfo.allIndex = 0;
        scrollInfo.pageTop = 0;
        break;
    case 3:
        selMax = 1;
        scrollInfo.pageIndexNum = 9;
        scrollInfo.allIndexNum = 303;
        scrollInfo.pageIndex = 0;
        scrollInfo.allIndex = 0;
        scrollInfo.pageTop = 0;
        break;
    case 4:
        selMax = 1;
        scrollInfo.pageIndexNum = 9;
        scrollInfo.allIndexNum = 17;
        scrollInfo.pageIndex = 0;
        scrollInfo.allIndex = 0;
        scrollInfo.pageTop = 0;
        break;
    }
}
// Inferred inline APIs; the names are ours.
static inline void SetWinPos(ccSprite* s, int x, int y)
{
    s->dx = x;
    s->dy = y;
}

static inline void SetTexSize(ccSprite* s, int w, int h)
{
    s->su = w;
    s->sv = h;
}

static inline void SetDrawSize(ccSprite* s, float w, float h)
{
    s->sx = w;
    s->sy = h;
}

void BOOK::Draw()
{
    int i;

    for (i = 0; i < 4; i++) {
        checkValue[i] = 0;
    }
    switch (type) {
    case 0:
        Disp01();
        break;
    case 1:
        Disp02();
        break;
    case 2:
        Disp03();
        break;
    case 3:
        Disp04();
        break;
    case 4:
        Disp05();
        break;
    case 5:
        Disp06();
        break;
    case 6:
        Disp07();
        break;
    case 7:
        Disp08();
        break;
    }
    win->SetAlpha(0x80);
    SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
    win->DispSquare(BookOfs[type * 3 + 1], BookOfs[type * 3 + 2], 0);
    switch (type) {
    case 0:
        SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
        win->DispSelectCursol(curX - 14, curY, 16, sel, 0x80, 3);
        break;
    case 1:
        SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
        win->DispSelectCursol(curX - 14, curY, 19, sel, 0x80, 3);
        break;
    case 2:
        if (!isSubWinOpen) {
            SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
            win->DispSelectCursol(curX - 14, curY, 16, sel + scrollInfo.allIndex, 0x80, 3);
            SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2 + 252, BookOfs[type * 3] + 96);
            win->DispScrollBar(0, scrollInfo.pageIndexNum, scrollInfo.pageTop, scrollInfo.allIndexNum);
        }
        break;
    case 3:
        if (!isSubWinOpen) {
            SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
            win->DispSelectCursol(curX - 14, curY, 16, sel + scrollInfo.allIndex, 0x80, 3);
            SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2 + 252, BookOfs[type * 3] + 76);
            win->DispScrollBar(0, scrollInfo.pageIndexNum, scrollInfo.pageTop, scrollInfo.allIndexNum);
        }
        break;
    case 4:
        SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
        win->DispSelectCursol(curX - 14, curY, 16, sel + scrollInfo.allIndex, 0x80, 3);
        SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2 + 252, BookOfs[type * 3] + 76);
        win->DispScrollBar(0, scrollInfo.pageIndexNum, scrollInfo.pageTop, scrollInfo.allIndexNum);
        break;
    case 5:
        SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
        win->DispSelectCursol(curX - 14, curY, 21, sel, 0x80, 3);
        break;
    case 6:
        SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
        win->DispSelectCursol(curX - 14, curY, 16, sel, 0x80, 3);
        break;
    case 7:
        if (!isSubWinOpen) {
            SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
            win->DispSelectCursol(curX - 14, curY, 10, sel, 0x80, 3);
        }
        if (isSubWinOpen == 2) {
            SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2, BookOfs[type * 3]);
            win->DispSelectCursol(curX - 14, curY, 14, sel + scrollInfo.allIndex, 0x80, 3);
            SetWinPos(win, (512 - (BookOfs[type * 3 + 1] + 2) * 14) / 2 + 224, BookOfs[type * 3] + 76);
            win->DispScrollBar(0, scrollInfo.pageIndexNum, scrollInfo.pageTop, scrollInfo.allIndexNum);
        }
        break;
    }
    win->SendPacket();
    button->SendPacket();
    menuWin->Trans();
    bg->SetTexPos(0, 0, 1);
    SetTexSize(bg, 256, 256);
    SetDrawSize(bg, 512.0f, 512.0f);
    bg->SetPos(0.0f, -16.0f);
    bg->SetAlpha(0x80);
    bg->MakePacket(0, 1);
    bg->SendPacket();
}
void BOOK::CheckItemGet()
{
    switch (type) {
    case 0:
        CheckItemGet01();
        break;
    case 1:
        CheckItemGet02();
        break;
    case 2:
        CheckItemGet03();
        break;
    case 3:
        CheckItemGet04();
        break;
    case 4:
        CheckItemGet05();
        break;
    case 5:
        CheckItemGet06();
        break;
    case 6:
        CheckItemGet07();
        break;
    case 7:
        CheckItemGet08();
        break;
    }
}
void BOOK::PadControl()
{
    switch (type) {
    case 0:
        PadControl01();
        break;
    case 1:
        PadControl02();
        break;
    case 2:
        PadControl03();
        break;
    case 3:
        PadControl04();
        break;
    case 4:
        PadControl05();
        break;
    case 5:
        PadControl06();
        break;
    case 6:
        PadControl07();
        break;
    case 7:
        PadControl08();
        break;
    }
    if (!isSubWinOpen && !cancelFlag && !wait && (ccSys->pad[0].push & saveData->assignPADcancel)) {
        exit = 1;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", BookAddItem__4BOOKFP8BOOKITEM);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", GetBook01Item__4BOOKFP8BOOKITEMiiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", GetBook02Item__4BOOKFP8BOOKITEMiiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", GetBook03Item__4BOOKFP8BOOKITEMiiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", GetBook04Item__4BOOKFP8BOOKITEMiiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", GetBook06Item__4BOOKFP8BOOKITEMiiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", GetBook07Item__4BOOKFP8BOOKITEMiiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", GetBook08Item__4BOOKFP8BOOKITEMiiii);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit2514);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", GetBookItem__4BOOKFP8BOOKITEMiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", Disp01__4BOOKFv);
void BOOK::CheckItemGet01()
{
    if (wait == 1 || wait == 0) {
        GetBookItem(Book10Item, checkValue[0], type, 0);
        GetBookItem(Book11Item, checkValue[1], type, 1);
    }
}
void BOOK::PadControl01()
{
    if (!wait) {
        if (!msgDispFlag) {
            if (ccSys->pad[0].push & 0x4000) {
                if (!sel) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel++;
                }
            }
            else if (ccSys->pad[0].push & 0x1000) {
                if (sel == 1) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel--;
                }
            }
        }
    }
    else {
        wait--;
    }
}
void BOOK::CheckItemGet02()
{
    if (wait == 1) {
        GetBookItem(Book20Item, checkValue[0], type, 0);
        GetBookItem(Book21Item, checkValue[1], type, 1);
        GetBookItem(Book22Item, checkValue[2], type, 2);
    }
}
void BOOK::PadControl02()
{
    if (!wait) {
        if (!msgDispFlag) {
            if (ccSys->pad[0].push & 0x4000) {
                if (sel != 2) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel++;
                }
            }
            else if (ccSys->pad[0].push & 0x1000) {
                if (sel) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel--;
                }
            }
        }
    }
    else {
        wait--;
    }
}
void BOOK::CheckItemGet03()
{
    if (!isSubWinOpen && wait == 1) {
        GetBookItem(Book30Item, checkValue[0], type, 1);
        GetBookItem(Book32Item, checkValue[2], type, 2);
        GetBookItem(Book31Item, checkValue[1], type, 0);
        GetBookItem(Book33Item, checkValue[3], type, 3);
    }
}
// Steps the list cursor one row at a time until it reaches target.
static inline void ScrollTo(SCROLL_INFO* s, int target)
{
    if (s->allIndex == target) {
        return;
    }
    if (s->allIndex > target) {
        for (;;) {
            if (s->pageIndex) {
                s->pageIndex--;
                s->allIndex--;
            }
            else if (s->allIndex) {
                s->allIndex--;
                s->pageTop--;
            }
            if (s->allIndex == target) {
                return;
            }
        }
    }
    if (s->allIndex < target) {
        for (;;) {
            if (s->pageIndex != s->pageIndexNum - 1) {
                s->pageIndex++;
                s->allIndex++;
            }
            else if (s->allIndexNum - 1 != s->allIndex) {
                s->allIndex++;
                s->pageTop++;
            }
            if (s->allIndex == target) {
                return;
            }
        }
    }
}
// Inferred inline APIs; the names are ours.
static inline int NextChar(CHARINFO* data, int n)
{
    int i;

    if (n >= 67) {
        return -1;
    }
    for (i = n; i < 67; i++) {
        if (data[i].isFriend > 0) {
            return i;
        }
    }
    return -1;
}

static inline int PrevChar(CHARINFO* data, int n)
{
    int i;

    if (n < 0) {
        return -1;
    }
    for (i = n; i >= 0; i--) {
        if (data[i].isFriend > 0) {
            return i;
        }
    }
    return -1;
}

void BOOK::PadControl03()
{
    int i;

    if (!isSubWinOpen) {
        if (!wait) {
            if (!msgDispFlag) {
                if (sel != selMax) {
                    if (ccSys->pad[0].push & 0x4000) {
                        if (sel != selMax) {
                            keyWait = 2;
                            ccSeOn(0x11);
                            sel++;
                            if (sel == 2) {
                                i = NextChar(charData, scrollInfo.allIndex);
                                ScrollTo(&scrollInfo, i);
                            }
                        }
                    }
                    else if ((ccSys->pad[0].push & 0x1000) && sel) {
                        keyWait = 2;
                        ccSeOn(0x11);
                        sel--;
                    }
                }
                else {
                    if (ccSys->pad[0].push & saveData->assignPADok) {
                        BookOfs[type * 3 + 1] = 19;
                        ccSeOn(0x10);
                        isSubWinOpen = 1;
                        keyWait = 0;
                    }
                    if (ccSys->pad[0].repeat & 0x4000) {
                        i = NextChar(charData, scrollInfo.allIndex + 1);
                        keyWait = 2;
                        ccSeOn(0x11);
                        if (i != -1) {
                            ScrollTo(&scrollInfo, i);
                        }
                    }
                    else if (ccSys->pad[0].repeat & 0x1000) {
                        i = PrevChar(charData, scrollInfo.allIndex - 1);
                        ccSeOn(0x11);
                        if (i != -1) {
                            ScrollTo(&scrollInfo, i);
                            keyWait = 2;
                            return;
                        }
                        ScrollTo(&scrollInfo, 0);
                        sel--;
                    }
                }
            }
        }
        else {
            wait--;
        }
    }
    else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        BookOfs[type * 3 + 1] = 19;
        ccSeOn(0x13);
        cancelFlag = 1;
        isSubWinOpen = 0;
        keyWait = 0;
    }
}
void BOOK::CheckItemGet04()
{
    if (!isSubWinOpen && wait == 1) {
        GetBookItem(Book40Item, checkValue[0], type, 0);
        GetBookItem(Book41Item, checkValue[1], type, 1);
    }
}
// Inferred inline APIs; the names are ours.
static inline int NextEnemy(ENEMYINFO* data, int n)
{
    int i;

    if (n >= 304) {
        return -1;
    }
    for (i = n; i < 304; i++) {
        if (data[i].killCnt > 0) {
            return i;
        }
    }
    return -1;
}

static inline int PrevEnemy(ENEMYINFO* data, int n)
{
    int i;

    if (n < 0) {
        return -1;
    }
    for (i = n; i >= 0; i--) {
        if (data[i].killCnt > 0) {
            return i;
        }
    }
    return -1;
}

void BOOK::PadControl04()
{
    int i;

    if (!isSubWinOpen) {
        if (!wait) {
            if (!msgDispFlag) {
                if (sel != selMax) {
                    if (keyWait) {
                        keyWait--;
                        return;
                    }
                    if (ccSys->pad[0].direct & 0x4000) {
                        if (sel != selMax) {
                            keyWait = 2;
                            ccSeOn(0x11);
                            sel++;
                            if (sel == 1) {
                                i = NextEnemy(enemyData, scrollInfo.allIndex);
                                if (i == -1) {
                                    sel--;
                                    return;
                                }
                                ScrollTo(&scrollInfo, i);
                            }
                        }
                    }
                    else if ((ccSys->pad[0].direct & 0x1000) && sel) {
                        keyWait = 2;
                        ccSeOn(0x11);
                        sel--;
                    }
                }
                else {
                    if (ccSys->pad[0].push & saveData->assignPADok) {
                        ccSeOn(0x10);
                        isSubWinOpen = 1;
                        keyWait = 0;
                    }
                    if (ccSys->pad[0].repeat & 0x4000) {
                        i = NextEnemy(enemyData, scrollInfo.allIndex + 1);
                        keyWait = 2;
                        ccSeOn(0x11);
                        if (i != -1) {
                            ScrollTo(&scrollInfo, i);
                        }
                    }
                    else if (ccSys->pad[0].repeat & 0x1000) {
                        i = PrevEnemy(enemyData, scrollInfo.allIndex - 1);
                        ccSeOn(0x11);
                        if (i != -1) {
                            ScrollTo(&scrollInfo, i);
                            keyWait = 2;
                            return;
                        }
                        ScrollTo(&scrollInfo, 0);
                        sel--;
                    }
                }
            }
        }
        else {
            wait--;
        }
    }
    else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        ccSeOn(0x13);
        cancelFlag = 1;
        isSubWinOpen = 0;
        keyWait = 0;
    }
}
// Inferred inline API; the name is ours. It searches the first 17 entries only.
static inline int NextFriend(CHARINFO* data, int n)
{
    int i;

    if (n >= 18) {
        return -1;
    }
    for (i = n; i < 17; i++) {
        if (data[i].isFriend > 0) {
            return i;
        }
    }
    return -1;
}

void BOOK::PadControl05()
{
    int i;

    if (!wait) {
        if (!msgDispFlag) {
            if (sel != selMax) {
                if (keyWait) {
                    keyWait--;
                    return;
                }
                if (ccSys->pad[0].direct & 0x4000) {
                    if (sel != selMax) {
                        keyWait = 2;
                        ccSeOn(0x11);
                        sel++;
                        if (sel == 1) {
                            i = NextFriend(charData, scrollInfo.allIndex);
                            if (i == -1) {
                                sel--;
                                return;
                            }
                            ScrollTo(&scrollInfo, i);
                        }
                    }
                }
                else if ((ccSys->pad[0].direct & 0x1000) && sel) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel--;
                }
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                i = NextFriend(charData, scrollInfo.allIndex + 1);
                keyWait = 2;
                ccSeOn(0x11);
                if (i != -1) {
                    ScrollTo(&scrollInfo, i);
                }
            }
            else if (ccSys->pad[0].repeat & 0x1000) {
                i = PrevChar(charData, scrollInfo.allIndex - 1);
                ccSeOn(0x11);
                if (i != -1) {
                    ScrollTo(&scrollInfo, i);
                    keyWait = 2;
                    return;
                }
                ScrollTo(&scrollInfo, 0);
                sel--;
            }
        }
    }
    else {
        wait--;
    }
}
void BOOK::CheckItemGet05()
{
    if (wait == 1) {
        GetBookItem(Book50Item, checkValue[0], type, 0);
    }
}
void BOOK::CheckItemGet06()
{
    if (wait == 1) {
        GetBookItem(Book60Item, checkValue[0], type, 0);
        GetBookItem(Book61Item, checkValue[1], type, 1);
        GetBookItem(Book62Item, checkValue[2], type, 2);
    }
}
void BOOK::PadControl06()
{
    if (!wait) {
        if (!msgDispFlag) {
            if (ccSys->pad[0].push & 0x4000) {
                if (sel != 2) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel++;
                }
            }
            else if (ccSys->pad[0].push & 0x1000) {
                if (sel) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel--;
                }
            }
        }
    }
    else {
        wait--;
    }
}
void BOOK::CheckItemGet07()
{
    if (wait == 1) {
        GetBookItem(Book70Item, checkValue[0], type, 0);
        GetBookItem(Book71Item, checkValue[1], type, 1);
        GetBookItem(Book72Item, checkValue[2], type, 2);
    }
}
void BOOK::CheckItemGet08()
{
    if (wait == 1 && isSubWinOpen) {
        if (isSubWinOpen == 1) {
            GetBookItem(Book80Item, checkValue[0], type, 0);
        }
        else {
            GetBookItem(Book81Item, checkValue[0], type, 1);
            GetBookItem(Book82Item, checkValue[1], type, 2);
        }
    }
}
void BOOK::PadControl07()
{
    if (!wait) {
        if (!msgDispFlag) {
            if (ccSys->pad[0].push & 0x4000) {
                if (sel != 2) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel++;
                }
            }
            else if (ccSys->pad[0].push & 0x1000) {
                if (sel) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel--;
                }
            }
        }
    }
    else {
        wait--;
    }
}
// Inferred inline APIs; the names are ours.
static inline int NextFood(int n)
{
    int i;

    if (n >= 16) {
        return -1;
    }
    for (i = n; i < 16; i++) {
        if (saveData->pucciFoodCount[i] > 0) {
            return i;
        }
    }
    return -1;
}

static inline int PrevFood(int n)
{
    int i;

    if (n < 0) {
        return -1;
    }
    for (i = n; i >= 0; i--) {
        if (saveData->pucciFoodCount[i] > 0) {
            return i;
        }
    }
    return -1;
}

void BOOK::PadControl08()
{
    int i;

    switch (isSubWinOpen) {
    case 0:
        if (!wait) {
            if (ccSys->pad[0].push & 0x4000) {
                if (sel != 1) {
                    ccSeOn(0x11);
                    sel++;
                }
            }
            else if ((ccSys->pad[0].push & 0x1000) && sel) {
                ccSeOn(0x11);
                sel--;
            }
            if (ccSys->pad[0].push & saveData->assignPADok) {
                if (!sel) {
                    ccSeOn(0x10);
                    BookOfs[type * 3] = 40;
                    BookOfs[type * 3 + 1] = 17;
                    BookOfs[type * 3 + 2] = 13;
                    isSubWinOpen = 1;
                    wait = 15;
                }
                else {
                    sel = 0;
                    win->InitCursol(0);
                    scrollInfo.pageIndexNum = 8;
                    scrollInfo.allIndexNum = 16;
                    scrollInfo.pageIndex = 0;
                    scrollInfo.allIndex = 0;
                    scrollInfo.pageTop = 0;
                    ccSeOn(0x10);
                    BookOfs[type * 3] = 40;
                    BookOfs[type * 3 + 1] = 17;
                    BookOfs[type * 3 + 2] = 12;
                    isSubWinOpen = 2;
                    wait = 15;
                }
            }
        }
        else {
            wait--;
        }
        break;
    case 1:
        if (!wait) {
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                sel = 0;
                win->InitCursol(0);
                ccSeOn(0x13);
                BookOfs[type * 3] = 80;
                BookOfs[type * 3 + 1] = 12;
                BookOfs[type * 3 + 2] = 4;
                isSubWinOpen = 0;
                cancelFlag = 1;
                keyWait = 0;
            }
        }
        else {
            wait--;
        }
        break;
    case 2:
        if (!wait) {
            if (!sel) {
                if (ccSys->pad[0].push & saveData->assignPADcancel) {
                    sel = 0;
                    win->InitCursol(0);
                    ccSeOn(0x13);
                    BookOfs[type * 3] = 80;
                    BookOfs[type * 3 + 1] = 12;
                    BookOfs[type * 3 + 2] = 4;
                    isSubWinOpen = 0;
                    cancelFlag = 1;
                    keyWait = 0;
                    return;
                }
                if (ccSys->pad[0].repeat & 0x4000) {
                    if (sel != 1) {
                        keyWait = 2;
                        ccSeOn(0x11);
                        sel++;
                        if (sel == 1) {
                            i = NextFood(scrollInfo.allIndex);
                            if (i == -1) {
                                sel--;
                                return;
                            }
                            ScrollTo(&scrollInfo, i);
                        }
                    }
                }
                else if ((ccSys->pad[0].direct & 0x1000) && sel) {
                    keyWait = 2;
                    ccSeOn(0x11);
                    sel--;
                }
            }
            else {
                if (ccSys->pad[0].push & saveData->assignPADcancel) {
                    sel = 1;
                    ccSeOn(0x13);
                    BookOfs[type * 3] = 80;
                    BookOfs[type * 3 + 1] = 12;
                    BookOfs[type * 3 + 2] = 4;
                    isSubWinOpen = 0;
                    win->InitCursol(0);
                    cancelFlag = 1;
                    keyWait = 0;
                    return;
                }
                if (ccSys->pad[0].repeat & 0x4000) {
                    i = NextFood(scrollInfo.allIndex + 1);
                    keyWait = 2;
                    ccSeOn(0x11);
                    if (i != -1) {
                        ScrollTo(&scrollInfo, i);
                    }
                }
                else if (ccSys->pad[0].repeat & 0x1000) {
                    i = PrevFood(scrollInfo.allIndex - 1);
                    ccSeOn(0x11);
                    if (i != -1) {
                        ScrollTo(&scrollInfo, i);
                        keyWait = 2;
                        return;
                    }
                    keyWait = 2;
                    ScrollTo(&scrollInfo, 0);
                    sel--;
                }
            }
        }
        else {
            wait--;
        }
        break;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", Disp02__4BOOKFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit2963);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit2964);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", Disp03__4BOOKFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit4153);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", Disp04__4BOOKFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit4617);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", Disp05__4BOOKFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", Disp06__4BOOKFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", Disp07__4BOOKFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5297_6A4F78);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", Disp08__4BOOKFv);
void ccThBookDelete(void*)
{
    delete book;
    book = 0;
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5337_6A4F90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5338);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5339);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5340);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5341);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5342);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5343);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/book", lit5344_6A5000);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/book", ccThBook__FPv);
