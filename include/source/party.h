// The player's party: up to three members (source/party.cpp). Generated from
// the game's DWARF info by tools/dwarf_class.py.
#ifndef PARTY_H
#define PARTY_H


class ccChar;

class ccParty {  // size 0x1c
public:
    /* 0x00 */ ccChar *memberChar[3];
    /* 0x0C */ int memberID[3];
    /* 0x18 */ int num;

    void InitParty();
    int AddMember(int spcID);
    void DelMember(int listNum);
    int CheckMemberID(int spcID);
    int CheckAnnihilation();
};
typedef char check_size_ccParty[sizeof(ccParty) == 0x1c ? 1 : -1];

extern ccParty ccPartyManager;

int getPartyMenberID(int n);
ccChar* getPartyMenberChar(int n);
int getPartyMenberNum();
unsigned char checkPartyAnnihilation();
int checkPartyMenberNum(int n);
void resignParty(int spcID);

#endif
