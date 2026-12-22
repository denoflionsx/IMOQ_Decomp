void KyviaCore::Action()
{
    int KillFlg;
    unsigned char Gcheck;
    int i;
    ccChar* ch;
    int aws;
    ccParticleGenerator* gp;

    switch (actNum) {
    case 0:
        break;
    case 1:
        if (anmStatus) {
            ChangeAction(0, 0, 4);
        }

        SpdDown(0.0f, 5.0f);
        break;
    case 2:
        if (anmStatus) {
            ChangeAction(0, 0, 4);
        }

        SpdDown(0.0f, 5.0f);
        break;
    case 3:
        CharHoldON(DiscPos, 5000, 5000);
        switch (actProccess) {
        case 0:
            AtkGomora();
            actProccess++;
            break;
        case 1:
            Gcheck = GetGomoraState();
            if (Gcheck) {
                ChangeAction(0, 1, 4);
            }
            SpdDown(0.0f, 5.0f);
            break;
        }
        break;
    case 4:
    case 5:
        break;
    case 21:
        EntryGomora();
        ChangeAction(0, 1, 4);
        break;
    case 20:
        StartGomora();
        ChangeAction(21, 3, 4);
        break;
    case 11:
        cheatHP = 0;
        anm->ApplyClump(clumpx, ccsc);
        ChangeAction(12, 3, 4);
        moveSpd = 0.0f;
        break;
    case 12:
        break;
    case 13:
        switch (actProccess) {
        case 0:
            anmw->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_xx11wave", 0), 0);
            actProccess++;
            break;
        case 1:
            if (actCount++ == 25) {
                for (i = 0; i < 3; i++) {
                    ch = ccPartyManager.GetMemberChar(i);
                    if (ch) {
                        ch->EntryAffect(this, 1, 10, 0, 0);
                    }
                }
            }
            aws = anmw->AnimateForward();
            anmw->SetMatrix_PosRotXYZ(pos, dirc);
            DrawParts(anmw, 0);
            if (aws) {
                ChangeAction(12, 3, 4);
            }
            break;
        }
        SpdDown(0.0f, 5.0f);
        break;
    case 14:
        switch (actProccess) {
        case 0:
            ccDeleteCmnd(this);
            KillFlg = KillGomora();
            if (!KillFlg) {
                actProccess++;
            }
            sceVu0CopyVector(DeadPos, pos);
            ZERO_VECTOR(DeadRot);
            sceVu0UnitMatrix(Mat);
            break;
        case 1:
            ZERO_VECTOR(OffSet);
            OffSet[2] = 200.0f;
            gp = new ccParticleGenerator(&CoreGenerator[1], &CoreGeneratorForceField[1], 0, 0, 0);
            gp->SyncPos(DeadPos);
            gp->syncRot = DeadRot;
            sceVu0CopyVector(gp->offset, OffSet);
            startParticleGenerator(gp);
            actProccess++;
            OffSet[2] = 0.0f;
            // Fall through.
        case 2:
            Alpha -= 0.02f;
            cameraGetRot(DeadRot, camID);
            if (actCount++ == 30) {
                gp = new ccParticleGenerator(&CoreGenerator[2], &CoreGeneratorForceField[1], 0, 0, 0);
                gp->SyncPos(DeadPos);
                gp->syncRot = DeadRot;
                sceVu0CopyVector(gp->offset, OffSet);
                startParticleGenerator(gp);
            }
            if (Alpha <= 0.0f) {
                Alpha = 0.0f;
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
                LifeFlg = 0;
#endif
                OnExit();
                ResetData();
#if KYVIA_STAGE == 1 || KYVIA_STAGE == 4
                ZERO_VECTOR(DeadPos);
#endif
#if KYVIA_STAGE == 1
                DeadFlg = 1;
                SetBaseParam(ccGetBossParam(12), &param);
#else
                SetBaseParam(ccGetBossParam(13), &param);
#endif
                ChangeAction(0, 1, 4);
            }
            break;
        }
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}

void KyviaCore::Main()
{
    ccChar* ch;
    int i;
    if (!exit) {
        CalcReal(0);

        CalcTargetInfo();

        ccTransPosW2P(centerPosP, centerPos);
        centerDist = ccGetDist(posP, centerPosP);
        centerDirc = ccGetDirc(posP, centerPosP);

        if (lockPlayer) {
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ch->EntryAffect(this, 5, 0x7FFF, 0, 0);
                }
            }

        }

        if (stop) {
            stopCount++;
            if (stopCount > 60) {
                stopCount = 0;
                stop = 0;
            }
            moveSpd = 0.0f;
        }
        else {
            stopCount = 0;
        }

        FadeCore();

        Think();

        Action();

        Move();

        if (bossCam) {
            bossCam->CamMain();
        }

        if (stageSW) {
            DrawStageEffect();
        }
        if (drawSW) {
            PreDrawAnm();
            setTransparency = transparency = Alpha;
            Draw();

            DrawAfterImages();
        }
        if (effSW) {
            DrawBossEffect();
        }
        Slave();
    }
}

