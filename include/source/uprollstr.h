// Strings that roll up the screen, such as damage numbers over characters
// (source/uprollstr.cpp). Layouts from the game's DWARF info
// (docs/dwarf/source/uprollstr.h).
#ifndef UPROLLSTR_H
#define UPROLLSTR_H

class ccChar;

class ccUprollStrLine {  // size 0x2c
public:
    /* 0x00 */ char str[16];
    /* 0x10 */ int color;
    /* 0x14 */ int alphaCnt;
    /* 0x18 */ signed short alpha;
    /* 0x1A */ signed short lx;
    /* 0x1C */ signed short ly;
    /* 0x1E */ signed short addly;
    /* 0x20 */ signed short ftype;
    /* 0x24 */ float sx;
    /* 0x28 */ float sy;
};
typedef char check_size_ccUprollStrLine[sizeof(ccUprollStrLine) == 0x2c ? 1 : -1];

class ccUprollStr {  // size 0x2cc
public:
    /* 0x000 */ ccUprollStrLine line[16];
    /* 0x2C0 */ signed short lineNum;
    /* 0x2C2 */ signed short lineTop;
    /* 0x2C4 */ signed short x;
    /* 0x2C6 */ signed short y;
    /* 0x2C8 */ unsigned char dispSw;

    ccUprollStr();
    void AddStr(const char* str, int fontColor, int fontType, float _sx, float _sy);
    void Draw();
    void Ctrl();

    // Inline: the game stores both after computing them. The name is ours.
    void SetPos(int x, int y)
    {
        this->x = x;
        this->y = y;
    }
};
typedef char check_size_ccUprollStr[sizeof(ccUprollStr) == 0x2cc ? 1 : -1];

// A node of a circular doubly linked list.
class ccList2 {  // size 0x8
public:
    /* 0x00 */ ccList2* before;
    /* 0x04 */ ccList2* next;

    ccList2()
    {
        before = this;
        next = this;
    }
    ~ccList2()
    {
        next->before = before;
        before->next = next;
    }
    // Links this node in after r. The name is ours.
    void Insert(ccList2* r)
    {
        next = r->next;
        before = r;
        r->next->before = this;
        r->next = this;
    }
};
typedef char check_size_ccList2[sizeof(ccList2) == 0x8 ? 1 : -1];

// The rolling strings over one character.
class ccDamUprStr {  // size 0x2d8
public:
    /* 0x000 */ ccList2 list;
    /* 0x008 */ ccChar* ch;
    /* 0x00C */ ccUprollStr uproll;

    static ccList2 root;

    ccDamUprStr()
    {
        list.Insert(&root);
        ch = 0;
    }

    static void ResetAll();
    static void CtrlAll();
    static void DrawAll();
    static ccDamUprStr* AddStr(const char* str, int col, int ftype, ccChar* ch, float sx, float sy);
};
typedef char check_size_ccDamUprStr[sizeof(ccDamUprStr) == 0x2d8 ? 1 : -1];

int ccConditionIconNum(ccChar* cmnd);

#endif
