#ifndef FELLOW_H
#define FELLOW_H

#include "source/spcchar.h"

class ccFellow : public ccSpcChar {
public:
    /* 0x1E4 bit 0 */ unsigned char followSW : 1;
    /* 0x1E4 bit 1 */ unsigned char targetFlag : 1;
    /* 0x1E8 */ int dispWait;
    /* 0x1EC */ int atkDellay;
    /* 0x1F0 */ float distTg;
    /* 0x1F4 */ float dircTg;
    /* 0x1F8 */ float hitZOffset;
    /* 0x200 */ sceVu0FVECTOR diskOffset;
    /* 0x210 */ sceVu0FVECTOR movePos;
    /* 0x220 */ char** motionTbl;

    ccFellow()
    {
    }
    ~ccFellow();
    void Initialize(char** mtbl);
    void SetTargetDirc();
    void Action();
    virtual void Brains()
    {
    }
    virtual void Move();
    virtual void Privately()
    {
    }
    virtual void Main();
    virtual int Attack(ccChar* tp, int strategy);
    virtual void Influence();
    virtual void CheckNote(ccAnmNote* note);
    virtual int UseSkill(int sid, ccChar* tp);
}; /* size 0x230 */

void ccFellowCheckNote(ccAnmNote* note);
void fellowsAffectFunc(ccChar* p);

// Number of fellow definitions; valid character IDs are 1..ccFellowCount().
int ccFellowCount();
// Spawns party character `id` (1-based); returns 0 for an unknown ID.
ccSpcChar* ccFellowStart(int id, int listNum, int cmd);

#endif
