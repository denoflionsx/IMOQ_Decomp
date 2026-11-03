// D:\usr\RpgUS\prog\source\NameCodeTbl.cpp
// Character grids for the name-entry keyboard (source/NameEntry.cpp). The
// Japanese grids are empty in the US release; only the English one is filled.

#include "source/namemsg.h"
#include "source/NameCodeTbl.h"

char HiraBlock[][14] = { "" };
char KanaBlock[][14] = { "" };
char KigouBlock[][14] = { "" };
char KanjiBlock[][14] = { "" };
char KanjiCodeBlock[][38] = { "" };
char KanjiList[][14] = { "" };
char EigoBlock[][14] = {
    "A B C D E ",
    "F G H I J ",
    "K L M 0 1 ",
    "N O P Q R ",
    "S T U V W ",
    "X Y Z 2 3 ",
    "a b c d e ",
    "f g h i j ",
    "k l m 4 5 ",
    "n o p q r ",
    "s t u v w ",
    "x y z 6 7 ",
    ". , & < > ",
    "( ) + - * ",
    "/ : ; 8 9 ",
    "$ | = ? ! ",
    "{ } ' \" ~ ",
    "^         ",
};
