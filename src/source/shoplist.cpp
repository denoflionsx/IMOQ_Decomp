#line 2 "D:\\usr\\RpgUS\\prog\\source\\shoplist.cpp"
#include "source/shoplist.h"
#include "source/npcmsg.h"

// Item numbers hold the category in the high half and the item index in the low half.

#ifdef VERSION_JP
static int itemShopItemList_01[24] = {
    0x000A0000, 0x000A0012, 0x000A0003, 0x000A0004, 0x000A0005, 0x000D0000, 0x000D0001, 0x000D0002, 0x000A0006, 0x000A0007,
    0x000A0008, 0x000A0009, 0x000A000A, 0x000A000B, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

static int itemShopItemList_02[24] = {
    0x000A0000, 0x000A0012, 0x000A0003, 0x000A0004, 0x000A0005, 0x000D0000, 0x000D0001, 0x000D0002, 0x000A0006, 0x000A0007,
    0x000A0008, 0x000A0009, 0x000A000A, 0x000A000B, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

static int itemShopItemList_03[24] = {
    0x000A0001, 0x000A0012, 0x000A0003, 0x000A0004, 0x000A0005, 0x000D0000, 0x000D0001, 0x000D0002, 0x000A0006, 0x000A0007,
    0x000A0008, 0x000A0009, 0x000A000A, 0x000A000B, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
#else
#define COMMON_ITEM_SHOP_STOCK                                                                                                                                           \
    0x000A0003, 0x000A0004, 0x000A0005, 0x000D0000, 0x000D0001, 0x000D0002, 0x000A0006, 0x000A0007, 0x000A0008, 0x000A0009, 0x000A000A, 0x000A000B

#define SHOP_BANE_SCROLLS 0x000B002A, 0x000B002B, 0x000B002C, 0x000B002D, 0x000B002E, 0x000B002F

static int itemShopItemList_01[ShopStockSlots] = {
    0x000A0000, 0x000A0012, COMMON_ITEM_SHOP_STOCK, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

static int itemShopItemList_02[ShopStockSlots] = {
    0x000A0000, 0x000A0012, COMMON_ITEM_SHOP_STOCK, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

static int itemShopItemList_03[ShopStockSlots] = {
    0x000A0001, 0x000A0012, 0x000A0013, COMMON_ITEM_SHOP_STOCK, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};
#endif

#ifdef VERSION_JP
static int itemShopItemList_04[24] = {
    0x000A0001, 0x000A0012, 0x000A0003, 0x000A0004, 0x000A0005, 0x000D0000, 0x000D0001, 0x000D0002, 0x000A0006, 0x000A0007,
    0x000A0008, 0x000A0009, 0x000A000A, 0x000A000B, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
#elif defined(VERSION_US)
static int itemShopItemList_04[ShopStockSlots] = {
    0x000A0002, 0x000A0012, 0x000A0013, COMMON_ITEM_SHOP_STOCK, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};
#else
static int itemShopItemList_04[ShopStockSlots] = {
    0x000A0017, 0x000A0012, 0x000A0013, COMMON_ITEM_SHOP_STOCK, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};
#endif

#ifdef VERSION_JP
static int itemShopItemList_05[24] = {
    0x000A0002, 0x000A0014, 0x000A0003, 0x000A0004, 0x000A0005, 0x000D0000, 0x000D0001, 0x000D0002, 0x000A0006, 0x000A0007,
    0x000A0008, 0x000A0009, 0x000A000A, 0x000A000B, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

int* itemShopItemList[5] = { itemShopItemList_01, itemShopItemList_02, itemShopItemList_03, itemShopItemList_04, itemShopItemList_05 };

static int equipShopItemList_01[24] = {
    0x00000002, 0x00000003, 0x00010003, 0x00020001, 0x00020002, 0x00030003, 0x00040002, 0x00050001, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

static int equipShopItemList_02[24] = {
    0x00000006, 0x00000007, 0x00010006, 0x00020006, 0x00020007, 0x00030006, 0x00040005, 0x00050006, 0x00060001, 0x00060015,
    0x00060029, 0x00070002, 0x00070016, 0x0007002A, 0x00080001, 0x00080015, 0x00080029, 0x00090002, 0x00090016, 0x0009002A,
    -1, -1, -1, -1,
};

static int equipShopItemList_03[24] = {
    0x00060008, 0x0006001C, 0x0007001C, 0x0009001C, 0x00000014, 0x00010013, 0x0000003C, 0x00020050, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

static int equipShopItemList_04[24] = {
    0x0006000B, 0x0007000B, 0x0007000B, 0x0008001F, 0x00000023, 0x00020028, 0x00030023, 0x00040023, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

static int equipShopItemList_05[24] = {
    0x00090011, 0x00080011, 0x00070025, 0x00090025, 0x0000002D, 0x0001002D, 0x00020033, 0x0005002D, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

int* equipShopItemList[5] = { equipShopItemList_01, equipShopItemList_02, equipShopItemList_03, equipShopItemList_04, equipShopItemList_05 };
#else
static int itemShopItemList_05[ShopStockSlots] = {
    0x000A0002, 0x000A0012, 0x000A0013, 0x000A0014, COMMON_ITEM_SHOP_STOCK, -1, -1, -1, -1, -1, -1, -1, -1,
};

int* itemShopItemList[sMerchantServerCount] = {
    itemShopItemList_01, itemShopItemList_02, itemShopItemList_03, itemShopItemList_04, itemShopItemList_05,
};

static int equipShopItemList_01[ShopStockSlots] = {
    0x00000002, 0x00000003, 0x00010003, 0x00020001, 0x00020002, 0x00030003, 0x00040002, 0x00050001, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

static int equipShopItemList_02[ShopStockSlots] = {
    0x00000006, 0x00000007, 0x00010006, 0x00020006, 0x00020007, 0x00030006, 0x00040005, 0x00050006, 0x00060001, 0x00060015, 0x00060029, 0x00070002,
    0x00070016, 0x0007002A, 0x00080001, 0x00080015, 0x00080029, 0x00090002, 0x00090016, 0x0009002A, -1,         -1,         -1,         -1,
};

static int equipShopItemList_03[ShopStockSlots] = {
    0x00000011, 0x00000012, 0x0000003C, 0x00010012, 0x00020017, 0x00020018, 0x00020050, 0x00030012, 0x00040012, 0x00050012, 0x00060006, 0x0006001B,
    0x0006002E, 0x00070006, 0x0007001B, 0x0007002E, 0x00080006, 0x0008001B, 0x0008002E, 0x00090006, 0x0009001B, 0x0009002E, -1,         -1,
};

static int equipShopItemList_04[ShopStockSlots] = {
    0x0000001E, 0x0000001F, 0x00000020, 0x00010020, 0x00020029, 0x0002002A, 0x0002002B, 0x00030020, 0x00040020, 0x00050020, 0x0006000A, 0x0006001E,
    0x00060032, 0x0007000A, 0x0007001E, 0x00070032, 0x0008000A, 0x0008001E, 0x00080032, 0x0009000A, 0x0009001E, 0x00090032, -1,         -1,
};

static int equipShopItemList_05[ShopStockSlots] = {
    0x00000028, 0x00000029, 0x0000002A, 0x0001002A, 0x00020036, 0x00020037, 0x00020038, 0x0003002A, 0x0004002A, 0x0005002A, 0x0006000E, 0x00060022,
    0x00060036, 0x0007000E, 0x00070022, 0x00070036, 0x0008000E, 0x00080022, 0x00080036, 0x0009000E, 0x00090022, 0x00090036, -1,         -1,
};

int* equipShopItemList[sMerchantServerCount] = {
    equipShopItemList_01, equipShopItemList_02, equipShopItemList_03, equipShopItemList_04, equipShopItemList_05,
};
#endif

#ifdef VERSION_JP
static int magicShopItemList_01[25] = {
    0x000B0038, 0x000B0039, 0x000B002A, 0x000B002B, 0x000B002C, 0x000B002D, 0x000B002E, 0x000B002F, 0x000B0000, 0x000B0006,
    0x000B000C, 0x000B0012, 0x000B0018, 0x000B001E, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1,
};

static int magicShopItemList_02[25] = {
    0x000B0038, 0x000B0039, 0x000B002A, 0x000B002B, 0x000B002C, 0x000B002D, 0x000B002E, 0x000B002F, 0x000B0001, 0x000B0007,
    0x000B000D, 0x000B0013, 0x000B0019, 0x000B001F, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1,
};

static int magicShopItemList_03[24] = {
    0x000B0000, 0x000B0001, 0x000B0002, 0x000B0003, 0x000B0004, 0x000B0005, 0x000B0006, 0x000B0007, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
#elif defined(VERSION_US)
static int magicShopItemList_01[] = {
    0x000B0038, 0x000B0039, SHOP_BANE_SCROLLS, 0x000B0000, 0x000B0006, 0x000B000C, 0x000B0012, 0x000B0018, 0x000B001E, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

static int magicShopItemList_02[] = {
    0x000B0038, 0x000B0039, SHOP_BANE_SCROLLS, 0x000B0001, 0x000B0007, 0x000B000D, 0x000B0013, 0x000B0019, 0x000B001F, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

static int magicShopItemList_03[ShopStockSlots] = {
    0x000B0038, 0x000B003A, 0x000B0025, 0x000B0027, 0x000B0002, 0x000B0003, 0x000B0008, 0x000B0009, 0x000B000E, 0x000B000F, 0x000B0014, 0x000B0015,
    0x000B001A, 0x000B001B, 0x000B0020, 0x000B0021, -1,         -1,         -1,         -1,         -1,         -1,         -1,         -1,
};
#else
static int magicShopItemList_01[ShopStockSlots] = {
    0x000B0038, 0x000B0039, SHOP_BANE_SCROLLS, 0x000B0000, 0x000B0006, 0x000B000C, 0x000B0012, 0x000B0018, 0x000B001E, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

static int magicShopItemList_02[ShopStockSlots] = {
    0x000B0038, 0x000B0039, SHOP_BANE_SCROLLS, 0x000B0001, 0x000B0007, 0x000B000D, 0x000B0013, 0x000B0019, 0x000B001F, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

static int magicShopItemList_03[ShopStockSlots] = {
    0x000B0038, 0x000B003A, SHOP_BANE_SCROLLS, 0x000B0002, 0x000B0003, 0x000B0008, 0x000B0009, 0x000B000E, 0x000B000F, 0x000B0014,
    0x000B0015, 0x000B001A, 0x000B001B,        0x000B0020, 0x000B0021, -1,         -1,         -1,         -1,
};
#endif

#ifdef VERSION_JP
static int magicShopItemList_04[24] = {
    0x000B0000, 0x000B0001, 0x000B0002, 0x000B0003, 0x000B0004, 0x000B0005, 0x000B0006, 0x000B0007, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

static int magicShopItemList_05[24] = {
    0x000B0000, 0x000B0001, 0x000B0002, 0x000B0003, 0x000B0004, 0x000B0005, 0x000B0006, 0x000B0007, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};

int* magicShopItemList[5] = { magicShopItemList_01, magicShopItemList_02, magicShopItemList_03, magicShopItemList_04, magicShopItemList_05 };
#else
static int magicShopItemList_04[ShopStockSlots] = {
    0x000B0038, 0x000B003A, SHOP_BANE_SCROLLS, 0x000B0004, 0x000B0005, 0x000B000A, 0x000B000B, 0x000B0010, 0x000B0011, 0x000B0016,
    0x000B0017, 0x000B001C, 0x000B001D,        0x000B0022, 0x000B0023, -1,         -1,         -1,         -1,
};

static int magicShopItemList_05[ShopStockSlots] = {
    0x000B0038, 0x000B003B, SHOP_BANE_SCROLLS, 0x000B003C, 0x000B003D, 0x000B003E, 0x000B003F, 0x000B0040, 0x000B0041, 0x000B0042,
    0x000B0043, 0x000B0044, 0x000B0045,        0x000B0046, 0x000B0047, -1,         -1,         -1,         -1,
};

int* magicShopItemList[sMerchantServerCount] = {
    magicShopItemList_01, magicShopItemList_02, magicShopItemList_03, magicShopItemList_04, magicShopItemList_05,
};
#endif
