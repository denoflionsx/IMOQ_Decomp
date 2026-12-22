void KyviaBoss::Action()
{
    enum {
        hidden = KYVIA_STAGE == 1 ? 6 : 5,
        show,
        hide,
        large = KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    };
    sceVu0FVECTOR vec;
#if KYVIA_STAGE == 3
    int SPno;
    int CameraRange;
#endif
    int view;
    sceVu0FVECTOR tmpPOS;
    sceVu0FMATRIX mat;
#if KYVIA_STAGE != 1
    ccParticleGenerator* gp;
#endif
    ccChar* ch;
    int charNum;
    int Rnd;
    int i;
#if KYVIA_STAGE == 3
    int PartyNum;
#endif
    float Len;
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    ccBossEffThunderbolt* bolt;
    sceVu0FVECTOR boltvec;
    int bossNo;
    int ran;
#endif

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
        CharHoldON(DiscPos, 10000, 10000);
        switch (actProccess) {
        case 0:
            SlaveCore->SetCoreState(hide);
            actProccess++;
#if KYVIA_STAGE == 1 || KYVIA_STAGE == 2
            bossBlur->Enable();
#endif
            break;
        case 1:
            if (SlaveCore->CoreState == hidden) {
                actProccess++;
            }
            break;
        case 2:
#if KYVIA_STAGE == 2
            if (DiscLV != DiscMaxLV) {
                if (bossCam) {
                    bossCam->SetMode(3, 4500.0f, 0, 0);
                }
            }
            else if (bossCam) {
                bossCam->SetMode(3, 3500.0f, 0, 0);
            }
#elif KYVIA_STAGE == 3
            switch (DiscLV) {
            case 1:
                CameraRange = 6200;
                break;
            case 2:
                CameraRange = 3000;
                break;
            case 3:
                CameraRange = 4000;
                break;
            }
            if (bossCam) {
                bossCam->SetMode(3, CameraRange, 0, 0);
            }
#else
            if (bossCam) {
                bossCam->SetMode(3, KYVIA_STAGE == 1 ? 3100.0f : 3000.0f, 0, 0);
            }
#endif
            actProccess++;
            break;
        case 3:
            if (bossCam) {
                if (!bossCam->ResetFlg) {
                    actProccess++;
                }
            }
            else {
                actProccess++;
            }
            break;
        case 4:
            sceVu0UnitMatrix(mat);
            ZERO_VECTOR(tmpPOS);
            cameraGetPos(tesPOS, camID);
            cameraGetRot(tesDIRC, camID);
#if KYVIA_STAGE == 4
            tmpPOS[1] = -2000.0f;
#else
            tmpPOS[0] = -110.0f;
            tmpPOS[1] = -2400.0f;
#endif
            sceVu0RotMatrixZ(mat, mat, tesDIRC[2]);
            sceVu0ApplyMatrix(tmpPOS, mat, tmpPOS);
            tesDIRC[0] = 0.0f;
            tesDIRC[1] = 0.0f;
            tesDIRC[2] -= 3.1415927f;
            if (tesDIRC[2] > 3.1415927f) {
                tesDIRC[2] -= 6.2831855f;
            }

            if (tesDIRC[2] < -3.1415927f) {
                tesDIRC[2] += 6.2831855f;
            }

            sceVu0AddVector(tesPOS, tesPOS, tmpPOS);
            anmw->SetMatrix_PosRotZYX(tesPOS, tesDIRC);
            actProccess++;
            break;
        case 5:
            if (AFcou == AFtiming) {
                EntryAfterImageAnm(anmw, tesPOS, tesDIRC, &t);
            }
            QuakeVector[0] = 20.0f;
            QuakeVector[1] = 30.0f;
            QuakeVector[2] = 40.0f;
            view = anmw->AnimateForward();
            DrawParts(anmw, 0);
            if (anmw->frameNow == 48) {
                CharDAMAGE(DiscPos, 0, 10000, 10000);
            }
            if (bossCam) {
                bossCam->QuakeCam(QuakeVector);
            }

            if (view) {
                if (bossCam) {
                    bossCam->SetMode(4, 0.0f, 0, 0);
                }

                SlaveCore->SetCoreState(show);
                anmw->SetAnm(ccsc, "ANM_ex0batc0", 0);
                actProccess++;
            }
            break;
        case 6:
            if (bossCam) {
                if (!bossCam->ResetFlg) {
                    actProccess++;
#if KYVIA_STAGE == 1 || KYVIA_STAGE == 2
                    bossBlur->Disable();
#endif
                }
            }
            else {
                actProccess++;
            }
            break;
        case 7:
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
            }
            break;
        }
        break;
    case 4:
        CharHoldON(DiscPos, 10000, 10000);
        switch (actProccess) {
        case 0:
            ZERO_VECTOR(LOffset);
            ZERO_VECTOR(MoveTransfer);
            sceVu0CopyVector(LOffset, pos);
#if KYVIA_STAGE == 3
            LOffset[1] -= 600.0f;
            LOffset[2] += 1200.0f;
#else
            LOffset[1] -= large ? 550.0f : 350.0f;
            LOffset[2] += large ? 1100.0f : 650.0f;
#endif
            if (SlaveCore->GetActNum()) {
                SlaveCore->SetCoreState(hide);
                actProccess++;
#if KYVIA_STAGE == 3
                EffCameraFlg = 0;
#elif KYVIA_STAGE == 4
                EffCameraFlg = rand() % 2 != 0;
#else
                EffCameraFlg = abs(ccRand() % 2) != 0;
#endif
                if (EffCameraFlg) {
                    bossCam->SetMode(5, 0.0f, 0, 0);
                }
            }
#if KYVIA_STAGE == 1 || KYVIA_STAGE == 2
            bossBlur->Enable();
#endif
            break;
        case 1:
            if (SlaveCore->CoreState == hidden) {
                actProccess++;
                if (EffCameraFlg) {
                    ZERO_VECTOR(Atk_vec);
                    sceVu0UnitMatrix(Atk_mat);
                    Atk_vec[1] = large ? -550.0f : -350.0f;
                    Z = ccRandF(0.5f);
                    sceVu0RotMatrixZ(Atk_mat, Atk_mat, Z);
                    sceVu0ApplyMatrix(Atk_vec, Atk_mat, Atk_vec);
                    sceVu0AddVector(Atk_vec, LOffset, Atk_vec);
                    bossCam->SetFreeCamPosView(Atk_vec, LOffset);
                    ZERO_VECTOR(Atk_vec);
                    Atk_vec[1] = large ? -550.0f : -350.0f;
                    QuakeVector[0] = 10.0f;
                    QuakeVector[1] = 10.0f;
                    QuakeVector[2] = 10.0f;
                }
            }
            break;
        case 2:
            gp = new ccParticleGenerator(&KyviaGenerator[0], &KyviaGeneratorForceField[0], 0, 0, 0);
            sceVu0CopyVector(gp->pos, LOffset);
            startParticleGenerator(gp);
            actProccess++;
            charNum = 0;
#if KYVIA_STAGE == 3
            SPno = 0;
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(SPno);
                if (ch) {
                    sceVu0CopyVector(LChar[SPno], ch->pos);
                    charNum++;
                }
                SPno++;
                if (SPno >= 4) {
                    SPno = 0;
                }
            }
            SetBPos();
            PartyNum = getPartyMenberNum();
            switch (3 - PartyNum) {
            case 1:
                for (i = 2; i < 3; i++) {
                    Rnd = ccRand() % 2;
                    if (Rnd) {
                        sceVu0CopyVector(LChar[i], LChar[0]);
                    }
                    else {
                        sceVu0CopyVector(LChar[i], LChar[1]);
                    }
                }
                break;
            case 2:
                for (i = 1; i < 3; i++) {
                    sceVu0CopyVector(LChar[i], LChar[0]);
                }
                break;
            }
