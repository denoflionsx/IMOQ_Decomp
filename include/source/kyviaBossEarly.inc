void KyviaBoss::CharHoldON(float* Vec, int RangeX, int RangeY)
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

void KyviaBoss::CharDAMAGE(float* Vec, int DAMAGE, int RangeX, int RangeY)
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
                ch->EntryAffect(this, 1, DAMAGE, 0, 0);
            }
        }
    }
}

int KyviaBoss::KyviaMagicDamage(float* pos)
{
    int flg;
    for (int i = 0; i < 3; i++) {
        ccChar* ch = ccPartyManager.GetMemberChar(i);
        if (ch) {
            sceVu0FVECTOR p;
            sceVu0CopyVector(p, ch->pos);
            float X = fabs(p[0] - pos[0]);
            float Y = fabs(p[1] - pos[1]);
            if (X < 10000.0f && Y < 10000.0f) {
                ch->EntryAffect(THIS, 1, 0, 0, 0);
            }
        }
    }
    KyviaBoss* bs = THIS;
    for (int i = 0; i < 3; i++) {
        ccChar* ch = ccPartyManager.GetMemberChar(i);
        if (ch) {
            ch->EntryAffect(bs, 6, -1, 0, 0);
        }
    }
    ccMenu->forbid = 0;
    return 1;
}

void KyviaBoss::MoveSpline(float* NewPos, float* point1, float* point2, float* point3, float* point4, float SetT)
{
    float b1;
    float b2;
    float b3;
    float b4;

    if (0.0f == SetT) {
        SetT = Btime;
    }
    b1 = -0.5f * (SetT * (SetT * SetT)) + SetT * SetT - 0.5f * SetT;
    b2 = 1.0f + (1.5f * (SetT * (SetT * SetT)) + -2.5f * SetT * SetT);
    b3 = 0.5f * SetT + (-1.5f * (SetT * (SetT * SetT)) + 2.0f * SetT * SetT);
    b4 = 0.5f * (SetT * (SetT * SetT)) - 0.5f * SetT * SetT;

    NewPos[0] = point1[0] * b1 + point2[0] * b2 + point3[0] * b3 + point4[0] * b4;
    NewPos[1] = point1[1] * b1 + point2[1] * b2 + point3[1] * b3 + point4[1] * b4;
    NewPos[2] = point1[2] * b1 + point2[2] * b2 + point3[2] * b3 + point4[2] * b4;
    NewPos[3] = 1.0f;
}

void KyviaBoss::Slave()
{
    for (int i = 0; i < 1; i++) {
        if (slaveNum[i]) {
            KyviaCore* slv = static_cast<KyviaCore*>(slaveCtrl[i]);
            for (int sn = 0; sn < slaveNum[i]; sn++) {
                slv->Main();
                slv++;
            }
        }
    }
}

int KyviaBoss::EntrySlave(int sn, int on)
{
    int ret;
    KyviaCore* slv;
    int i;
    ret = -1;

    slv = (KyviaCore*)slaveCtrl[sn];
    for (i = 0; i < slaveNum[sn]; i++) {
        if (slv->CheckExit()) {
            slv->OffExit();
            slv->Order(on);
            slv->SetEnterPos(DiscPos);
            ret = slv->CheckSlaveID();
            break;
        }
        slv++;
    }

    return ret;
}
