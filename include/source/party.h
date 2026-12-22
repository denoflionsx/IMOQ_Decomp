#ifndef PARTY_H
#define PARTY_H

#include <iterator>

class ccChar;

class ccParty {
public:
    /* 0x00 */ ccChar* memberChar[3];
    /* 0x0C */ int memberID[3];
    /* 0x18 */ int num;

    // Event scripts name members 1-3 (code -1..-3), so slot 3 is asked for: outside 0-2 there is
    // no member (retail read past the array: memberID[0] as a null pointer)
    ccChar* GetMemberChar(int n)
    {
        return n >= 0 && n < std::ssize(memberChar) ? memberChar[n] : nullptr;
    }

    int GetMemberID(int n)
    {
        return n >= 0 && n < std::ssize(memberID) ? memberID[n] : -1;
    }

    int GetNum()
    {
        return num;
    }

    void InitParty();
    int AddMember(int spcID);
    void DelMember(int listNum);
    int CheckMemberID(int spcID);
    int CheckAnnihilation();
    int GetAliveNum();
}; /* size 0x1c */
static_assert(sizeof(ccParty) == 0x1c);

extern ccParty ccPartyManager;

int getPartyMenberID(int n);
ccChar* getPartyMenberChar(int n);
int getPartyMenberNum();
unsigned char checkPartyAnnihilation();
int getPartyAliveMemberNum();
int checkPartyMenberNum(int n);
void resignParty(int spcID);

#endif
