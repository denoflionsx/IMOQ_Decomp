#ifndef SHOPLIST_H
#define SHOPLIST_H

enum {
    ShopStockSlots = 24
};

const int* ccGetShopStock(int volume, int server, int shop);

#endif
