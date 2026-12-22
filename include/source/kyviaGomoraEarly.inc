void KyviaGomora::Action()
{
    ccParticleGenerator* gp;
    int i;
    ccChar* ch;
    int aws;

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
        switch (actProccess) {
        case 0:
            AtkWait = KyviaStage == 4 ? slaveID * (rand() % 10) : abs(slaveID * (ccRand() % 10));
            bodyHit.HitDisable();
            actProccess++;
            break;
        case 1:
            if (actCount++ == AtkWait) {
                actProccess++;
            }
            break;
        case 2:
            if (time > 1.0f) {
                if (Enyint == 4) {
                    gp = new ccParticleGenerator(GomoraGenerator, GomoraGeneratorForceField, 0, 0, 0);
                    sceVu0CopyVector(gp->pos, pos);
                    startParticleGenerator(gp);
                    if (ccCheckTarget(targetChar)) {
                        targetChar->EntryAffect(this, 1, 0, 0, 0);
                    }
                }
                time = 0.0f;
                Enyint++;
            }

            switch (Enyint) {
            case 0:
                Enyfloat = time;
                time = 0.0f;
                Enyint++;
                ccDeleteCmnd(this);
                SetAtkPoint();
                break;
            case 1:
                MoveSpline(AtkVec1, AtkVec1, AtkVec2, AtkVec3, 0.0f);
                break;
            case 2:
                MoveSpline(AtkVec1, AtkVec2, AtkVec3, AtkVec4, 0.0f);
                break;
            case 3:
                MoveSpline(AtkVec2, AtkVec3, AtkVec4, AtkVec4, 0.0f);
                break;
            case 4:
                MoveSpline(AtkVec5, AtkVec5, AtkVec6, AtkVec7, 0.0f);
                break;
            case 5:
                MoveSpline(AtkVec5, AtkVec6, AtkVec7, AtkVec8, 0.0f);
                break;
            case 6:
                MoveSpline(AtkVec6, AtkVec7, AtkVec8, AtkVec8, 0.0f);
                break;
            case 7:
                ChangeAction(0, 0, 4);
                Enyint = 0;
                time = Enyfloat;
                AtkFlg = 0;
                TmpAtkFlg = 0;
                bodyHit.HitEnable();
                ccEntryCmnd(this);
                break;
            }

            if (Enyint) {
                time += 0.12f;
            }
            break;
        }
        break;
    case 4:
        switch (actProccess) {
        case 0:
            if (actCount++ > 72) {
                anmw->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_xx11wave", 0), 0);
                actCount = 0;
                actProccess++;
            }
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
            if (anmStatus && aws) {
                ChangeAction(0, 1, 4);
            }
            break;
        }
        SpdDown(0.0f, 5.0f);
        break;
    case 5:
        switch (actProccess) {
        case 0:
            ccMenu->RequestStreamMenu(20, 0);
            actProccess++;
            break;
        case 1:
            ChangeAction(0, 1, 4);
            break;
        }
        SpdDown(0.0f, 5.0f);
        break;
    case 11:
        cheatHP = 0;
        anm->ApplyClump(clumpx, ccsc);
        ChangeAction(12, 3, 4);
        moveSpd = 0.0f;
        break;
    case 12:
    case 13:
        break;
    case 14:
        switch (actProccess) {
        case 0:
            ccDeleteCmnd(this);
            bodyHit.HitDisable();
            LifeFlg = 0;
            actProccess++;
            gp = new ccParticleGenerator(&GomoraGenerator[(KyviaStage == 2 || KyviaStage == 3) ? 3 : 1], &GomoraGeneratorForceField[0], &GomoraGeneratorForceField[2], &GomoraGeneratorForceField[4], 0);
            sceVu0CopyVector(gp->pos, pos);
            startParticleGenerator(gp);
            state = 3;
            break;
        case 1:
            if (anm->frameNow == 38) {
                anm->frameNow = 30;
            }
            Alpha -= 0.04f;
            if (Alpha <= 0.0f) {
                Alpha = (KyviaStage == 2 || KyviaStage == 3) ? 0.0001f : 0.0f;
                actProccess++;
                gp = new ccParticleGenerator(&GomoraGenerator[2], &GomoraGeneratorForceField[3], &GomoraGeneratorForceField[4], 0, 0);
                sceVu0CopyVector(gp->pos, pos);
                startParticleGenerator(gp);
            }
            break;
        case 2:
            InitData();
            OnExit();
            if (KyviaStage == 1 || KyviaStage == 4) {
                ZERO_VECTOR(pos);
            }
            state = 3;
            break;
        }
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}

void KyviaGomora::Main()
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

        FadeGomora();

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
    }
}

