#line 2 "include/german/source/gimtbl_text.inc"
// Field objects (treasure, food, idols, gates) and their entries

ccChar* ccEntryGimBox(ccEntry* entry);
ccChar* ccEntryGimCircle(ccEntry* entry);
ccChar* ccEntryGimGate(ccEntry* entry);
ccChar* ccEntryGimSymbol(ccEntry* entry);
ccChar* ccEntryGimEtc(ccEntry* entry);
ccChar* ccEntryGimFood(ccEntry* entry);
ccChar* ccEntryGimIdol(ccEntry* entry);
ccChar* ccEntryGimPgflag(ccEntry* entry);

ccGimmickTable gimmickTbl[46] = {
    { { { "Schatz", "ITEM_T_BOX", 16384, 0, 0, 0, 0, 60.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBBOX0.CCS" } } },
    { { { "Riskanter Schatz", "TRAP_T_BOX", 32768, 1, 0, 0, 0, 60.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "CLT_xgbbox00c1", { 12, "XGBBOX0.CCS" } } },
    { { { "Holzkiste", "ITEM_W_BOX", 65536, 2, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBCONT0.CCS" } } },
    { { { "Holzkiste", "TRAP_W_BOX", 131072, 3, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "CLT_xgbcont0c1", { 12, "XGBCONT0.CCS" } } },
    { { { "Fass", "ITEM_BARREL", 65536, 4, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBBUTT0.CCS" } } },
    { { { "Fass", "TRAP_BARREL", 131072, 5, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "CLT_xgbbutt0c1", { 12, "XGBBUTT0.CCS" } } },
    { { { "Virus-Kristall", "VIRUS_CRYSTAL", 524288, 6, 0, 0, 0, 220.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGVIRUS0.CCS" } } },
    { { { "Holzkiste", "OBJECT_00", 65536, 7, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBCONT0.CCS" } } },
    { { { "Fass", "OBJECT_01", 65536, 8, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBBUTT0.CCS" } } },
    { { { "Glas", "OBJECT_02", 65536, 9, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBPOT1.CCS" } } },
    { { { "Urne", "OBJECT_03", 65536, 10, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBPOT0.CCS" } } },
    { { { "Skelett", "OBJECT_04", 65536, 11, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBSKE1.CCS" } } },
    { { { "Kriegerkörper", "OBJECT_05", 65536, 12, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBSKE0.CCS" } } },
    { { { "Ei", "OBJECT_06", 65536, 13, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBEGG0.CCS" } } },
    { { { "kleine Eier", "OBJECT_07", 65536, 14, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBEGG1.CCS" } } },
    { { { "Magisches Portal", "MAGIC_CIRCLE", 0, 15, 0, 0, 0, 0.0f, 0.0f, 0 } }, { 0, ccEntryGimCircle, 1, 0, 0, 0, 0, "CLT_x031c2", { 12, "XMAGCIR.CCS" } } },
    { { { "Chaos-Tor", "CHAOS_GATE", 8192, 16, 0, 0, 0, 100.0f, 60.0f, 0 } }, { 0, ccEntryGimGate, 1, 0, 0, 0, 0, "", { 12, "CHGATE.CCS" } } },
    { { { "Symbol", "SYMBOL", 262144, 17, 0, 0, 0, 220.0f, 40.0f, 0 } }, { 0, ccEntryGimSymbol, 1, 0, 0, 0, 0, "", { 12, "XGSYMBOL.CCS" } } },
    { { { "Symbol", "SYMBOL_OBJ", 262144, 18, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimSymbol, 1, 0, 0, 0, 0, "", { 12, "XGBBOX0.CCS" } } },
    { { { "??01?", "WARNING", 0, 19, 0, 0, 0, 0.0f, 0.0f, 0 } }, { 0, ccEntryGimEtc, 1, 0, 0, 0, 0, "", { 12, "XGBBOX0.CCS" } } },
    { { { "Myst-Quelle", "FOUNTAIN", 4194304, 20, 0, 0, 0, 0.0f, 500.0f, 0 } }, { 0, ccEntryGimEtc, 1, 0, 0, 0, 0, "", { 12, "XGWATER0.CCS" } } },
    { { { "??02??", "ENTRANCE", 0, 21, 0, 0, 0, 0.0f, 0.0f, 0 } }, { 0, ccEntryGimEtc, 1, 0, 0, 0, 0, "", { 12, "XGBBOX0.CCS" } } },
    { { { "Goldei", "FOOD_00", 8388608, 22, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD00.CCS" } } },
    { { { "Gruntbonbons", "FOOD_01", 8388608, 23, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD01.CCS" } } },
    { { { "Nachtzwiebel", "FOOD_02", 8388608, 24, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD02.CCS" } } },
    { { { "Schlangenkaktus", "FOOD_03", 8388608, 25, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD03.CCS" } } },
    { { { "Oh No Melone", "FOOD_04", 8388608, 26, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD04.CCS" } } },
    { { { "Cordyceps", "FOOD_05", 8388608, 27, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD05.CCS" } } },
    { { { "Weiße Kirsche", "FOOD_06", 8388608, 28, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD06.CCS" } } },
    { { { "Wurzelgemüse", "FOOD_07", 8388608, 29, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD07.CCS" } } },
    { { { "La Kürbis", "FOOD_08", 8388608, 30, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD08.CCS" } } },
    { { { "Pilz", "FOOD_09", 8388608, 31, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD09.CCS" } } },
    { { { "Mandragora", "FOOD_0A", 8388608, 32, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0A.CCS" } } },
    { { { "Ananas", "FOOD_0B", 8388608, 33, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0B.CCS" } } },
    { { { "Junges Ei", "FOOD_0C", 8388608, 34, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0C.CCS" } } },
    { { { "Bärkatzenei", "FOOD_0D", 8388608, 35, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0D.CCS" } } },
    { { { "Unsichtbares Ei", "FOOD_0E", 8388608, 36, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0E.CCS" } } },
    { { { "Blutiges Ei", "FOOD_0F", 8388608, 37, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0F.CCS" } } },
    { { { "Schatz", "IDOL_WATER", 1048576, 38, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSABOD1.CCS" } } },
    { { { "Schatz", "IDOL_FIRE", 1048576, 39, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSFBOD1.CCS" } } },
    { { { "Schatz", "IDOL_WOOD", 1048576, 40, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSWBOD1.CCS" } } },
    { { { "Schatz", "IDOL_THUNDER", 1048576, 41, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSLBOD1.CCS" } } },
    { { { "Schatz", "IDOL_SOIL", 1048576, 42, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSEBOD1.CCS" } } },
    { { { "Schatz", "IDOL_DARK", 1048576, 43, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSDBOD1.CCS" } } },
    { { { "Zeitstatue", "IDOL_TIME", 2097152, 44, 0, 0, 0, 200.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSTBOD1.CCS" } } },
    { { { "??03??", "PG_FLAG", 0, 45, 0, 0, 0, 200.0f, 200.0f, 0 } }, { 0, ccEntryGimPgflag, 1, 0, 0, 0, 0, "", { 15, "XP_FLAG.CCS\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0" } } },
};
