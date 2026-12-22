#line 2 "include/source/gimtbl_text.inc"
// Field objects (treasure, food, idols, gates) and their entries

ccChar* ccEntryGimBox(ccEntry* ent);
ccChar* ccEntryGimCircle(ccEntry* ent);
ccChar* ccEntryGimGate(ccEntry* ent);
ccChar* ccEntryGimSymbol(ccEntry* ent);
ccChar* ccEntryGimEtc(ccEntry* ent);
ccChar* ccEntryGimFood(ccEntry* ent);
ccChar* ccEntryGimIdol(ccEntry* ent);
ccChar* ccEntryGimPgflag(ccEntry* ent);

ccGimmickTable gimmickTbl[46] = {
    { { { "보물상자", "ITEM_T_BOX", 16384, 0, 0, 0, 0, 60.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBBOX0.CCS" } } },
    { { { "위험한 보물상자", "TRAP_T_BOX", 32768, 1, 0, 0, 0, 60.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "CLT_xgbbox00c1", { 12, "XGBBOX0.CCS" } } },
    { { { "나무상자", "ITEM_W_BOX", 65536, 2, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBCONT0.CCS" } } },
    { { { "나무상자", "TRAP_W_BOX", 131072, 3, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "CLT_xgbcont0c1", { 12, "XGBCONT0.CCS" } } },
    { { { "통", "ITEM_BARREL", 65536, 4, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBBUTT0.CCS" } } },
    { { { "통", "TRAP_BARREL", 131072, 5, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "CLT_xgbbutt0c1", { 12, "XGBBUTT0.CCS" } } },
    { { { "바이러스 결정", "VIRUS_CRYSTAL", 524288, 6, 0, 0, 0, 220.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGVIRUS0.CCS" } } },
    { { { "나무상자", "OBJECT_00", 65536, 7, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBCONT0.CCS" } } },
    { { { "통", "OBJECT_01", 65536, 8, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBBUTT0.CCS" } } },
    { { { "단지", "OBJECT_02", 65536, 9, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBPOT1.CCS" } } },
    { { { "항아리", "OBJECT_03", 65536, 10, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBPOT0.CCS" } } },
    { { { "해골", "OBJECT_04", 65536, 11, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBSKE1.CCS" } } },
    { { { "전사의 시체", "OBJECT_05", 65536, 12, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBSKE0.CCS" } } },
    { { { "알", "OBJECT_06", 65536, 13, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBEGG0.CCS" } } },
    { { { "작은 알", "OBJECT_07", 65536, 14, 0, 0, 0, 100.0f, 40.0f, 0 } }, { 0, ccEntryGimBox, 1, 0, 0, 0, 0, "", { 12, "XGBEGG1.CCS" } } },
    { { { "마법진", "MAGIC_CIRCLE", 0, 15, 0, 0, 0, 0.0f, 0.0f, 0 } }, { 0, ccEntryGimCircle, 1, 0, 0, 0, 0, "CLT_x031c2", { 12, "XMAGCIR.CCS" } } },
    { { { "카오스게이트", "CHAOS_GATE", 8192, 16, 0, 0, 0, 100.0f, 60.0f, 0 } }, { 0, ccEntryGimGate, 1, 0, 0, 0, 0, "", { 12, "CHGATE.CCS" } } },
    { { { "심볼", "SYMBOL", 262144, 17, 0, 0, 0, 220.0f, 40.0f, 0 } }, { 0, ccEntryGimSymbol, 1, 0, 0, 0, 0, "", { 12, "XGSYMBOL.CCS" } } },
    { { { "심볼", "SYMBOL_OBJ", 262144, 18, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimSymbol, 1, 0, 0, 0, 0, "", { 12, "XGBBOX0.CCS" } } },
    { { { "", "WARNING", 0, 19, 0, 0, 0, 0.0f, 0.0f, 0 } }, { 0, ccEntryGimEtc, 1, 0, 0, 0, 0, "", { 12, "XGBBOX0.CCS" } } },
    { { { "환상의 샘", "FOUNTAIN", 4194304, 20, 0, 0, 0, 0.0f, 500.0f, 0 } }, { 0, ccEntryGimEtc, 1, 0, 0, 0, 0, "", { 12, "XGWATER0.CCS" } } },
    { { { "", "ENTRANCE", 0, 21, 0, 0, 0, 0.0f, 0.0f, 0 } }, { 0, ccEntryGimEtc, 1, 0, 0, 0, 0, "", { 12, "XGBBOX0.CCS" } } },
    { { { "황금 알", "FOOD_00", 8388608, 22, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD00.CCS" } } },
    { { { "헤비쿠소민트", "FOOD_01", 8388608, 23, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD01.CCS" } } },
    { { { "어니언 나이츠", "FOOD_02", 8388608, 24, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD02.CCS" } } },
    { { { "사보헤비텐", "FOOD_03", 8388608, 25, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD03.CCS" } } },
    { { { "모우다 메론", "FOOD_04", 8388608, 26, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD04.CCS" } } },
    { { { "동충하초", "FOOD_05", 8388608, 27, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD05.CCS" } } },
    { { { "화이트 체리", "FOOD_06", 8388608, 28, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD06.CCS" } } },
    { { { "가브가브", "FOOD_07", 8388608, 29, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD07.CCS" } } },
    { { { "라·펌프킨", "FOOD_08", 8388608, 30, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD08.CCS" } } },
    { { { "매직 버섯", "FOOD_09", 8388608, 31, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD09.CCS" } } },
    { { { "만드라고라", "FOOD_0A", 8388608, 32, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0A.CCS" } } },
    { { { "내플애플", "FOOD_0B", 8388608, 33, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0B.CCS" } } },
    { { { "미완의 알", "FOOD_0C", 8388608, 34, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0C.CCS" } } },
    { { { "곰고양이 알", "FOOD_0D", 8388608, 35, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0D.CCS" } } },
    { { { "아직못본 알", "FOOD_0E", 8388608, 36, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0E.CCS" } } },
    { { { "피로물든 알", "FOOD_0F", 8388608, 37, 0, 0, 0, 60.0f, 60.0f, 0 } }, { 0, ccEntryGimFood, 1, 0, 0, 0, 0, "", { 12, "XGFOOD0F.CCS" } } },
    { { { "보물상자", "IDOL_WATER", 1048576, 38, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSABOD1.CCS" } } },
    { { { "보물상자", "IDOL_FIRE", 1048576, 39, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSFBOD1.CCS" } } },
    { { { "보물상자", "IDOL_WOOD", 1048576, 40, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSWBOD1.CCS" } } },
    { { { "보물상자", "IDOL_THUNDER", 1048576, 41, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSLBOD1.CCS" } } },
    { { { "보물상자", "IDOL_SOIL", 1048576, 42, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSEBOD1.CCS" } } },
    { { { "보물상자", "IDOL_DARK", 1048576, 43, 0, 0, 0, 60.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSDBOD1.CCS" } } },
    { { { "시간의 신상", "IDOL_TIME", 2097152, 44, 0, 0, 0, 200.0f, 200.0f, 0 } }, { 0, ccEntryGimIdol, 1, 0, 0, 0, 0, "", { 12, "XGSTBOD1.CCS" } } },
    { { { "", "PG_FLAG", 0, 45, 0, 0, 0, 200.0f, 200.0f, 0 } }, { 0, ccEntryGimPgflag, 1, 0, 0, 0, 0, "", { 15, "XP_FLAG.CCS" } } },
};