void KyviaGomora::Think()
{
    AFcou++;
    if (AFcou > AFtiming) {
        AFcou = 0;
    }
    if (StFlg == 1) {
        if (state == 6 || state == 5 || state == 4) {
            if (tmpstate == 1) {
                sceVu0CopyVector(pos, *CorePos);
                sceVu0AddVector(pos, pos, OffSet);
            }
            return;
        }
        if (Alpha == 0.0f) {
            OnDraw();
            state = 1;
            do {
                targetChar = SelectTarget(ccRand() % 11, 999999.0f);
            } while (!targetChar);
            ChangeAction(0, 1, 4);
        }
        Alpha += 0.01f;
        if (Alpha >= 1.0f) {
            Alpha = 1.0f;
        }
        if (timeFlg == 1) {
            StFlg = 0;
            SetSpPoint();
            state = 0;
            Alpha = 1.0f;
            LifeFlg = 1;
            bodyHit.radius = base->width;
            bodyHit.height = base->height;
            bodyHit.type = 0x80;
            bodyHit.mask = 0x80;
            bodyHit.mask2 = 0;
            bodyHit.HitEnable();
            ccEntryCmnd(this);
        }
        else {
            sceVu0CopyVector(pos, *CorePos);
            sceVu0AddVector(pos, pos, OffSet);
        }
        TmpAtkFlg = 0;
        return;
    }

    dirc[1] -= 0.08f;
    if (dirc[1] > 3.1415927f) {
        dirc[1] -= 6.2831855f;
    }
    if (dirc[1] < -3.1415927f) {
        dirc[1] += 6.2831855f;
    }
    switch (actNum) {
    case 0:

        if (!condition.hold) {
            if (!endFlg) {
                ActionEnd();
            }

            if (endFlg == 1) {
                ActionDecision();
            }

            MoveGomora();

            SwitchActionPattern();
        }
        break;
    case 1:
    case 2:
        break;
    case 3:

        if (AFcou == AFtiming) {
            EntryAfterImage(&t);
        }
        break;
    case 4:
    case 5:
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

void KyviaGomora::FadeGomora()
{
    if (!timeFlg) {
        switch (state) {
        case 5:
            Alpha += 0.05f;

            if (Alpha > 1.0f) {
                if (!tmpstate) {
                    timeFlg = 1;
                    state = 0;
                    FadeFlg = 1;
                    ccEntryCmnd(this);
                }
                else {
                    state = tmpstate;
                    FadeFlg = 1;
                }
                Alpha = 1.0f;
            }

            break;

        case 6:
            Alpha -= 0.05f;

            if (Alpha < 0.0f) {
                Alpha = 0.0f;
                state = 4;
                FadeFlg = 1;
            }
            break;
        }
    }
}

void KyviaGomora::SetSpPoint()
{
    sceVu0FVECTOR InitPos;
    sceVu0FVECTOR NewPos;
    sceVu0FVECTOR SetP;
    sceVu0FVECTOR RndVector;
    sceVu0FMATRIX InitMat;
    int MovePattern;
    ZERO_VECTOR(RndVector);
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

    MovePattern = KyviaStage == 4 ? rand() % 6 : abs(ccRand() % 6);
    switch (MovePattern) {
    case 0:
        SetP[0] = 100.0 + fabs(ccRandF(650.0f));
        SetP[1] = fabs(ccRandF(100.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(650.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(100.0f));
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
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(650.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec4, SpVec4, SetP);
        break;
    case 2:
        SetP[0] = -1.0 * fabs(ccRandF(300.0f));
        SetP[1] = -1.0 * fabs(ccRandF(700.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = fabs(ccRandF(350.0f));
        SetP[1] = fabs(ccRandF(230.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(350.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec4, SpVec4, SetP);
        break;
    case 3:
        SetP[0] = 100.0 + fabs(ccRandF(300.0f));
        SetP[1] = fabs(ccRandF(200.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(250.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(600.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = fabs(ccRandF(250.0f));
        SetP[1] = fabs(ccRandF(200.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec4, SpVec4, SetP);
        break;
    case 4:
        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(200.0f));
        SetP[1] = -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = 100.0 + fabs(ccRandF(100.0f));
        SetP[1] = 50.0 + fabs(ccRandF(100.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(250.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(200.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec4, SpVec4, SetP);
        break;
    case 5:
        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(200.0f));
        SetP[1] = -1.0 * fabs(ccRandF(600.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec2, SpVec2, SetP);

        SetP[0] = 100.0 + fabs(ccRandF(100.0f));
        SetP[1] = 50.0 + fabs(ccRandF(100.0f));
        SetP[2] = fabs(ccRandF(150.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);

        SetP[0] = -100.0 + -1.0 * fabs(ccRandF(650.0f));
        SetP[1] = -50.0 + -1.0 * fabs(ccRandF(300.0f));
        SetP[2] = fabs(ccRandF(100.0f));
        sceVu0AddVector(SpVec3, SpVec3, SetP);
        break;
    }
    sceVu0AddVector(SpVec2, SpVec2, OffSet);
    sceVu0AddVector(SpVec3, SpVec3, OffSet);
    sceVu0AddVector(SpVec4, SpVec4, OffSet);
}

void KyviaGomora::SetAtkPoint()
{
    sceVu0FVECTOR RndVec;
    ccCharBaseParam* base;

    ZERO_VECTOR(RndVec);
    sceVu0CopyVector(AtkVec1, pos);
    sceVu0CopyVector(AtkVec2, pos);
    sceVu0CopyVector(AtkVec7, pos);
    sceVu0CopyVector(AtkVec8, pos);
    sceVu0CopyVector(AtkVec3, targetChar->pos);
    sceVu0CopyVector(AtkVec4, targetChar->pos);
    sceVu0CopyVector(AtkVec5, targetChar->pos);
    sceVu0CopyVector(AtkVec6, targetChar->pos);
    base = targetChar->base;

    AtkVec2[0] -= ccRand() % 4 * 5;
    AtkVec2[1] -= ccRand() % 4 * 5;
    AtkVec2[2] -= (float)fabs(ccRand() % 6 * 5);
    AtkVec3[0] += ccRand() % 4 * 5;
    AtkVec3[1] += ccRand() % 4 * 5;
    AtkVec3[2] += (float)fabs(ccRand() % 6 * 5);

    AtkVec3[2] += base->height;
    AtkVec4[2] += base->height;
    AtkVec5[2] += base->height;
    AtkVec6[2] += base->height;
    RndVec[0] += ccRand() % 7 * 15;
    RndVec[1] += ccRand() % 9 * 10;
    RndVec[2] += ccRand() % 20 * 5;
    sceVu0AddVector(AtkVec3, AtkVec3, RndVec);
    sceVu0AddVector(AtkVec4, AtkVec4, RndVec);
    sceVu0AddVector(AtkVec5, AtkVec5, RndVec);
    sceVu0AddVector(AtkVec6, AtkVec6, RndVec);
}

void KyviaGomora::SetGomoraState(int sta)
{
    switch (sta) {
    case 6:
        timeFlg = 0;
        tmpstate = state;
        FadeFlg = 0;
        ccDeleteCmnd(this);
        break;

    case 5:
        FadeFlg = 0;
        break;
    }

    state = sta;
}

void KyviaGomora::Move()
{
    float spd;
    ccTransPosW2P(posP, pos);

    if (moveSpd != 0.0f) {
        spd = moveSpd;
        posP[0] += spd * sinf(moveDirc);
        posP[1] -= spd * cosf(moveDirc);
    }

    sceVu0AddVector(posP, posP, moveVector);

    ccTransPosP2W(pos, posP);
    sceVu0FVECTOR hitVec;

    sceVu0CopyVector(hitVec, pos);
    hitVec[2] -= 100.0f;

    CopyVec4(bodyHit.pos, hitVec);

    if (bodyHit.CollisionDetection()) {
        sceVu0AddVector(pos, pos, bodyHit.offset);
        sceVu0AddVector(posP, posP, bodyHit.offset);
        sceVu0CopyVector(bodyHit.pos, pos);
    }
}

void KyviaGomora::ActionEnd()
{
    endFlg = 1;
    NO++;
}

void KyviaGomora::ActionDecision()
{
    int CharFlg;
    do {
        CharFlg = ccRand() % 6 + 1;
        targetChar = SelectTarget(CharFlg, 999999.0f);
    } while (!targetChar);
    endFlg = 2;
}

void KyviaGomora::SwitchActionPattern()
{
    if (!state) {
        if (TmpAtkFlg) {
            AtkFlg = TmpAtkFlg;
        }
        if (AtkFlg) {
            ChangeAction(3, 0, 4);
        }
    }
}

void KyviaGomora::MoveSpline(float* point1, float* point2, float* point3, float* point4, float SetT)
{
    float b1;
    float b2;
    float b3;
    float b4;

    if (0.0f == SetT) {
        SetT = time;
    }
    b1 = -0.5f * (SetT * (SetT * SetT)) + SetT * SetT - 0.5f * SetT;
    b2 = 1.0f + (1.5f * (SetT * (SetT * SetT)) + -2.5f * SetT * SetT);
    b3 = 0.5f * SetT + (-1.5f * (SetT * (SetT * SetT)) + 2.0f * SetT * SetT);
    b4 = 0.5f * (SetT * (SetT * SetT)) - 0.5f * SetT * SetT;

    pos[0] = point1[0] * b1 + point2[0] * b2 + point3[0] * b3 + point4[0] * b4;
    pos[1] = point1[1] * b1 + point2[1] * b2 + point3[1] * b3 + point4[1] * b4;
    pos[2] = point1[2] * b1 + point2[2] * b2 + point3[2] * b3 + point4[2] * b4;
    pos[3] = 1.0f;
}

void KyviaGomora::SetDiscPos(float* POS)
{
    sceVu0CopyVector(DiscPos, POS);
}

void KyviaGomora::SetMasterPos(sceVu0FVECTOR* POS)
{
    CorePos = POS;

    sceVu0CopyVector(pos, *CorePos);
    sceVu0AddVector(pos, pos, OffSet);
}