#else
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    sceVu0CopyVector(LChar[i], ch->pos);
                    charNum++;
                }
            }
            SetBPos();
            switch (3 - charNum) {
            case 1:
                Rnd = ccRand() % 2;
                if (Rnd) {
                    sceVu0CopyVector(LChar[2], LChar[0]);
                }
                else {
                    sceVu0CopyVector(LChar[2], LChar[1]);
                }
                break;
            case 2:
                Rnd = ccRand() % 2;
                sceVu0CopyVector(LChar[1], LChar[0]);
                sceVu0CopyVector(LChar[2], LChar[0]);
                break;
            }
#endif
#if KYVIA_STAGE == 4
            Btime = 0.0f;
            AddTime = 0.05f;
#else
            AddTime = 0.04f;
            SubBtime = 1.5 * -AddTime;
            Btime = 0.0f;
#endif
            BeamCount = 2;
            break;
        case 3:
            if (EffCameraFlg) {
                bossCam->QuakeCam(QuakeVector);
                if (actCount++ == 60) {
                    actCount = 0;
                    actProccess++;
                    sceVu0RotMatrixX(Atk_mat, Atk_mat, 0.15f);
                }
            }
            else {
                actProccess++;
            }
            break;
        case 4:
            if (EffCameraFlg) {
                Len = 2000.0 - fabs(MoveTransfer[1]);
                if (Len > 8.0f) {
                    MoveTransfer[1] += -1.0f * (Len / 4.0f);
                }
                sceVu0ApplyMatrix(vec, Atk_mat, MoveTransfer);
                sceVu0AddVector(vec, vec, Atk_vec);
                sceVu0AddVector(vec, LOffset, vec);
                bossCam->SetFreeCamPosView(vec, LOffset);
            }
            if (actCount++ == 30) {
                actProccess++;
                for (i = 0; i < 3; i++) {
#if KYVIA_STAGE == 4
                    sceVu0CopyVector(LBpos[i], LOffset);
                    gp = new ccParticleGenerator(&KyviaGenerator[1], &KyviaGeneratorForceField[1], 0, 0, 0);
                    gp->SyncPos(LBpos[i]);
                    startParticleGenerator(gp);
#else
                    Bgp[i] = 0;
                    Bgp2[i] = 0;
                    sceVu0CopyVector(LBpos[i], LOffset);
                    sceVu0CopyVector(LBposSub[i], LOffset);
                    Bgp[i] = new ccParticleGenerator(&KyviaGenerator[5], &KyviaGeneratorForceField[1], 0, 0, 0);
                    Bgp[i]->SyncPos(LBpos[i]);
                    startParticleGenerator(Bgp[i]);
                    Bgp2[i] = new ccParticleGenerator(&KyviaGenerator[5], &KyviaGeneratorForceField[KYVIA_STAGE == 3 ? 9 : 8], 0, 0, 0);
                    Bgp2[i]->SyncPos(LBposSub[i]);
                    startParticleGenerator(Bgp2[i]);
#endif
                    actCount = 0;
                }
            }
            break;
        case 5:
            if (Btime > 1.0f) {
#if KYVIA_STAGE == 4
                Btime = 0.0f;
                timeMode++;
                if (timeMode == 3) {
                    AddTime += 0.04f;
                }
#else
                timeMode++;
                if (timeMode == 3) {
                    AddTime = 2.0f * AddTime;
                }
                Btime = 0.0f;
                SubBtime = 1.5 * -AddTime;
#endif
            }
            switch (timeMode) {
            case 1:
#if KYVIA_STAGE == 3
                for (i = 0; i < 3; i++) {
                    MoveSpline(LBpos[i], LOffset, LOffset, LPoint[i], LPoint[i + 3], Btime);
                }
#else
                MoveSpline(LBpos[0], LOffset, LOffset, LPoint[0], LPoint[3], Btime);
                MoveSpline(LBpos[1], LOffset, LOffset, LPoint[1], LPoint[4], Btime);
                MoveSpline(LBpos[2], LOffset, LOffset, LPoint[2], LPoint[5], Btime);
#endif
#if KYVIA_STAGE != 4
                if (SubBtime > 0.0f) {
                    MoveSpline(LBposSub[0], LOffset, LOffset, LPoint[0], LPoint[3], SubBtime);
                    MoveSpline(LBposSub[1], LOffset, LOffset, LPoint[1], LPoint[4], SubBtime);
                    MoveSpline(LBposSub[2], LOffset, LOffset, LPoint[2], LPoint[5], SubBtime);
                }
#endif
                break;
            case 2:
#if KYVIA_STAGE == 3
                for (i = 0; i < 3; i++) {
                    MoveSpline(LBpos[i], LOffset, LPoint[i], LPoint[i + 3], LChar[i], Btime);
                }
#else
                MoveSpline(LBpos[0], LOffset, LPoint[0], LPoint[3], LChar[0], Btime);
                MoveSpline(LBpos[1], LOffset, LPoint[1], LPoint[4], LChar[1], Btime);
                MoveSpline(LBpos[2], LOffset, LPoint[2], LPoint[5], LChar[2], Btime);
#endif
#if KYVIA_STAGE != 4
                if (SubBtime > 0.0f) {
                    MoveSpline(LBposSub[0], LOffset, LPoint[0], LPoint[3], LChar[0], SubBtime);
                    MoveSpline(LBposSub[1], LOffset, LPoint[1], LPoint[4], LChar[1], SubBtime);
                    MoveSpline(LBposSub[2], LOffset, LPoint[2], LPoint[5], LChar[2], SubBtime);
                }
#endif
                break;
            case 3:
#if KYVIA_STAGE == 3
                for (i = 0; i < 3; i++) {
                    MoveSpline(LBpos[i], LPoint[i], LPoint[i + 3], LChar[i], LChar[i], Btime);
                }
#else
                MoveSpline(LBpos[0], LPoint[0], LPoint[3], LChar[0], LChar[0], Btime);
                MoveSpline(LBpos[1], LPoint[1], LPoint[4], LChar[1], LChar[1], Btime);
                MoveSpline(LBpos[2], LPoint[2], LPoint[5], LChar[2], LChar[2], Btime);
#endif
#if KYVIA_STAGE != 4
                if (SubBtime > 0.0f) {
                    MoveSpline(LBposSub[0], LPoint[0], LPoint[3], LChar[0], LChar[0], SubBtime);
                    MoveSpline(LBposSub[1], LPoint[1], LPoint[4], LChar[1], LChar[1], SubBtime);
                    MoveSpline(LBposSub[2], LPoint[2], LPoint[5], LChar[2], LChar[2], SubBtime);
                }
#endif
                break;
            case 4:
                timeMode = 1;
#if KYVIA_STAGE == 3
                for (i = 1; i < 3; i++) {
                    if (Bgp[i]) {
                        Bgp[i]->ParticleKill();
                    }
                    if (Bgp2[i]) {
                        Bgp2[i]->ParticleKill();
                    }
                }
#endif
                for (i = 0; i < 3; i++) {
#if KYVIA_STAGE == 1 || KYVIA_STAGE == 2
                    if (Bgp[i]) {
                        Bgp[i]->ParticleKill();
                    }
                    if (Bgp2[i]) {
                        Bgp2[i]->ParticleKill();
                    }
#endif
                    ch = ccPartyManager.GetMemberChar(i);
                    if (ch) {
                        if (EffCameraFlg) {
                            gp = new ccParticleGenerator(&KyviaGenerator[3], &KyviaGeneratorForceField[3], &KyviaGeneratorForceField[4], &KyviaGeneratorForceField[5], 0);
                        }
                        else {
                            gp = new ccParticleGenerator(&KyviaGenerator[2], &KyviaGeneratorForceField[2], 0, 0, 0);
                        }
                        sceVu0CopyVector(gp->pos, LBpos[i]);
                        startParticleGenerator(gp);
                    }
                }
                actProccess++;
                break;
            }
            Btime += AddTime;
