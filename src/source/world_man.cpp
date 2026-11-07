#include "include_asm.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/mother.h"
#include "source/world_man.h"


// Linear congruential generator behind all field and dungeon generation.
unsigned int fieldrand(unsigned int range)
{
    randcnt++;
    seed = (seed * 109 + 1021) % 0xFFFFFFFE;
    return seed % range;
}

INCLUDE_ASM("asm/main/nonmatchings/source/world_man", MoveTexture__FP7MOVETEXP8ccStream);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", __ct__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Quit__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Init__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", IsProtectArea__9WORLD_MANFv);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit986_353FB8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit987_353FC8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit988_353FD0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit989_353FE0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit990_353FF0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit991_353FF8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit992_354000);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit993_354010);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit994_354020);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit995_354028);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit996_354030);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit997_354038);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit998_354040);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit999_354048);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1000_354058);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1001_354068);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1002_354070);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1003_354078);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1004_354080);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1005_354090);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1006_354098);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1007_3540A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1008_3540B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1009_3540C0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1010_3540C8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1011_3540D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1012_3540D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1013_3540E8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1014_3540F8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1015_354108);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1016_354118);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1017_354128);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1018_354130);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1019_354140);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1020_354150);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1021_354158);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1022_354160);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1023_354170);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1024_354180);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1025_354188);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1026_354190);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1027_354198);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1028_3541A8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1029_3541B8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1030_3541C8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1031_3541D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1032_3541E8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1033_3541F8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1034_354208);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1035_354210);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1036_354218);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1037_354228);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1038_354230);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1039_354240);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1040_354250);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1041_354260);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1042_354268);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1043_354278);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1044_354288);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1045_354298);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1046_3542A8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1047_3542B8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1048_3542C8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1049_3542D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1050_3542E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1051_3542E8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1052_3542F8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1053_354308);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1054_354318);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1055_354328);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1056_354338);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1057_354340);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1058_354348);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1059_354350);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1060_354358);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1061_354368);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1062_354378);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1063_354388);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1064_354390);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1065_3543A0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1066_3543A8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1067_3543B8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1068_3543C8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1069_3543D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1070_3543E8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1071_3543F8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1072_354408);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1073_354418);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1074);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1075);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1076);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1077);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1078);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1079);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1080);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1081);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1082);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1083);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1084);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1085);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1086);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1087);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1088);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1089_354500);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1090);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1091);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1092);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1093);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1094);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1095);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1096);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1097);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1098);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1099);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1100);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1101);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1102);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1103);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1104);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1105);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1106);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1107);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1108);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1109);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1110);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1111);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1112);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1113);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1114);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1115);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1116);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1117);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1118);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1119);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1120);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1121);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1122);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1123);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1124);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1125);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1126);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1127);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1128);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1129);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1130);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1131);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1132);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1133);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1134);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1135);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1136);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1137);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1138);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1139);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1140);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1141);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1142_354780);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1143_354788);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1144_354798);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1145_3547A8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1146);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1147);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1148);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1149);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1150);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1151);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1152);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1153);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1154);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1155);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1156);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1157);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1158);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1159);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1160);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1161);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1162);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1163);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1164);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1165);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1166);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1167);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1168);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1169);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1170);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1171_3548E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1172);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1173);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1174);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1175);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1176);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1177);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1178);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1179);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1180);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1181);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1182);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1183);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1184);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1185);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1186);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1187);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1188);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1189);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1190);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1191);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1192);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1193_354A00);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1194);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1195);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1196);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1197);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1198);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1199);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1200);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1201);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1202);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1203);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1204);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1205);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1206);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1207);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1208);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1209);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1210);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1211);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1212);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1213);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1214);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1215_354B20);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1216);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1217);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1218);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1219);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1220);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1221);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1222);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1223);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1224);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1225);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1226);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1227);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1228);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1229);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1230);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1231);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1232);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1233);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1234);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1235);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1236_354C38);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1237_354C40);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1238);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1239);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1240);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1241);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1242);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1243);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1244);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1245);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1246);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1247);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1248);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1249);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1250);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1251);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1252);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1253);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1254);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1255);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1256);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1257);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1258);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1259);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1260);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1261);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1262);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1263);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1264);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1265);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1266);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1267);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1268);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1269);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1270);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1271);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1272);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1273);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1274);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1275);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1276);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1277);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1278);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1279);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1280);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1281);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1282);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1283);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1284);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1285);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1286);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1287);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1288);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1289);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1292);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1293);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1294);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1295);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1296_354F40);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1297);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1298);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1299);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1300);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1301);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1302);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1303);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1304);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1305);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1306);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1307);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1320);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1321);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1322);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1323);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1324);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1325_355050);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1326);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1327);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1328);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1329);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1330);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1331);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1332);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1333);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1334);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1335);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1336);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1337);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1338);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1339);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1340);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1341);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1342);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1343);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1344);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1345);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1346);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1347);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1348);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1349);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1350);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1351);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1352);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1353);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1354);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1355);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1356);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1357);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1358);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1359);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1360);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1361);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1362);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1363);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1364);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1365);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1366);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1367);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1368);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1369);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1370);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1371);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1372);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1373);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1374);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1375);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1376);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1377);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1378);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1379);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1380);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1381);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1382);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1383);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1384);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1385);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1386);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1387);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1388);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1389);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1390);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1391);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1392);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1393);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1394);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1395);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1396);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1397);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1398_3553A8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1399_3553B8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1400_3553C8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1401_3553D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1402);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1403);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1404);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1405);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1406);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1407);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1408);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1409);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1410);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit1411);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetDungeonTypeFromField__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetEventAreaInfo__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetEventAreaInfo__9WORLD_MANFi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", RequestCCS__9WORLD_MANFi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", RoomSelect__9WORLD_MANFii);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Enter__9WORLD_MANFPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GoField__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetCenter__9WORLD_MANFPf);
// Copies the fields of wp2 that are set; 0xFF (or 0 for dungeonSize) means unset.
static void CopyWordParam(WORDPARAM* wp, WORDPARAM* wp2)
{
    if (wp2->fieldType != 0xFF) {
        wp->fieldType = wp2->fieldType;
    }
    if (wp2->dungeonSize) {
        wp->dungeonSize = wp2->dungeonSize;
    }
    if (wp2->weather != 0xFF) {
        wp->weather = wp2->weather;
    }
    if (wp2->ground != 0xFF) {
        wp->ground = wp2->ground;
    }
    if (wp2->object != 0xFF) {
        wp->object = wp2->object;
    }
    if (wp2->areaLevel != 0xFF) {
        wp->areaLevel = wp2->areaLevel;
    }
    if (wp2->enemyOfs != 0xFF) {
        wp->enemyOfs = wp2->enemyOfs;
    }
    if (wp2->itemOfs != 0xFF) {
        wp->itemOfs = wp2->itemOfs;
    }
    if (wp2->circleOfs != 0xFF) {
        wp->circleOfs = wp2->circleOfs;
    }
}
#ifdef NON_MATCHING
// Field types 0-4 allow weather 0-3, 7-10 allow 0-7, and 5-6 remap 8 and 9 to 4 and 5.
static inline void SetWeather(WORDPARAM* param, int weather)
{
    switch (param->fieldType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (weather >= 4) {
            weather = 0;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        if (weather >= 8) {
            weather = 0;
        }
        break;
    case 5:
    case 6:
        if (weather == 8) {
            weather = 4;
        }
        else if (weather == 9) {
            weather = 5;
        }
        else if (weather >= 4) {
            weather = 0;
        }
        break;
    }
    param->weather = weather;
}

// Seeds the generator from an area's three keywords and rolls its parameters. The
// keywords' own parameters then override the rolls in ascending priority, and event
// areas override them again.
void WORLD_MAN::SimGenerateCode(int w0, int w1, int w2)
{
    int i;
    int j;
    int root;
    WORDPARAM* paramsort[3];
    WORDPARAM* tmp;
    WORDPARAM tmpparam[3];
    EVENTAREA_INFO* areaInfo;

    A = w0;
    B = w1;
    C = w2;
    WORDPARAM* pa = GetWordParamPtr(0, 0, w0);
    WORDPARAM* pb = GetWordParamPtr(0, 1, w1);
    WORDPARAM* pc = GetWordParamPtr(0, 2, w2);
    root = w0 * 1000000 + w1 * 1000 + w2;
    seed = root;
    fieldSeed = fieldrand(0xFFFFFFFE);
    dungeonSeed[0] = fieldrand(0xFFFFFFFE);
    dungeonSeed[1] = fieldrand(0xFFFFFFFE);
    dungeonSeed[2] = fieldrand(0xFFFFFFFE);
    paramsort[0] = pa;
    paramsort[1] = pb;
    paramsort[2] = pc;
    for (i = 1; i < 3; i++) {
        for (j = i - 1; j >= 0; j--) {
            if (paramsort[j]->pri > paramsort[j + 1]->pri) {
                tmp = paramsort[j];
                paramsort[j] = paramsort[j + 1];
                paramsort[j + 1] = tmp;
            }
            else {
                break;
            }
        }
    }
    wordparam->fieldType = fieldrand(11);
    SetWeather(wordparam, fieldrand(10));
    wordparam->dungeonSize = fieldrand(10) + 1;
    wordparam->ground = fieldrand(3);
    wordparam->object = fieldrand(3);
    wordparam->areaLevel = fieldrand(5) + 1;
    wordparam->enemyOfs = fieldrand(20) - 9;
    wordparam->itemOfs = fieldrand(20) - 9;
    wordparam->circleOfs = fieldrand(3);
    for (i = 0; i < 3; i++) {
        memcpy(&tmpparam[i], paramsort[i], sizeof(WORDPARAM));
    }
    CopyWordParam(&tmpparam[0], &tmpparam[1]);
    CopyWordParam(&tmpparam[0], &tmpparam[2]);
    CopyWordParam(wordparam, &tmpparam[0]);
    eventAreaNumber = ccCheckEventAreaNum(w0, w1, w2);
    if (eventAreaNumber) {
        areaInfo = ccGetEventAreaInfo(eventAreaNumber);
        if (areaInfo->circle != 0xFF) {
            wordparam->circleOfs = areaInfo->circle;
        }
        if (areaInfo->enemy != 0xFF) {
            wordparam->enemyOfs = areaInfo->enemy;
        }
        if (areaInfo->item != 0xFF) {
            wordparam->itemOfs = areaInfo->item;
        }
        if (areaInfo->type != 0xFF) {
            wordparam->fieldType = areaInfo->type;
        }
        if (areaInfo->bgnum != 0xFF) {
            wordparam->weather = areaInfo->bgnum;
        }
        if (eventAreaNumber == 71 && (saveData->eventFlag[217] & (1L << 62))) {
            wordparam->enemyOfs = 119;
            wordparam->itemOfs = 119;
        }
        if (eventAreaNumber == 47 && volumeNum >= 3) {
            wordparam->enemyOfs = 78;
            wordparam->itemOfs = 122;
        }
    }
    SetWeather(wordparam, wordparam->weather);
    fieldtype = wordparam->fieldType;
    bgnum = wordparam->weather;
    dungeonType[0] = 0;
    SetDungeonTypeFromField();
    wordparam->ID = root;
    if (A == 131) {
        timeSym = 1;
    }
    else {
        timeSym = 0;
    }
    if (wordparam->dungeonSize >= 11) {
        wordparam->dungeonSize = 1;
    }
    dungeonLevelNum = dungeonData[wordparam->dungeonSize].levelMax;
    dungeonRoomNum = dungeonData[wordparam->dungeonSize].roomMax;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SimGenerateCode__9WORLD_MANFiii);
#endif
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetGenerateCode__9WORLD_MANFiii);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetTime__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetBG__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetFieldType__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", CheckLensFlare__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetWeather__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", DeleteEvent__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetDungeonTexClut__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GO__9WORLD_MANFi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Draw__9EVENTAREAFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Draw__8ROOTTOWNFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetCenter__9WORLD_MANFff);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", AddCenter__9WORLD_MANFff);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetHeight__9WORLD_MANFff);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetCharPosition__9WORLD_MANFPfPfPfPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetStartPos__9WORLD_MANFPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", EntryGimmick__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetActiveLayer__9WORLD_MANFi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetTownType__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetDungeonType__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", CheckEventArea__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetEventAreaNumber__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetLightDirection__9WORLD_MANFP14ccDistantLight);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SleepDistantLight__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", AwakeDistantLight__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Get2DPos__9WORLD_MANFPfPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Get3DPos__9WORLD_MANFPfPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Get2DMapPtr__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", Get2DMapInfo__9WORLD_MANFPi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetWordParamPtr__9WORLD_MANFiii);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetWordParamPtr__9WORLD_MANFi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetWordParamFromEvCode__9WORLD_MANFii);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetWordParamPart__9WORLD_MANFi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetWordParamID__9WORLD_MANFPc);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetFieldAttrb__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetFood__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetTransMode__9WORLD_MANFi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetTransMode__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetTransCenter__9WORLD_MANFPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetTransCenter__9WORLD_MANFPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetTransDiff__9WORLD_MANFPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetMapAlpha__9WORLD_MANFf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetMapAlpha__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetABC__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetEventData__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", ShowMap__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", ChangeMapMode__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetPrevRoom__9WORLD_MANFPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GoPrevRoom__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetDungeonMarkerPoint__9WORLD_MANFPfPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", GetDungeonMarkerPoint__9WORLD_MANFPfPf);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", SetLastStage__9WORLD_MANFv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", ccGetEventAreaInfo__Fi);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", ccCheckEventAreaNum__Fiii);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", ccThFieldDispDelete__FPv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", ccThFieldDisp__FPv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", fieldSel__Fv);
INCLUDE_ASM("asm/main/nonmatchings/source/world_man", dungeonSel__Fv);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_a1);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_b1);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_c1);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_a2);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_b2);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_c2);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_a3);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_b3);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_c3);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_a4);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_b4);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", word_c4);
// Floors and rooms per floor for each dungeon size.
DUNGEON_INFO dungeonData[11] = {
    { 2, 5 }, { 2, 5 }, { 2, 7 }, { 3, 7 }, { 3, 9 }, { 4, 7 }, { 4, 9 }, { 4, 11 }, { 5, 7 }, { 5, 9 }, { 5, 11 },
};
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", eventAreaInfo);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", eventAreaCCS);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", FIELDINFO);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", FIELDINFO2);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", DungeonName);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", DungeonName2);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", TownCCS);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", TownDCCS);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", tobjName);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit3299);
INCLUDE_RODATA("asm/main/nonmatchings/source/world_man", lit3300);