void KyviaCore::Think()
{
    if (StFlg == 1) {
        if (Alpha == 0.0f) {
            sceVu0FVECTOR InitPos;
            sceVu0FMATRIX InitMat;
            ccParticleGenerator* gp;
            sceVu0UnitMatrix(InitMat);
            ZERO_VECTOR(InitPos);

            InitPos[1] = 500.0f;
            sceVu0RotMatrixZ(InitMat, InitMat, ccRandF(3.1415927f));
            sceVu0ApplyMatrix(InitPos, InitMat, InitPos);
            sceVu0AddVector(pos, InitPos, DiscPos);

            OnDraw();

            gp = new ccParticleGenerator(CoreGenerator, CoreGeneratorForceField, 0, 0, 0);
            gp->SyncPos(pos);

            startParticleGenerator(gp);
#if KYVIA_STAGE == 1
            DeadFlg = 0;
#elif KYVIA_STAGE == 4
            ccEntryCmnd(this);
            ChangeAction(21, 0, 4);
#else
            LifeFlg = 1;
#endif
            SetSpPoint();
        }
        Alpha += 0.02f;
        if (Alpha >= 1.0f) {
            StFlg = 0;
            Alpha = 1.0f;
#if KYVIA_STAGE == 1
            ccEntryCmnd(this);
            ChangeAction(21, 0, 4);
#elif KYVIA_STAGE != 4
            ccEntryCmnd(this);
            if (!Gomorahold) {
                ChangeAction(21, 0, 4);
            }
#endif
        }
    }
    else {
        dirc[2] += 0.03f;
        if (dirc[2] > 3.1415927f) {
            dirc[2] -= 6.2831855f;
        }
        if (dirc[2] < -3.1415927f) {
            dirc[2] += 6.2831855f;
        }
    }
    switch (actNum) {
    case 0:
        if (!endFlg) {
            ActionEnd();
        }
        if (endFlg == 1) {
            ActionDecision();
        }
        if (!condition.hold) {
            SwitchActionPattern();
        }
        break;
    case 1:
        DmgCount++;
        break;
    case 2:
        DmgCount++;
        break;
    case 3:
    case 4:
    case 5:
    case 21:
    case 20:
    case 11:
    case 12:
    case 13:
    case 14:
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
    condition.hold = 0;
}

void KyviaCore::ThinkHEALTH()
{
    int test;
    int Check;
    int n;
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    unsigned char gomoFLg = 0;
#endif
    KyviaGomora* slv;

    if (timeMode == GomoraMode && GomoraLock == 1) {
        test = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
        if (KYVIA_STAGE == 3 || test < GomoraMeter) {
            ChangeAction(20, 0, 4);
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
            gomoFLg = 1;
#endif
        }
        GomoraMode = (KYVIA_STAGE == 4 ? rand() % 3 : abs(ccRand() % 3)) + 1;
        GomoraLock = 0;
    }
    if (DmgCount > (KYVIA_STAGE == 2 ? 180 : 200)) {
        tempState = CoreState;
        CoreState = 4;
    }
    if (0.8 * maxHP > HP) {
        CoreState = 1;
        GomoraMeter = 60;
        Dmgtime += 15;
        AtkMeter = 45;
    }
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    if (gomoFLg) {
        return;
    }
#endif
    if (ThinkLock) {
        AtkThink = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
        if (AtkThink < 80) {
            test = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
            if (test < AtkMeter) {
                slv = (KyviaGomora*)slaveCtrl[0];
                // Retail reads Check before its first assignment.
                Check = 0;
                for (n = 0; n < 5; n++) {
                    Check = Check || slv->LifeFlg;
                    slv++;
                }
                if (Check) {
                    ChangeAction(3, 3, 4);
                }
            }
        }
        else {
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
            kAtkFlg = 1;
#else
            *kAtkFlg = 1;
#endif
        }
        ThinkLock = 0;
    }
}

void KyviaCore::ThinkNORMAL()
{
    int test;
    int Check;
    int n;
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    unsigned char gomoFLg = 0;
#endif
    KyviaGomora* slv;

    if (timeMode == GomoraMode && GomoraLock == 1) {
        test = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
        ChangeAction(20, 0, 4);
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
        gomoFLg = 1;
#endif
        GomoraMode = (KYVIA_STAGE == 4 ? rand() % 3 : abs(ccRand() % 3)) + 1;
        GomoraLock = 0;
    }
    if (DmgCount > (KYVIA_STAGE == 2 ? 150 : 180)) {
        tempState = CoreState;
        CoreState = 4;
    }
    if (0.4 * maxHP > HP) {
        CoreState = 2;
        GomoraMeter = 80;
        Dmgtime += 30;
        AtkMeter = 60;
    }
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    if (gomoFLg) {
        return;
    }
#endif
    if (ThinkLock) {
        AtkThink = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
        if (AtkThink < 70) {
            test = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
            if (test < AtkMeter) {
                slv = (KyviaGomora*)slaveCtrl[0];
                // Retail reads Check before its first assignment.
                Check = 0;
                for (n = 0; n < 5; n++) {
                    Check = Check || slv->LifeFlg;
                    slv++;
                }
                if (Check) {
                    ChangeAction(3, 3, 4);
                }
            }
        }
        else {
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
            kAtkFlg = 1;
#else
            *kAtkFlg = 1;
#endif
        }
        ThinkLock = 0;
    }
}

void KyviaCore::ThinkDYING()
{
    int test;
    int Check;
    int n;
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    unsigned char gomoFLg = 0;
#endif
    KyviaGomora* slv;

    if (timeMode == GomoraMode && GomoraLock == 1) {
        test = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
        ChangeAction(20, 0, 4);
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
        gomoFLg = 1;
#endif
        GomoraMode = (KYVIA_STAGE == 4 ? rand() % 3 : abs(ccRand() % 3)) + 1;
        GomoraLock = 0;
    }
    if (DmgCount > 100) {
        tempState = CoreState;
        CoreState = 4;
    }
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    if (gomoFLg) {
        return;
    }
#endif
    if (ThinkLock) {
        AtkThink = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
        if (AtkThink < 50) {
            test = KYVIA_STAGE == 4 ? rand() % 101 : abs(ccRand() % 101);
            if (test < AtkMeter) {
                slv = (KyviaGomora*)slaveCtrl[0];
                // Retail reads Check before its first assignment.
                Check = 0;
                for (n = 0; n < 5; n++) {
                    Check = Check || slv->LifeFlg;
                    slv++;
                }
                if (Check) {
                    ChangeAction(3, 3, 4);
                }
            }
        }
        else {
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
            kAtkFlg = 1;
#else
            *kAtkFlg = 1;
#endif
        }
        ThinkLock = 0;
    }
}

void KyviaCore::ThinkESCAPE()
{
    switch (ThinkProccess) {
    case 0:
        TempTimeMode = timeMode;
        ThinkProccess++;
        TempTime = timeCount;

        timeCount = 5.0f * timeCount;

        ccDeleteCmnd(this);

        EscapeCou = 0;
        break;
    case 1:
        AFcou++;

        if (AFcou > AFtiming) {
            AFcou = 0;
        }
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
        sceVu0FVECTOR AnmPos;
        sceVu0FVECTOR AnmRot;
        sceVu0CopyVector(AnmPos, anm->matrix[3]);
        ZERO_VECTOR(AnmRot);
        if (AFcou == 1) {
            EntryAfterImageAnm(anm, AnmPos, AnmRot, &t);
        }
#else
        if (AFcou == 1) {
            EntryAfterImage(&t);
        }
#endif
        if (EscapeCou == 2) {
            CoreState = tempState;
            timeCount = TempTime;
            ThinkProccess = 0;
            DmgCount = 0;
            DmgWait = 0;
            ccEntryCmnd(this);
        }
        break;
    }
}

enum {
    CORE_HIDDEN = KYVIA_STAGE == 1 ? 6 : 5,
    CORE_IN,
    CORE_OUT
};

void KyviaCore::SetCoreState(int ste)
{
    switch (ste) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
#if KYVIA_STAGE == 1
    case 5:
#endif
    case CORE_HIDDEN:
        break;
    case CORE_IN:
        if (CoreState != CORE_IN) {
            FadeInGomora();
            CoreState = CORE_IN;
        }
        FadeFlg = 0;
        break;
    case CORE_OUT:
        // Retail uses || in both tests.
        if (CoreState != CORE_OUT || CoreState != CORE_HIDDEN) {
            tempState = CoreState;
        }
        if (CoreState != CORE_OUT || CoreState != CORE_HIDDEN) {
            timeFlg = 0.0f;
            ccDeleteCmnd(this);
            CoreState = CORE_OUT;
            FadeOutGomora();
        }
        FadeFlg = 0;
        break;
    }
    CoreState = ste;
}

