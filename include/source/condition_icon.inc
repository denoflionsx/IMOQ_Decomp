case 0:
    n0 = con->poison ? 0 : -1;
    break;
case 1:
    n0 = con->curse ? 6 : -1;
    break;
case 2:
    n0 = con->paralysis ? 1 : -1;
    break;
case 3:
    n0 = con->sleep ? 5 : -1;
    break;
case 4:
    n0 = con->confusion ? 4 : -1;
    break;
case 5:
    n0 = con->charm ? 3 : -1;
    break;
case 6:
    if (con->speed) {
        if (con->speedValue < CONDITION_NORMAL_SPEED) {
            n0 = 2;
        }
        else if (con->speedValue > CONDITION_NORMAL_SPEED) {
            n0 = 22;
        }
    }
    break;
case 7:
    n0 = bta->pAtk < 0 ? i : bta->pAtk > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 8:
    n0 = bta->pDef < 0 ? i : bta->pDef > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 9:
    n0 = bta->pHit < 0 ? i : bta->pHit > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 10:
    n0 = bta->mAtk < 0 ? i : bta->mAtk > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 11:
    n0 = bta->mDef < 0 ? i : bta->mDef > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 12:
    n0 = bta->mHit < 0 ? i : bta->mHit > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 13:
    n0 = atr->soil < 0 ? i : atr->soil > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 14:
    n0 = atr->water < 0 ? i : atr->water > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 15:
    n0 = atr->fire < 0 ? i : atr->fire > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 16:
    n0 = atr->wind < 0 ? i : atr->wind > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 17:
    n0 = atr->thunder < 0 ? i : atr->thunder > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 18:
    n0 = atr->dark < 0 ? i : atr->dark > 0 ? i + ABILITY_UP_ICON_OFFSET : -1;
    break;
case 19:
    n0 = con->regeneHP ? 20 : -1;
    break;
case 20:
    n0 = con->regeneSP ? 21 : -1;
    break;
