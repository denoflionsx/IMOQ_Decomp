#line 2 "include/source/condition_icon.inc"
case 0:
    if (con->poison) {
        n0 = 0;
    }
    break;
case 1:
    if (con->curse) {
        n0 = 6;
    }
    break;
case 2:
    if (con->paralysis) {
        n0 = 1;
    }
    break;
case 3:
    if (con->sleep) {
        n0 = 5;
    }
    break;
case 4:
    if (con->confusion) {
        n0 = 4;
    }
    break;
case 5:
    if (con->charm) {
        n0 = 3;
    }
    break;
case 6:
    if (con->speed) {
#ifdef VERSION_PAL
        const float normal_speed = 1.2f;
#else
        const float normal_speed = 1.0f;
#endif
        if (con->speedValue < normal_speed) {
            n0 = 2;
        }
        else if (con->speedValue > normal_speed) {
            n0 = 22;
        }
    }
    break;
case 7:
    if (bta->pAtk < 0) {
        n0 = 7;
    }
    else if (bta->pAtk > 0) {
        n0 = 23;
    }
    break;
case 8:
    if (bta->pDef < 0) {
        n0 = 8;
    }
    else if (bta->pDef > 0) {
        n0 = 24;
    }
    break;
case 9:
    if (bta->pHit < 0) {
        n0 = 9;
    }
    else if (bta->pHit > 0) {
        n0 = 25;
    }
    break;
case 10:
    if (bta->mAtk < 0) {
        n0 = 10;
    }
    else if (bta->mAtk > 0) {
        n0 = 26;
    }
    break;
case 11:
    if (bta->mDef < 0) {
        n0 = 11;
    }
    else if (bta->mDef > 0) {
        n0 = 27;
    }
    break;
case 12:
    if (bta->mHit < 0) {
        n0 = 12;
    }
    else if (bta->mHit > 0) {
        n0 = 28;
    }
    break;
case 13:
    if (atr->soil < 0) {
        n0 = 13;
    }
    else if (atr->soil > 0) {
        n0 = 29;
    }
    break;
case 14:
    if (atr->water < 0) {
        n0 = 14;
    }
    else if (atr->water > 0) {
        n0 = 30;
    }
    break;
case 15:
    if (atr->fire < 0) {
        n0 = 15;
    }
    else if (atr->fire > 0) {
        n0 = 31;
    }
    break;
case 16:
    if (atr->wind < 0) {
        n0 = 16;
    }
    else if (atr->wind > 0) {
        n0 = 32;
    }
    break;
case 17:
    if (atr->thunder < 0) {
        n0 = 17;
    }
    else if (atr->thunder > 0) {
        n0 = 33;
    }
    break;
case 18:
    if (atr->dark < 0) {
        n0 = 18;
    }
    else if (atr->dark > 0) {
        n0 = 34;
    }
    break;
case 19:
    if (con->regeneHP) {
        n0 = 20;
    }
    break;
case 20:
    if (con->regeneSP) {
        n0 = 21;
    }
    break;