#if KYVIA_STAGE != 4
            SubBtime += AddTime;
#endif
            break;
        case 6:
            CharDAMAGE(DiscPos, 0, 10000, 10000);
            actProccess++;
            break;
        case 7:
            if (EffCameraFlg) {
                actCount++;
                if (actCount == 30) {
                    CharDAMAGE(DiscPos, 0, 10000, 10000);
                }
                if (actCount == 60) {
                    CharDAMAGE(DiscPos, 0, 10000, 10000);
                }
                if (actCount == 90) {
                    actProccess++;
                }
            }
            else if (actCount++ == 30) {
                actProccess++;
            }
            break;
        case 8:
#if KYVIA_STAGE == 1 || KYVIA_STAGE == 2
            bossBlur->Disable();
#endif
            if (EffCameraFlg) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }
            SlaveCore->SetCoreState(show);
            actProccess++;
            break;
        case 9:
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
            }
            break;
        }
        SpdDown(0.0f, 5.0f);
        break;
    case 5:
        CharHoldON(DiscPos, 10000, 10000);
        switch (actProccess) {
        case 0:
            if (SlaveCore->GetActNum()) {
                SlaveCore->SetCoreState(hide);
                actProccess++;
            }
            break;
        case 1:
            if (SlaveCore->CoreState == hidden) {
                actProccess++;
                if (bossCam) {
                    bossCam->SetMode(3, large ? 3000.0f : 2200.0f, 0, 0);
                }
#if KYVIA_STAGE == 1 || KYVIA_STAGE == 2
                bossBlur->Enable();
#endif
            }
            break;
        case 2:

            if (bossCam) {
                if (!bossCam->ResetFlg) {
                    actProccess++;
                }
            }
            else {
                actProccess++;
            }
            break;
        case 3:

            ccMenu->RequestStreamMenu(large ? 66 : (KYVIA_STAGE == 1 ? 48 : 49), 0);
            if (bossCam) {
                bossCam->SetMode(5, 0.0f, 0, 0);

                sceVu0CopyVector(LOffset, pos);
                LOffset[1] -= large ? 550.0f : 350.0f;
                LOffset[2] += large ? 1100.0f : 650.0f;

                ZERO_VECTOR(Atk_vec);
                sceVu0UnitMatrix(Atk_mat);

                Atk_vec[1] = large ? -2300.0f : -2120.0f;

                sceVu0RotMatrixZ(Atk_mat, Atk_mat, ccRandF(large ? 0.15f : 0.4f));
                sceVu0RotMatrixX(Atk_mat, Atk_mat, large ? 0.18f : 0.2f);

                sceVu0ApplyMatrix(vec, Atk_mat, Atk_vec);

                sceVu0AddVector(vec, vec, LOffset);

                vec[3] = 1.0f;

                bossCam->SetFreeCamPosView(vec, LOffset);
            }
            actProccess++;
            break;
        case 4:

            actProccess++;
            sceVu0CopyVector(SPoint, DiscPos);
            SPoint[1] += 500.0f;
            SPoint[2] += 2500.0f;
            break;
        case 5:
            actProccess++;

            ccBossEffMeteoriteMissileCreate(&DiscPos, 500.0f, 7, 0, KyviaMagicDamage, bossCam);
            break;
        case 6:
            if (actCount++ == 100) {
                actProccess++;
                bossCam->SetMode(6, 0.0f, 0, 0);
            }
            break;
        case 7:

            SlaveCore->SetCoreState(show);
            if (bossCam) {
                bossCam->SetMode(4, 0.0f, 0, 0);
            }
            actProccess++;
            break;
        case 8:

            if (bossCam) {
                if (!bossCam->ResetFlg) {
                    actProccess++;
#if KYVIA_STAGE == 1 || KYVIA_STAGE == 2
                    bossBlur->Disable();
#endif
                }
            }
            else {
                actProccess++;
            }
            break;
        case 9:

            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
            }
            break;
        }
        SpdDown(0.0f, 5.0f);
        break;