void KyviaCore::SwitchActionPattern()
{
    if (DmgCount) {
        DmgWait++;
    }
    if (DmgWait == Dmgtime) {
        DmgCount = 0;
        DmgWait = 0;
    }

    switch (CoreState) {
    case 0:
        ThinkHEALTH();
        break;
    case 1:
        ThinkNORMAL();
        break;
    case 2:
        ThinkDYING();
        break;
    case 4:
        ThinkESCAPE();
        break;
    case CORE_HIDDEN:
    case CORE_IN:
    case CORE_OUT:
        return;
    }

    if (time > 1.0f) {
        time = 0.0f;
        timeMode++;
        if (CoreState == 4) {
            EscapeCou++;
        }
        ThinkLock = 1;
    }

    switch (timeMode) {
    case 1:

        MoveSpline(SpVec1, SpVec1, SpVec2, SpVec3);
        break;
    case 2:

        MoveSpline(SpVec1, SpVec2, SpVec3, SpVec4);
        break;
    case 3:

        MoveSpline(SpVec2, SpVec3, SpVec4, SpVec4);
        break;
    case 4:

        SetSpPoint();
        timeMode = 1;
        GomoraLock = 1;
        break;
    }

    if (timeFlg) {
        time += timeCount;
    }
}

int KyviaCore::KillGomora()
{
    int DeadCou = 0;
    KyviaGomora* slv = (KyviaGomora*)slaveCtrl[0];
    int i;
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->state != 2 && slv->state != 3) {
            slv->ChangeAction(14, 2, 4);
            DeadCou++;
        }
        slv++;
    }
    return DeadCou;
}

