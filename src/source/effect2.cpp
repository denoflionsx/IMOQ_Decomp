#include "include_asm.h"

#include "source/effect2.h"
#include "source/particle.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "source/world_man.h"

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", effElementGeneratorTbl);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", effElementFFTbl);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit1326_5ED510);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit1343_5ED520);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit1351_5ED530);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit1506_5ED540);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit1566_5ED550);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit1665_5ED560);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit1732_5ED570);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit2498);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit2703);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit3197);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit3472);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit3524_5ED5F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit3643);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit3811);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit3928);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit4191);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit4381);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit4522);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit4839);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5114);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5409);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5604);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5749);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5984);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6412);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6522);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6628);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6762);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6767);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6880);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit7533);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit7534);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit7559);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit7602);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit7603);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit7633);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit7852);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", ccElementShock__FPfi);
ccEffectElementManager::ccEffectElementManager()
{
    for (int i = 0; i < 1024; i++) {
        m_effTbl[i] = 0;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__22ccEffectElementManagerFv);
ccEffectElement::~ccEffectElement()
{
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__22ccEffectElementManagerFv);
// Fades the transparency from s to e over t frames; a non-positive t sets e at once.
void ccAnimateObject::SetFade(float s, float e, float t)
{
    if (t <= 0.0f) {
        m_transparency = e;
    }
    else {
        m_startFade = s;
        m_endFade = e;
        m_fadeSpd = (e - s) / t;
        m_transparency = s;
        m_fadeFlag = 1;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", AnimateFade__15ccAnimateObjectFv);
void ccAnimateObject::SetScaleAnm(float s, float e, float t)
{
    sceVu0FVECTOR sv;
    sceVu0FVECTOR ev;

    sv[0] = sv[1] = sv[2] = s;
    sv[3] = 1.0f;
    ev[0] = ev[1] = ev[2] = e;
    ev[3] = 1.0f;
    SetScaleAnm(sv, ev, t);
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", SetScaleAnm__15ccAnimateObjectFPfPff);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", AnimateScale__15ccAnimateObjectFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", AnimateSpeed__15ccAnimateObjectFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", AnimatePos__15ccAnimateObjectFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__13ccFallElementFP7ccSkillii);
ccMoveElement::~ccMoveElement()
{
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__13ccFallElementFv);
ccDrawElement::~ccDrawElement()
{
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__13ccFallElementFv);
// Counts down the element's life, then draws it.
void ccDrawElement::Main()
{
    if (m_life >= 0) {
        if (m_life-- == 0) {
            m_delFlag = 1;
        }
    }
    Draw();
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Shock__13ccFallElementFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__20ccThunderFallElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__20ccThunderFallElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__20ccThunderFallElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Shock__20ccThunderFallElementFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__20ccConvergenceElementFP7ccSkillii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__20ccConvergenceElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__20ccConvergenceElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", MoveSE__20ccConvergenceElementFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", ShockSE__20ccConvergenceElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Shock3__20ccConvergenceElementFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Shock4__20ccConvergenceElementFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__22ccSummonsSystemElementFP7ccSkillii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__22ccSummonsSystemElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__22ccSummonsSystemElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__25ccDarkUpheavalMngrElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__25ccDarkUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__25ccDarkUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Entry__25ccDarkUpheavalMngrElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__24ccIceUpheavalMngrElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__24ccIceUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Delete__24ccIceUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__24ccIceUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Level3__24ccIceUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Level4__24ccIceUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Entry__24ccIceUpheavalMngrElementFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _SetupLevel3__24ccIceUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _SetupLevel4__24ccIceUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__25ccTreeUpheavalMngrElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__25ccTreeUpheavalMngrElementFv);
void ccTreeUpheavalMngrElement::Main()
{
    if (ccSkillEntryCheck(m_skillPtr)) {
        sceVu0CopyVector(m_tPos, m_skillPtr->tPos);
    }
    if (m_level == 3) {
        _Level3();
    }
    else {
        _Level4();
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Level3__25ccTreeUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Level4__25ccTreeUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _EntryLevel4__25ccTreeUpheavalMngrElementFi);
// Level 3 needs no extra setup.
void ccTreeUpheavalMngrElement::_SetupLevel3()
{
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit3289);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _SetupLevel4__25ccTreeUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__25ccSoilUpheavalMngrElementFv);
void ccSoilUpheavalMngrElement::Main()
{
    if (ccSkillEntryCheck(m_skillPtr)) {
        sceVu0CopyVector(m_tPos, m_skillPtr->tPos);
    }
    if (m_level == 3) {
        _Level3();
    }
    else {
        _Level4();
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Level3__25ccSoilUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Level4__25ccSoilUpheavalMngrElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Entry__25ccSoilUpheavalMngrElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__19ccFireSummonElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__19ccFireSummonElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__19ccFireSummonElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__21ccWaterSummonsElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__Q221ccWaterSummonsElement9ELEMENT_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__Q221ccWaterSummonsElement9ELEMENT_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__21ccWaterSummonsElementFv);
void ccWaterSummonsElement::Main()
{
    if (ccSkillEntryCheck(m_skillPtr)) {
        sceVu0CopyVector(m_tPos, m_skillPtr->tPos);
    }
    if (m_level == 3) {
        Level3();
    }
    else {
        Level4();
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Level3__21ccWaterSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Level4__21ccWaterSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__23ccThunderSummonsElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__Q223ccThunderSummonsElement9THUNDER_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__Q223ccThunderSummonsElement9THUNDER_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__23ccThunderSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _EntryThunder__23ccThunderSummonsElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Init__23ccThunderSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__23ccThunderSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__20ccDarkSummonsElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__Q220ccDarkSummonsElement6BALL_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__Q220ccDarkSummonsElement6BALL_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__Q220ccDarkSummonsElement9ELEMENT_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__Q220ccDarkSummonsElement9ELEMENT_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__20ccDarkSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", CalcSplinePoint__20ccDarkSummonsElementFPQ220ccDarkSummonsElement6BALL_T);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__20ccDarkSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", EntryBall__20ccDarkSummonsElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", EntryBat__20ccDarkSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__20ccSoilSummonsElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__Q220ccSoilSummonsElement9ELEMENT_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__Q220ccSoilSummonsElement9ELEMENT_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__20ccSoilSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__20ccSoilSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__20ccTreeSummonsElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__Q220ccTreeSummonsElement8NEEDLE_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__Q220ccTreeSummonsElement8NEEDLE_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__20ccTreeSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__20ccTreeSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__22ccGoblinSummonsElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__Q222ccGoblinSummonsElement9ELEMENT_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__Q222ccGoblinSummonsElement9ELEMENT_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__Q222ccGoblinSummonsElement6STAR_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__Q222ccGoblinSummonsElement6STAR_TFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__22ccGoblinSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__22ccGoblinSummonsElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _EntryElement__22ccGoblinSummonsElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__20ccMagicCircleElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__20ccMagicCircleElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__20ccMagicCircleElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__18ccLightBallElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Init__18ccLightBallElementFPfs);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit3291);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit4670);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5107);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5108);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5109);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5110);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5111);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5112);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5113);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5172);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__17ccDarkHandElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__17ccDarkHandElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__17ccDarkHandElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__17ccDarkBallElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__17ccDarkBallElementFv);
void ccDarkBallElement::Draw()
{
    ccEff* eff = m_effDark;

    eff->scaleX = eff->scaleY = m_scale[0];
    eff->Draw(m_pos, 0);
    if (m_proccess++ == 0) {
        m_gpStar->pauseFlag = 0;
    }
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5565);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__13ccFireElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__13ccFireElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__13ccFireElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__15ccNeedleElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__15ccNeedleElementFv);
void ccNeedleElement::Draw()
{
    ccClump* cmp = m_needle;

    cmp->SetMatrix_PosRotZYXScale(m_pos, m_dirc, m_scale);
    cmp->SetTransparency(m_transparency);
    cmp->Draw();
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5600);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5601);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5602);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5603);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__13ccStarElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__13ccStarElementFv);
// Draws the star and spins it a fifteenth of a turn per frame.
void ccStarElement::Draw()
{
    float rot;
    ccEff* eff = &m_star;

    eff->scaleX = eff->scaleY = m_scale[0];
    eff->transparency = m_transparency;
    eff->rotate = m_dirc[1];
    eff->Draw(m_pos, 0);
    rot = m_dirc[1];
    rot += 0.20943952f;
    if (rot > 3.1415927f) {
        rot -= 6.2831855f;
    }
    m_dirc[1] = rot;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__13ccRockElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__13ccRockElementFv);
void ccRockElement::Draw()
{
    ccClump* cmp = m_cmpRock;

    cmp->SetMatrix_PosRotZYXScale(m_pos, m_dirc, m_scale);
    cmp->SetTransparency(m_transparency);
    cmp->Draw();
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5745);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5746);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5747);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5748);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__13ccDarkElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__13ccDarkElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__13ccDarkElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__16ccThunderElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__16ccThunderElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__16ccThunderElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__12ccIceElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__12ccIceElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__12ccIceElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__13ccRingElementFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5925);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5975);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5976);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5977);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5978);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5979);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5980);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5981);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5982);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit5983);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", SetModel__13ccRingElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__13ccRingElementFPfPfPfi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__13ccRingElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__17ccFireBallElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__17ccFireBallElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__17ccFireBallElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__19ccPlasmaBallElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__19ccPlasmaBallElementFv);
void ccPlasmaBallElement::Draw()
{
    ccAnm* anm = m_anmBall;

    anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale(m_pos, m_dirc, m_scale);
    anm->localtp = m_transparency;
    anm->Draw();
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__21ccSoilUpheavalElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__21ccSoilUpheavalElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__21ccTreeUpheavalElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__21ccTreeUpheavalElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__21ccTreeUpheavalElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__16ccBlantchElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__16ccBlantchElementFv);
void ccBlantchElement::Draw()
{
    ccClump* cmp = m_cmpTree;

    cmp->SetMatrix_PosRotZYXScale(m_pos, m_dirc, m_scale);
    cmp->SetTransparency(m_transparency);
    cmp->Draw();
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6408);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6409);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6410);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6411);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6519);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6520);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6521);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__16ccDarkBatElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__16ccDarkBatElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__16ccDarkBatElementFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6758);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6759);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6760);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6761);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6763);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6764);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6765_6AC510);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6766);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__16ccExplodeElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__16ccExplodeElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__16ccExplodeElementFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6828);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6829);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6830);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6831);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6832);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6833);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6873);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6874);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6875);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6876);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6877);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6878);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/effect2", lit6879);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__19ccEnergyGrowElementFPfPfPfPfi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__19ccEnergyGrowElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__19ccEnergyGrowElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Entry__19ccEnergyGrowElementFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__15ccBubbleElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__15ccBubbleElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__15ccBubbleElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", ccFallElementGenerate__FP7ccSkillii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__16ccTornadeElementFP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__16ccTornadeElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Level3__16ccTornadeElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", _Level4__16ccTornadeElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", ccConvergenceElementGenerate__FP7ccSkillii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", effSummonRingElement__FPfPfi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", effEnergyGrow__FPfPfPfPfPfii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", effExplode3__FPfPffi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", effThunderShock__FPfi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", ccSummonsElementGenerate__FP7ccSkillii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", ccUpheavalElementGenerate__FP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", ccSkillTornadeElementsGenerate__FP7ccSkilli);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__20ccThunderBoltElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __ct__20ccThunderBoltElementFPfifiP16ccEffThunderData);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", UnitPoint__20ccThunderBoltElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", SetBreakPoint__20ccThunderBoltElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__20ccThunderBoltElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__24ccResistantShieldElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__24ccResistantShieldElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", effResistantShield__FP6ccCharii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", effResistantShield__FP6ccChariPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__20ccThunderBoltElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__16ccTornadeElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Main__19ccEnergyGrowElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", __dt__21ccSoilUpheavalElementFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/effect2", Draw__18ccLightBallElementFv);
