#line 2 "D:\\usr\\RpgUS\\prog\\source\\party.cpp"
#include "source/party.h"
#include "source/player.h"
#include "source/spc.h"
#include "source/spcchar.h"

ccParty ccPartyManager;
int partyStrategy;

#line 27
void ccParty::InitParty()
{
    int i;



    num = 1;
    memberChar[0] = plw.pw;
    memberID[0] = (unsigned short)ccGetCharParam(0)->base.id;

    for (i = 1; i < 3; i++) {
        memberChar[i] = 0;
        memberID[i] = -1;
    }
}

#line 45
int ccParty::AddMember(int spcID)
{
    int i;


    for (i = 0; i < 3; i++) {
        if (memberID[i] == -1) {

            memberChar[i] = inviteSpc(spcID);


            if (memberChar[i] == 0) { return -1; }

            memberID[i] = (unsigned short)spcID;

            num++;
            return i;
        }
    }

    return -1;
}

#line 70
void ccParty::DelMember(int listNum)
{



    if (listNum > 0) {


        if (memberID[listNum] != -1) {

            memberChar[listNum] = 0;


            disbandSpc(memberID[listNum]);



            memberID[listNum] = -1;
            num--;
        } } }

#line 108
int ccParty::CheckMemberID(int spcID)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (memberID[i] == (unsigned short)spcID) { return i; }
    }

    return -1;
}

#line 145
int getPartyMenberID(int n)
{
    return ccPartyManager.memberID[n];
}

#line 152
ccChar* getPartyMenberChar(int n)
{
    return ccPartyManager.memberChar[n];
}

#line 159
int getPartyMenberNum()
{
    return ccPartyManager.num;
}

inline int ccParty::CheckAnnihilation()
{
    int n;
    int i;
    int dead;

    n = num;
    i = 0;
    dead = 0;
    for (; i < 3; i++) {
        ccChar* c = memberChar[i];

        if (c) {
            int d = c->condition.dead;

            if (d != 0 && d != 5) {
                dead++;
            }
        }
    }

    return dead == n;
}

#line 166
unsigned char checkPartyAnnihilation()
{
    return ccPartyManager.CheckAnnihilation();


}

// Mutation: the party size less the members CheckAnnihilation counts as dead.
inline int ccParty::GetAliveNum()
{
    int n;
    int i;
    int dead;

    n = num;
    i = 0;
    dead = 0;
    for (; i < 3; i++) {
        ccChar* c = memberChar[i];

        if (c) {
            int d = c->condition.dead;

            if (d != 0 && d != 5) {
                dead++;
            }
        }
    }

    return n - dead;
}

int getPartyAliveNum()
{
    return ccPartyManager.GetAliveNum();
}

#line 182
int checkPartyMenberNum(int n)
{
    return ccPartyManager.CheckMemberID(n);
}

#line 188
void resignParty(int spcID)
{
    int listNum;

    listNum = ccPartyManager.CheckMemberID(spcID);
    if (listNum != -1) { ccPartyManager.DelMember(listNum); }
}