void KyviaCore::EntryGomora()
{
    KyviaGomora* slv;
    int i;
    if (Gomorahold) {
        return;
    }
    slv = (KyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->state == 2 || slv->state == 3) {
            slv->SetDiscPos(DiscPos);
            int id = -1;
            KyviaGomora* entry = (KyviaGomora*)slaveCtrl[0];
            for (int j = 0; j < slaveNum[0]; j++) {
                if (entry->CheckExit()) {
                    entry->SetMasterPos(&pos);
                    entry->OffExit();
                    entry->Order(1);
                    id = entry->CheckSlaveID();
                    break;
                }
                entry++;
            }
            NowGomoraNum = id;
            Gomorahold = 1;
            return;
        }
        slv++;
    }
}

void KyviaCore::SetSpPoint()
{
    sceVu0FVECTOR InitPos;
    sceVu0FVECTOR NewPos;
    sceVu0FVECTOR SetP;
    sceVu0FMATRIX InitMat;
    int MovePattern;
    sceVu0UnitMatrix(InitMat);
    ZERO_VECTOR(InitPos);
    ZERO_VECTOR(SetP);

    InitPos[1] = fabs(ccRandF(350.0f)) + fabs(ccRandF(150.0f));

    sceVu0ApplyMatrix(InitPos, InitMat, InitPos);
    sceVu0AddVector(NewPos, InitPos, DiscPos);

    sceVu0CopyVector(SpVec1, pos);
    sceVu0CopyVector(SpVec2, NewPos);
    sceVu0CopyVector(SpVec3, NewPos);
    sceVu0CopyVector(SpVec4, NewPos);

    MovePattern = KYVIA_STAGE == 4 ? rand() % 3 : abs(ccRand() % 3);
    switch (MovePattern) {
    case 0:
        SetP[0] = 100.0 + fabs(ccRandF(650.0f));
        SetP[1] = fabs(ccRandF(100.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(650.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = fabs(ccRandF(250.0f));
        SetP[1] = fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec4, SpVec4, SetP);
        break;
    case 1:
        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(650.0f));
        SetP[1] = -1.0 * fabs(ccRandF(500.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = 100.0 + fabs(ccRandF(650.0f));
        SetP[1] = 50.0 + fabs(ccRandF(100.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(650.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec4, SpVec4, SetP);
        break;
    case 2:
        SetP[0] = -1.0 * fabs(ccRandF(300.0f));
        SetP[1] = -1.0 * fabs(ccRandF(700.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = fabs(ccRandF(350.0f));
        SetP[1] = fabs(ccRandF(230.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(350.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec4, SpVec4, SetP);
        break;
    default:
        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(650.0f));
        SetP[1] = -1.0 * fabs(ccRandF(500.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = 100.0 + fabs(ccRandF(650.0f));
        SetP[1] = 50.0 + fabs(ccRandF(100.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(650.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec4, SpVec4, SetP);
        break;
    }
}

void KyviaCore::CharHoldON(float* Vec, int RangeX, int RangeY)
{
    ccChar* ch;
    float X;
    float Y;
    sceVu0FVECTOR pos;
    int i;

    for (i = 0; i < 3; i++) {
        ch = ccPartyManager.GetMemberChar(i);

        if (ch) {
            sceVu0CopyVector(pos, ch->pos);
            X = fabs(pos[0] - Vec[0]);
            Y = fabs(pos[1] - Vec[1]);
            if (X < RangeX && Y < RangeY) {
                ch->EntryAffect(this, 5, -1, 0, 0);
            }
        }
    }
}

unsigned char KyviaCore::GetGomoraState()
{
    unsigned char Gomorastate = 0;
    int GomoraActNum;
    KyviaGomora* slv = static_cast<KyviaGomora*>(slaveCtrl[0]);
    for (int i = 0; i < slaveNum[0]; i++) {
        GomoraActNum = slv->actNum;
        if (GomoraActNum == 0 || GomoraActNum == 14) {
            Gomorastate = 1;
        }
        else {
            return 0;
        }
        slv++;
    }
    return Gomorastate;
}

int KyviaCore::GetActNum()
{
    int check = 0;

    unsigned char Gcheck = GetGomoraState();

    if (actNum == 0 || actNum == 14) {
        check = 1;
    }

    return check && Gcheck;
}

void KyviaCore::ActionEnd()
{
    endFlg = 1;
    NO++;
}

void KyviaCore::ActionDecision()
{
    int CharFlg;
    do {
        CharFlg = ccRand() % 11;
        targetChar = SelectTarget(CharFlg, 999999.0f);
    } while (!targetChar);
}

void KyviaCore::MoveSpline(float* point1, float* point2, float* point3, float* point4)
{
    float b1;
    float b2;
    float b3;
    float b4;

    b1 = -0.5f * (time * (time * time)) + time * time - 0.5f * time;
    b2 = 1.0f + (1.5f * (time * (time * time)) + -2.5f * time * time);
    b3 = 0.5f * time + (-1.5f * (time * (time * time)) + 2.0f * time * time);
    b4 = 0.5f * (time * (time * time)) - 0.5f * time * time;

    pos[0] = point1[0] * b1 + point2[0] * b2 + point3[0] * b3 + point4[0] * b4;
    pos[1] = point1[1] * b1 + point2[1] * b2 + point3[1] * b3 + point4[1] * b4;
    pos[2] = point1[2] * b1 + point2[2] * b2 + point3[2] * b3 + point4[2] * b4;
    pos[3] = 1.0f;
}

void KyviaCore::SetEnterPos(float* Setpos)
{
    sceVu0CopyVector(DiscPos, Setpos);
}

void KyviaCore::Slave()
{
    for (int i = 0; i < 4; i++) {
        if (slaveNum[i]) {
            KyviaGomora* slv = static_cast<KyviaGomora*>(slaveCtrl[i]);
            for (int sn = 0; sn < slaveNum[i]; sn++) {
                slv->Main();
                slv++;
            }
        }
    }
}

int KyviaCore::AtkGomora()
{
    int DeadCou;
    KyviaGomora* slv;
    int i;

    DeadCou = 0;
    slv = (KyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->state != 2 && slv->state != 3) {
            slv->TmpAtkFlg = 1;
        }

        slv++;
    }

    return DeadCou;
}

void KyviaCore::FadeOutGomora()
{
    KyviaGomora* slv;
    int i;
    slv = (KyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->state != 2 && slv->state != 3) {
            slv->SetGomoraState(6);
        }

        slv++;
    }
}

void KyviaCore::FadeInGomora()
{
    KyviaGomora* slv;
    int i;
    slv = (KyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        if (slv->state != 2 && slv->state != 3) {
            slv->SetGomoraState(5);
        }

        slv++;
    }
}

void KyviaCore::StartGomora()
{
    KyviaGomora* slv;
    if (Gomorahold == 1) {
        slv = static_cast<KyviaGomora*>(slaveCtrl[0]) + NowGomoraNum;
        slv->timeFlg = 1;
        slv->state = 1;
        Gomorahold = 0;
    }
}

void KyviaCore::FadeCore()
{
    if (0.0f == timeFlg) {
        switch (CoreState) {
        case CORE_IN:
            Alpha += 0.05f;

            if (Alpha > 1.0f) {
                timeFlg = 1.0f;
                CoreState = tempState;
                Alpha = 1.0f;
                FadeFlg = 1;

                ccEntryCmnd(this);
            }

            break;

        case CORE_OUT:
            Alpha -= 0.05f;

            if (Alpha < 0.0f) {
                Alpha = 0.0f;
                FadeFlg = 1;
                CoreState = CORE_HIDDEN;
            }
            break;
        }
    }
}

unsigned char KyviaCore::FadeCheck()
{
    int flg;
    KyviaGomora* slv;
    int i;

    slv = (KyviaGomora*)slaveCtrl[0];
    for (i = 0; i < slaveNum[0]; i++) {
        flg = slv->FadeFlg;

#if KYVIA_STAGE == 4
        if (!flg) {
#else
        if (slv->state != 2 && slv->state != 3 && !flg) {
#endif
            return 0;
        }

        slv++;
    }

#if KYVIA_STAGE == 4
    return FadeFlg != 0;
#else
    return FadeFlg;
#endif
}