#if KYVIA_STAGE == 2 || KYVIA_STAGE == 3
    case 6:
        CharHoldON(DiscPos, 10000, 10000);
        switch (actProccess) {
        case 0:
            if (SlaveCore->GetActNum()) {
                SlaveCore->SetCoreState(hide);
                StageID = BeginStageEffect(0x64000000, 15, 15, 32277);
                actProccess++;
            }
            QuakeVector[0] = KYVIA_STAGE == 2 ? 30.0f : 0.0f;
            QuakeVector[1] = KYVIA_STAGE == 2 ? 30.0f : 0.0f;
            QuakeVector[2] = KYVIA_STAGE == 2 ? 20.0f : 0.0f;
            break;
        case 1:
            if (SlaveCore->CoreState == hidden) {
                actProccess++;
#if KYVIA_STAGE == 2
                if (bossCam) {
                    bossCam->SetMode(3, 5000.0f, 0, 0);
                }
#else
                switch (DiscLV) {
                case 1:
                    CameraRange = 6000;
                    break;
                case 2:
                    CameraRange = 3500;
                    break;
                case 3:
                    CameraRange = 5000;
                    break;
                }
                if (bossCam) {
                    bossCam->SetMode(3, CameraRange, 0, 0);
                }
#endif
            }
            break;
        case 2:
            ZERO_VECTOR(boltvec);
            boltvec[2] = 500.0f;
            if (bossCam) {
                if (!bossCam->ResetFlg) {
                    bossNo = ccBossEffThunderboltCreate(DiscPos, 200, KYVIA_STAGE == 2 ? 250 : 50, KYVIA_STAGE == 2 ? 10 : 20, 0);
                    bolt = (ccBossEffThunderbolt*)ccGetBossEffAdrs(bossNo);
                    sceVu0CopyVector(bolt->DefaultData.OffSet, boltvec);
                    actProccess++;
                }
            }
            else {
                actProccess++;
                bossNo = ccBossEffThunderboltCreate(DiscPos, 350, 400, 20, 0);
                bolt = (ccBossEffThunderbolt*)ccGetBossEffAdrs(bossNo);
                sceVu0CopyVector(bolt->DefaultData.OffSet, boltvec);
            }
            break;
        case 3:
            if (actCount == 140) {
                QuakeVector[0] = 30.0f;
                QuakeVector[1] = 30.0f;
                QuakeVector[2] = KYVIA_STAGE == 2 ? 40.0f : 165.0f;
            }
            if (actCount < 140) {
                ran = KYVIA_STAGE == 2 ? ccRand() % 30 : (int)fabs(ccRand() % 30);
                if (ran < (KYVIA_STAGE == 2 ? 2 : 8)) {
                    ran = KYVIA_STAGE == 2 ? ccRand() % 10 : (int)fabs(ccRand() % 10);
                    if (ran >= 6) {
                        scFadeDef->EntryFlash(ran, KYVIA_STAGE == 2 ? 0x50FFCCCC : 0x7AFFFFFF);
                        CharDAMAGE(DiscPos, 0, 10000, 10000);
                    }
                }
            }
            if (actCount == 150) {
                scFadeDef->EntryFlash(10, KYVIA_STAGE == 2 ? 0x50FFFFFF : 0x80FFFFFF);
                CharDAMAGE(DiscPos, 0, 10000, 10000);
            }
            if (actCount == 190) {
                scFadeDef->EntryFlash(10, KYVIA_STAGE == 2 ? 0x60FFFFFF : 0x80FFFFFF);
                CharDAMAGE(DiscPos, 0, 10000, 10000);
            }
            if (actCount == 120) {
                scFadeDef->EntryFlash(15, KYVIA_STAGE == 2 ? 0x30FFFFFF : 0x80FFFFFF);
                CharDAMAGE(DiscPos, 0, 10000, 10000);
            }
            if (actCount == 180) {
                scFadeDef->EntryFlash(10, KYVIA_STAGE == 2 ? 0x50FFFFFF : 0x80FFFFFF);
                CharDAMAGE(DiscPos, 0, 10000, 10000);
            }
            if (actCount == 195) {
                scFadeDef->EntryFlash(5, KYVIA_STAGE == 2 ? 0x60FFFFFF : 0x80FFFFFF);
                CharDAMAGE(DiscPos, 0, 10000, 10000);
            }
            if (actCount == 200) {
                scFadeDef->EntryFlash(10, KYVIA_STAGE == 2 ? 0x08FFFFFF : 0x80FFFFFF);
                CharDAMAGE(DiscPos, 0, 10000, 10000);
            }
            if (bossCam) {
                bossCam->QuakeCam(QuakeVector);
            }
            if (actCount++ == 200) {
                actProccess = 4;
                actCount = 0;
            }
            break;
        case 4:
            if (actCount++ == 30) {
                actProccess = 7;
                actCount = 0;
            }
            break;
        case 7:
            SlaveCore->SetCoreState(show);
            if (bossCam) {
                bossCam->SetMode(4, 0.0f, 0, 0);
            }
            actProccess++;
            EndStageEffect(StageID, 0x64000000, 35);
            break;
        case 8:
            if (bossCam) {
                if (!bossCam->ResetFlg) {
                    actProccess++;
                }
            }
            else {
                actProccess++;
            }
            break;
        case 9:
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
            }
            break;
        }
        break;
#endif
    case 11:
        cheatHP = 0;
        ChangeAction(12, 3, 4);
        moveSpd = 0.0f;
        break;
    case 12:
    case 13:
        break;
    case 14:
        switch (actProccess) {
        case 0:
            actProccess++;
            break;
        case 1:
#if KYVIA_STAGE == 1
            OnExit();
#else
            if (actCount++ == 20) {
                OnExit();
            }
#endif
            break;
        }
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}
