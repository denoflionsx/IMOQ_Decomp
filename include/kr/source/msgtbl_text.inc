#line 2 "include/source/msgtbl_text.inc"

ccEvMsgData weaponMsg_01[3] = {
    { 0x100, 0, "어서오십시오\0여기는 무기점입니다\0\0" },
    { 0x1, 0, "무기나 방어구를 장비하면\\0고유의 스킬을 쓸 수 있게 됩니다\0\0" },
    { 0, 0, "장비품을 살 때는 파라미터뿐 아니라\\0스킬도 신경 쓰는것이 좋습니다\0\0" },
};

ccEvMsgData* weaponMsg[5] = {
    weaponMsg_01, weaponMsg_01, weaponMsg_01, weaponMsg_01, weaponMsg_01,
};

ccEvMsgData fairyMsg_01[4] = {
    { 0x100, 0, "어서 오십시오\0사용하지 않는 아이템을 맡아드립니다\0\0" },
    { 0x1, 0, "이곳에서는 아이템을 최대 ９９종류까지\\0보관할 수 있습니다\0\0" },
    { 0x1, 0, "한 종류의 아이템은 최대 ９９개까지\\0보관할 수 있습니다\0\0" },
    { 0, 0, "보관한 아이템은 어느 타운의 물품보관소\0에서도 찾을 수 있습니다\0\0" },
};

ccEvMsgData* fairyMsg[5] = {
    fairyMsg_01, fairyMsg_01, fairyMsg_01, fairyMsg_01, fairyMsg_01,
};

ccEvMsgData itemMsg_01[3] = {
    { 0x100, 0, "만일에 대한 대비!\0다양한 효과의 약이 있어요!\0\0" },
    { 0x1, 0, "ＨＰ 회복약을 준비 하는것은\0모험자의 상식!\0\0" },
    { 0, 0, "ＳＰ회복약이 있으면 소모에 신경쓰지 않고\\0스킬을 마구 쓸 수 있습니다\0\0" },
};

ccEvMsgData* itemMsg[5] = {
    itemMsg_01, itemMsg_01, itemMsg_01, itemMsg_01, itemMsg_01,
};

ccEvMsgData magicMsg_01[3] = {
    { 0x100, 0, "어서오세요!\0마법의 두루마리는 필요없나요?\0\0" },
    { 0x1, 0, "두루마리는 한 번 사용하고 버리는\0아이템이지만 ＳＰ를 소비하지 않고 \0스킬을 쓸 수 있는 점이 매력적이죠!\0" },
    { 0, 0, "자신이 사용할 수 없는 속성의 스킬을\0두루마리로 보충하는 것도 좋아요\\0\0" },
};

ccEvMsgData* magicMsg[5] = {
    magicMsg_01, magicMsg_01, magicMsg_01, magicMsg_01, magicMsg_01,
};

ccEvMsgData recordMsg_01[2] = {
    { 0x100, 0, "어서오세요!\0모험을 기록하는 것은 어떠세요?\0\0" },
    { 0, 0, "데이터 저장을 실시합니다\0모험의 고비마다 반드시 들러주십시오\0\0" },
};

ccEvMsgData* recordMsg[5] = {
    recordMsg_01, recordMsg_01, recordMsg_01, recordMsg_01, recordMsg_01,
};

ccEvMsgData breedMsg_01[5] = {
    { 0x100, 0, "도나 로리야크의 쁘티쿠소 목장에\0오신 걸 환영합니다\0\0" },
    { 0x1, 0, "이 목장에서는 전설의 생물 쁘티쿠소의\0새끼에게 먹이를 줄 수 있습니다\0\0" },
    { 0, 0, "쁘티쿠소 새끼는 항상 배고파하니까\\0에리어에서 먹이를 입수해 오십시오\0\0" },
    { 0x1, 0, "쁘티쿠소의 피리는 그 쁘티쿠소가 자란\\0각 타운과 동일한 서버내에서만\0불러낼 수 있으므로 주의해 주십시오\0" },
    { 0, 0, "즉, Θ 서버에서 자란 쁘티쿠소는\0Θ 서버의 필드에서만 불러낼 수\\0있습니다\0" },
};

ccEvMsgData breedMsg_02[5] = {
    { 0x100, 0, "카르미나 가데리카의 쁘티쿠소 목장에\0오신걸 환영합니다\0\0" },
    { 0x1, 0, "이 목장에서는 전설의 생물 쁘티쿠소\0새끼에게 먹이를 줄 수 있습니다\0\0" },
    { 0, 0, "쁘티쿠소새끼는 항상 배고파하므로\0에리어에서 먹이를 입수해 오십시오\0\0" },
    { 0x1, 0, "쁘티쿠소의 피리는 그 쁘티쿠소가 자란\\0각 타운과 동일한 서버내에서만\0불러낼 수 있으므로 주의해 주십시오\0" },
    { 0, 0, "즉, Λ 서버에서 자란 쁘티쿠소는\0Λ 서버의 필드에서만 불러낼 수\\0있습니다\0" },
};

ccEvMsgData breedMsg_03[5] = {
    { 0x100, 0, "포트 아우프의 쁘티쿠소목장에\0오신 걸 환영합니다\0\0" },
    { 0x1, 0, "이 목장에서는 전설의 생물 쁘티쿠소\0새끼에게 먹이를 줄 수 있습니다\0\0" },
    { 0, 0, "쁘티쿠소새끼는 항상 배고파하므로\0에리어에서 먹이를 입수해 오십시오\0\0" },
    { 0x1, 0, "쁘티쿠소의 피리는 그 쁘티쿠소가 자란\\0각 타운과 동일한 서버내에서만\0불러낼 수 있으므로 주의해 주십시오\0" },
    { 0, 0, "즉, Σ서버에서 자란 쁘티쿠소는\0Σ서버의 필드에서만 불러낼 수\\0있습니다\0" },
};

ccEvMsgData breedMsg_04[5] = {
    { 0x100, 0, "리아 파일의 쁘티쿠소 목장에\0오신 걸 환영합니다\0\0" },
    { 0x1, 0, "이 목장에서는 전설의 생물 쁘티쿠소\0새끼에게 먹이를 줄 수 있습니다\0\0" },
    { 0, 0, "쁘티쿠소새끼는 항상 배고파하므로\0에리어에서 먹이를 입수해 오십시오\0\0" },
    { 0x1, 0, "쁘티쿠소의 피리는 그 쁘티쿠소가 자란\\0각 타운과 동일한 서버내에서만\0불러낼 수 있으므로 주의해 주십시오\0" },
    { 0, 0, "즉, Ω서버에서 자란 쁘티쿠소는\0Ω서버의 필드에서만 불러 낼 수\\0있습니다\0" },
};

ccEvMsgData* breedMsg[5] = {
    breedMsg_01, breedMsg_01, breedMsg_02, breedMsg_03, breedMsg_04,
};

ccEvMsgData breedTeachMsg0[6] = {
    { 0x1, 0, "그들은 이 세상에서 「성수」라 불리우며 \0옛부터 신성한 동물로서 귀여움을 \0받아온 생물입니다\0" },
    { 0x1, 0, "최근에는 그 수가 감소하여 \0꽤 희귀한 존재가 되었습니다\0\0" },
    { 0x1, 0, "그 중에서도 쁘티쿠소 새끼는 상당히\\0희귀하므로 당신은 운이 좋은 겁니다\0이녀석을 키울 수 있으니까요\\0" },
    { 0x1, 0, "참고로, 이 타운 안에서 돌아다니는 \0쁘티쿠소는 야생 쁘티쿠소이며,\0그들은 먹이를 먹지 않습니다\0" },
    { 0x1, 0, "어른이니까요\\0\0\0" },
    { 0, 0, "구해 온 먹이를 새끼에게\0주십시오\0\0" },
};

ccEvMsgData breedTeachMsg1[5] = {
    { 0x1, 0, "지금까지 여러 에리어에서 보셨겠지만\0각 에리어의 어딘가에 먹이가 있습니다\0\0" },
    { 0x1, 0, "먹이를 에리어, 즉 필드나 \0던전에서 채집해 와서\0먹여 주십시오\0" },
    { 0x1, 0, "말을 걸면 먹고싶은 것을 말하니,\0그것을 주면 됩니다\0\0" },
    { 0x1, 0, "원하는 먹이 이외의 것도 먹기는 하지만\0그 먹이 때문에, 어떤 모습으로 성장\\0할지는 아무도 모릅니다\0" },
    { 0, 0, "뭐, 이것저것 먹여보는 것도\0좋을지 모르겠군요\\0\0" },
};

ccEvMsgData breedTeachMsg2[5] = {
    { 0x1, 0, "쁘티쿠소에게 계속 먹이를 주면\\0새끼에서 어른으로 성장해 갑니다\0\0" },
    { 0x1, 0, "성장하는 과정에서 실제로 크기도\0커지고 말투도 바뀝니다\0\0" },
    { 0x1, 0, "처음에는 먹이도 그렇고, 애매모호한\0것만 말하지만, 크게 성장함에 따라\\0보다 구체적인 내용의 대화가 됩니다\0" },
    { 0x1, 0, "처음엔 그냥 아무거나 먹이세요\\0\0\0" },
    { 0, 0, "구체적으로 요구 하게 되면\\0그 음식을 찾아다 주면\\0될 겁니다\0" },
};

ccEvMsgData breedTeachMsg3[4] = {
    { 0x1, 0, "그들은 이 세상에서 「성수」라 불리우며 \0옛부터 신성한 동물로서 귀여움을 \0받아온 생물입니다\0" },
    { 0x1, 0, "최근에는 그 수가 감소하여 \0꽤 희귀한 존재가 되었습니다\0\0" },
    { 0x1, 0, "그 중에서도 쁘티쿠소 새끼는 상당히\\0희귀하므로 당신은 운이 좋은 겁니다\0이녀석을 키울 수 있으니까요\\0" },
    { 0, 0, "채집해온 먹이를 새끼에게 주십시오\0\0\0" },
};

ccEvMsgData* breedTeachMsgTbl[3] = {
    breedTeachMsg0, breedTeachMsg1, breedTeachMsg2,
};

ccEvMsgData* breedTeachMsgTbl2[3] = {
    breedTeachMsg3, breedTeachMsg1, breedTeachMsg2,
};

ccEvMsgData breedRaceMsg0[6] = {
    { 0x1, 0, "플래그 레이스의 룰은 간단!\0쁘티쿠소를 타고 타운에 있는 ３개의\0깃발을 모두 잡을 때까지의 시간을 겨룹니다\0" },
    { 0x1, 0, "기본적으로 쁘티쿠소의 조작은 바뀌지\\0않습니다. ×버튼으로 언제든지 끝낼 수\\0있습니다\0" },
    { 0x1, 0, "깃발을 잡는 순서는 정해져 있지 않으므로\0아무곳에서나 집어도 괜찮습니다\0\0" },
    { 0x1, 0, "쁘티쿠소는 3가지 종류 중에서 선택합니다만\0각각 특징이 있으므로 자신의 취향에 맞는\0쁘티쿠소를 고르십시오\0" },
    { 0x1, 0, "레이스 중에는\0타운을 돌아다니는 ＰＣ를 주의하십시오\0\0" },
    { 0, 0, "그들을 잘 피하는 것이\0가장 빨리 달리는 방법이기도 합니다\0\0" },
};

ccEvMsgData breedRaceMsg1[2] = {
    { 0x1, 0, "플래그 레이스에 참가해주셔서\0감사합니다\0\0" },
    { 0, 0, "레이스에 참가하려면 참가비 １００ＧＰ가\0필요합니다\0\0" },
};

ccEvMsgData breedRaceRankMsg0[2] = {
    { 0x1, 0, "이번에는 아쉬웠습니다\0다시 도전해 주십시오\0\0" },
    { 0, 0, "참가비를 받아주십시오\0\0\0" },
};

ccEvMsgData breedRaceRankMsg1_0[2] = {
    { 0x1, 0, "축하합니다!\0대단한 기록갱신입니다! 당신이 \0이 타운에서 가장 빠른 플래거입니다\0" },
    { 0, 0, "처음으로 １위에 입상하신 분에게는\0특제 바탕화면 데이터를 드리겠습니다\0\0" },
};

ccEvMsgData breedRaceRankMsg1_1[2] = {
    { 0x1, 0, "축하합니다!\0당신이 기록했던 타임을\0상회하는 타임이 나왔습니다!\0" },
    { 0, 0, "１위 상품을 받으십시오\0\0\0" },
};

ccEvMsgData breedRaceRankMsg2[2] = {
    { 0x1, 0, "아~! 아깝습니다\000２위에 랭크되었습니다\0좀 더 빨랐으면 최고기록입니다\0" },
    { 0, 0, "２위 상품을 받으십시오\0\0\0" },
};

ccEvMsgData breedRaceRankMsg3[2] = {
    { 0x1, 0, "대단한 속도입니다\000３위에 랭크되었습니다\0기록이 눈앞에 있습니다\0" },
    { 0, 0, "３위 상품을 받으십시오\0\0\0" },
};

ccEvMsgData breedRaceRankMsg4[2] = {
    { 0x1, 0, "아~, 정말 아쉽습니다\0조금만 더 빨랐으면 랭크안에 들었을텐데\0\0" },
    { 0, 0, "애석상을 받으십시오\0\0\0" },
};

ccEvMsgData breedRaceRankMsg5[2] = {
    { 0x1, 0, "어머나, 이 랭크의 상품이\0다 떨어졌습니다\0\0" },
    { 0, 0, "대신에 이쪽 상품을 받으세요\\0\0\0" },
};

ccEvMsgData breedRaceRankMsg6[1] = { { 0, 0, "１위 상품인 이것도\0받으십시오\0\0" } };

ccEvMsgData breedRaceRankMsg7[2] = {
    { 0x1, 0, "이럴수가!!!\0당신은 모든 타운에서 최고기록을\0냈습니다. 그랜드슬램 달성입니다!!\0" },
    { 0, 0, "이 훌륭한 기록에 경의를 표하며\\0당신에게 이것을 드리겠습니다\0\0" },
};

ccEvMsgData* breedRaceRankMsg[9] = {
    breedRaceRankMsg0, breedRaceRankMsg1_1, breedRaceRankMsg2, breedRaceRankMsg3, breedRaceRankMsg4, breedRaceRankMsg5,
    breedRaceRankMsg6, breedRaceRankMsg7, breedRaceRankMsg1_0,
};

ccEvMsgData sysopeMsg[3] = {
    { 0x1, 0, "더 월드를 플레이해주셔서\0대단히 감사합니다\0\0" },
    { 0x1, 0, "이 에리어는 구성데이터 파손때문에\0대단히 불안정한 상태이므로\0정상적인 플레이를 할 수 없습니다\0" },
    { 0, 0, "즉시 필드로 돌아가셔서 게이트 아웃하여\0타운으로 돌아가주십시오\0\0" },
};

ccEvMsgData pcMsg0_00[1] = { { 0x100, 0, "아, 에 그러니까…\0안녕하세요\\0\0" } };

ccEvMsgData pcMsg0_10[1] = { { 0, 0, "저…\0전, 말이 서툴러서\0그렇게 할 말은 없지만…\0" } };

ccEvMsgData pcMsg0_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg0_01[1] = { { 0, 0, "고, 고마워요…\0아직 익숙지 않아서…\0\0" } };

ccEvMsgData pcMsg0_11[1] = { { 0, 0, "왜 왠지…\0모든게 다 처음이라 신선합니다…\0\0" } };

ccEvMsgData pcMsg0_21[1] = { { 0, 0, "저, 저는…\0둔하고 멍청해서 \0자주 괴롭힘을 당해요\\0" } };

ccEvMsgData pcMsg0_02[2] = {
    { 0x1, 0, "시작한지 얼마안되었을 때\0카오스 게이트 사용법을 몰라 곤란했었는데\0\0" },
    { 0, 0, "오르카라는 ＰＣ가 친절하게\0가르쳐주었어요…\0다음에 보면 고맙다는 인사를 하고싶은데\0" },
};

ccEvMsgData pcMsg0_12[2] = {
    { 0x1, 0, "으…으으…, 무기의 장비를 몰라서\0시마라는 사람에게 물었더니 \0「그런것도 모르면 때려쳐!」\0" },
    { 0, 0, "라는 소리를 들었습니다…ㅠㅠ\0온라인게임은 좋은 사람도 있지만\0그렇지 않은 사람도 있군요…\0" },
};

ccEvMsgData pcMsg0_22[2] = {
    { 0x1, 0, "학교급식때 싫어하는 음식을 못먹어서\0방과후까지 학교에 남거나 하지 \0않았습니까?\0" },
    { 0, 0, "전, 피망을 아무리해도 못먹어서…\0선생님이 다른 데 보고 있는 틈을 타\0책가방에 넣어버렸습니다…\0" },
};

ccEvMsgData pcMsg0_03[1] = { { 0, 0, "얼마전 서버가 다운되었죠\0그런 일도 있네요\\0\0" } };

ccEvMsgData pcMsg0_13[1] = { { 0, 0, "시마님…엇!\0싫다~그런 나쁜 사람에 대한건\0난 전혀 생각하지 않아요. 하하하…\0" } };

ccEvMsgData pcMsg0_23[1] = { { 0, 0, "갑자기 서버가 다운되버려 놀라서\0간 떨어질 뻔 했습니다…하지만 네트라면\\0긴장해도 남들이 모르니깐 안심입니다!\0" } };

ccEvMsgData pcMsg0_04[1] = { { 0, 0, "서버가 다운되거나 해서\0걱정했는데 거의 복구된 것 같군요\\0Λ서버에 갈 수 있게 되었고\\0" } };

ccEvMsgData pcMsg0_14[2] = {
    { 0x1, 0, "Seems like things are returning\0normal. I can get back to\0Λ server now\0" },
    { 0, 0, "She says that I'm dependable! We\0all gotta do what we gotta do.\0Heh heh heh...\0" },
};

ccEvMsgData pcMsg0_24[1] = {
    { 0, 0, "?? Server is always at night, but\0my mom told me that I can't play\0at night.\0" },
};

ccEvMsgData pcMsg0_05[1] = { { 0, 0, "왠지 요즘\\0서버 트러블이 많네요…\0전부터 그랬나?\0" } };

ccEvMsgData pcMsg0_15[2] = {
    { 0x1, 0, "Cima always asks me to get stuff,\0but she never pays me for it.\0:-(\0" },
    { 0, 0, "But if it's for Cima... I don't\0mind spending my life savings on\0her! Cima!!!\0" },
};

ccEvMsgData pcMsg0_25[1] = {
    { 0, 0, "People problems in real life and\0server problems in the game! My\0life is just full of problems!\0" },
};

ccEvMsgData pcMsg0_06[1] = { { 0, 0, "해커 짓이라니…\0정말 괜찮은건가요?\0\0" } };

ccEvMsgData pcMsg0_16[2] = {
    { 0x1, 0, "최근에 시마님 기분이 좋아서 저를\0윽박지르는 일이 적어 졌어요 ^^\0\0" },
    { 0, 0, "…외롭다 T.T\0시마니임~!!\0저를 더 괴롭혀 주세요!!\0" },
};

ccEvMsgData pcMsg0_26[1] = { { 0, 0, "해커도 어렸을적엔 괴롭힘당하는 아이\0였지 않았을까…\0전 왠지모르게 그 기분이 알아요 …\0" } };

ccEvMsgData pcMsg0_07[1] = { { 0, 0, "최근에 이 게임을 하고 있으면\\0왜그런지 가슴이 두근거립니다\0\0" } };

ccEvMsgData pcMsg0_17[2] = {
    { 0x1, 0, "「더 월드」도 원래대로!\0시마님도 원래대로!\0괴롭힘 당하는 나날들도…원래대로…\0" },
    { 0, 0, "시, 시마 언니~\0헉헉헉\\0\0" },
};

ccEvMsgData pcMsg0_27[2] = {
    { 0x1, 0, "칼슘 섭취하고 있나요?\0칼슘이 모자라면 걸핏하면 화를\0내게되죠\0" },
    { 0, 0, "남을 괴롭히는 아이는 칼슘이\0모자라는 것은 아닌지…\0\0" },
};

ccEvMsgData* pcMsg0[48] = {
    pcMsg0_00, pcMsg0_10, pcMsg0_20, pcMsg0_01, pcMsg0_11, pcMsg0_21,
    pcMsg0_02, pcMsg0_12, pcMsg0_22, pcMsg0_03, pcMsg0_13, pcMsg0_23,
    pcMsg0_04, pcMsg0_14, pcMsg0_24, pcMsg0_05, pcMsg0_15, pcMsg0_25,
    pcMsg0_06, pcMsg0_16, pcMsg0_26, pcMsg0_07, pcMsg0_17, pcMsg0_27,
    pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01,
    pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01,
    pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01,
    pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01, pcMsg0_01,
};

ccEvMsgData pcMsg1_00[1] = { { 0x100, 0, "안녕!\0너의 ＰＣ는 레벨 얼마?\0\0" } };

ccEvMsgData pcMsg1_10[1] = { { 0, 0, "뭐야?\0또 나의 근육강좌를 듣고 싶은 건가?\0…나중에 다시 들려주지!\0" } };

ccEvMsgData pcMsg1_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg1_01[1] = { { 0, 0, "레벨이 좀처럼 올라가질 않아서 말야…\0요령이 없는 건가…?\0\0" } };

ccEvMsgData pcMsg1_11[2] = {
    { 0x1, 0, "좀더 단련해서 건강해져야지\\0\0\0" },
    { 0, 0, "프로틴을 마시고 있긴 하지만\0마시기 힘들단 말야.\0좀 쉽게 마실 방법 없을까?\0" },
};

ccEvMsgData pcMsg1_21[1] = { { 0, 0, "어쨌든 들어봐. 난 한상 중요한 상황이 되면\\0겁먹고 도망쳐 버리는데….\0도대체 왜 그럴까?\0" } };

ccEvMsgData pcMsg1_02[1] = { { 0, 0, "얼마전에 말야, 무리해서 레벨을\0올리다가 죽을뻔 했는데\0오르카라는 ＰＣ한테 도움받았었지…\0" } };

ccEvMsgData pcMsg1_12[2] = {
    { 0x1, 0, "좀더 단련해서 건강해져야지\\0\0\0" },
    { 0, 0, "얼마전에 말야, 무리해서 근육 운동을\0하다가 죽을뻔 했는데\0구급차에 실려갔었지…\0" },
};

ccEvMsgData pcMsg1_22[1] = { { 0, 0, "얼마전에 말야, 무리해서 연극 무대에\0올라갔는데, 긴장해서 아무말도 못했었어.\0그런데, 마야라는 사람이 도와줬었지…\0" } };

ccEvMsgData pcMsg1_03[1] = { { 0, 0, "레벨 올리는 도중에 서버 다운.\0그래서 그때까지의 고생이 물거품으로…\0\0" } };

ccEvMsgData pcMsg1_13[2] = {
    { 0x1, 0, "좀더 단련 해서 근육맨이 돼야…\0\0\0" },
    { 0, 0, "울끈불끈 해지긴 했는데\0이건 가짜 근육같아…\0좀전에 알았어…\0" },
};

ccEvMsgData pcMsg1_23[1] = { { 0, 0, "서버는 다운되고…\0레벨은 오르지 않고…\0근육맨도 못되고…ToT\0" } };

ccEvMsgData pcMsg1_04[1] = { { 0, 0, "Λ서버가 통행가능이 되었으므로\0이번에야마로 레벨업에 온마음과\\0정신  쏟아야지\\0" } };

ccEvMsgData pcMsg1_14[2] = {
    { 0x1, 0, "Nevermind that, some guy at a TV\0station loved my workout, so I'm\0going to have my own show!\0" },
    { 0, 0, "And it's going to be called, \"Build\0Up 1, 2, 3 Workout! How About You?\"\0\0" },
};

ccEvMsgData pcMsg1_24[2] = {
    { 0x1, 0, "I'm thinking about showing off my\0work out to celebrate ?? Server\0opening again!\0" },
    { 0, 0, "Build 'em up! Build 'em up!\0Muscle, muscle, muscle! Come on!\0\0" },
};

ccEvMsgData pcMsg1_05[1] = { { 0, 0, "이렇게 트러블이 많으면\\0마음놓고 레벨업도\0할 수 없지\\0" } };

ccEvMsgData pcMsg1_15[2] = {
    { 0x1, 0, "Hey, did you see my show, \"Build\0Up 1, 2, 3 Workout\"?\0\0" },
    { 0, 0, "It got cancelled after only two\0shows... people just don't get\0the beauty of muscles!\0" },
};

ccEvMsgData pcMsg1_25[2] = {
    { 0x1, 0, "I think the server goes down every\0time I show off my workout.\0\0" },
    { 0, 0, "What, the server can't take my\0workout? It needs more muscles!\0\0" },
};

ccEvMsgData pcMsg1_06[1] = { { 0, 0, "내 레벨이 좀처럼 올라가지 않는\0것도 해커들 탓인가!?\0\0" } };

ccEvMsgData pcMsg1_16[1] = { { 0, 0, "내 몸이 탄탄하다가 물렁하게 된\0것도 해커들의 탓일까!?\0\0" } };

ccEvMsgData pcMsg1_26[2] = {
    { 0x1, 0, "최근에 군살이 생겨서말야…\0여자도 아닌 자식들이 '가슴~'그러며\\0내 가슴을 주무른다…\0" },
    { 0, 0, "기분 좋잖아!!\0\0\0" },
};

ccEvMsgData pcMsg1_07[1] = { { 0, 0, "레벨이 이러쿵 저러쿵해도\0좌우지간 좋아졌어(웃음)\0\0" } };

ccEvMsgData pcMsg1_17[2] = {
    { 0x1, 0, "내 실제 몸은 심하게 레벨이\0떨어졌어…. 자랑거리였던 탱탱한 근육\0이 보기에도 끔찍하게 물렁물렁하게…\0" },
    { 0, 0, "그래서 이때다싶어 스모를 시작해 봤다\0이름은 '원래는 근육'\0목표는 요코즈나!　고맙소!\0" },
};

ccEvMsgData pcMsg1_27[2] = {
    { 0x1, 0, "선배선수가 들어 올리면 기분이 좋아져서\0나도모르게 씨름판밖으로 다리를 내밀고\\0말단말야…\0" },
    { 0, 0, "테, 테크니션…\0\0\0" },
};

ccEvMsgData* pcMsg1[48] = {
    pcMsg1_00, pcMsg1_10, pcMsg1_20, pcMsg1_01, pcMsg1_11, pcMsg1_21,
    pcMsg1_02, pcMsg1_12, pcMsg1_22, pcMsg1_03, pcMsg1_13, pcMsg1_23,
    pcMsg1_04, pcMsg1_14, pcMsg1_24, pcMsg1_05, pcMsg1_15, pcMsg1_25,
    pcMsg1_06, pcMsg1_16, pcMsg1_26, pcMsg1_07, pcMsg1_17, pcMsg1_27,
    pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01,
    pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01,
    pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01,
    pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01, pcMsg1_01,
};

ccEvMsgData pcMsg2_00[1] = { { 0x100, 0, "어이, 열심히 하고 있어?\0\0\0" } };

ccEvMsgData pcMsg2_10[2] = {
    { 0x1, 0, "저기말야, 그보다 내\0영어 발음 좀 들어 줄래?\0\0" },
    { 0, 0, "디스이즈 어 페엔~\0어때?\0비밀이지만, 비결은 혀를 꼬는거지\\0" },
};

ccEvMsgData pcMsg2_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg2_01[1] = { { 0, 0, "아직 초보자지?\0ＰＣ 움직임을 보면 알지\\0\0" } };

ccEvMsgData pcMsg2_11[2] = {
    { 0x1, 0, "애니메이션 많이 보니?\0나는 그냥 가끔 봐\0\0" },
    { 0, 0, "이번 주 '우주전함 수퍼노바' 봤어?\0정말 멋지더라!\0함장 목소리! 구자영씨였지?\0" },
};

ccEvMsgData pcMsg2_21[1] = { { 0, 0, "온라인게임은 외국사람과 할 기회도 \0있으니까 영어를 배워보려고 해\0\0" } };

ccEvMsgData pcMsg2_02[1] = { { 0, 0, "아직 초보자지?\0ＰＣ 움직임을 보면 알지\\0\0" } };

ccEvMsgData pcMsg2_12[2] = {
    { 0x1, 0, "이번 주 '마법나라의 노바' 봤어?\0정말 재밌더라!\0삐푸루~빠푸루~ 빠삐뻬뽀~\0" },
    { 0, 0, "너, 너무 귀여워~!\0\0\0" },
};

ccEvMsgData pcMsg2_22[2] = {
    { 0x1, 0, "나 영어 많이 늘었다.\0한번 들어봐!\0\0" },
    { 0, 0, "엠 아이 어 플라워?\0예스, 아이엠\0어, 어렵다…영어는…\0" },
};

ccEvMsgData pcMsg2_03[1] = { { 0, 0, "얼마전 서버 다운됐었지?\0그럴때는 조급하게 리셋같은거\0안하는게 좋아\0" } };

ccEvMsgData pcMsg2_13[2] = {
    { 0x1, 0, "애니메이션 많이 보니?\0나는 그냥 가끔 봐\0\0" },
    { 0, 0, "서버 다운되었을 때 '노바에몽'을 보고 \0있었기에 아무런 피해가 없었지\\0\0" },
};

ccEvMsgData pcMsg2_23[1] = { { 0, 0, "역시 유학을 가던지 하는 쪽이\0영어를 빨리 배울 수 있겠지…\0\0" } };

ccEvMsgData pcMsg2_04[1] = { { 0, 0, "왠지 안색이 안좋아\0…라고 해도!\0게임 캐릭터잖아（^ ^）\0" } };

ccEvMsgData pcMsg2_14[2] = {
    { 0x1, 0, "The baseball game went into extra\0innings, so I missed \"Space Ship\0Super Nova.\"\0" },
    { 0, 0, "Oh well. Hachiro had a HR, so I\0guess it's OK.\0\0" },
};

ccEvMsgData pcMsg2_24[2] = {
    { 0x1, 0, "I'm trying to learn english, so I\0was watching some sitcoms, but I\0don't get what's so funny.\0" },
    { 0, 0, "Is it a cultural thing?\0\0\0" },
};

ccEvMsgData pcMsg2_05[1] = { { 0, 0, "왠지 요즘 위태로워\\0너도 이제 슬슬 그만두는게\0좋지 않니?\0" } };

ccEvMsgData pcMsg2_15[2] = {
    { 0x1, 0, "Hey, isn't the new animation,\0\"New Generation Novangelion\"\0great?!\0" },
    { 0, 0, "I love Japanese animation!\0\0\0" },
};

ccEvMsgData pcMsg2_25[2] = {
    { 0x1, 0, "I'm starting to understand\0sitcoms now, but...\0\0" },
    { 0, 0, "I still don't understand the\0light bulbs!\0\0" },
};

ccEvMsgData pcMsg2_06[1] = { { 0, 0, "아니?\0이번 트러블 해커의 소행\\0이었던 같다지\\0" } };

ccEvMsgData pcMsg2_16[2] = {
    { 0x1, 0, "들었니?\0\0\0" },
    { 0, 0, "이거 위험한데, '우주전함 슈퍼노바'…\0구자영씨가 죽어서 누가 대신\0함장목소리 하고 있는…거지?\0" },
};

ccEvMsgData pcMsg2_26[2] = {
    { 0x1, 0, "얼마 전 영어공부를 겸해서\0'아이 엠 해커!' 라고 소리쳤더니\0어카운트 박탈될뻔했었다…\0" },
    { 0, 0, "거리에서 떠도는 소문이라서 사용해\0봤지만, 원래 해커란 어떤의미지?\0\0" },
};

ccEvMsgData pcMsg2_07[2] = {
    { 0x1, 0, "어?　상쾌해보이네\0좋은 일 있었니?\0\0" },
    { 0, 0, "…어!\0게임 캐릭터였었나(웃음)\0\0" },
};

ccEvMsgData pcMsg2_17[2] = {
    { 0x1, 0, "'우주전함 수퍼노바' 의 함장 목소리…\0죽은 구자영씨의 음성데이터를\0컴퓨터로 분석해서 만드는 것 같아…\0" },
    { 0, 0, "분명히 구자영씨 이외의 함장목소리\0는 있을 수 없다고 생각하지만…\0굉장한 세상이 된 거로군…\0" },
};

ccEvMsgData pcMsg2_27[2] = {
    { 0x1, 0, "미국에 사는 메일 친구가 생겼어!\0이걸로 영어가 능숙해지겠지~!\0\0" },
    { 0, 0, "글쎄, 얘기하는 내용은 일본애니메이션\0에 관한 것 뿐이지만말야.(웃음)\0미일교류라는 건가?\0" },
};

ccEvMsgData* pcMsg2[48] = {
    pcMsg2_00, pcMsg2_10, pcMsg2_20, pcMsg2_01, pcMsg2_11, pcMsg2_21,
    pcMsg2_02, pcMsg2_12, pcMsg2_22, pcMsg2_03, pcMsg2_13, pcMsg2_23,
    pcMsg2_04, pcMsg2_14, pcMsg2_24, pcMsg2_05, pcMsg2_15, pcMsg2_25,
    pcMsg2_06, pcMsg2_16, pcMsg2_26, pcMsg2_07, pcMsg2_17, pcMsg2_27,
    pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01,
    pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01,
    pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01,
    pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01, pcMsg2_01,
};

ccEvMsgData pcMsg3_00[1] = { { 0x100, 0, "좋은 아이템\0좀처럼 나오질 않는군요…\0\0" } };

ccEvMsgData pcMsg3_10[1] = { { 0, 0, "다른사람의 불행한 얘기를 들으면 왠지\\0자신이 행복한 것 같은 기분이 들게 되지\\0않습니까?…당신에게도 나누어주고싶어…\0" } };

ccEvMsgData pcMsg3_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg3_01[1] = { { 0, 0, "옛날부터 제비뽑기 운이 없었는데…\0에리어 운도 없는 것 같아…\0\0" } };

ccEvMsgData pcMsg3_11[1] = { { 0, 0, "얼마 전 검은고양이 가족이 제 앞을 지나\0갔습니다…어미고양이 ２마리하고 새끼\0고양이 ５０마리…이제 끝입니다…\0" } };

ccEvMsgData pcMsg3_21[2] = {
    { 0x1, 0, "아 아무것도 보지 않았어요…\0힘센 전사의 영혼같은건 전혀 안보입니다!\0\0" },
    { 0, 0, "아, 하지만 저 전사 어딘가에서 본적이…\0…!\0아냐 못봤어! 못봤어! 난 아무것도 못봤어\\0" },
};

ccEvMsgData pcMsg3_02[2] = {
    { 0x1, 0, "아이템 운이 없는 제가 가지고 있는\0유일한 레어아이템\0\0" },
    { 0, 0, "이것은 오르카님에게 받은 것입니다\0최근에 뵙질 못했는데, 무슨 일일까?\0\0" },
};

ccEvMsgData pcMsg3_12[2] = {
    { 0x1, 0, "이정도로 불행이 계속되다니…\0전 혹시 불행한 미소녀\\0라는 걸까요…?\0" },
    { 0, 0, "맞아, 바로 그거야!\0그렇게라도 생각하지 않으면…\0불행이 두려워…\0" },
};

ccEvMsgData pcMsg3_22[2] = {
    { 0x1, 0, "아, 싫다… 아무리 내가 불행이\0점지해 준 아이라해도 하얀소녀의\0영혼같은 건 보이지않아요…\0" },
    { 0, 0, "아마 플라즈마일겁니다\0교수님도 그렇게 말했었고…\0\0" },
};

ccEvMsgData pcMsg3_03[1] = { { 0, 0, "서버가 다운된 탓에 모처럼 생긴\\0레어 아이템이 사라져버렸습니다…\0정말로 운이 없는 나……\0" } };

ccEvMsgData pcMsg3_13[1] = { { 0, 0, "설마 서버가 다운된 것이 나의 불행\\0탓은 아니겠지요 그렇죠…?\0왜 눈을 딴데로 돌려요? 왜!!\0" } };

ccEvMsgData pcMsg3_23[2] = {
    { 0, 0, "왠지…불길하다 무언가가…!\0…으윽!!\0이 이상은 이제 무리입니다!!\0" },
    { 0, 0, "당신의 뒤에 석상이 보이는 듯…\0음…그게 무슨 뜻일까요?\0\0" },
};

ccEvMsgData pcMsg3_04[1] = { { 0, 0, "Λ서버 에리어라면\\0새로운 아이템이 발견될지도…\0하지만 안되겠지…\0" } };

ccEvMsgData pcMsg3_14[2] = {
    { 0x1, 0, "All the dishes in my house are\0plastic.\0\0" },
    { 0, 0, "I'd break all of them if they were\0glass. It's just one of those\0\"feelings\"... you know?\0" },
};

ccEvMsgData pcMsg3_24[2] = {
    { 0x1, 0, "The city lights of Carmina\0Gadelica are very beautiful. They\0are like jewels in the sky.\0" },
    { 0, 0, "They are too bright for me.\0\0\0" },
};

ccEvMsgData pcMsg3_05[1] = { { 0, 0, "'운이 없는 여자' 사람들은 나를 그렇게\0부릅니다…하지만 걸린 적도 있어요\\0비록 식중독이었지만…\0" } };

ccEvMsgData pcMsg3_15[2] = {
    { 0x1, 0, "There are no strings on any of my\0shoes.\0\0" },
    { 0, 0, "The shoe strings keep breaking on\0me for some reason.\0\0" },
};

ccEvMsgData pcMsg3_25[2] = {
    { 0x1, 0, "I met someone for the first time and\0we ended up playing together until\0early in the morning.\0" },
    { 0, 0, "But everyone tells me that the\0server was down that day, so I\0couldn't have played.\0" },
};

ccEvMsgData pcMsg3_06[1] = { { 0, 0, "바이러스 무서워…\0\0\0" } };

ccEvMsgData pcMsg3_16[2] = {
    { 0x1, 0, "매일 １０통정도 메일이 오는데,그 중\000４통은 수상쩍은 첨부화일이고 나머지\\0６통은 스팸메일 아님 음란사이트메일…\0" },
    { 0, 0, "이런 나기때문에 바이러스대책은\0만전을 기했다고 생각했는데…\0\0" },
};

ccEvMsgData pcMsg3_26[2] = {
    { 0x1, 0, "…여기서만 하는 얘긴데…\0얼마전 '더 월드'\0하면서 깜빡 잠이 들었어요…\0" },
    { 0, 0, "문득 잠이깨서 친구에게 사과했더니,\0친구 '엇?아까까지 평상시처럼 놀았\0잖아' 하대요…등골이 오싹했습니다…\0" },
};

ccEvMsgData pcMsg3_07[2] = {
    { 0x1, 0, "후후훗…이런 저이지만 실은\0레어는 아닌데 좀처럼 안보는\0아이템을 손에 넣었어요…\0" },
    { 0, 0, "“피로시의 자서전”이라고 하는데요…\0이 게임, 책이 귀한 것 아닌가요?\0드디어 저에게도 운이 찾아온 걸까요\\0" },
};

ccEvMsgData pcMsg3_17[2] = {
    { 0x1, 0, "그러고보니 지금까지 바이러스 첨부화일\0이나 스팸메일밖에 안왔었는데 최근에는\0당첨메일이 오고 있어요!\0" },
    { 0, 0, "단돈 ２십만원으로 신기종 pc를\0구입했어요!\0이런 행운이 있어도 괜찮은지!\0" },
};

ccEvMsgData pcMsg3_27[2] = {
    { 0x1, 0, "…아, 나에게도 친구가 생겼어요!\0언제나 창밖에서 이쪽을 바라보고 있는\0빨간스커트의 여자아이(^^)\0" },
    { 0, 0, "…엇? …유령?\0아하하, 그런거 있을리가 없죠!\0…어? …그러고 보니 여긴 ３층이다…\0" },
};

ccEvMsgData* pcMsg3[48] = {
    pcMsg3_00, pcMsg3_10, pcMsg3_20, pcMsg3_01, pcMsg3_11, pcMsg3_21,
    pcMsg3_02, pcMsg3_12, pcMsg3_22, pcMsg3_03, pcMsg3_13, pcMsg3_23,
    pcMsg3_04, pcMsg3_14, pcMsg3_24, pcMsg3_05, pcMsg3_15, pcMsg3_25,
    pcMsg3_06, pcMsg3_16, pcMsg3_26, pcMsg3_07, pcMsg3_17, pcMsg3_27,
    pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01,
    pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01,
    pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01,
    pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01, pcMsg3_01,
};

ccEvMsgData pcMsg4_00[1] = { { 0x100, 0, "어이!\0잘 놀고 있어?\0\0" } };

ccEvMsgData pcMsg4_10[1] = { { 0, 0, "그런데…너 무녀가 아니잖아!\0빨간색이라 속았다…\0미안하지만, 난 무녀 외에는 얘기 안한다\0" } };

ccEvMsgData pcMsg4_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg4_01[1] = { { 0, 0, "이 게임 무지 재밌다아~\0허걱? 난 프로그램개발 관계자\0아니양 (^_^;)\0" } };

ccEvMsgData pcMsg4_11[1] = { { 0, 0, "이 게임 말로 표현 못할 정도로 좋다!\0특히 기획이 좋지! 최고당!\0\0" } };

ccEvMsgData pcMsg4_21[1] = { { 0, 0, "피로시를 만나면 안부 전해줘!\0\0\0" } };

ccEvMsgData pcMsg4_02[1] = { { 0, 0, "랜덤 에리어기능\0무지 재밌어\\0두근두근거려\0" } };

ccEvMsgData pcMsg4_12[2] = {
    { 0x1, 0, "얼마전 여자애하고 같이 모험했었는데\0근데말야~ 아무래도 현실에서는\0무녀인것 같단말야~\0" },
    { 0, 0, "나 운명적인 만남을 느꼈어!\0\0\0" },
};

ccEvMsgData pcMsg4_22[2] = {
    { 0x1, 0, "얼마 전 이상한게 생겨서말야…\0뭘까 하고 병원에 갔더니 챠독나방\\0이란 벌레가 원인이었다\0" },
    { 0, 0, "너도 조심하는게 좋아\0\0\0" },
};

ccEvMsgData pcMsg4_03[1] = { { 0, 0, "서버가 다운되었다고?\0그딴건 관계 없어\\0재밌는건 재밌는거지\\0" } };

ccEvMsgData pcMsg4_13[1] = { { 0, 0, "무슨 소릴 하는거야!\0서버는 다운이 돼야 서버지!\0그런게 또 재밌잖아!\0" } };

ccEvMsgData pcMsg4_23[1] = { { 0, 0, "에구구\0안 읽은 책이 쌓여 있어…\0'더 월드' 가 재밌어서!\0" } };

ccEvMsgData pcMsg4_04[1] = { { 0, 0, "휴후 Λ서버가 오픈되었다!\0더더욱 재밌어질거 같은데!\0\0" } };

ccEvMsgData pcMsg4_14[2] = {
    { 0x1, 0, "You seem to be playing a lot with\0girls, but this is an online game,\0so they may not actually be girls.\0" },
    { 0, 0, "I'm not bragging or anything, but\0the girl that I play with is a\0priestess in real life!\0" },
};

ccEvMsgData pcMsg4_24[1] = {
    { 0, 0, "I get so anxious when I'm in\0Carmina Gadelica! Hey, I don't\0have ulterior motives or anything.\0" },
};

ccEvMsgData pcMsg4_05[1] = { { 0, 0, "큰일이난 것 같지만\0그건 그거대로 재밌잖아!\0\0" } };

ccEvMsgData pcMsg4_15[1] = {
    { 0, 0, "Even if the world ends, I can\0live on as long as the priestess\0is still around!\0" },
};

ccEvMsgData pcMsg4_25[2] = {
    { 0x1, 0, "They terminated my account for some\0reason!\0\0" },
    { 0, 0, "I did set up a dummy account in\0case these things happened, but I\0can't believe this!\0" },
};

ccEvMsgData pcMsg4_06[1] = { { 0, 0, "바이러스? 해커?\0그런거 신경안써!\0스릴이 있구 재밌잖아!\0" } };

ccEvMsgData pcMsg4_16[1] = { { 0, 0, "나말이지 해커라도 미코라면\\0용서할 거야! 음.. 뭐랄까 오히려\0해커인 미코라니 더 멋지잖아!\0" } };

ccEvMsgData pcMsg4_26[1] = { { 0, 0, "그런 버그들이 우글대는곳엔\0안들어가지! 패턴이야 패턴!\0\0" } };

ccEvMsgData pcMsg4_07[1] = { { 0, 0, "사람들이 늘어나면\\0더욱더 재밌어진다!\0\0" } };

ccEvMsgData pcMsg4_17[2] = {
    { 0x1, 0, "요전번에 리얼에서 미코라는 애하고\\0오프라인 만남을 가졌었어…\0\0" },
    { 0, 0, "미안, 내가 틀렸다!\0\0\0" },
};

ccEvMsgData pcMsg4_27[1] = { { 0, 0, "부탁이니깐 나에게 할아버지 말투로\0말하는것만은 그만둬 줘!\0신경쓰인단말야\0" } };

ccEvMsgData* pcMsg4[48] = {
    pcMsg4_00, pcMsg4_10, pcMsg4_20, pcMsg4_01, pcMsg4_11, pcMsg4_21,
    pcMsg4_02, pcMsg4_12, pcMsg4_22, pcMsg4_03, pcMsg4_13, pcMsg4_23,
    pcMsg4_04, pcMsg4_14, pcMsg4_24, pcMsg4_05, pcMsg4_15, pcMsg4_25,
    pcMsg4_06, pcMsg4_16, pcMsg4_26, pcMsg4_07, pcMsg4_17, pcMsg4_27,
    pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01,
    pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01,
    pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01,
    pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01, pcMsg4_01,
};

ccEvMsgData pcMsg5_00[1] = { { 0x100, 0, "………………………\0\0\0" } };

ccEvMsgData pcMsg5_10[1] = { { 0, 0, "…………………아……다시………\0무진장…속도가 느려지고  있네요\\0……그럼………다음에……봐요…\0" } };

ccEvMsgData pcMsg5_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg5_01[3] = {
    { 0x1, 0, "………………………\0\0\0" },
    { 0x1, 0, "………………………\0\0\0" },
    { 0, 0, "……미안합니다……회선이 느려서\0\0\0" },
};

ccEvMsgData pcMsg5_11[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "……이상하네……브로드밴드인데\0\0\0" },
};

ccEvMsgData pcMsg5_21[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "……무…슨……일…이신…지…?\0…어…죄송합…니다……끊어지겠다…\0………다시…다음에……@$*&\0" },
};

ccEvMsgData pcMsg5_02[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "……전……회선이 느려서……\0……별로……말걸지 않는……\0편이……좋겠어요\\0" },
};

ccEvMsgData pcMsg5_12[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "……음……앗……?\0……저  보입…니까……?\0…느려서…화면이 따라가질…못…하네\0" },
};

ccEvMsgData pcMsg5_22[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "………PING……３０００……은……\0……어떤……것……\0\0" },
};

ccEvMsgData pcMsg5_03[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "……서버다운?……\0전………매일이예요…\0……하하하하（-_-;）\0" },
};

ccEvMsgData pcMsg5_13[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "……앗……미안…해요……\0……화면이…정지해서…재기동…\0…했었어…요…\0" },
};

ccEvMsgData pcMsg5_23[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "…보통…으로…걷고 있는……것 처럼…\0보입니…까?……저에겐…워프……\0…하고있는…거로…밖에…안보입니다…\0" },
};

ccEvMsgData pcMsg5_04[3] = {
    { 0x1, 0, "………………………\0\0\0" },
    { 0x1, 0, "………………………\0\0\0" },
    { 0, 0, "…Λ서버가……오픈되었습니다\0………그 메일수신하는데\0……２０분……걸렸습니다…\0" },
};

ccEvMsgData pcMsg5_14[3] = {
    { 0x1, 0, "........\0\0\0" },
    { 0x1, 0, "........\0\0\0" },
    { 0, 0, "...For some... reason, \"The...\0World\"... eats up... my memory...\0I... should call CC... Corp...\0" },
};

ccEvMsgData pcMsg5_24[3] = {
    { 0x1, 0, ".........\0\0\0" },
    { 0x1, 0, ".........\0\0\0" },
    { 0, 0, "There are... more people in new\0...servers... so it's... heavier...\0than... usual...\0" },
};

ccEvMsgData pcMsg5_05[3] = {
    { 0x1, 0, "…음………힘들군요\\0\0\0" },
    { 0x1, 0, ".........\0\0\0" },
    { 0, 0, "...kind of... crazy...\0\0\0" },
};

ccEvMsgData pcMsg5_15[3] = {
    { 0x1, 0, "...kind of...crazy..\0\0\0" },
    { 0x1, 0, ".........\0\0\0" },
    { 0, 0, "CC Corp's customer... service...\0...said... they... don't... know...\0..........\0" },
};

ccEvMsgData pcMsg5_25[3] = {
    { 0x1, 0, "...kind of...crazy..\0\0\0" },
    { 0x1, 0, ".........\0\0\0" },
    { 0, 0, "...It freezes... every... time...\0I fight... monsters... so my level\0...won't go any... higher...\0" },
};

ccEvMsgData pcMsg5_06[2] = {
    { 0x1, 0, ".........\0\0\0" },
    { 0, 0, "……해커는………무서워요\\0\0\0" },
};

ccEvMsgData pcMsg5_16[2] = {
    { 0x1, 0, ".........\0\0\0" },
    { 0, 0, "……저희건…평상시에도……느린데…\0…바이러스……다운로드…하기전에…\0…접속…끊기는…건…아닌지…\0" },
};

ccEvMsgData pcMsg5_26[2] = {
    { 0x1, 0, ".........\0\0\0" },
    { 0, 0, "……해커는……좋은 커넥션…\0…쓰고 있…겠지……\0\0" },
};

ccEvMsgData pcMsg5_07[1] = { { 0, 0, "지금까진 대화도 제대로 못했었는데\0어쩐일인지 이젠 느리지않아요!\0원래는 이렇게 쾌적했었군요\\0" } };

ccEvMsgData pcMsg5_17[1] = { { 0, 0, "게임만 했더니 체력이 좀 약해져서\0아령을 사왔는데…\000１０ｋｇ은 좀 너무 무거운가 -_-a\0" } };

ccEvMsgData pcMsg5_27[2] = {
    { 0x1, 0, "………………………\0\0\0" },
    { 0, 0, "…아 고쳤다\0음, 가끔 느려질때도 있지만\0그래도 전에 비하면 빨라졌습니다 ^^\0" },
};

ccEvMsgData* pcMsg5[48] = {
    pcMsg5_00, pcMsg5_10, pcMsg5_20, pcMsg5_01, pcMsg5_11, pcMsg5_21,
    pcMsg5_02, pcMsg5_12, pcMsg5_22, pcMsg5_03, pcMsg5_13, pcMsg5_23,
    pcMsg5_04, pcMsg5_14, pcMsg5_24, pcMsg5_05, pcMsg5_15, pcMsg5_25,
    pcMsg5_06, pcMsg5_16, pcMsg5_26, pcMsg5_07, pcMsg5_17, pcMsg5_27,
    pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01,
    pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01,
    pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01,
    pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01, pcMsg5_01,
};

ccEvMsgData pcMsg6_00[1] = { { 0x100, 0, "안녕!\0요즘 어때?\0\0" } };

ccEvMsgData pcMsg6_10[1] = { { 0, 0, "…엇!\0우시와카한테서 메일이다 ^^\0그럼 다음에 보자!\0" } };

ccEvMsgData pcMsg6_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg6_01[1] = { { 0, 0, "중부사는 움직임이 둔하단말야!\0쌍검사로 하면 좋았을 걸\0\0" } };

ccEvMsgData pcMsg6_11[1] = { { 0, 0, "생각해보니 벤케이는 도끼가 아니라\\0창을 썼지… 캐릭터 다시 만들까…\0\0" } };

ccEvMsgData pcMsg6_21[1] = { { 0, 0, "그 무기 나한테 주…지않겠지\\0보라고, 일단 벤케이니깐말야\0무기 모으고 있거든 ^_^a\0" } };

ccEvMsgData pcMsg6_02[1] = { { 0, 0, "중부사는 움직임이 둔하단말야!\0쌍검사로 하면 좋았을 걸\0\0" } };

ccEvMsgData pcMsg6_12[1] = { { 0, 0, "아~나도 우시와카처럼 화려하게\0싸우고 싶다!\0\0" } };

ccEvMsgData pcMsg6_22[1] = { { 0, 0, "여러사람이 재미삼아 무기를 준다\0근데말야  어느것 하나 쓸모없는\0무기들 뿐이란 말야\0" } };

ccEvMsgData pcMsg6_03[2] = {
    { 0x1, 0, "물리계의 스킬은 고스트계에게는\0전혀 먹히질 않아\0\0" },
    { 0, 0, "마법계스킬을 갖추어두면 좋았을 걸\0\0\0" },
};

ccEvMsgData pcMsg6_13[1] = { { 0, 0, "아까 하야테님하고 얘기했는데\0중부사가 좋다고 해서 \0깜짝 놀랐어. 확실히 힘은 있지만…\0" } };

ccEvMsgData pcMsg6_23[1] = { { 0, 0, "보물상자에서 괜찮은 무기가 나왔는데\0무기를 너무 많이 가지고 있어서 울면서\0포기했어. 요정의 물품보관소에 맡겨둘걸\0" } };

ccEvMsgData pcMsg6_04[2] = {
    { 0x1, 0, "아무리 '몸'의 내성이 높아도\0마법이나 졸음은 막을수없지\\0\0" },
    { 0, 0, " '마음'의 내성이 더 올라가면 좋을텐데\0\0\0" },
};

ccEvMsgData pcMsg6_14[2] = {
    { 0x1, 0, "Although I'm a game character,\0I've got a weak point like the\0real Benkei.\0" },
    { 0, 0, "I think I might have flunked my\0midterms. \0\0" },
};

ccEvMsgData pcMsg6_24[2] = {
    { 0x1, 0, "I'm collecting weapons like the\0real weapons, but the real guy\0collected his enemy's weapons.\0" },
    { 0, 0, "But I can't PK in this version of\0\"The World,\" so... oh, well.\0\0" },
};

ccEvMsgData pcMsg6_05[2] = {
    { 0x1, 0, "애써서 '불'의 속성 장비를\0모았다고했는데\0\0" },
    { 0, 0, "다라이곤한텐\0통 먹히질 않았어…\0이번엔 '물'의 속성을 높여 볼까나?\0" },
};

ccEvMsgData pcMsg6_15[2] = {
    { 0x1, 0, "I didn't flunk my midterms! I was\0pretty close though. :-)\0\0" },
    { 0, 0, "If I flunked it, my mom would've\0taken the game away from me, but\0now I can play freely!\0" },
};

ccEvMsgData pcMsg6_25[2] = {
    { 0x1, 0, "I've got a pretty good collection\0of weapons now. I wonder how much\0money I could make...\0" },
    { 0, 0, "Oh! I shouldn't be having these\0thoughts!\0\0" },
};

ccEvMsgData pcMsg6_06[2] = {
    { 0x1, 0, "공격계 스킬을 갖추고 모험을 나가면\\0동료의 회복도 못해서 결국은 도중포기…\0\0" },
    { 0, 0, "역시 회복스킬은 중요하지\\0\0\0" },
};

ccEvMsgData pcMsg6_16[2] = {
    { 0x1, 0, "…그런데 우시와카녀석 늦네\0오기로 해놓고선 도무지\\0오질않으니…뭐하고 있는거야…\0" },
    { 0, 0, "설마 이걸로 기죽은 건\0아닐테지…?　이 정도로 기죽으면\\0벤케이의 라이벌이라 할수 없다구!\0" },
};

ccEvMsgData pcMsg6_26[2] = {
    { 0x1, 0, "진짜 벤케이처럼 무기를 모으다가\0타운이 위험을 느끼고나서 부터 여러\0사람들이 선뜻 무기를 주게 되었지\\0" },
    { 0, 0, "이상한 소문도 있고, 모두가 이번을 계기로\0접는 걸까… 뭐, 그건 그렇고 이제\0조금 더 있으면 １００개가 된다! 헤헤헤…\0" },
};

ccEvMsgData pcMsg6_07[1] = { { 0, 0, "중검사란 움직임은 둔하지만\0그 점이 믿음직스러워서 좋지\\0\0" } };

ccEvMsgData pcMsg6_17[1] = { { 0, 0, "후후…힘의 벤케이, 기술의 우시와카!\0너희쪽 창천, 창해에게도\0지지 않는다!\0" } };

ccEvMsgData pcMsg6_27[1] = { { 0, 0, "드디어 무기수집 １００개달성!\0…한 것까진 좋은데, 짐도 보관소도\0꽉 차서…어떻게 하지, 이거?\0" } };

ccEvMsgData* pcMsg6[48] = {
    pcMsg6_00, pcMsg6_10, pcMsg6_20, pcMsg6_01, pcMsg6_11, pcMsg6_21,
    pcMsg6_02, pcMsg6_12, pcMsg6_22, pcMsg6_03, pcMsg6_13, pcMsg6_23,
    pcMsg6_04, pcMsg6_14, pcMsg6_24, pcMsg6_05, pcMsg6_15, pcMsg6_25,
    pcMsg6_06, pcMsg6_16, pcMsg6_26, pcMsg6_07, pcMsg6_17, pcMsg6_27,
    pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01,
    pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01,
    pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01,
    pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01, pcMsg6_01,
};

ccEvMsgData pcMsg7_00[1] = { { 0x100, 0, "안녕하세요\\0요즘 어떠세요?\0\0" } };

ccEvMsgData pcMsg7_10[1] = { { 0, 0, "…응?…어디선가 도움을 청하는 소리가!\0미소녀검사 하야테, 지금 갑니다!\0앗, 얘기는 다음에~\0" } };

ccEvMsgData pcMsg7_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg7_01[1] = { { 0, 0, "쌍검사는 약한 것 같지 않나요?\0하아, 중부사로 할 걸…\0\0" } };

ccEvMsgData pcMsg7_11[2] = {
    { 0x1, 0, "울려라 쌍검… 하야테 빔!!\0자, 각오하세요!\0미소녀 검사 프린세스 하야테예요!\0" },
    { 0, 0, "헉! 언제부터 거기 있었어요?\0\0\0" },
};

ccEvMsgData pcMsg7_21[2] = {
    { 0x1, 0, "잠깐! 그 무기 본적 없는 무긴데!\0\0\0" },
    { 0, 0, "흠…잠깐, 그거…나도 있는거네\0좀더 강한 무기 갖고싶다는 생각 안들어요?\0\0" },
};

ccEvMsgData pcMsg7_02[1] = { { 0, 0, "쌍검사는 약한 것 같지 않나요?\0하아, 중부사로 할 걸…\0\0" } };

ccEvMsgData pcMsg7_12[2] = {
    { 0x1, 0, "뭔가, 등장할 때 임팩트가 필요한데 말야\0\0\0" },
    { 0, 0, "하지만, 바보같은 생각하기 전에\0레벨 업을 해둬야지.\0안그러면 창피하잖아요?\0" },
};

ccEvMsgData pcMsg7_22[2] = {
    { 0x1, 0, "잠깐! 그 무기 본적 없는 무긴데!\0\0\0" },
    { 0, 0, "어디서 구했어요? 나도 갖고싶어!\0\0\0" },
};

ccEvMsgData pcMsg7_03[2] = {
    { 0x1, 0, "마법계의 스킬은 골렘계열에겐\0그다지 효과가 없죠…\0\0" },
    { 0, 0, "물리계 스킬을 갖추면 좋았을텐데\0\0\0" },
};

ccEvMsgData pcMsg7_13[1] = { { 0, 0, "아까 벤케이님하고 얘기하다가, 서로 \0상대방 직업을 부러워하길래 웃었어요\\0^^; 확실히 쌍검사가 빠르지만…\0" } };

ccEvMsgData pcMsg7_23[2] = {
    { 0x1, 0, "엇! 또 새 무기 구한거예요?\0\0\0" },
    { 0, 0, "어떻게하면 단기간에 그렇게 많은\0무기를 구할 수 있지?\0\0" },
};

ccEvMsgData pcMsg7_04[2] = {
    { 0x1, 0, "'마음'의 내성이 높다고는 하나\0독이나 마비를 막는건 불가능하죠\0\0" },
    { 0, 0, "아아 '몸'의 내성을 올리려면\\0어떻게 해야 하나요…?\0\0" },
};

ccEvMsgData pcMsg7_14[2] = {
    { 0x1, 0, "If you've got any problems, please\0tell me and the Beautiful Warrior\0Hayate will fix it!\0" },
    { 0, 0, "Oh, but you seem stronger than me.\0I'll count on you when I'm in\0trouble.\0" },
};

ccEvMsgData pcMsg7_24[1] = {
    { 0, 0, "What's the most powerful Twin\0Blade weapon in ?? Server? I'll\0get it first this time!\0" },
};

ccEvMsgData pcMsg7_05[2] = {
    { 0x1, 0, "이게 뭐야!\0'수'속성 장비로 도배한 내 공격이\0\0" },
    { 0, 0, "하이드로사우르스에게는\0전혀 효과가 없더군요…\0'화'속성을 올려서 도전해봐야겠어요\\0" },
};

ccEvMsgData pcMsg7_15[2] = {
    { 0x1, 0, "I tried to help some people the\0other day like a good hero should.\0\0" },
    { 0, 0, "But the monsters were much more\0powerful than I thought, so I\0died! I need to get stronger!\0" },
};

ccEvMsgData pcMsg7_25[1] = {
    { 0, 0, "What? Where did you get that weapon?!\0I open every single chest\0I find, but I've never seen it!\0" },
};

ccEvMsgData pcMsg7_06[2] = {
    { 0x1, 0, "회복 스킬은 충분했는데\0조무래기 적들에게 포위당해서 전멸당하고\\0말았습니다…T.T\0" },
    { 0, 0, "역시 적을 한꺼번에 날려버릴\0공격스킬도 중요하겠네요…\0\0" },
};

ccEvMsgData pcMsg7_16[1] = { { 0, 0, "신음하는 쌍검~필살~하야테 저스티스~\0초 귀여운 미소녀검사 하야테~\0'정의를 위해서라면 악도 행한다☆'\0" } };

ccEvMsgData pcMsg7_26[2] = {
    { 0x1, 0, "잠깐 기다려!\0그 쌍검은 처음 본다!\0\0" },
    { 0, 0, "넌 정말 쌍검을 여러가지\\0잘도 구하는구나~! 감탄했다…\0남아도는거 있음 좀 줘라（-_-+）\0" },
};

ccEvMsgData pcMsg7_07[1] = { { 0, 0, "쌍검사는 힘은 약하지만\0재빠르고 멋지죠\0\0" } };

ccEvMsgData pcMsg7_17[2] = {
    { 0x1, 0, "그러고보니, 최근에 정의의 사도\0흉내가 익숙해 졌어요\\0미소녀검사 하야테 등장!…이라고 ^^\0" },
    { 0, 0, "솔로 플레이는 이제 충분히 했으니까…\0다음엔 전대물…을 할까? 당연히 내가 레드!\0열혈정의 하야텐져!\0" },
};

ccEvMsgData pcMsg7_27[2] = {
    { 0x1, 0, "저기저기~ 그거 혹시\0최강클래스 쌍검아냐?\0정말 너 대단하구나~!\0" },
    { 0, 0, "…앗, 죄송합니다!\0전 흥분하면 말을 막해버리거든요\\0헤헤헤 ^^;\0" },
};

ccEvMsgData* pcMsg7[48] = {
    pcMsg7_00, pcMsg7_10, pcMsg7_20, pcMsg7_01, pcMsg7_11, pcMsg7_21,
    pcMsg7_02, pcMsg7_12, pcMsg7_22, pcMsg7_03, pcMsg7_13, pcMsg7_23,
    pcMsg7_04, pcMsg7_14, pcMsg7_24, pcMsg7_05, pcMsg7_15, pcMsg7_25,
    pcMsg7_06, pcMsg7_16, pcMsg7_26, pcMsg7_07, pcMsg7_17, pcMsg7_27,
    pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01,
    pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01,
    pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01,
    pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01, pcMsg7_01,
};

ccEvMsgData pcMsg8_00[1] = { { 0x100, 0, "안녕\\0\0\0" } };

ccEvMsgData pcMsg8_10[1] = { { 0, 0, "너도 좋아하지? 업계 완전 비화 (^_^)\0기가네트에 있는 티호이한테 \0구해둘테니까! 기다리고 있어!\0" } };

ccEvMsgData pcMsg8_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg8_01[2] = {
    { 0x1, 0, "역시 Ｗ３, 제대로 하면 다르긴\\0다르네? 패치나와도 쉽게는\0고쳐지지 않을거라고 생각했었는데\0" },
    { 0, 0, "의외로 어떻게 접속은 되는군.\0잘한다ＣＣ\0\0" },
};

ccEvMsgData pcMsg8_11[1] = { { 0, 0, "진짜! 정말로 나왔다!\0'반짝반짝 다이어리'의 시라미양\\0내가슴에 １００ＨＩＴ콤보\0" } };

ccEvMsgData pcMsg8_21[1] = { { 0, 0, "그얘기 들었어? 이번에 드디어 반다이직영\0건담베이스 사이드１０ 부산에 오픈!\0아! 건담 콕핏트를 완전 재현 했다는…\0" } };

ccEvMsgData pcMsg8_02[2] = {
    { 0x1, 0, "창천과 창해\0왜, 그 Σ 서버의 오카마가 겨뤘던 녀석\0\0" },
    { 0, 0, "꽤 상황이 위험한 모양이던데\0음, 마루제에서 나온 말이라 믿을 순\\0없지만\0" },
};

ccEvMsgData pcMsg8_12[2] = {
    { 0x1, 0, "게임잡지 게-통 봤냐? 그거 진짜 못쓰겠어.\0그래서 ＢＱ세대는 싫다니깐\\0\0" },
    { 0, 0, "우쭐대고 광선을 마구 쏴대니깐\\0이렇게 되는 거라구\0\0" },
};

ccEvMsgData pcMsg8_22[1] = {
    { 0, 0, "JE그룹 전사장, 또 누군가가 덮쳤다던데\0그럴만도 하지. 보디가드가 있다고 해도 늘\000１억이나 갖고다니면, 고양이라도 덮치겠다\0" },
};

ccEvMsgData pcMsg8_03[1] = { { 0, 0, "요전번에 그거\0시스템 관리자들이 사라졌다는 이야기래\0\0" } };

ccEvMsgData pcMsg8_13[1] = { { 0, 0, "시라미양 껴안는 베개 정말 죽이더라\\0SN이 만든 물건이니까.\0헬로 옥션에서도 무지 비쌌다던데\0" } };

ccEvMsgData pcMsg8_23[1] = { { 0, 0, "코볼트아주머니 올해 ９５세 라는데\0진짜로 그렇게 안보여…정말이지\\0마블제약과의 유착. 뭔가 냄새가 나\0" } };

ccEvMsgData pcMsg8_04[2] = {
    { 0x1, 0, "Λ가 열렸다는 것은 ＮＥＬ을 잠근 \0것일까? 하지만 판매까지 두달 \0있잖아\0" },
    { 0, 0, "아무리 ＰＡ하고 사이가 좋다해도 Ｊ온리\0에서 플라잉은 없겠지?\0\0" },
};

ccEvMsgData pcMsg8_14[2] = {
    { 0x1, 0, "I went to Comiket the other day.\0\"Studio Red Frog\" had a huge line\0in front of it and they sold out!\0" },
    { 0, 0, "I mean 10k copies were sold out in\0one hour! I got a copy, and it's\0great!\0" },
};

ccEvMsgData pcMsg8_24[2] = {
    { 0x1, 0, "It's going to be on this month's\0\"Flesh!\" but Kaki and Sawa are\0going out!\0" },
    { 0, 0, "I'm totally depressed! I don't\0think I'm going to get over it.\0\0" },
};

ccEvMsgData pcMsg8_05[2] = {
    { 0x1, 0, "왠지 ＣＣ사 양복쟁이녀석들 위험한거 같아\0아마, 반이상이 Ｗ측 녀석이라지?\0\0" },
    { 0, 0, "하얀배지하고는 성격이 안맞아\000２, ３명은 짤리겠는데 어이구…\0\0" },
};

ccEvMsgData pcMsg8_15[2] = {
    { 0x1, 0, "The magazine I got the other day\0was great! It's already going for\0$500 in an online auction!\0" },
    { 0, 0, "I guess everyone is just in love\0with it. Really.\0\0" },
};

ccEvMsgData pcMsg8_25[2] = {
    { 0x1, 0, "The novel \"Bonds of Blood\" has sold\0over 5 million copies, and George\0Stevens is going to make a film!\0" },
    { 0, 0, "The guy was an unknown author. It\0really is the American dream.\0\0" },
};

ccEvMsgData pcMsg8_06[2] = {
    { 0x1, 0, "보안담당 패거리들 울고 있겠지?\0ＰＤ도 아이스도 전멸이면…?\0\0" },
    { 0, 0, "방화벽 어쩌구 했던 때를\0그리워하거나 하면서…\0\0" },
};

ccEvMsgData pcMsg8_16[1] = { { 0, 0, "'반짝반짝 다이어리'를 전부 클리어\\0시라미양을 공략하는데는 메그 이벤트와\000１７시에 하교하면서 삼바 추면 ＯＫ!\0" } };

ccEvMsgData pcMsg8_26[1] = { { 0, 0, "모델 전지영이 사마귀를 딸에게 이식\0한거 같아…. 역시나 압구정의 여왕!\0미경이 너무 이뻐! 사마귀!\0" } };

ccEvMsgData pcMsg8_07[1] = { { 0, 0, "결국 프랙토 합병했나?\0그랬을걸…\0\0" } };

ccEvMsgData pcMsg8_17[2] = {
    { 0x1, 0, "게-통 게임잡지 봤니? 진짜 죽이는 정보!\0'반짝반짝 다이어리２'발매예정!\0신 캐릭터 히지키양 탄생~!\0" },
    { 0, 0, "하로오크에서 시라미양 안는 베개로\000２００만원 까지 갔던 것 같고, 올해도\0반짝반짝 인 마이하트 인가?\0" },
};

ccEvMsgData pcMsg8_27[1] = { { 0, 0, "양동진, 최근에 양파머리가 점점\0커지고 있는가 했더니 아무래도\0진짜 양파를 이식한거 같아\0" } };

ccEvMsgData* pcMsg8[45] = {
    pcMsg8_00, pcMsg8_10, pcMsg8_20, pcMsg8_01, pcMsg8_11, pcMsg8_21,
    pcMsg8_02, pcMsg8_12, pcMsg8_22, pcMsg8_03, pcMsg8_13, pcMsg8_23,
    pcMsg8_04, pcMsg8_14, pcMsg8_24, pcMsg8_05, pcMsg8_15, pcMsg8_25,
    pcMsg8_06, pcMsg8_16, pcMsg8_26, pcMsg8_07, pcMsg8_17, pcMsg8_27,
    pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01,
    pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01,
    pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01, pcMsg8_01,
    pcMsg8_01, pcMsg8_01, pcMsg8_01,
};

ccEvMsgData pcMsg9_00[1] = { { 0x100, 0, "요즘 어떠세요?\0\0\0" } };

ccEvMsgData pcMsg9_10[1] = { { 0, 0, "…아앗! 이야기하고 있는 사이에 메일이\0많이 쌓여버렸네!!\0미안해요, 잠깐 정리좀할께요 -_-/\0" } };

ccEvMsgData pcMsg9_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg9_01[1] = { { 0, 0, "조금전에 이 게임 시작하고\\0이제야 겨우 익숙해졌어요\\0\0" } };

ccEvMsgData pcMsg9_11[1] = { { 0, 0, "친구 １００명이 생기면 좋겠다 -_-a\0\0\0" } };

ccEvMsgData pcMsg9_21[1] = { { 0, 0, "저희집 친척들간엔 싸움이\0그치질 않아요\\0모두 사이좋게 지내면 좋을텐데…\0" } };

ccEvMsgData pcMsg9_02[2] = {
    { 0x1, 0, "전에 오르카하고 다니지 않았었나요?\0\0\0" },
    { 0, 0, "대단하네요, 그런 유명한 사람과\\0아는사이라니\0\0" },
};

ccEvMsgData pcMsg9_12[2] = {
    { 0x1, 0, "저, 저기…오르카님하고 아는 사이면\\0혹시 발뭉크님하고도\0아는 사람인가요?\0" },
    { 0, 0, "그렇다면, 소개받고 싶은데\0…말예요\\0\0" },
};

ccEvMsgData pcMsg9_22[2] = {
    { 0x1, 0, "저, 어쩐지 사촌이 저를 싫어하는 것\0같아요…슬퍼요 ㅠㅠ\0\0" },
    { 0, 0, "하지만 전 저의 신념을 굽히지\\0않겠습니다!\0반드시 사이좋게 지낼거야!\0" },
};

ccEvMsgData pcMsg9_03[1] = { { 0, 0, "저번엔 갑자기 게임이 다운됐죠\0괜찮았나요?\0\0" } };

ccEvMsgData pcMsg9_13[1] = { { 0, 0, "지금 현재 친구들 리스트 ３８명입니다!\0나머지 ６２명!　힘내자~!\0\0" } };

ccEvMsgData pcMsg9_23[2] = {
    { 0, 0, "게임이 다운된 걸 뒤늦게 알았거든요\\0그때 마침 친구하고 통화중이어서…\0친구에게 감사! 에헤헤 ^^;\0" },
    { 0, 0, "\0\0\0" },
};

ccEvMsgData pcMsg9_04[1] = { { 0, 0, "Λ서버가 복구되어서\0정말 다행입니다\0\0" } };

ccEvMsgData pcMsg9_14[2] = {
    { 0x1, 0, "이 타운에서 창천의 발뭉크님을 만났어요\\0하아… 너, 너무 멋져요~\0\0" },
    { 0, 0, "만약 저랑 파티 맺자고 하신다면\\0기절해 버릴지도\0\0" },
};

ccEvMsgData pcMsg9_24[2] = {
    { 0x1, 0, "이 세계의 사람들은, 서로를 상처 입히기만 하고\\0너무 불친절한 것 같아요\\0\0" },
    { 0, 0, "조금만 더 상대를 생각하면 좋을텐데\0모두 사이좋게 지내는게 제일이죠\0\0" },
};

ccEvMsgData pcMsg9_05[1] = { { 0, 0, "일단 왔습니다만\0서버 상태가 나빠서\0모험은 그만둘까…\0" } };

ccEvMsgData pcMsg9_15[1] = { { 0, 0, "친구 １００명 만들기, 드디어 ５４명 달성!\0드디어 반을 넘겼어요\\0\0" } };

ccEvMsgData pcMsg9_25[2] = {
    { 0x1, 0, "친구들과 드라이브 갔었는데 정말 좋았어요\\0날씨 좋은 날은, 오픈카가 최고에요!\0\0" },
    { 0, 0, "하지만, 돌아올 때 비가 와가지고\\0홀딱 젖어 버렸어요\\0\0" },
};

ccEvMsgData pcMsg9_06[1] = { { 0, 0, "해커도 참 너무 하네요\\0바이러스를 뿌리다니…\0\0" } };

ccEvMsgData pcMsg9_16[2] = {
    { 0x1, 0, "친구 １００명 계획~!\0친구리스트 ７０명 돌파했습니다!\0이제 ３０명만 있으면 １００명!\0" },
    { 0, 0, "사용자가 줄었는데 할 수 있을까…\0\0\0" },
};

ccEvMsgData pcMsg9_26[2] = {
    { 0x1, 0, "사촌의 ＰＣ가 바이러스에 감염된 것\0같아요…. 저를 싫어한다고 생각했었기\\0때문에 저를 믿어 준 건 일단 기쁘지만…\0" },
    { 0, 0, "난 컴퓨터로는 '더 월드'\0밖에 해본 적 없거든요!\0어, 어떡하지~…?!\0" },
};

ccEvMsgData pcMsg9_07[1] = { { 0, 0, "최근엔 서버의 상태도 좋은 것 같고\\0왠지 안심이 되네요\\0\0" } };

ccEvMsgData pcMsg9_17[2] = {
    { 0x1, 0, "친구 １００명 계획~!\0드디어 친구 １００명이 생겼습니다!\0해냈다~!!\0" },
    { 0, 0, "근데 １００명이나 있으니\0그만큼 메일도 잔뜩오는 바람에 …\0답장을 쓰는데만 하루가 꼬박걸립니다…ㅠㅠ\0" },
};

ccEvMsgData pcMsg9_27[2] = {
    { 0x1, 0, "파트너가 컴퓨터를 가르쳐줘서 망가진\\0사촌의 컴퓨터를 그럭저럭 고칠수\\0있었어요!\0" },
    { 0, 0, "사촌이 싫어한다고 생각했었는데\0제가 괜히 오해했던 것\0같아요…-_-a 다행이네요 ^^\0" },
};

ccEvMsgData* pcMsg9[48] = {
    pcMsg9_00, pcMsg9_10, pcMsg9_20, pcMsg9_01, pcMsg9_11, pcMsg9_21,
    pcMsg9_02, pcMsg9_12, pcMsg9_22, pcMsg9_03, pcMsg9_13, pcMsg9_23,
    pcMsg9_04, pcMsg9_14, pcMsg9_24, pcMsg9_05, pcMsg9_15, pcMsg9_25,
    pcMsg9_06, pcMsg9_16, pcMsg9_26, pcMsg9_07, pcMsg9_17, pcMsg9_27,
    pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01,
    pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01,
    pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01,
    pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01, pcMsg9_01,
};

ccEvMsgData pcMsg10_00[1] = { { 0x100, 0, "안녕!\0\0\0" } };

ccEvMsgData pcMsg10_10[1] = { { 0, 0, "이 이상의 대화는 짭새가 들을지도\0모릅니다…미안하지만 전\\0실례합니닷! 또 연락하죠!\0" } };

ccEvMsgData pcMsg10_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg10_01[1] = { { 0, 0, "당신 ＰＣ는 꽤 멋지군요!\0\0\0" } };

ccEvMsgData pcMsg10_11[1] = { { 0, 0, "게임이라도 밖의 세계는 기분\0좋군요~ 아~실수를 좀 \0해서… ( -_-)a\0" } };

ccEvMsgData pcMsg10_21[1] = { { 0, 0, "나에게 있어서 멋진 사람은 전부다\0형님 입니다, 형님!!\0\0" } };

ccEvMsgData pcMsg10_02[2] = {
    { 0x1, 0, "전에 멋진 ２인조 ＰＣ를 봤었습니다\0분명히 '피아나의 후예'라\\0했었는데…\0" },
    { 0, 0, "또 만나고 싶슴다\0\0\0" },
};

ccEvMsgData pcMsg10_12[1] = { { 0, 0, "음성입력이 되니 살았다는 기분입니다~\0손가락이 하나 없어서, 키보드로\0하면 힘듭니다!\0" } };

ccEvMsgData pcMsg10_22[1] = { { 0, 0, "형님! 죽이고 죽고 결말을 짓는다\0…그것이 생명의 순환! 그것이 우리들의\0\"의리\"인 겁니다! (-_-)o\0" } };

ccEvMsgData pcMsg10_03[1] = { { 0, 0, "뭔가 대단한 일이 있던것 같군요\\0\0\0" } };

ccEvMsgData pcMsg10_13[1] = { { 0, 0, "뭔가 돈이 될 건수 없을까요~\0\0\0" } };

ccEvMsgData pcMsg10_23[1] = { { 0, 0, "형님. '더 월드' 에는 사시미칼이나\0각목은 없습니까?\0\0" } };

ccEvMsgData pcMsg10_04[1] = { { 0, 0, "아까 전멸했슴다\0Λ서버에서 모험하는 것은\0아직 너무 이른것 같슴다 (T-T）\0" } };

ccEvMsgData pcMsg10_14[1] = { { 0, 0, "젠장, Λ서버의 몬스터 놈들! 현실 이었다면\\0그런 파리들 쯤 문제 없는데!\0\0" } };

ccEvMsgData pcMsg10_24[2] = {
    { 0x1, 0, "큰 조직에 있었는데, 조직이 해산 돼가지고\\0앞으로 어떻게 살아야 할 지 막막합니다\0\0" },
    { 0, 0, "손 씻고 깨끗하게 살아보려고 해도…\0그게 또 큰일입니다\0\0" },
};

ccEvMsgData pcMsg10_05[1] = { { 0, 0, "이렇게 서버장애가 계속되다니\0어째 배신당하는 느낌입니다…\0이 게임 좋아했었는데\0" } };

ccEvMsgData pcMsg10_15[1] = { { 0, 0, "CC사 놈들 일은 제대로 하고 있답니까?0회사로 쫓아가서 엎어버리는게 낫겠습니다\0\0" } };

ccEvMsgData pcMsg10_25[2] = {
    { 0x1, 0, "전에 옛날 똘마니를 만났는데\0이젠 손 씻고, 애가 둘이더군요.\0\0" },
    { 0, 0, "이 바닥에 있던 인간이\0손씻고 제대로 사는게 쉬운 일이 아닌데\0참 대단한 녀석입니다\0" },
};

ccEvMsgData pcMsg10_06[1] = { { 0, 0, "Ω서버는 복구가 언제 될지 전망이\0확실치 않은 거 같습니다\0왜 이런 일이…\0" } };

ccEvMsgData pcMsg10_16[1] = { { 0, 0, "하지만 이렇게 이상하게되어 버린\0것이 바이러스 탓이라는게\0사실입니까?\0" } };

ccEvMsgData pcMsg10_26[1] = { { 0, 0, "망할 해커놈들!!\0형님이 한마디만 하시면, 이 Ａ-길\\0목숨을 걸고 놈들을 담가버리겠습니다!!\0" } };

ccEvMsgData pcMsg10_07[1] = { { 0, 0, "당신 ＰＣ 멋지군요!\0…앗 데자뷰가……\0\0" } };

ccEvMsgData pcMsg10_17[2] = {
    { 0x1, 0, "지금 밖에 짭새들이 진을 치고\\0저를 기다리고 있습니다…\0헷, 또 사고 쳐가지고…\0" },
    { 0, 0, "다음은 ７년후인가…\0그때 '더 월드' 는\0어떻게 되어 있을까…?\0" },
};

ccEvMsgData pcMsg10_27[1] = { { 0, 0, "다음에 빵에서 나오면 저하고\\0오프에서 만나 주십시오, 형님!\0\0" } };

ccEvMsgData* pcMsg10[48] = {
    pcMsg10_00, pcMsg10_10, pcMsg10_20, pcMsg10_01, pcMsg10_11, pcMsg10_21,
    pcMsg10_02, pcMsg10_12, pcMsg10_22, pcMsg10_03, pcMsg10_13, pcMsg10_23,
    pcMsg10_04, pcMsg10_14, pcMsg10_24, pcMsg10_05, pcMsg10_15, pcMsg10_25,
    pcMsg10_06, pcMsg10_16, pcMsg10_26, pcMsg10_07, pcMsg10_17, pcMsg10_27,
    pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01,
    pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01,
    pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01,
    pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01, pcMsg10_01,
};

ccEvMsgData pcMsg11_00[1] = { { 0x100, 0, "할말 있어 ?\0\0\0" } };

ccEvMsgData pcMsg11_10[1] = { { 0, 0, "뭐야! 너 너무 귀찮게 구는거 아냐?\0난 이렇게 보여도 바쁘단말야!\0다음에 보자!\0" } };

ccEvMsgData pcMsg11_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg11_01[1] = { { 0, 0, "여기 타운은 물건이 별루네\0\0\0" } };

ccEvMsgData pcMsg11_11[1] = { { 0, 0, "무지 촌스런자식 없지 않아?\0유키인가 하는 녀석\0뭔데 그녀석? 무지 열받는다니까\\0" } };

ccEvMsgData pcMsg11_21[1] = { { 0, 0, "학교에서 무지 열받는 선생이 있어\\0자꾸 무릎 꿇으라고 하는 인간\0그렇게 하고 싶으면 자기나 할 것이지\\0" } };

ccEvMsgData pcMsg11_02[1] = { { 0, 0, "여기 타운 물건이 별로 없어\\0\0\0" } };

ccEvMsgData pcMsg11_12[1] = { { 0, 0, "Ａ-길은 야쿠자처럼 말하지만,\0어딘지 거짓말 같지 않아?\0분명 중딩이야. 그 녀석\0" } };

ccEvMsgData pcMsg11_22[1] = { { 0, 0, "잘 모르는 애가 사귀자고 했는데\0얼굴이 아주 예술로 엉망이더라고\\0폭탄은 제발 사라져줘!!\0" } };

ccEvMsgData pcMsg11_03[1] = { { 0, 0, "'더 월드' 는  서버가 금방\\0다운되거든\\0\0" } };

ccEvMsgData pcMsg11_13[1] = { { 0, 0, "사치코 정말 위험하다니까…\0아마 서버 다운된 것도 그 녀석 탓이야\0절대 뭔가에 홀렸다니까…\0" } };

ccEvMsgData pcMsg11_23[1] = { { 0, 0, "뭔가 즐거운 일 없나~\0\0\0" } };

ccEvMsgData pcMsg11_04[1] = { { 0, 0, "Λ서버뿐 아니라\\0다른 서버도 오픈하란말이야~\0\0" } };

ccEvMsgData pcMsg11_14[2] = {
    { 0x1, 0, "그리드가 귀찮게 하지 않았어?\0그녀석은 항상 뭔가 중얼거리고 있다니까\\0\0" },
    { 0, 0, "재미 없으면 그만 두면 되잖아\0바보자식!\0\0" },
};

ccEvMsgData pcMsg11_24[2] = {
    { 0x1, 0, "ＴＡＳＫ한테「Λ」는 어떻게 읽는거냐고\\0물어봤더니 그자식 모르더만.\0공부좀 하란말야 바보자식!\0" },
    { 0, 0, "뭐, 나는 읽을 줄 아냐고?\0당연하지! 상식이잖아!\0\0" },
};

ccEvMsgData pcMsg11_05[1] = { { 0, 0, "이렇게 트러블투성이라면\\0사과의 뜻으로 사용료를 공짜로 하던가\0그런 생각은 하지 않나…정말이지\\0" } };

ccEvMsgData pcMsg11_15[2] = {
    { 0x1, 0, "자기가 영웅이라고 생각하는\0하야테라는 녀석이 있는데, \0그녀석 악당이라고! 비겁한 자식이야!\0" },
    { 0, 0, "덤벼 보란 말이야!\0영웅이라고? 만화 너무 많이 본거 아냐?!\0\0" },
};

ccEvMsgData pcMsg11_25[2] = {
    { 0x1, 0, "이동네는 마음에 드는게 없다니까\\0그냥 다 사라져 버렸으면 좋겠다니까\\0\0" },
    { 0, 0, "켄지 녀석 불러야지\\0이자식 안부르면 삐지니까\\0\0" },
};

ccEvMsgData pcMsg11_06[1] = { { 0, 0, "바이러스따위 뿌려지기 전에\0보안을 철저히 하면 돼\0\0" } };

ccEvMsgData pcMsg11_16[1] = { { 0, 0, "유지라는 자식 뭔가 수상하지 않아?\0그자식이 말한 그대로 되고\\0분명히 바이러스 만들고 있을꺼야!\0" } };

ccEvMsgData pcMsg11_26[1] = { { 0, 0, "정말 머리가 많이 빠져서 진짜 싫다~!\0스레이트 파마 하다보니깐 아무래도\0그렇게 되네. 곱슬머리는 괴로워…\0" } };

ccEvMsgData pcMsg11_07[1] = { { 0, 0, "어쩌네 저쩌네 해도\0꽤 좋아하지\\0이 게임(웃음)\0" } };

ccEvMsgData pcMsg11_17[1] = { { 0, 0, "모두 얘기해보니 의외로 괜찮은 녀석이고?\0누가 있는얘기 없는얘기 다 퍼뜨렸지?\0…어, 내가 (^^ )\0" } };

ccEvMsgData pcMsg11_27[2] = {
    { 0x1, 0, "얼마전 고백해온 애 너무\0끈질겨서 장난으로 사귀어 줬는데\0의외로 괜찮은 녀석이다\0" },
    { 0, 0, "뭐? “남자는 얼굴이 아냐”라고?\0우와, 촌스럽다!\0\0" },
};

ccEvMsgData* pcMsg11[48] = {
    pcMsg11_00, pcMsg11_10, pcMsg11_20, pcMsg11_01, pcMsg11_11, pcMsg11_21,
    pcMsg11_02, pcMsg11_12, pcMsg11_22, pcMsg11_03, pcMsg11_13, pcMsg11_23,
    pcMsg11_04, pcMsg11_14, pcMsg11_24, pcMsg11_05, pcMsg11_15, pcMsg11_25,
    pcMsg11_06, pcMsg11_16, pcMsg11_26, pcMsg11_07, pcMsg11_17, pcMsg11_27,
    pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01,
    pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01,
    pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01,
    pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01, pcMsg11_01,
};

ccEvMsgData pcMsg12_00[1] = { { 0x100, 0, "한가하다\0\0\0" } };

ccEvMsgData pcMsg12_10[1] = { { 0, 0, "…후우…\0…피곤해서 간다\0안녕~, 바이~\0" } };

ccEvMsgData pcMsg12_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg12_01[1] = { { 0, 0, "졸려… 이제 돌아갈까……\0\0\0" } };

ccEvMsgData pcMsg12_11[2] = {
    { 0x1, 0, "'편안한 밤' 이란 라디오 프로 아니…?\0\0\0" },
    { 0, 0, "「편안한 밤」이라는 라디오 프로 알아?\0엄청 재미있다고!!\0이거야말로 최고!\0" },
};

ccEvMsgData pcMsg12_21[2] = {
    { 0, 0, "아아…\0그 노래가 머리속에서 계속 맴돈다\0\0" },
    { 0, 0, "근데, 왠지 제목이 기억 안난단 말야\0\0\0" },
};

ccEvMsgData pcMsg12_02[1] = { { 0, 0, "졸려…, 이제 돌아갈까……\0\0\0" } };

ccEvMsgData pcMsg12_12[2] = {
    { 0x1, 0, "얼마전 라디오에서 처음으로\0내 엽서가 뽑혔다…\0서영씨의 귀여운 목소리로…!!\0" },
    { 0, 0, "잘~자~잘~자~!! 얏호호~!\0\0\0" },
};

ccEvMsgData pcMsg12_22[2] = {
    { 0x1, 0, "그러니까, 뭐였더라 그 노래?\0왜 그거말야\0얼마전까지 유행했었는데...…\0" },
    { 0, 0, "\0\0\0" },
};

ccEvMsgData pcMsg12_03[1] = { { 0, 0, "배고프다\0슬슬 돌아갈까…\0\0" } };

ccEvMsgData pcMsg12_13[2] = {
    { 0x1, 0, "라디오가 조금있으면 시작되서\0난 먼저 가볼께…\0미~안, 미~안\0" },
    { 0, 0, "모두들 계속 들으라고!\0\0\0" },
};

ccEvMsgData pcMsg12_23[2] = {
    { 0x1, 0, "라라, 라라라, 라라라~\0\0\0" },
    { 0, 0, "아 기억났다!! 그 곡이다\0그 프로그램의 테마송이었다…\0얼라? 제목이 뭐였더라\\0" },
};

ccEvMsgData pcMsg12_04[1] = { { 0, 0, "따분해……\0슬슬 나갈까…\0\0" } };

ccEvMsgData pcMsg12_14[2] = {
    { 0x1, 0, "아, 그러고보니 방송국 보내려고\\0써놓은 엽서 아직 안보냈네\0\0" },
    { 0, 0, "요새야 다들 전자메일을 보내지만\0난 우편이 더 좋아서\0\0" },
};

ccEvMsgData pcMsg12_24[1] = { { 0, 0, "할일 없어가지고 이 게임을 하고 있는데\0여기서도 할일이 없네…\0\0" } };

ccEvMsgData pcMsg12_05[1] = { { 0, 0, "왠지 서버도 불안정하고…\0슬슬 나갈까…\0\0" } };

ccEvMsgData pcMsg12_15[2] = {
    { 0x1, 0, "우리 동네에서는 '편안한 밤'이\0잡히질 않는단 말야\0\0" },
    { 0, 0, "안테나를 더 세우면\\0잡힐지도 모르겠다.\0\0" },
};

ccEvMsgData pcMsg12_25[2] = {
    { 0x1, 0, "서버 참 뭐같다니까\\0요즘들어 그런 생각이 들어\\0\0" },
    { 0, 0, "내가 아무 생각 없어 보여도\0점심엔 뭘 먹을까 라던지\\0나름대로 생각 많이한다고\\0" },
};

ccEvMsgData pcMsg12_06[1] = { { 0, 0, "서버 장애의 원인을 알아서\0안심했다\0자 그럼 나갈까\\0" } };

ccEvMsgData pcMsg12_16[2] = {
    { 0x1, 0, "맞다. 이럴 땐 라디오에 투고해야지\\0엽서라도 쓸까? 이래뵈도 매월\\0５０장씩은 보내고 있다…\0" },
    { 0, 0, "거의 안뽑히지만…\0\0\0" },
};

ccEvMsgData pcMsg12_26[2] = {
    { 0x1, 0, "…이제 아르바이트라도 하지 않으면\\0돈이 바닥날 것 같아…\0\0" },
    { 0, 0, "매일 컵라면 먹는 것도 질렸고…\0이용료도 내야하고…\0\0" },
};

ccEvMsgData pcMsg12_07[1] = { { 0, 0, "이제 나갈까…\0아~근데 왠지 못그만두겠다…\0\0" } };

ccEvMsgData pcMsg12_17[2] = {
    { 0x1, 0, "…도대체 왜 이렇게 한가한거지…\0이유를 생각해서 타개책을 짜지않으면…\0…음…우선은…\0" },
    { 0, 0, "일이 없다…그러니까 돈이 없구…\0게다가 여자친구가 도망갔고, 친구도 없다\0으윽…왠지 슬퍼진다…\0" },
};

ccEvMsgData pcMsg12_27[2] = {
    { 0x1, 0, "…배고파…\0알바 할데가 없으니 돈도 없고\\0이용료는 커녕 식비도 없다…\0" },
    { 0, 0, "'더 월드' 에서 벌어들인 ＧＰ가\0현실세계의 돈이 된다면…\0\0" },
};

ccEvMsgData* pcMsg12[48] = {
    pcMsg12_00, pcMsg12_10, pcMsg12_20, pcMsg12_01, pcMsg12_11, pcMsg12_21,
    pcMsg12_02, pcMsg12_12, pcMsg12_22, pcMsg12_03, pcMsg12_13, pcMsg12_23,
    pcMsg12_04, pcMsg12_14, pcMsg12_24, pcMsg12_05, pcMsg12_15, pcMsg12_25,
    pcMsg12_06, pcMsg12_16, pcMsg12_26, pcMsg12_07, pcMsg12_17, pcMsg12_27,
    pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01,
    pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01,
    pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01,
    pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01, pcMsg12_01,
};

ccEvMsgData pcMsg13_00[1] = { { 0x100, 0, "음… 걱정되네…\0\0\0" } };

ccEvMsgData pcMsg13_10[1] = { { 0, 0, "이 세상 모르는것 투성이!\0왜 왜 그럴까♪\0\0" } };

ccEvMsgData pcMsg13_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg13_01[1] = { { 0, 0, "몇 시에 들어와도 사람들이 있다…\0모두들 뭐하는 사람들일까?\0\0" } };

ccEvMsgData pcMsg13_11[1] = { { 0, 0, "적들과 열심히 싸우고 있는데\0레벨이 오르지 않는 건 왜지?\0\0" } };

ccEvMsgData pcMsg13_21[1] = { { 0, 0, "이 타운의 강, 옛날엔 배가 다녔었는데\0왜 지금은 안다닐까?\0\0" } };

ccEvMsgData pcMsg13_02[1] = { { 0, 0, "창해의 오르카…\0최근엔 안보이는데\0무슨 일 있는 걸까\\0" } };

ccEvMsgData pcMsg13_12[1] = { { 0, 0, "아침 ８시에 게임을 시작해서\0정신차리고 보니 다시 아침８시였던건\0왜일까?\0" } };

ccEvMsgData pcMsg13_22[1] = { { 0, 0, "창천의 발뭉크의 팔에 찰랑거리는거\0역시 엘메스 프레슬리가 모델\0일까?\0" } };

ccEvMsgData pcMsg13_03[1] = { { 0, 0, "서버가 다운된지도 얼마 안됐는데\0왜 이렇게 사람들이 있는 걸까…?\0\0" } };

ccEvMsgData pcMsg13_13[1] = { { 0, 0, "서버가 장애를 일으켰던 날에\0인간관계에도 장애가 생기는 건 \0어째서일까?\0" } };

ccEvMsgData pcMsg13_23[1] = { { 0, 0, "쁘티쿠소는 쁘티쿠소야채를\0산채로 먹는 걸까?\0\0" } };

ccEvMsgData pcMsg13_04[1] = { { 0, 0, "Λ서버가 오픈되었는데\0Σ나 Ω서버는 언제나 될지…\0\0" } };

ccEvMsgData pcMsg13_14[1] = { { 0, 0, "카르미나 가데리카에 건물은 무지 많은데\0한군데도 들어 갈 수가 없어\\0\0" } };

ccEvMsgData pcMsg13_24[1] = { { 0, 0, "카르미나 가데리카 위에 날아다니는 물체는\0도대체 뭘까?\0\0" } };

ccEvMsgData pcMsg13_05[1] = { { 0, 0, "왜 이렇게 서버 장애가\0계속되는거지?\0\0" } };

ccEvMsgData pcMsg13_15[1] = { { 0, 0, "왜 내가 플레이 할 수 있는 날만 골라서\0서버 장애가 일어나는 거냐고!!!\0머피의 법칙인가 -_-\0" } };

ccEvMsgData pcMsg13_25[1] = { { 0, 0, "왜 돈 없을 때만 골라서\0세일을 하는거냐고!!\0\0" } };

ccEvMsgData pcMsg13_06[1] = { { 0, 0, "바이러스가 남아있을지도 모르는데…\0왜 이렇게 사람들이 많은 거지…?\0\0" } };

ccEvMsgData pcMsg13_16[1] = { { 0, 0, "아무리봐도 위험할 것 같은데\0왜 서버정지를 안하지?\0" } };

ccEvMsgData pcMsg13_26[1] = { { 0, 0, "배경은 엉망이 됐는데\0왜 캐릭터들은 멀쩡하게 있는거지?\0\0" } };

ccEvMsgData pcMsg13_07[1] = { { 0, 0, "최근에 뭔가가 바뀐듯한 느낌이 들어\\0'더 월드' 안에서 무슨 일이 생긴거야…?\0\0" } };

ccEvMsgData pcMsg13_17[1] = { { 0, 0, "왠지 안개가 걷힌듯이\0상쾌한 기분이야. 왜 그럴까?\0\0" } };

ccEvMsgData pcMsg13_27[1] = { { 0, 0, "의식불명의 원인이란게\0결국 뭐였던걸까…?\0\0" } };

ccEvMsgData* pcMsg13[48] = {
    pcMsg13_00, pcMsg13_10, pcMsg13_20, pcMsg13_01, pcMsg13_11, pcMsg13_21,
    pcMsg13_02, pcMsg13_12, pcMsg13_22, pcMsg13_03, pcMsg13_13, pcMsg13_23,
    pcMsg13_04, pcMsg13_14, pcMsg13_24, pcMsg13_05, pcMsg13_15, pcMsg13_25,
    pcMsg13_06, pcMsg13_16, pcMsg13_26, pcMsg13_07, pcMsg13_17, pcMsg13_27,
    pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01,
    pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01,
    pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01,
    pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01, pcMsg13_01,
};

ccEvMsgData pcMsg14_00[1] = { { 0x100, 0, "고양이는 귀엽죠?\0\0\0" } };

ccEvMsgData pcMsg14_10[1] = { { 0, 0, "에구냐옹! 우리집 먹보 고양이들이\0날 부르네 (^-^)\0그럼, 또 봐 냐옹~\0" } };

ccEvMsgData pcMsg14_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg14_01[1] = { { 0, 0, "고양이 발바닥은 기분 좋아요\\0\0\0" } };

ccEvMsgData pcMsg14_11[2] = {
    { 0x1, 0, "내가 생각해냈어. 이 인사\\0안냐옹!\0\0" },
    { 0, 0, "어때?\0고양이 같고 느낌도 괜찮지…?\0\0" },
};

ccEvMsgData pcMsg14_21[1] = { { 0, 0, "우리 고양이를 소개할께\0얼룩 고양이 토라, 삼색 얼룩고양이 미케,\0러시안 고양이 부치, 좋지?\0" } };

ccEvMsgData pcMsg14_02[1] = { { 0, 0, "양지에서 볕쬐고 있는 고양이\0행복해보여서 좋아~옹\0\0" } };

ccEvMsgData pcMsg14_12[2] = {
    { 0x1, 0, "헤나고에게 내가 고안한\0고양이 좋아하는 사람들의 인사 '안냐옹'\0을 가르쳐주었더니 좋아하면서 써줬어 ^^\0" },
    { 0, 0, "별난 사람이지만 고양이를 좋아하나?\0\0\0" },
};

ccEvMsgData pcMsg14_22[1] = { { 0, 0, "한밤중에 울고 있는 고양이소리는 아기\\0울음소리같지.  엣?  기분나쁘다고?\0무슨 말하는거야! 귀엽잖아!\0" } };

ccEvMsgData pcMsg14_03[1] = { { 0, 0, "우리집 고양이말야\0밤에 술 한잔 할 땐 같이 있어준다\0안주가 목적이겠지만 왠지 기뻐\0" } };

ccEvMsgData pcMsg14_13[1] = { { 0, 0, "최고급 고양이 장난감을 사왔다\0물론 소재는 고양이털 １００％!\0그냥 고양이면 다 좋아!\0" } };

ccEvMsgData pcMsg14_23[1] = { { 0, 0, "고양이 귀는 남자가 하면 안되나?\0고양이 귀 달고 거리를 걷고 싶다옹\0\0" } };

ccEvMsgData pcMsg14_04[1] = { { 0, 0, "기르는 고양이에게 손을 물렸다…\0그정도야 늘 있는 일이지 (^_^)\0\0" } };

ccEvMsgData pcMsg14_14[1] = { { 0, 0, "항상 고양이처럼 몸을 구부리고 있는데\0덕분에 엄마한테 맨날 혼나지\\0\0" } };

ccEvMsgData pcMsg14_24[1] = { { 0, 0, "어디에서 살게 되던 간에\0고양이만 있으면 돼\0\0" } };

ccEvMsgData pcMsg14_05[1] = { { 0, 0, "고양이에게 파나 양파 같은거\0먹이면 안된다\0\0" } };

ccEvMsgData pcMsg14_15[2] = {
    { 0x1, 0, "난 고양이가 좋아서\0고양이처럼 빨리 움직인다!\0\0" },
    { 0, 0, "중국 권법, 고양이권을 배우고 있지!\0그렇게 어렵지 않아!\0\0" },
};

ccEvMsgData pcMsg14_25[1] = { { 0, 0, "요전번에 마음먹고 고양이 귀를 달고\\0거리를 걸어 보았다. 그 쾌감이란!\0다음엔 엉덩이에 꼬리도 달아봐야지옹\0" } };

ccEvMsgData pcMsg14_07[1] = { { 0, 0, "최근에 왠지 고양이가 하는 말을\0알 것 같은 기분이 들어…\0\0" } };

ccEvMsgData pcMsg14_17[2] = {
    { 0x1, 0, "실은, 고양이만을 좋아하던 나한테도\0맘에 드는 여자가 생겼다…\0\0" },
    { 0, 0, "에헤헤\\0그애하고는 고양이얘기로 무척 마음이\0맞는다…누군지는 창피하니깐 비밀!\0" },
};

ccEvMsgData pcMsg14_27[2] = {
    { 0x1, 0, "패션 리더인 효리의\0고양이 귀 패션덕에 고양이 귀가\0상당히 일반화 되었지옹\0" },
    { 0, 0, "고양이 귀 혁명냐옹!\0한국전체 고양이 귀가 넘쳐나면 좋겠냐옹!\0야옹야옹야옹야옹!\0" },
};

ccEvMsgData* pcMsg14[48] = {
    pcMsg14_00, pcMsg14_10, pcMsg14_20, pcMsg14_01, pcMsg14_11, pcMsg14_21,
    pcMsg14_02, pcMsg14_12, pcMsg14_22, pcMsg14_03, pcMsg14_13, pcMsg14_23,
    pcMsg14_04, pcMsg14_14, pcMsg14_24, pcMsg14_05, pcMsg14_15, pcMsg14_25,
    pcMsg14_05, pcMsg14_15, pcMsg14_25, pcMsg14_07, pcMsg14_17, pcMsg14_27,
    pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01,
    pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01,
    pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01,
    pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01, pcMsg14_01,
};

ccEvMsgData pcMsg15_00[1] = { { 0x100, 0, "안녕!\0트레이드라도 해볼래?\0\0" } };

ccEvMsgData pcMsg15_10[2] = {
    { 0x1, 0, "크, 크아아! 원고가 백지!\0어제 다 썼다고 생각했는데!\0그건 꿈이었나!!!\0" },
    { 0, 0, "일났다, 진짜 큰일났다!\0적어도 플롯 만이라도 해놔야지!\0미안하지만 난 여기서 실례!\0" },
};

ccEvMsgData pcMsg15_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg15_01[2] = {
    { 0x1, 0, "회사를 다녔을때는\0저녁밥 메뉴땜에 고민하곤 했었는데\0자택근무가 되니깐\\0" },
    { 0, 0, "점심메뉴도\0고민거리 중의 하나가 되어버렸어\\0\0" },
};

ccEvMsgData pcMsg15_11[2] = {
    { 0x1, 0, "마감일이 다가오고 있다~…\0그래서 사실 이런거 하고 있을때가\0아닌데…아니지만…\0" },
    { 0, 0, "하고 싶단말야\0뭐, 어떻게든 되겠지…\0\0" },
};

ccEvMsgData pcMsg15_21[2] = {
    { 0x1, 0, "볶음밥…은 요전에 먹었고…\0카레도 어제 먹었고…\0\0" },
    { 0, 0, "잠깐?\0카레 볶음밥은 어떨까?\0위험해, 난 천재…?\0" },
};

ccEvMsgData pcMsg15_02[2] = {
    { 0x1, 0, "집에서 일을 하고 있는데말야\0집앞에서 공사를 시작해서\0낮엔 일을 할 수 없단말야…\0" },
    { 0, 0, "그래서 밤에 일을 하는데\0잠은 언제 자지?\0\0" },
};

ccEvMsgData pcMsg15_12[2] = {
    { 0x1, 0, "이번 고객은 태도가 거만해서 말야…\0이거저거 마구 따져대는데…\0뭐 이런 사람 다있나 하는 느낌이야\0" },
    { 0, 0, "고객이지만은…\0\0\0" },
};

ccEvMsgData pcMsg15_22[2] = {
    { 0x1, 0, "아아…\0여자친구가 있으면 밥 걱정따윈\0하지 않아도 좋을텐데…\0" },
    { 0, 0, "'교쿠로 안녀엉♪'\0하면서 말야!!\0흑! 솔로는 슬프다 ㅠㅠ\0" },
};

ccEvMsgData pcMsg15_03[1] = { { 0, 0, "눈에 다래끼 났어\\0\0\0" } };

ccEvMsgData pcMsg15_13[2] = {
    { 0x1, 0, "좋았어!\0레벨 하나만 더 올리고 일해야지…\0\0" },
    { 0, 0, "레벨 하나만 더…\0\0\0" },
};

ccEvMsgData pcMsg15_23[2] = {
    { 0x1, 0, "얼마 전 카레볶음밥 진짜 맛있었다\0나 혹시 요리에 재능이 있는건가…?\0\0" },
    { 0, 0, "좀더 요리 공부를 해둘걸\0요리사가 되기에는 너무 늦었나?\0\0" },
};

ccEvMsgData pcMsg15_04[1] = { { 0, 0, "맛있는 라면집 좀 가르쳐줘\\0\0\0" } };

ccEvMsgData pcMsg15_14[2] = {
    { 0x1, 0, "게임하면서 밤 새는것과\\0일하면서 밤 새는건 차원이 다르지…\0\0" },
    { 0, 0, "게임 디버깅 하는 사람이 밤을 새면\\0어떤 기분일까?\0\0" },
};

ccEvMsgData pcMsg15_24[2] = {
    { 0x1, 0, "요즘 건강 요법에 빠져 있는데\0효과가 있는지 없는지는 잘 모르겠어\\0\0" },
    { 0, 0, "누가 뭐라고 해도, 여자친구가\0제일 좋은 건강 요법이지만… 헤헤헤\\0\0" },
};

ccEvMsgData pcMsg15_05[1] = { { 0, 0, "얼마전 아주 멋진 코털이 빠졌다\0기념으로 놔두었는데\0어디론가 가버렸다……어쩌나\0" } };

ccEvMsgData pcMsg15_15[1] = { { 0, 0, "내 컬럼에 삽화 그리던 사람이 바꼈다\0아티스트라는건 정말 알 수 없는 인간들이야\0\0" } };

ccEvMsgData pcMsg15_25[2] = {
    { 0x1, 0, "자판 안보고 타이핑 할 수 있어?\0직업상 타이핑 속도가 빨라야 해서…\0뭐 완전히 안보고 치는건 아니지만\0" },
    { 0, 0, "가끔씩은 키보드를 제대로 치는지\\0눈으로 확인 해야 한다니까…\0\0" },
};

ccEvMsgData pcMsg15_06[1] = { { 0, 0, "밖에 나가서 귀가 가려울 때\0무진장 난처하지\\0\0" } };

ccEvMsgData pcMsg15_16[1] = { { 0, 0, "'더 월드' 에서 노는 것이\0일이라면 얼마나 좋을까…\0\0" } };

ccEvMsgData pcMsg15_26[1] = { { 0, 0, "일반적인 음식에 질려서 여러가지를 섞어\\0신메뉴를 만들었는데 꽤 맛있었다!\0장어라면 같은 건 최고야!\0" } };

ccEvMsgData pcMsg15_07[1] = { { 0, 0, "우허허\\0여자친구가 생겼습니다\0여기서 알게됐지\\0" } };

ccEvMsgData pcMsg15_17[2] = {
    { 0x1, 0, "…어?\0놀고 있을 때 아니지 않냐고?\0…아하 일 말이구나\0" },
    { 0, 0, "…훗훗훗!　무려 이번 일은\0'더 월드' 리뷰다!\0정말, 일이 바쁘다!\0" },
};

ccEvMsgData pcMsg15_27[2] = {
    { 0x1, 0, "여자친구가 있는 건 행복이야!\0오늘 저녁밥 어떻게할까…라는\0고민도 이젠 안해도 된다!\0" },
    { 0, 0, "아직 실제로 만난 적은 없지만…\0굉장히 좋은 애야\0아니, 정말루…분명히…아마…\0" },
};

ccEvMsgData* pcMsg15[48] = {
    pcMsg15_00, pcMsg15_10, pcMsg15_20, pcMsg15_01, pcMsg15_11, pcMsg15_21,
    pcMsg15_02, pcMsg15_12, pcMsg15_22, pcMsg15_03, pcMsg15_13, pcMsg15_23,
    pcMsg15_04, pcMsg15_14, pcMsg15_24, pcMsg15_05, pcMsg15_15, pcMsg15_25,
    pcMsg15_06, pcMsg15_16, pcMsg15_26, pcMsg15_07, pcMsg15_17, pcMsg15_27,
    pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01,
    pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01,
    pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01,
    pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01, pcMsg15_01,
};

ccEvMsgData pcMsg16_00[1] = { { 0x100, 0, "굿모닝!\0…아니, 애프터눈 인가?\0\0" } };

ccEvMsgData pcMsg16_10[1] = { { 0, 0, "…왠지 말 하고 있는 동안에 내 자신이\0한심해졌어…\0더 이상 바보짓 안하게 해줘… -_-\0" } };

ccEvMsgData pcMsg16_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg16_01[2] = {
    { 0x1, 0, "여름이 되면\\0겨울의 추위가 그리워지고\\0\0" },
    { 0, 0, "겨울이 되면 쨍쨍\0내리쬐는 태양이 그리워지는\0나란 녀석은 청개구리인가…\0" },
};

ccEvMsgData pcMsg16_11[2] = {
    { 0x1, 0, "분명히 큰 돈을 가지고 있었는데\0지갑안에는 단돈 몇푼 밖에…\0\0" },
    { 0, 0, "잘 생각해보니 꿈이었다\0그런 일 없었어?\0\0" },
};

ccEvMsgData pcMsg16_21[1] = { { 0, 0, "낮잠자고 일어나니 하루가 지나갔던\\0적은 있어도 일어났더니 어제였던 적은…\0…없었지\\0" } };

ccEvMsgData pcMsg16_02[2] = {
    { 0x1, 0, "겨울에 난방이 잘 되는 방에서\0이불속에 들어가 아이스크림을\0먹고\\0" },
    { 0, 0, "여름엔 에어컨을 마구마구 돌리면서\0삼계탕을 호호불며 먹는거…\0그건 사치인가?…\0" },
};

ccEvMsgData pcMsg16_12[1] = { { 0, 0, "물건이 없어져서 그걸 찾으려고\\0온 방안을 샅샅이 뒤진 끝에 내가 그걸\0쥐고 있었다는 걸 알았어. 나란 인간은…\0" } };

ccEvMsgData pcMsg16_22[1] = { { 0, 0, "며칠 전 쇼핑하러 나갔었는데\0좌우 신발을 바꿔 신었었지…\0뭐 어떻게든 되는거지…\0" } };

ccEvMsgData pcMsg16_03[1] = { { 0, 0, "패밀리 레스토랑에서 뭐먹을까\\0무진장 고민한 끝에 주문했는데\0결국 뭘 먹었는지 잊어버린 나란 사람…\0" } };

ccEvMsgData pcMsg16_13[1] = { { 0, 0, "아침밥 먹는거 깜빡해서 점심에 먹으면\\0되겠지라고 생각하면서 결국 하루종일\0아무것도 안먹었던 적이 있지…\0" } };

ccEvMsgData pcMsg16_23[2] = {
    { 0x1, 0, "무더운 여름 밤에 쏘아올리는 불꽃을\0바라보며, 얼어붙은 겨울날 툇마루에서\0내려오는 눈을 향해, 마음은 달려간다…\0" },
    { 0, 0, "난 참 로맨틱해…\0\0\0" },
};

ccEvMsgData pcMsg16_04[1] = { { 0, 0, "아무리해도 생각나지 않는 일이 있어서\0밤에 잠을 못자고 낮잠 잤던 적\\0없니?\0" } };

ccEvMsgData pcMsg16_14[1] = { { 0, 0, "온라인 게임에서 남자가 여자 행세하는건\0있어도, 여자가 남자 행세하는건…\0있을까?\0" } };

ccEvMsgData pcMsg16_24[1] = { { 0, 0, "와이드 화면으로 보고 싶어서\0풀 스크린 버전 DVD를\0산 적 있어?\0" } };

ccEvMsgData pcMsg16_05[1] = { { 0, 0, "콘택즈렌즈 한쪽이 보이질\\0않는구나 했더니 한쪽 눈에 두개를\0끼우고 있던 적 없니?\0" } };

ccEvMsgData pcMsg16_15[1] = { { 0, 0, "집을 나서자 마자 비가 우수수 쏟아지는데\0정말 살기 싫어지더군\0\0" } };

ccEvMsgData pcMsg16_25[1] = { { 0, 0, "낚시 갔다가 돌아오려고 하는데\0고기가 잡혀버리는거야\0나만 그런가?\0" } };

ccEvMsgData pcMsg16_06[1] = { { 0, 0, "얼마전 자판기에서 따끈따끈한\0오렌지쥬스가 나왔다…\0\0" } };

ccEvMsgData pcMsg16_16[1] = { { 0, 0, "얼마전 편의점에서 도시락하고\\0아이스크림 사니깐, \0두개 다 전자렌지에다 데워줬다…\0" } };

ccEvMsgData pcMsg16_26[1] = { { 0, 0, "잠결에 양치하려고 칫솔을\0코에 찔러넣은 적 없니?\0어? 지금 코피 무지 난다…\0" } };

ccEvMsgData pcMsg16_07[1] = { { 0, 0, "크림스튜를 만들려고 했는데\0정신차리고 보니 카레가 완성된 적…\0은 자주 있지……그치, 그치!\0" } };

ccEvMsgData pcMsg16_17[1] = { { 0, 0, "택시를 잡으려고 손 드니깐\\0길 건너편의 모르는 아저씨가\0나에게 손을 흔들어주었다…\0" } };

ccEvMsgData pcMsg16_27[2] = {
    { 0x1, 0, "넌 잠버릇이 좋은 쪽?\0아침에 일어나면 머리모양이 굉장하지\\0뭐 엉망진창이 되어있어…\0" },
    { 0, 0, "뒤통수부분의 머리카락의 존재를\0느끼지 못하는 것은…\0기분탓일까?…?\0" },
};

ccEvMsgData* pcMsg16[48] = {
    pcMsg16_00, pcMsg16_10, pcMsg16_20, pcMsg16_01, pcMsg16_11, pcMsg16_21,
    pcMsg16_02, pcMsg16_12, pcMsg16_22, pcMsg16_03, pcMsg16_13, pcMsg16_23,
    pcMsg16_04, pcMsg16_14, pcMsg16_24, pcMsg16_05, pcMsg16_15, pcMsg16_25,
    pcMsg16_06, pcMsg16_16, pcMsg16_26, pcMsg16_07, pcMsg16_17, pcMsg16_27,
    pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01,
    pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01,
    pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01,
    pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01, pcMsg16_01,
};

ccEvMsgData pcMsg17_00[1] = { { 0x100, 0, "안녕!\0이 게임엔 익숙해졌니?\0\0" } };

ccEvMsgData pcMsg17_10[1] = { { 0, 0, "…으윽\0미 미안!　화장실!\0어어 이따가 다시보자!\0" } };

ccEvMsgData pcMsg17_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg17_01[2] = {
    { 0x1, 0, "워드 랜덤 입력은 편리하지만\0주의하지 않으면 무지무지 레벨이\0높은 지역으로 가버리잖아\0" },
    { 0, 0, "처음 할 때는 에리어 레벨을 지정할 수\\0있는 워드를 쓰는 편이 좋을지도 몰라\\0\0" },
};

ccEvMsgData pcMsg17_11[2] = {
    { 0x1, 0, "나, 고양이 기르는데\0너무너무 무진장 귀여워서 말야(>_<)\0\0" },
    { 0, 0, "앗, 밥주는거 잊고 있었다…!\0안돼애~\0빨리 줘야겠다…\0" },
};

ccEvMsgData pcMsg17_21[1] = { { 0, 0, "밤새워 플레이하는 탓일까\\0왠지 긴장되네\0ＡＣＥＲＯＬＡ~갑니다!\0" } };

ccEvMsgData pcMsg17_02[2] = {
    { 0x1, 0, "워드 랜덤 입력은 편리하지만\0주의하지 않으면 무지무지 레벨이\0높은 지역으로 가버리잖아\0" },
    { 0, 0, "처음 할 때는 에리어 레벨을 지정할 수\\0있는 워드를 쓰는 편이 좋을지도 몰라\\0\0" },
};

ccEvMsgData pcMsg17_12[2] = {
    { 0x1, 0, "얼마 전 고양이조아님하고 고양이 얘기로\0신이나서…그 분의 고양이 좋아하는\0수준엔 당할재간이 없더라 ^^\0" },
    { 0, 0, "너도 한번 그사람하고 얘기 해 봐\0\0\0" },
};

ccEvMsgData pcMsg17_22[1] = { { 0, 0, "연속가동시간 최고기록 갱신!\0현재 ４８시간째 플레이하고 있습니다!\0하하… 하지만 이제 한계일지도…\0" } };

ccEvMsgData pcMsg17_03[1] = { { 0, 0, "가끔말야 하늘에 이상한 것이 떠나니는데\0그게 뭐지?\0\0" } };

ccEvMsgData pcMsg17_13[1] = { { 0, 0, "서버다운은 괜찮지만\0그 후에 고양이가 리셋버튼 누르면 최악!\0그치만 귀여우니깐 봐주자!\0" } };

ccEvMsgData pcMsg17_23[1] = { { 0, 0, "전에 밤새서 플레이했을때는\0나중에 좀 힘들었습니다…\0하지만 '더 월드' 가 재밌어서 ㅜㅜ\0" } };

ccEvMsgData pcMsg17_04[1] = { { 0, 0, "강한 무기를 자유자재로 잘 다루고\\0싶으면, 우선은 레벨을 올려야 하지\\0\0" } };

ccEvMsgData pcMsg17_14[1] = { { 0, 0, "우리집 고양이가 다른 고양이랑 사귀나봐.\0새끼 낳으면 너도 줄께\0\0" } };

ccEvMsgData pcMsg17_24[1] = { { 0, 0, "더 월드에도 고양이가 나오면 좋을텐데\0쁘티쿠소도 좋지만, 왠지 생긴게~\0\0" } };

ccEvMsgData pcMsg17_05[1] = { { 0, 0, "고양이리셋 피해를 최소한으로 하는데는\0부지런히 저장해 놓는 것이 제일이다\0\0" } };

ccEvMsgData pcMsg17_15[1] = { { 0, 0, "고양이는 예쁘고 따뜻해! \0항상 고양이를 껴안고 자.\0여름만 빼고\\0" } };

ccEvMsgData pcMsg17_25[1] = { { 0, 0, "회선이 너무 느려.\0슬슬 로켓이나 리니어 회선으로 바꿔볼까?\0\0" } };

ccEvMsgData pcMsg17_07[1] = { { 0, 0, "게임은 하루에 한시간만!\0내일부터 ^^;\0\0" } };

ccEvMsgData pcMsg17_17[2] = {
    { 0x1, 0, "고양이조아님하고 자주 신나게 고양이얘기를\0하는데 최근에 그 사람 어딘지 이상하고\\0재밌다~（웃음）\0" },
    { 0, 0, "'고양일 좋아한다면 나도 좋아해?'\0라고 진지한 얼굴로 묻거든(^^;)\0아하하 진짜 우습다~^^\0" },
};

ccEvMsgData pcMsg17_27[2] = {
    { 0x1, 0, "소문듣고 고양이화장실 사봤어!\0물청소라서 굉장히 위생적!\0…이라고 생각했는데…\0" },
    { 0, 0, "고양이는 물을 싫어하잖아?\0전혀 쓰질 않아~-_-;\0\0" },
};

ccEvMsgData* pcMsg17[48] = {
    pcMsg17_00, pcMsg17_10, pcMsg17_20, pcMsg17_01, pcMsg17_11, pcMsg17_21,
    pcMsg17_02, pcMsg17_12, pcMsg17_22, pcMsg17_03, pcMsg17_13, pcMsg17_23,
    pcMsg17_04, pcMsg17_14, pcMsg17_24, pcMsg17_05, pcMsg17_15, pcMsg17_25,
    pcMsg17_05, pcMsg17_15, pcMsg17_25, pcMsg17_07, pcMsg17_17, pcMsg17_27,
    pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01,
    pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01,
    pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01,
    pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01, pcMsg17_01,
};

ccEvMsgData pcMsg18_00[1] = { { 0x100, 0, "안녕\\0\0\0" } };

ccEvMsgData pcMsg18_10[1] = { { 0, 0, "…음 신곡 가사 어떻게 할까?\0좀처럼 음이 떠오르질 않아서말야…\0좀더 생각할테니깐 그럼\0" } };

ccEvMsgData pcMsg18_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg18_01[1] = { { 0, 0, "스킬이 적은 초반에는\0마법점에 파는 스크롤을\0사두면 좋아\0" } };

ccEvMsgData pcMsg18_11[1] = { { 0, 0, "최근에 랩을 시작했어. 너도 음과\\0비트의 폭풍에 몸을 맡겨보지 않을래?\0그것이! 남자가! 사는법! ＹＯ!\0" } };

ccEvMsgData pcMsg18_21[1] = { { 0, 0, "１년간 러시아에 있었던 적이 있어서\0러시아 말은 좀 할 수 있어^^\0언제 가르쳐줄께\0" } };

ccEvMsgData pcMsg18_02[1] = { { 0, 0, "기록점에서 꾸준히 저장한다\0기본이지\\0이크, 숙제해야겠다\0" } };

ccEvMsgData pcMsg18_12[2] = {
    { 0x1, 0, "아직 랩초보라서 턴테이블 돌리는건\0시켜주질 않아\0\0" },
    { 0, 0, "엇?!\0랩퍼하고 ＤＪ는 다른건가!\0\0" },
};

ccEvMsgData pcMsg18_22[2] = {
    { 0x1, 0, "오늘의 러시아어 레슨은 이것!\0페레스트로이카!\0…듣기좋지~\0" },
    { 0, 0, "의미는 수수께끼\0\0\0" },
};

ccEvMsgData pcMsg18_03[2] = {
    { 0x1, 0, "요전에 친구가 된 키쿠린 이란 ＰＣ\0자주 얘기해보니까\\0학교에서도 친구였던거있지 (-ㅁ-)\0" },
    { 0, 0, "왠지 재밌네\0\0\0" },
};

ccEvMsgData pcMsg18_13[1] = { { 0, 0, "서버가 다운되버려서 그 동안 인사연습\0좀 했었어. YA! 보!르!시!치! ＹＯ!\0어때어때? 꽤 잘하지?\0" } };

ccEvMsgData pcMsg18_23[2] = {
    { 0x1, 0, "오늘 러시아어 레슨은 이것!\0고르바쵸프!\0…느낌이 좋아~\0" },
    { 0, 0, "의미는 머리에 지도…던가…?\0\0\0" },
};

ccEvMsgData pcMsg18_04[1] = { { 0, 0, "좋아했던 밴드가 해체되었다…\0나 혼자 있게 해줘……\0\0" } };

ccEvMsgData pcMsg18_14[1] = { { 0, 0, "TOSHIKI, 꿈을 줘서 고마워!\0\0\0" } };

ccEvMsgData pcMsg18_24[1] = { { 0, 0, "HEX가 해체 하는건 슬프지만\0괜찮아. 좋은 추억을 줘서 고마워\\0\0" } };

ccEvMsgData pcMsg18_06[1] = { { 0, 0, "친구가 전학가버렸다…\0기껏 친해졌더니…\0\0" } };

ccEvMsgData pcMsg18_16[2] = {
    { 0x1, 0, "랩하는 동료가 '연습보러 오지 않을래?' \0해서 가봤는데, 글쎄 전기도 켜지 않은\0컴컴한 방에서 하고 있더라구…\0" },
    { 0, 0, "이상하게 생각하면서도 방에 들어가보니\0아무것도 없을 공간에서 뿌지직하는\0소리가… '그건 랩소리가 아니잖아'\0" },
};

ccEvMsgData pcMsg18_26[2] = {
    { 0x1, 0, "오레곤 애쉬의 테츠야씨가 쓰는 모자\0갖고는 싶은데, 돈은 없고…\0\0" },
    { 0, 0, "어렸을 때 엄마가 사준 자이언츠 모자\0로는 촌스럽겠지?\0\0" },
};

ccEvMsgData pcMsg18_07[1] = { { 0, 0, "네트웍이란 참 좋다!\0어디 살든 여기 오면\\0멀리 있는 친구들도 만날 수 있잖아\0" } };

ccEvMsgData pcMsg18_17[2] = {
    { 0x1, 0, "얼마전에 그 오레곤 애쉬의\0테츠야가 '같이 음악 할래?' 라고\\0말을 걸더라구ＹＯ!\0" },
    { 0, 0, "최고야! 분명히 성공할거구?\0그리고 유행한다!\0모두 열광할거구! 와!\0" },
};

ccEvMsgData pcMsg18_27[2] = {
    { 0x1, 0, "역시 랩퍼는 수염이 있어야겠다 싶어서\0수염을 기르기 시작했는데, 어디부터\0수염이고 코털인지 분간이 안된다?\0" },
    { 0, 0, "아! 그럼 턱수염만 기르는 녀석들은\0모두 어떻게 할까 망설이다 그렇게\0된건가?\0" },
};

ccEvMsgData* pcMsg18[48] = {
    pcMsg18_00, pcMsg18_10, pcMsg18_20, pcMsg18_01, pcMsg18_11, pcMsg18_21,
    pcMsg18_02, pcMsg18_12, pcMsg18_22, pcMsg18_03, pcMsg18_13, pcMsg18_23,
    pcMsg18_04, pcMsg18_14, pcMsg18_24, pcMsg18_04, pcMsg18_14, pcMsg18_24,
    pcMsg18_06, pcMsg18_16, pcMsg18_26, pcMsg18_07, pcMsg18_17, pcMsg18_27,
    pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01,
    pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01,
    pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01,
    pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01, pcMsg18_01,
};

ccEvMsgData pcMsg19_00[1] = { { 0x100, 0, "훗훗훗\0\0\0" } };

ccEvMsgData pcMsg19_10[2] = {
    { 0x1, 0, "큭큭…다음엔 어떤 거짓말로\0녀석들을 속여줄까…\0\0" },
    { 0, 0, "야!\0훔쳐듣지마!!\0아직 생각중이야!\0" },
};

ccEvMsgData pcMsg19_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg19_01[1] = { { 0, 0, "이 부근을 얼쩡거리고 있으면\\0방어력이 올라간다는 것 같아\0훗훗훗\0" } };

ccEvMsgData pcMsg19_11[1] = { { 0, 0, "마크 아누 다리는 아주 오래된거라\\0가끔 다리 밑이 빠져서 강에 떨어지는\0일이 있는 것 같아! 오, 지저스!\0" } };

ccEvMsgData pcMsg19_21[2] = {
    { 0x1, 0, "저 사람 혹시 유명한 창천의 발뭉크\0아닌가?!\0\0" },
    { 0, 0, "저기보는 사람 바보!\0돼지 궁뎅이\0하하하!!\0" },
};

ccEvMsgData pcMsg19_02[1] = { { 0, 0, "이 부근을 얼쩡거리고 있으면\\0공격력이 올라간다는거 같지\\0헷헷헷\\0" } };

ccEvMsgData pcMsg19_12[2] = {
    { 0x1, 0, "최근 거짓말쟁이가 많아 큰일이야\0초보자들은 진짜라고 생각하고 바로\0속아 넘어가는 것 같아\0" },
    { 0, 0, "너도 조심하는 편이 좋을걸\0헷헷헷\\0\0" },
};

ccEvMsgData pcMsg19_22[1] = { { 0, 0, "골목안에 １００００ＧＰ 떨어져 있었어!\0어, 진짜 진짜!\0속은 셈 치고 가봐!\0" } };

ccEvMsgData pcMsg19_03[1] = { { 0, 0, "이 부근을 얼쩡거리고 있으면\\0최대 ＨＰ가 올라간다는데\0크크크\0" } };

ccEvMsgData pcMsg19_13[1] = { { 0, 0, "필드에서 적에게 전멸당하면 기념으로\0그 필드의 흙을 가지고 돌아오는 관례가\0있는거 알고 있었니? 우허허허\\0" } };

ccEvMsgData pcMsg19_23[1] = { { 0, 0, "비밀정보인데 '더 월드'\0이번 달로 서비스 중단할 것 같아!\0우헤헤\\0" } };

ccEvMsgData pcMsg19_04[1] = { { 0, 0, "이 부근을 얼쩡거리고 있으면\\0숨겨진 문을  찾는다는거 같지\\0호호호\0" } };

ccEvMsgData pcMsg19_14[2] = {
    { 0x1, 0, "머쉬룸 필드의 던전에 들어가는\0입구 알고 있나?\0\0" },
    { 0, 0, "사실 그녀석은 살아 있어서\0가까이 가면 잡아 먹힌다고!\0헤헤헤헤\\0" },
};

ccEvMsgData pcMsg19_24[2] = {
    { 0x1, 0, "너한테만 말하는데, 난 인간이 아냐\0이 게임을 통해 지구인을 조사하고 있지\\0\0" },
    { 0, 0, "진짜라니까!\0의심이 많은 녀석이군 헤헤헤\\0\0" },
};

ccEvMsgData pcMsg19_05[1] = { { 0, 0, "이 부근을 얼쩡거리고 있으면\\0ＧＰ가 증가한다는군\0히히히\\0" } };

ccEvMsgData pcMsg19_15[2] = {
    { 0x1, 0, "침몰한 거대도시 필드를 알고 있나?\0손가락이 움직이고 있는 곳인데\0\0" },
    { 0, 0, "너무 가까이 가버리면\\0손으로 잡아가지고 먹어버린다\0\0" },
};

ccEvMsgData pcMsg19_25[2] = {
    { 0x1, 0, "여자친구들 데리고 Θ서버의\0당혹하는 금단의 처녀\\0에 가봐라\\0" },
    { 0, 0, "옷이 투명해져서 다 보인다\0헤헤헤헤헤\\0\0" },
};

ccEvMsgData pcMsg19_06[1] = { { 0, 0, "이 부근을 얼쩡거리고 있으면\\0시간 낭비라던데\0하하하\0" } };

ccEvMsgData pcMsg19_16[1] = {
    { 0, 0, "전투중 메뉴를 스킬에 맞춰서\0'상\032馨\005하?좌?우 ○?△\032馨\005□' 라고 입력하면\\0고대금단 주술 사바트를 쓴다던데…히히\\0" },
};

ccEvMsgData pcMsg19_26[1] = { { 0, 0, "아무래도 바이러스 탓으로 세이브해도\0세이브가 잘 안 되는거 같아!\0나 데이터가 몽땅 사라져 다시 레벨１０이야…\0" } };

ccEvMsgData pcMsg19_07[1] = { { 0, 0, "이 부근을 얼쩡대고 있으면\\0물리방어가 올라간다던데\0킥킥킥\0" } };

ccEvMsgData pcMsg19_17[2] = {
    { 0x1, 0, "Ω초보자들이 실망하는 낙원에\0환상의 아이템 '키 오브 더 트윌라이트'\0가 있다는데\0" },
    { 0, 0, "아무에게도 말하지마!\0핫핫핫\0\0" },
};

ccEvMsgData pcMsg19_27[2] = {
    { 0x1, 0, "실은 '더 월드' 는 너이외엔\0전원이 ＮＰＣ인 짝퉁 온라인 게임이라는 것\0같아…\0" },
    { 0, 0, "그 증거로 나에게 말을 걸어도\0같은 것 밖에 말하지 안잖아?\0히히히\\0" },
};

ccEvMsgData* pcMsg19[48] = {
    pcMsg19_00, pcMsg19_10, pcMsg19_20, pcMsg19_01, pcMsg19_11, pcMsg19_21,
    pcMsg19_02, pcMsg19_12, pcMsg19_22, pcMsg19_03, pcMsg19_13, pcMsg19_23,
    pcMsg19_04, pcMsg19_14, pcMsg19_24, pcMsg19_05, pcMsg19_15, pcMsg19_25,
    pcMsg19_06, pcMsg19_16, pcMsg19_26, pcMsg19_07, pcMsg19_17, pcMsg19_27,
    pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01,
    pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01,
    pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01,
    pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01, pcMsg19_01,
};

ccEvMsgData pcMsg20_00[1] = { { 0x100, 0, "저기저기저기저기\\0잘있니?\0\0" } };

ccEvMsgData pcMsg20_10[1] = { { 0, 0, "저기저기저기저기\\0귀찮으니까 나한테\0말좀 걸지 말아줄래?\0" } };

ccEvMsgData pcMsg20_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg20_01[1] = { { 0, 0, "저기저기저기저기\\0카레하고 라면 어느 걸 좋아해?\0\0" } };

ccEvMsgData pcMsg20_11[1] = { { 0, 0, "저기저기저기저기\\0밥하고 빵 어느 걸 좋아해?\0\0" } };

ccEvMsgData pcMsg20_21[2] = {
    { 0x1, 0, "저기저기저기저기저기저기저기\\0저기저기저기저기저기저기저기\\0저기저기저기저기저기저기저기\\0" },
    { 0, 0, "자, 내가 '저기'라고 몇번 했게?\0\0\0" },
};

ccEvMsgData pcMsg20_02[1] = { { 0, 0, "저기저기저기저기\\0하늘에 이상한 물체가 날아다니거나\0하지 않니?\0" } };

ccEvMsgData pcMsg20_12[1] = { { 0, 0, "저기저기저기저기\\0요즘 거리에 무턱대고 집요하게 묻는\0시끄러운 자식 없니?\0" } };

ccEvMsgData pcMsg20_22[1] = { { 0, 0, "저기저기저기저기\\0너는 내가 싫으니?\0\0" } };

ccEvMsgData pcMsg20_03[1] = { { 0, 0, "저기저기저기저기\\0이상한 소리 들렸는데\0뭔지 모르겠니?\0" } };

ccEvMsgData pcMsg20_13[1] = { { 0, 0, "저기저기저기저기\\0내가 시끄럽니?\0\0" } };

ccEvMsgData pcMsg20_23[1] = { { 0, 0, "저기저기저기저기 랑\\0어이어이어이어이\0어느게 좋니?\0" } };

ccEvMsgData pcMsg20_04[1] = { { 0, 0, "저기저기저기저기\\0오랜만에 게임 하는 건데\0'맨날 게임만 하냐!' 고 혼나지 않니?\0" } };

ccEvMsgData pcMsg20_14[2] = {
    { 0x1, 0, "저기저기저기저기\\0\0\0" },
    { 0, 0, "…어라? 뭐 물어보려고 했더라?\0\0\0" },
};

ccEvMsgData pcMsg20_24[1] = { { 0, 0, "저기저기저기\\0김치는 한국 사람만 먹고\\0스테이크는 미국사람만 먹는다는말 사실이야?\0" } };

ccEvMsgData pcMsg20_05[1] = { { 0, 0, "저기저기저기저기\\0식구들이 세이브 데이터 지워버린적 있니\0\0" } };

ccEvMsgData pcMsg20_15[1] = { { 0, 0, "저기저기저기저기\\0나중에 먹으려고 놔둔 간식을\0누가 먹어버린 적 없니?\0" } };

ccEvMsgData pcMsg20_25[1] = { { 0, 0, "저기저기저기저기\\0곤충 시력이 사람과 같다는게 정말이야?\0\0" } };

ccEvMsgData pcMsg20_06[1] = { { 0, 0, "저기저기저기저기\\0서버다운에 대해 뭔가 모르니?\0\0" } };

ccEvMsgData pcMsg20_16[2] = {
    { 0x1, 0, "저기저기저기저기\\0그거 나 줘, 그거!\0\0" },
    { 0, 0, "뭐였는지 까먹었다!\0\0\0" },
};

ccEvMsgData pcMsg20_26[1] = { { 0, 0, "저기저기저기저기\\0역시 믿을만하지 못하니깐 됐어!\0\0" } };

ccEvMsgData pcMsg20_07[1] = { { 0, 0, "저기저기저기저기\\0고로케에는 간장이 좋니? \0소스가 좋니?\0" } };

ccEvMsgData pcMsg20_17[1] = { { 0, 0, "저기저기저기저기\\0저기말야…\0무슨 볼일이라도?\0" } };

ccEvMsgData pcMsg20_27[2] = {
    { 0x1, 0, "워리를 찾아라!\0\0\0" },
    { 0, 0, "저기저기저기저기저기저기저기\\0저기저기저기저기저기저기저기\\0저기저기조기저기저기죠기저기\\0" },
};

ccEvMsgData* pcMsg20[48] = {
    pcMsg20_00, pcMsg20_10, pcMsg20_20, pcMsg20_01, pcMsg20_11, pcMsg20_21,
    pcMsg20_02, pcMsg20_12, pcMsg20_22, pcMsg20_03, pcMsg20_13, pcMsg20_23,
    pcMsg20_04, pcMsg20_14, pcMsg20_24, pcMsg20_05, pcMsg20_15, pcMsg20_25,
    pcMsg20_06, pcMsg20_16, pcMsg20_26, pcMsg20_07, pcMsg20_17, pcMsg20_27,
    pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01,
    pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01,
    pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01,
    pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01, pcMsg20_01,
};

ccEvMsgData pcMsg21_00[1] = { { 0x100, 0, "음…\0전에 봤던가?\0\0" } };

ccEvMsgData pcMsg21_10[1] = { { 0, 0, "…근데 넌 누구였었지?\0아~ 생각이 날듯말듯 한다!\0다음에 만날 때 까지는 생각해낼께!\0" } };

ccEvMsgData pcMsg21_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg21_01[1] = { { 0, 0, "자기보다도 약한 적을 쓰러뜨려도\0얻을 수 있는 경험치는 적은 것 같아\0\0" } };

ccEvMsgData pcMsg21_11[2] = {
    { 0x1, 0, "미안, 미안…\0최근에 건망증이 심해서말야…\0기다려. 생각해낼테니\0" },
    { 0, 0, "음 근데, 오프라인에서 만난 적\\0있었나?\0\0" },
};

ccEvMsgData pcMsg21_21[2] = {
    { 0x1, 0, "어깨 아퍼~!!\0'게임 너무 많이 한다' 고 엄마가\0이따금 그러는데 말야…\0" },
    { 0, 0, "그만둘 수가 없단 말야（^^;）\0\0\0" },
};

ccEvMsgData pcMsg21_02[1] = { { 0, 0, "게시판은 부지런히 체크해두는게\0좋다더라\\0\0" } };

ccEvMsgData pcMsg21_12[2] = {
    { 0x1, 0, "알았다. 건담선생이지?\0와, 난 항상 이렇다니까…\0그리고보니 요전번엔 미안했어!\0" },
    { 0, 0, "내버려두고 가버려서…\0엉? 건담선생이 아냐?\0뭐야. 빨리 얘기해야지!\0" },
};

ccEvMsgData pcMsg21_22[2] = {
    { 0x1, 0, "허리가!  상당히!\0아파…아파…\0ㅠㅠ\0" },
    { 0, 0, "아아…최악이다…\0\0\0" },
};

ccEvMsgData pcMsg21_03[1] = { { 0, 0, "파티를 맺는 ＰＣ와는\0사이좋게 지내두는 것이 좋다는것 같군\0\0" } };

ccEvMsgData pcMsg21_13[2] = {
    { 0x1, 0, "친구가 너무 많은 것도 난감한 일이야 ^^\0\0\0" },
    { 0, 0, "앗, 미안\0넌 친구가 없을것 같아서…\0\0" },
};

ccEvMsgData pcMsg21_23[2] = {
    { 0x1, 0, "어깨하고 허리가 뻐근해…\0이거 혹시\0귀신이라도 씌운거 아냐…\0" },
    { 0, 0, "아아~!\0좀 쉬고 싶어졌다!\0\0" },
};

ccEvMsgData pcMsg21_04[1] = { { 0, 0, "Λ이외의 서버도\0이제 곧 열린다는 것 같아\0\0" } };

ccEvMsgData pcMsg21_14[2] = {
    { 0x1, 0, "오, 잘만났다\0전에 3000GP 빌려준거 갚아.\0\0" },
    { 0, 0, "응? 네가 아니라고?\0이런…남자한테 빌려주는게 아니었는데\0남자 이름따위 기억 못한다니까\\0" },
};

ccEvMsgData pcMsg21_24[2] = {
    { 0x1, 0, "차 새로 샀다!\0유럽 차라고! 예이~!\0\0" },
    { 0, 0, "근데 운전석이 반대쪽이라…\0그래서 이거 무지 헷갈리네\0\0" },
};

ccEvMsgData pcMsg21_06[1] = { { 0, 0, "뭐 그건 그렇고…\0어쩐지 이 게임……\0위험한거 같대……\0" } };

ccEvMsgData pcMsg21_16[2] = {
    { 0x1, 0, "…앗 알았다!　강성원이지?\0이제 알겠다!\0여전히 깜짝 쵸콜릿 사고 있니?\0" },
    { 0, 0, "엉? 강성원 아냐?\0그리고 보니 요전에도 틀렸었지-_-a\0미안 미안!\0" },
};

ccEvMsgData pcMsg21_26[2] = {
    { 0x1, 0, "미안해\0나의 이 건망증이 어찌나 심한지~\0얼마전 동창회에서 실수했었지…\0" },
    { 0, 0, "선생님이 '오랜만이구나' 하셨는데\0'아저씨 누구야?' 해서…\0선생님 울어버렸지 -_-\0" },
};

ccEvMsgData pcMsg21_07[1] = { { 0, 0, "클리어해도 게임은\0영원히 계속된다는 것 같아\0\0" } };

ccEvMsgData pcMsg21_17[2] = {
    { 0x1, 0, "요즘에 건망증이 더욱 심해져서말야…\0현실 세계에서의 내 이름까지\\0까먹는단 말야 -_-\0" },
    { 0, 0, "…어…이거 정말로 웃을수도 없고…\0…누구지, 나는?\0\0" },
};

ccEvMsgData pcMsg21_27[2] = {
    { 0x1, 0, "여자애들 이름은 기억하고 있는데말야\0경현, 경미, 수연, 윤정, 춘옥…\0한번 보면 잊지 않을 자신있어\\0" },
    { 0, 0, "앗! 어딘지 억양이 닮았다고 했더니\0…그럼, 너 경아의 다른 캐릭터구나?\0속이려고 했지…엇? 아냐?\0" },
};

ccEvMsgData* pcMsg21[48] = {
    pcMsg21_00, pcMsg21_10, pcMsg21_20, pcMsg21_01, pcMsg21_11, pcMsg21_21,
    pcMsg21_02, pcMsg21_12, pcMsg21_22, pcMsg21_03, pcMsg21_13, pcMsg21_23,
    pcMsg21_04, pcMsg21_14, pcMsg21_24, pcMsg21_04, pcMsg21_14, pcMsg21_24,
    pcMsg21_06, pcMsg21_16, pcMsg21_26, pcMsg21_07, pcMsg21_17, pcMsg21_27,
    pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01,
    pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01,
    pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01,
    pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01, pcMsg21_01,
};

ccEvMsgData pcMsg22_00[1] = { { 0x100, 0, "이봐, 좋은 것 가르쳐 줄까?\0\0\0" } };

ccEvMsgData pcMsg22_10[1] = { { 0, 0, "히라미의 최신정보!\0다음에 다시 만날 때까지\\0새 정보 입수해둘께!\0" } };

ccEvMsgData pcMsg22_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg22_01[1] = { { 0, 0, "한번에 가질수있는 아이템 수는\0제한이 있으니까 당장 사용하지 않는 것은 \0요정의 물품보관소에 맡겨두는게 좋아\0" } };

ccEvMsgData pcMsg22_11[1] = { { 0, 0, "돈을 모으는거라면 아이템을 팔아서\0돈으로 만드는 수 밖에 없는거 같아\0\0" } };

ccEvMsgData pcMsg22_21[1] = { { 0, 0, "히라미의 체크에 의하면…\0누구라고는 말하지 않는데 니자님에게서\0음습하고 사악한 분위기를 느껴…\0" } };

ccEvMsgData pcMsg22_02[2] = {
    { 0x1, 0, "장비를 변경하면 스킬도\0바뀌어 버리지\\0\0" },
    { 0, 0, "새 무기를 장비할 때는 파라미터보단\0스킬을 우선시하는게 좋아\0\0" },
};

ccEvMsgData pcMsg22_12[1] = { { 0, 0, "어딘가 “백화산란”이란 레어 무기가\0있다는것 같은데…\0이름부터가 멋지지않니~!\0" } };

ccEvMsgData pcMsg22_22[2] = {
    { 0x1, 0, "히라미의 체크에 의하면…\0윙이라는 ＰＣ 약간 마조키스트끼가\0있다나…. 꺄~, 닭살 돋는다!\0" },
    { 0, 0, "시마라는 유명한 제멋대로인 ＰＣ와\0얘기 했었는데 왠지 얼굴이 황홀해!\0정말이지 믿을 수 없어!\0" },
};

ccEvMsgData pcMsg22_03[1] = { { 0, 0, "커다란 고블린을 소환하는 마법스킬이\0어딘가에 있다고 들었어\\0\0" } };

ccEvMsgData pcMsg22_13[2] = {
    { 0x1, 0, "다음 버전업에서 '더 월드'\0상당히 바뀌는 모양이야\0기대되는걸!\0" },
    { 0, 0, "\0\0\0" },
};

ccEvMsgData pcMsg22_23[2] = {
    { 0x1, 0, "히라미 체크에 의하면…\0헤나고 한테서 엄청난 양의\0독전파가 검출되었어!\0" },
    { 0, 0, "말할 필요도 없나? ^^;\0\0\0" },
};

ccEvMsgData pcMsg22_04[1] = { { 0, 0, "아이템 중에는 능력치를 영구적으로\0상승시키는 '책' 이라는 종류가\0있다는거 같아\0" } };

ccEvMsgData pcMsg22_14[2] = {
    { 0x1, 0, "「제미니 소울」이라는 무기가\0어딘가에 있는 것 같아\0\0" },
    { 0, 0, "「제미니」라는 이름으로 봐서\0쌍검이 아닐까 싶어\\0\0" },
};

ccEvMsgData pcMsg22_24[2] = {
    { 0x1, 0, "정보 수집가 로서, TASK한테 지고싶지 않아!\0\0\0" },
    { 0, 0, "TASK의 정보는 전부 엉터리에 거짓말이야!\0난 진실을 전하고 싶어!\0\0" },
};

ccEvMsgData pcMsg22_06[1] = { { 0, 0, "마담킬러라는 아이템이\0있는 것 같아\0\0" } };

ccEvMsgData pcMsg22_16[1] = { { 0, 0, "어떤 시리즈의 장비를 갖추면\\0특수한 소환이 가능해지는 것 같아\0더구나 무엇보다도 귀엽구!\0" } };

ccEvMsgData pcMsg22_26[2] = {
    { 0x1, 0, "히라미 체크에 의하면…\0아무래도 Ｍ－７８씨는 터무니없는\0거짓말쟁이인거 같애…\0" },
    { 0, 0, "나도 '우주에서 왔다' 고 하는 그의\0″\011말을 하마터면 믿을뻔했어…\0\0" },
};

ccEvMsgData pcMsg22_07[1] = { { 0, 0, "여기까지 게임을 즐겨줘서\0개발자는 상당히 감사하고\\0있다는 것 같아\0" } };

ccEvMsgData pcMsg22_17[1] = { { 0, 0, "상급직으로 전직이 가능하도록\0개발하고 있는거 같아\0\0" } };

ccEvMsgData pcMsg22_27[2] = {
    { 0x1, 0, "누군가가 “부상당한 전사” 를 소환할 수\\0있는 무기를 가지고 있다는 소문이야\0\0" },
    { 0, 0, "뭔가 대폭발을 일으키는거 같아…\0무섭다…\0\0" },
};

ccEvMsgData* pcMsg22[48] = {
    pcMsg22_00, pcMsg22_10, pcMsg22_20, pcMsg22_01, pcMsg22_11, pcMsg22_21,
    pcMsg22_02, pcMsg22_12, pcMsg22_22, pcMsg22_03, pcMsg22_13, pcMsg22_23,
    pcMsg22_04, pcMsg22_14, pcMsg22_24, pcMsg22_04, pcMsg22_14, pcMsg22_24,
    pcMsg22_06, pcMsg22_16, pcMsg22_26, pcMsg22_07, pcMsg22_17, pcMsg22_27,
    pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01,
    pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01,
    pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01,
    pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01, pcMsg22_01,
};

ccEvMsgData pcMsg23_00[1] = { { 0x100, 0, "해피, 기뻐, 잘부탁해!\0\0\0" } };

ccEvMsgData pcMsg23_10[1] = { { 0, 0, "한랭전선의 영향으로 헤나고의 전파가\0약해져서, 헤나고, 잘 시간이지?\0또 보자~! 포용~!\0" } };

ccEvMsgData pcMsg23_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg23_01[1] = { { 0, 0, "멋진 남자네!\0그러고 보니 페로몬이 팍팍 분비~?!\0날 뜨겁게 달궈 놓다니~ ㅠㅠ\0" } };

ccEvMsgData pcMsg23_11[1] = { { 0, 0, "아이앰 일본여성, 사랑하게 소녀여!\0사무라이, 할복, 게이샤, 사쿠라\\0\0" } };

ccEvMsgData pcMsg23_21[1] = { { 0, 0, "헤나룬룬룬\\0헤나룬룬룬\\0헤나룬룬룬룬루~운\\0" } };

ccEvMsgData pcMsg23_02[1] = { { 0, 0, "왜 그런지 당신한테서\0보통이 아닌 엄청난 파장의 오라가\0발산된다는 느낌이 들었다\0" } };

ccEvMsgData pcMsg23_12[2] = {
    { 0x1, 0, "함장, ６시 방향에 러브반응!\0헤, 헤나고빔밖에 없을 것 같군!\0전파충전 ６５％! 부족하지만 발사!\0" },
    { 0, 0, "아하!\0이걸로 그쪽도 헤나고를 사랑하게\0되었군요? 그렇죠~?\0" },
};

ccEvMsgData pcMsg23_22[1] = { { 0, 0, "당신! 누구야!! 그리고 저 계집애는!\0그리고 나는 누구죠?\000１６자 이내로 간결하게 답하세요\\0" } };

ccEvMsgData pcMsg23_03[1] = { { 0, 0, "뭐랄까? 헤나고적으로는\0전파를 조심하겠지만, 그쪽은 \0뻐드렁니를 조심하면 득이되겠죠?\0" } };

ccEvMsgData pcMsg23_13[2] = {
    { 0x1, 0, "헤나고를 건드리면 화상입지?\0떨리는 마음! 다 타버릴 정도로 러브!\0헤나고 러브 봄버 ２００３!!\0" },
    { 0, 0, "아하!\0괜찮습니까?!\0너무한다…누가 이런 짓을…!\0" },
};

ccEvMsgData pcMsg23_23[2] = {
    { 0x1, 0, "너무 행복해요!!\0헤나고의 아버지를 만나주세요!\0'음 자넨가, 헤나고의 남자친구라는게'\0" },
    { 0, 0, "아빠! 허락해줘요! 그와의 사랑을!\0'좋다. 허락하마'\0신난다. １００메가 행복하다!!\0" },
};

ccEvMsgData pcMsg23_04[1] = { { 0, 0, "Λ는 뭐라 읽는지 아~니?\0대답해, 포용~\0왠지 두근거리단말야!\0" } };

ccEvMsgData pcMsg23_14[2] = {
    { 0x1, 0, "당신 뭔가 병이 있죠? 증상이 심각해요\\0수술 해야겠어. 빨리와요-\0\0" },
    { 0, 0, "가슴을 열어봐요! 어머, 당신의 심장\\0매우 예쁘네요? 헤나민 C 주입!\0헤나고를 믿으라! 그리하면 구원 받으리라!\0" },
};

ccEvMsgData pcMsg23_24[2] = {
    { 0x1, 0, "Un duex trois? 어머~ 내다리가~!!\0누가 좀 잡아줘~\0\0" },
    { 0, 0, "너! 너말야! 내 신발속에 뭔가 집어넣었지!\0덕분에 춤을 출 수 있잖아! 이예~이!\0\0" },
};

ccEvMsgData pcMsg23_06[1] = { { 0, 0, "해커, 사커, 록커 순서대로 가면\\0라이브 하는 것도 해킹이고\\0슛이지~. 더구나 드라이브도\0" } };

ccEvMsgData pcMsg23_16[2] = {
    { 0x1, 0, "헤나고축제다. 얼씨구 좋다!\0거기 가는 오빠 잠깐!\0춤추고 가요. 얼씨구 좋다!\0" },
    { 0, 0, "헤나고 노래 제창!!\0헤-나헤나 헤나헤나-부(부~)\0헤나고 노래 헤-나헤나(헤나!)\0" },
};

ccEvMsgData pcMsg23_26[2] = {
    { 0x1, 0, "돌아왔습니다. 헤나１그랑프리!!\0와아 ~이것은 급격한 헤나핀 커브!!\0아일톤 헤나의 주술인가?!\0" },
    { 0, 0, "크래시! 마리건!!\0멋있으니까 열심히 하세요!\0헤나고의 키스로 깨어나거라!!\0" },
};

ccEvMsgData pcMsg23_07[2] = {
    { 0x1, 0, "전파가 끊어져서\0보통 여자애로 돌아온 것 같아☆\0\0" },
    { 0, 0, "하지만 전파가 없으면 대우주의 오라가\0희미해지고 당신이 눈부시기에 당신을\0원하는 내가 있는 거지! 러브 키스\0" },
};

ccEvMsgData pcMsg23_17[2] = {
    { 0x1, 0, "거기 가는 오빠들, 점보러 와요!\0헤나고 점은 헤나고가 던지는 주사위의\0숫자로 운명이 결정됩니다!!\0" },
    { 0, 0, "하겠습니까? 자 던졌습니다! 뭘까요!\0꺄아~ 당신과 헤나고가 서로 사랑하는\0미래가 보입니다!\0" },
};

ccEvMsgData pcMsg23_27[2] = {
    { 0x1, 0, "헤나몬, 얻었다!\0헤나츄(ＬＶ.５억)\0필살기…헤나전파, 헤나굳히기\\0" },
    { 0, 0, "헤나전파로 그대를 헤나헤나로 만들어\\0그대에게 달려가고 싶다!\0그렇게 하면 당신을 내걸로?\0" },
};

ccEvMsgData* pcMsg23[48] = {
    pcMsg23_00, pcMsg23_10, pcMsg23_20, pcMsg23_01, pcMsg23_11, pcMsg23_21,
    pcMsg23_02, pcMsg23_12, pcMsg23_22, pcMsg23_03, pcMsg23_13, pcMsg23_23,
    pcMsg23_04, pcMsg23_14, pcMsg23_24, pcMsg23_04, pcMsg23_14, pcMsg23_24,
    pcMsg23_06, pcMsg23_16, pcMsg23_26, pcMsg23_07, pcMsg23_17, pcMsg23_27,
    pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01,
    pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01,
    pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01,
    pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01, pcMsg23_01,
};

ccEvMsgData pcMsg24_00[1] = { { 0x100, 0, "………\0……미안\0생각좀 하고 있어서……\0" } };

ccEvMsgData pcMsg24_10[1] = { { 0, 0, "…으음……잠시 혼자있게 해줄래?\0다른 사람이 있으면 아무래도\0생각이 집중이 안되거든…\0" } };

ccEvMsgData pcMsg24_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg24_01[1] = { { 0, 0, "넌 이 게임 시작한지\\0얼마나 되니?\0\0" } };

ccEvMsgData pcMsg24_11[1] = { { 0, 0, "…어?\0말을 걸어본 것 뿐이라고…?\0곤란한데. 너…\0" } };

ccEvMsgData pcMsg24_21[2] = {
    { 0x1, 0, "아 잠깐 기다려…\0에…그러니까… 뭐야!\0무슨 말 하려는건지 까먹었잖아!\0" },
    { 0, 0, "잠시 말걸지 말아 줘!\0생각 좀하게!\0\0" },
};

ccEvMsgData pcMsg24_02[1] = { { 0, 0, "이 게임에 대해서\0별로 좋지 않은 소문을 들은 적이\0있어 기분탓이라면 괜찮지만…\0" } };

ccEvMsgData pcMsg24_12[1] = { { 0, 0, "…아이템 손에 넣는 비결?\0…그건 스스로 생각해보라고\\0\0" } };

ccEvMsgData pcMsg24_22[2] = {
    { 0x1, 0, "아 잠깐 기다려…\0에…그러니까… 뭐야!\0무슨 말 하려는건지 까먹었잖아!\0" },
    { 0, 0, "…앗! 그렇구나!\0그 아이템에 대한 것…\0…이었나?\0" },
};

ccEvMsgData pcMsg24_03[1] = { { 0, 0, "저 노이즈는……\0역시………\0\0" } };

ccEvMsgData pcMsg24_13[1] = { { 0, 0, "과연…이제 알았다\0'더 월드'…\0이 게임 불안정 한 건가…?\0" } };

ccEvMsgData pcMsg24_23[2] = {
    { 0x1, 0, "…그렇구나…!\0그런것이었구나…!\0\0" },
    { 0, 0, "아…기다려…아냐, 그럼 안돼…\0\0\0" },
};

ccEvMsgData pcMsg24_04[1] = { { 0, 0, "폐쇄되었던 서버가 오픈…\0쓸데없는 걱정했나……\0\0" } };

ccEvMsgData pcMsg24_14[2] = {
    { 0x1, 0, "Λ 서버가 열리긴 했지만\0문제에 대해선 아무 설명도 없었다\0\0" },
    { 0, 0, "서버 다운 이후로, 운영자가 \0사용자에게 뭔가 감추고 있지 않나\0그런 생각이 든다\0" },
};

ccEvMsgData pcMsg24_24[2] = {
    { 0x1, 0, "최근의 문제에 대한 내 의견을\0내 홈페이지에 적어놓았으니,\0관심 있으면 한번 읽어봐\0" },
    { 0, 0, "주소는 http://www.big_a ...\0응? 아 잠깐, 생각이 안나네\0나중에 가르쳐 줄께\0" },
};

ccEvMsgData pcMsg24_05[1] = { { 0, 0, "네트에 유언비어는 늘 따라다니는 법\0이지만…,역시 신경이 쓰인다…\0\0" } };

ccEvMsgData pcMsg24_15[2] = {
    { 0x1, 0, "흠…신경쓰이네\0\0\0" },
    { 0, 0, "새로운 서버의 오픈으로\0진짜 문제를 숨기려 드는게 아닐까\\0\0" },
};

ccEvMsgData pcMsg24_25[2] = {
    { 0x1, 0, "전에 얘기했던 홈페이지 말인데\0없어졌다\0\0" },
    { 0, 0, "무료 홈페이지 계정을 이용했었는데\0지워져 버렸네\0맘대로 안되는 일이야\0" },
};

ccEvMsgData pcMsg24_06[1] = { { 0, 0, "ＣＣ사의 발표……수긍이 가\0그러나…너무 깔끔한 발표라서\0되려 신경이 쓰인다…\0" } };

ccEvMsgData pcMsg24_16[2] = {
    { 0x1, 0, "ＣＣ사…해커…바이러스…\0그리고 'ＴＨＥ　ＷＯＲＬＤ'…\0이 게임, 반드시 뭔가가…있다!\0" },
    { 0, 0, "근데, 그것이 무엇인지 모르겠어!!\0\0\0" },
};

ccEvMsgData pcMsg24_26[2] = {
    { 0x1, 0, "…어? …뭐였더라?\0아~정말! 잊어버렸잖아!\0…뭐였더라~…\0" },
    { 0, 0, "음…분명히…맞어맞어!\0내일 이영혜의 사진집\0발매일이었지! 헤헤헤…\0" },
};

ccEvMsgData pcMsg24_07[1] = { { 0, 0, "'더 월드' 에서 발생한 일을\0다큐멘터리 소설로 써볼까 해\0\0" } };

ccEvMsgData pcMsg24_17[2] = {
    { 0x1, 0, "일련의 버그사건과 의식불명사건…\0여러가지 생각해서 드디어 하나의\0답에 도달했다…\0" },
    { 0, 0, "결국 사건의 전말은\0나도 모른다…는 것\0\0" },
};

ccEvMsgData pcMsg24_27[2] = {
    { 0x1, 0, "…어? …뭐였더라?\0아~정말! 잊어버렸잖아!\0…뭐였더라~…\0" },
    { 0, 0, "음…아!　생각났다!\0오늘은 마누라 생일이었지\\0깜빡했다간 죽을뻔 했다…\0" },
};

ccEvMsgData* pcMsg24[48] = {
    pcMsg24_00, pcMsg24_10, pcMsg24_20, pcMsg24_01, pcMsg24_11, pcMsg24_21,
    pcMsg24_02, pcMsg24_12, pcMsg24_22, pcMsg24_03, pcMsg24_13, pcMsg24_23,
    pcMsg24_04, pcMsg24_14, pcMsg24_24, pcMsg24_05, pcMsg24_15, pcMsg24_25,
    pcMsg24_06, pcMsg24_16, pcMsg24_26, pcMsg24_07, pcMsg24_17, pcMsg24_27,
    pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01,
    pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01,
    pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01,
    pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01, pcMsg24_01,
};

ccEvMsgData pcMsg25_00[1] = { { 0x100, 0, "여! 안녕\\0\0\0" } };

ccEvMsgData pcMsg25_10[2] = {
    { 0x1, 0, "…어이 그렇게 불쌍히 여기는 듯한\0눈으로 나를 보는 건 그만둬라\\0\0" },
    { 0, 0, "뭐, 어차피 보통사람에게 천재가 생각\0하는 것은 이질적인 것으로 밖에 느껴\0지지 않을테니… 후후훗\0" },
};

ccEvMsgData pcMsg25_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg25_01[1] = { { 0, 0, "오랫동안 이 게임을 해왔지만, 결국 수\\0많은 ＲＰＧ와 별차이가 없다는 느낌이\0들어. 진정한 ＲＰＧ란 대체 무얼까…?\0" } };

ccEvMsgData pcMsg25_11[2] = {
    { 0x1, 0, "후후후…\0결국 대중은 안정을 추구하는법…\0이 ＲＰＧ건, 회사건…\0" },
    { 0, 0, "변하지 않는 것은 바로 정의…\0\0\0" },
};

ccEvMsgData pcMsg25_21[1] = { { 0, 0, "평화스럽군…그러나 이 평화에 안도해도\0좋을까? 당신은 자신의 의사를\0가지고 살아가고 있습니까?\0" } };

ccEvMsgData pcMsg25_02[1] = { { 0, 0, "더이상 플레이를 해도 별로 변화가 보이지\\0않는 것 같으면 당분간 로그인하는\0일은 없을거야. 슬픈일이지만…\0" } };

ccEvMsgData pcMsg25_12[1] = { { 0, 0, "어차피 혁명없이 혼돈은 타파 못해\0뭔가 버리는 것을 두려워하고 있으면\\0앞으로 나갈수는 없지…후훗 여기까진가\0" } };

ccEvMsgData pcMsg25_22[1] = { { 0, 0, "당신은 신의 아들이라는 것을 믿습니까?\0세상의 혁명가는 모두 그렇게 불렸지…\0혁명이 성공했을 때 얘기지만…\0" } };

ccEvMsgData pcMsg25_03[1] = { { 0, 0, "그런 이벤트가 숨겨져있었다니\0몰랐었어\\0생각보다 심오한 게임인가?\0" } };

ccEvMsgData pcMsg25_13[1] = { { 0, 0, "무언가가 일어나려고 하고 있는 것 같군…\0유혈의 냄새도 나고…후후후\0역시…아픔없이 혁명은 있을 수 없지…\0" } };

ccEvMsgData pcMsg25_23[1] = { { 0, 0, "그냥 이벤트인가…\0그렇지 않으면 무언가의 태동인가…\0확인할 필요가 있을 것 같군…\0" } };

ccEvMsgData pcMsg25_04[1] = { { 0, 0, "서버 다운을 상정한 사양이\0포함되어 있다니,  이 게임을\0재평가하지 않으면 안될거야\0" } };

ccEvMsgData pcMsg25_14[2] = {
    { 0x1, 0, "신규 서버의 개설은 우리 유저들의 승리라고\\0봐도 되겠지\\0내가 잘못 생각했나?\0" },
    { 0, 0, "하지만 그렇다고 해도 \0최초의 장소가 닫혀 버린건\0무슨 일이지?\0" },
};

ccEvMsgData pcMsg25_24[2] = {
    { 0x1, 0, "평화에 취한 녀석들은, 최근의 이벤트를\0웃으면서 즐기고 있지\\0\0" },
    { 0, 0, "하지만 이것이 진정한 온라인 게임의\0존재 방식이다! \0ＡＬＴＩＭＩＴ의 신화는 끝났다!\0" },
};

ccEvMsgData pcMsg25_05[1] = { { 0, 0, "무진장 재밌어졌다\0깊이 있는 ＲＰＧ란 바로 이런 것!\0\0" } };

ccEvMsgData pcMsg25_15[2] = {
    { 0x1, 0, "계속되는 서버 다운은\0더 월드의 불길한 앞날을 암시하는 것이다\0\0" },
    { 0, 0, "극한까지 번영한 세계의 모든것이\0무로 돌아가려고 하고 있다!\0하하하하하! 재미있군!\0" },
};

ccEvMsgData pcMsg25_25[2] = {
    { 0x1, 0, "붕괴가 시작되었다!\0파멸의 세레나데를 연주하세!\0\0" },
    { 0, 0, "부숴라! 전부 부숴라!\0파괴는 새로운 시작인 것이다!\0\0" },
};

ccEvMsgData pcMsg25_06[1] = { { 0, 0, "이 혼돈스런 세상이야말로 내가 바라고\\0기다렸던 상황이라고 말해야 할까\\0이니셔티브는 내가 갖는다!\0" } };

ccEvMsgData pcMsg25_16[1] = { { 0, 0, "푸하하하하! 이 혼돈이야말로 혁명으로의\0서곡! 민중이여, 무기를 들어라!\0나의 목소리를 들어라!\0" } };

ccEvMsgData pcMsg25_26[2] = {
    { 0x1, 0, "인간은 죄가 깊은 동물…신은 모든 것을\0무로 돌려 놓음으로써 전부 청산하고\\0새로운 유토피아를 건설하려고 하는걸까?\0" },
    { 0, 0, "그것도…재밌다!!\0\0\0" },
};

ccEvMsgData pcMsg25_07[1] = { { 0, 0, "…꿈은 깨지고 산천은 그대로고\\0가슴에 감춘 야망은 무너졌나…아니, \0다시 한번! 저 혼돈을 내 손으로! \0" } };

ccEvMsgData pcMsg25_17[2] = {
    { 0x1, 0, "사람들은 나를 반란분자라 하지만 확실히\\0평화라는 이름의 탕에 몸을 담그고 있는\0너희들 쪽에서 보면 그렇게 보일지도 모르지\\0" },
    { 0, 0, "그러나…지금은 무엇을 말해도 싸움\\0에서 진 개의 공허한 울음일뿐\0…유지는 쿨하게 사라지겠다…\0" },
};

ccEvMsgData pcMsg25_27[1] = { { 0, 0, "인간세상은 덧없는 꿈…\0그러나 시대는 흘러, 다시 반복된다\0그것이 인간 세계의 본성…큭큭큭\0" } };

ccEvMsgData* pcMsg25[48] = {
    pcMsg25_00, pcMsg25_10, pcMsg25_20, pcMsg25_01, pcMsg25_11, pcMsg25_21,
    pcMsg25_02, pcMsg25_12, pcMsg25_22, pcMsg25_03, pcMsg25_13, pcMsg25_23,
    pcMsg25_04, pcMsg25_14, pcMsg25_24, pcMsg25_05, pcMsg25_15, pcMsg25_25,
    pcMsg25_06, pcMsg25_16, pcMsg25_26, pcMsg25_07, pcMsg25_17, pcMsg25_27,
    pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01,
    pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01,
    pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01,
    pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01, pcMsg25_01,
};

ccEvMsgData pcMsg26_00[1] = { { 0x100, 0, "나에게 말걸기에는\000１０년은 이르다!\0\0" } };

ccEvMsgData pcMsg26_10[2] = {
    { 0x1, 0, "…뭐? 아직 있었어, 너?\0잘 기억해둬!\0끈질긴 남자는 사람들이 싫어한다!\0" },
    { 0, 0, "알았으면 내 앞에서 꺼져!\0\0\0" },
};

ccEvMsgData pcMsg26_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg26_01[1] = { { 0, 0, "최근엔 별볼일 없는 녀석들만\0들어오는군. 멍청한 녀석들에겐\0이 게임 어려울텐데!\0" } };

ccEvMsgData pcMsg26_11[1] = { { 0, 0, "다들 발뭉크와 오르카밖에 모르지만,\0이 게임은 그들을 중심으로 돌아가는 게\0아니다\0" } };

ccEvMsgData pcMsg26_21[1] = { { 0, 0, "지금 누구한테 말을 거는거냐!\0내가 누군지 알고 있나!\0\0" } };

ccEvMsgData pcMsg26_02[1] = { { 0, 0, "뭐야! 혹시 내가 지금\0제일 강한건가? 성가신 오르카도\0최근엔 안보이고\\0" } };

ccEvMsgData pcMsg26_12[1] = { { 0, 0, "하하하!!\0우리는 모두 똑같은 것이다!\0\0" } };

ccEvMsgData pcMsg26_22[2] = {
    { 0x1, 0, "나는 발뭉크가 코흘리개때부터 시작한\0고참 플레이어거든\\0\0" },
    { 0, 0, "…참, 게임캐릭터에 코흘리개라…\0그런게 있을리가 없지 ( -_-)\0너, 후훗~ 안믿는거지?\0" },
};

ccEvMsgData pcMsg26_03[1] = { { 0, 0, "핫핫핫  재밌어졌다. 최근에\0유저상대는 시시하니깐말야\0\0" } };

ccEvMsgData pcMsg26_13[1] = { { 0, 0, "근데 뭐 볼일 있냐?\0\0\0" } };

ccEvMsgData pcMsg26_23[1] = { { 0, 0, "윙은 좀 바보같지만, 귀엽지\\0모성본능을 일으키는 녀석인가?\0무의식중에 괴롭히고 싶어져…\0" } };

ccEvMsgData pcMsg26_04[1] = { { 0, 0, "아무래도 정상이 아닌 것 같군\0Λ 서버는. 그렇기때문에 내가 강한\0것이 돋보이는 거겠지\\0" } };

ccEvMsgData pcMsg26_14[2] = {
    { 0x1, 0, "최근에 윙을 내 부하로 쓰고 있지\\0뭐 나쁘진 않아\0\0" },
    { 0, 0, "마음에드는 척 말을 걸면\\0먹이를 앞에둔 강아지처럼 기뻐하지\\0\0" },
};

ccEvMsgData pcMsg26_24[2] = {
    { 0x1, 0, "발뭉크는 쿨하고 멋있어 보이는데\0그 캐릭터는 스페셜 이벤트에서\0상품으로 받은 것이지.\0" },
    { 0, 0, "그의 예전 캐릭터는 최악이었어!\0지금 보면 웃겨 죽을걸?\0\0" },
};

ccEvMsgData pcMsg26_05[1] = { { 0, 0, "농담아냐 ! 요 전의 몬스터는\0왜 그런게 나오는거지!\0\0" } };

ccEvMsgData pcMsg26_15[2] = {
    { 0x1, 0, "윙은 정말 바보라니까!\0회복약 하나 찾는데 15분이나 걸리다니!\0\0" },
    { 0, 0, "그녀석 때문에 죽을뻔 했을 때\0어쩔 수 없이 마지막에는\0그녀석을 미끼로 던져두고 도망쳤지\\0" },
};

ccEvMsgData pcMsg26_25[2] = {
    { 0x1, 0, "최근에는 이상한 몬스터와 서버 다운 때문에\0꽤나 하기 힘들어졌어\\0\0" },
    { 0, 0, "하지만 누구를 동료로 삼느냐에 따라\\0더 재미있어 졌을지도 모르지\\0\0" },
};

ccEvMsgData pcMsg26_06[1] = { { 0, 0, "죽어라. 죽어버려라!\0그리고 나만이 살아남는다!그렇지\\0나만이…하하하하하하\0" } };

ccEvMsgData pcMsg26_16[2] = {
    { 0x1, 0, "흥, 개가…\0내 앞에 무릎을 꿇거라!!\0" },
    { 0, 0, "우후훗…\0혼돈이, 파괴가 나를 뚫고 나간다…\0이런 엑스터시는 처음이야…!\0" },
};

ccEvMsgData pcMsg26_26[1] = { { 0, 0, "미안하지만, 나는 개하고 얘기 할\0시간따윈 없거든!\0눈에 거슬린다! 잽싸게 꺼져!!\0" } };

ccEvMsgData pcMsg26_07[1] = { { 0, 0, "의욕이 없어, 요즘엔\0또 전처럼 미적지근한 느낌으로\0돌아갔다..후우…\0" } };

ccEvMsgData pcMsg26_17[1] = { { 0, 0, "아아! 시시하다, 시시해!\0다시 늘 똑같은 생활로 돌아갔구나…\0윙이라도 괴롭혀서 기분 좀 풀까…\0" } };

ccEvMsgData pcMsg26_27[2] = {
    { 0x1, 0, "무슨일? 나에게 뭔가 볼일이라도?\0심심풀이로 네 얘기 들어줄께\0\0" },
    { 0, 0, "단…\0재미없으면 ５만 ＧＰ야!\0재밌있으면 ３만 ＧＰ로 깎아줄께!\0" },
};

ccEvMsgData* pcMsg26[48] = {
    pcMsg26_00, pcMsg26_10, pcMsg26_20, pcMsg26_01, pcMsg26_11, pcMsg26_21,
    pcMsg26_02, pcMsg26_12, pcMsg26_22, pcMsg26_03, pcMsg26_13, pcMsg26_23,
    pcMsg26_04, pcMsg26_14, pcMsg26_24, pcMsg26_05, pcMsg26_15, pcMsg26_25,
    pcMsg26_06, pcMsg26_16, pcMsg26_26, pcMsg26_07, pcMsg26_17, pcMsg26_27,
    pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01,
    pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01,
    pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01,
    pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01, pcMsg26_01,
};

ccEvMsgData pcMsg27_00[1] = { { 0x100, 0, "아주 잘있어요, 예\0\0\0" } };

ccEvMsgData pcMsg27_10[1] = { { 0, 0, "…엇?\0아직 볼일이 남았나요?…예\0\0" } };

ccEvMsgData pcMsg27_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg27_01[1] = { { 0, 0, "아직 게임 시작한지는 얼마 안됐지만\0느낌이 좋습니다, 예\0\0" } };

ccEvMsgData pcMsg27_11[1] = { { 0, 0, "무서운 적이 출현해요. 예\0\0\0" } };

ccEvMsgData pcMsg27_21[1] = { { 0, 0, "코자크 경관하고 착각하는 경우가 많죠. 예\0\0\0" } };

ccEvMsgData pcMsg27_02[1] = { { 0, 0, "드디어 게임의 느낌을\0알게되었습니다, 예\0\0" } };

ccEvMsgData pcMsg27_12[1] = { { 0, 0, "강한 무기를 가지고 있을걸로는\0보이지 않는군요. 예\0\0" } };

ccEvMsgData pcMsg27_22[1] = { { 0, 0, "방향 감각이 없지만\0덕분에 게임이 재미있어 지기도 합니다. 예\0\0" } };

ccEvMsgData pcMsg27_03[1] = { { 0, 0, "얼마 전 서버가 다운되었습니만\0문제는 없었습니다, 예\0\0" } };

ccEvMsgData pcMsg27_13[2] = {
    { 0x1, 0, "서버가 다운되었어도 아무렇지 않았지만\0적에게 당해버려서 ６시간동안 한\0플레이가 도루묵이 되었습니다 ㅠㅠ\0" },
    { 0, 0, "\0\0\0" },
};

ccEvMsgData pcMsg27_23[1] = { { 0, 0, "…이제 슬슬 나갈까 합니다\0내일 일찍 일어나야 하거든요, 예\0\0" } };

ccEvMsgData pcMsg27_04[1] = { { 0, 0, "Λ서버가 오픈되어 한결 모험의\0폭이 넓어졌습니다! 예\0\0" } };

ccEvMsgData pcMsg27_14[1] = { { 0, 0, "CC사는 항상 유저를 최 우선으로 생각하는\0회사였습니다.\0그래서 그들을 믿습니다, 예\0" } };

ccEvMsgData pcMsg27_24[1] = { { 0, 0, "그런 얘기는 이제 그만 두기로 했습니다.\0바보 같아 지니까요, 예\0\0" } };

ccEvMsgData pcMsg27_05[1] = { { 0, 0, "최근에 서버 장애가 많은데\0곧 개선될거라고 믿고 있습니다, 예\0\0" } };

ccEvMsgData pcMsg27_15[1] = { { 0, 0, "CC사가 배포한 고양이 잡기 게임에\0푹 빠져 있었습니다, 예\0\0" } };

ccEvMsgData pcMsg27_25[2] = {
    { 0x1, 0, "습관을 바꾸는 건 상당히 힘듭니다, 예\0\0\0" },
    { 0, 0, "또 같은 실수를 저질렀다 젠장, 예\0\0\0" },
};

ccEvMsgData pcMsg27_06[1] = { { 0, 0, "해커의 소행이라니…\0걱정입니다… 예\0\0" } };

ccEvMsgData pcMsg27_16[1] = { { 0, 0, "해커는 어디서 그런 기술을 익히는\0걸까요?  학교…에선 가르쳐주지\\0않겠죠… 예\0" } };

ccEvMsgData pcMsg27_26[1] = { { 0, 0, "제 성은 최가 아닙니다…예\0강도 아닙니다…예\0김도 아니에요…예\0" } };

ccEvMsgData pcMsg27_07[1] = { { 0, 0, "원래대로 돌아온 걸 텐데\0왠지 다른 느낌이 듭니다, 예\0\0" } };

ccEvMsgData pcMsg27_17[2] = {
    { 0x1, 0, "좋은 컨디션의 비결은 매일아침마다\0하는 달리기입니다!아침의 찬공기\\0속을 달리면 상쾌하죠! 예\0" },
    { 0, 0, "얼마 전엔 좋아하던 애하고\\0딱 마주치기도 했었고…\0일찍 일어나는 것은 좋습니다! 예\0" },
};

ccEvMsgData pcMsg27_27[1] = { { 0, 0, "큰맘먹고 새로 나온 비디오카드를\0샀기 때문에 화면이 굉장히 부드럽고\\0쾌적합니다! 예\0" } };

ccEvMsgData* pcMsg27[48] = {
    pcMsg27_00, pcMsg27_10, pcMsg27_20, pcMsg27_01, pcMsg27_11, pcMsg27_21,
    pcMsg27_02, pcMsg27_12, pcMsg27_22, pcMsg27_03, pcMsg27_13, pcMsg27_23,
    pcMsg27_04, pcMsg27_14, pcMsg27_24, pcMsg27_05, pcMsg27_15, pcMsg27_25,
    pcMsg27_06, pcMsg27_16, pcMsg27_26, pcMsg27_07, pcMsg27_17, pcMsg27_27,
    pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01,
    pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01,
    pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01,
    pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01, pcMsg27_01,
};

ccEvMsgData pcMsg28_00[1] = { { 0x100, 0, "안녕하세요\\0\0\0" } };

ccEvMsgData pcMsg28_10[2] = {
    { 0x1, 0, "…이런!  당신과 얘기하다보니 연구의욕이\0생겼습니다!\0\0" },
    { 0, 0, "지금은 그것 때문에 좀 머리가\0복잡하니깐 다른 얘기는 다음 기회에\0\0" },
};

ccEvMsgData pcMsg28_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg28_01[1] = { { 0, 0, "온라인 게임 처음이라\\0아직 잘 몰라서…\0\0" } };

ccEvMsgData pcMsg28_11[1] = { { 0, 0, "전 생물학을 전공하고 있어서\0컴퓨터에 대해서는 전혀 무지\\0해서…\0" } };

ccEvMsgData pcMsg28_21[1] = { { 0, 0, "학생때 이상하다고 생각했던 것인데,\0왜 성적표는 수우미양가 ５개의 점수로만\0표기되는 걸까요?\0" } };

ccEvMsgData pcMsg28_02[1] = { { 0, 0, "최근까지 워드생성을\0한 번도 써본적 없었습니다\0\0" } };

ccEvMsgData pcMsg28_12[2] = {
    { 0x1, 0, "음…그런데 이 세계의 생태계는\0어떻게 구축되어 있는 것일까요?\0\0" },
    { 0, 0, "몬스터는 어떻게 태어나서, 어떻게\0죽는 것일까요? 점점 연구의욕이\0끓어오릅니다!\0" },
};

ccEvMsgData pcMsg28_22[2] = {
    { 0x1, 0, "난 이제까지 머리속에 공부밖엔 \0없었는데 게임이라고는 하지만,\0처음으로 이성과 대화를 했는데…\0" },
    { 0, 0, "나이값도 못하고 가슴이 두근거렸습니다\0부끄럽습니다…\0이걸 계기로 뭔가 깊은 관계로 발전할지도…\0" },
};

ccEvMsgData pcMsg28_03[1] = { { 0, 0, "서버가 다운되었을때는\0정말 놀랐습니다\0\0" } };

ccEvMsgData pcMsg28_13[2] = {
    { 0x1, 0, "서버가 다운된다는 것은 서버가\0어디 아래로 내려간다는 건가요?\0\0" },
    { 0, 0, "엣? 뭐라구요?\0그런 의미가 아니라고요?\0아직도 공부가 부족하구나…!\0" },
};

ccEvMsgData pcMsg28_23[2] = {
    { 0x1, 0, "…놀랐다…어제 나랑 얘기했던\\0여성은 현실세계에선 남자래요…!\0\0" },
    { 0, 0, "이걸로 어제의 이론이 다 부정되었다!\0세상은 참 신비로 가득차 있구나…\0그렇기때문에 연구하는 보람이 있죠\0" },
};

ccEvMsgData pcMsg28_04[1] = { { 0, 0, "아직 Λ서버지역을\0모험한 적 없어요\\0적이 강할 것 같고\\0" } };

ccEvMsgData pcMsg28_14[2] = {
    { 0x1, 0, "지금 Λ서버에서 플레이 하는 사람들이\0꽤 많을 것 같습니다\0\0" },
    { 0, 0, "그것 참 재미있겠군요. 대 이동이라…\0왠지 모세의 십계가 생각납니다.\0\0" },
};

ccEvMsgData pcMsg28_24[1] = { { 0, 0, "게임을 하다 보면 F 맞고 낙제 한다는데\0완전히 거짓말 입니다!\0\0" } };

ccEvMsgData pcMsg28_06[1] = { { 0, 0, "해커가 바이러스를 뿌린것 만으로\0게임이 이렇게 되어 버릴 수\\0있나요?\0" } };

ccEvMsgData pcMsg28_16[1] = { { 0, 0, "음…전 생물학을 전공했기 때문에\0실제 바이러스라면 저의 전문분야지만\0전자세계에서의 얘기라면 모릅니다…\0" } };

ccEvMsgData pcMsg28_26[1] = { { 0, 0, "헤나고씨에게 들었는데요\\0바이러스를 뿌리고 있다는 해커들\\0축구에도 정통하다고 합니다…\0" } };

ccEvMsgData pcMsg28_07[1] = { { 0, 0, "결국…\0무엇이 일어났었던 걸까요?\0\0" } };

ccEvMsgData pcMsg28_17[2] = {
    { 0x1, 0, "당신은 네트게이를 아시나요?\0얼마 전 만나뵌 분이 아무래도 그런 것\0같습니다만…\0" },
    { 0, 0, "현실세계에서의 성동일성 장애에 의한\0욕구불만이 이것에 기인하고 있는 것\0일까요? 흠…이것은 재밌는 연구과제다…\0" },
};

ccEvMsgData pcMsg28_27[2] = {
    { 0x1, 0, "헤나고씨가 점을 쳐주었는데\0무려 두사람이 연결되는 환상이 보였다고\\0그럽니다…!\0" },
    { 0, 0, "저는 점같은 비과학적인 것은 \0별로 믿지 않지만, 제 인생에도 봄이\0찾아 왔다고나 할까요…\0" },
};

ccEvMsgData* pcMsg28[48] = {
    pcMsg28_00, pcMsg28_10, pcMsg28_20, pcMsg28_01, pcMsg28_11, pcMsg28_21,
    pcMsg28_02, pcMsg28_12, pcMsg28_22, pcMsg28_03, pcMsg28_13, pcMsg28_23,
    pcMsg28_04, pcMsg28_14, pcMsg28_24, pcMsg28_04, pcMsg28_14, pcMsg28_24,
    pcMsg28_06, pcMsg28_16, pcMsg28_26, pcMsg28_07, pcMsg28_17, pcMsg28_27,
    pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01,
    pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01,
    pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01,
    pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01, pcMsg28_01,
};

ccEvMsgData pcMsg29_00[1] = { { 0x100, 0, "안녕하세요~\0\0\0" } };

ccEvMsgData pcMsg29_10[2] = {
    { 0x1, 0, "…………………\0\0\0" },
    { 0, 0, "…미,미안…다운됐었어요…\0ＰＣ상태가 좀 안 좋아요~\0나중에 다시 봐요…\0" },
};

ccEvMsgData pcMsg29_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg29_01[1] = { { 0, 0, "어쩐지 아까부터\0같은 장소를 빙글빙글 돌고 있는\0느낌이 드는데…\0" } };

ccEvMsgData pcMsg29_11[1] = { { 0, 0, "유키씨에게 카레를 좋아한다고\\0대답했더니, 음…이라고 하더군요.\0음… 이라고…\0" } };

ccEvMsgData pcMsg29_21[1] = { { 0, 0, "유키씨에게 빵을 좋아한다고\\0대답했더니, 음…이라 하더군요\\0음 이라고…\0" } };

ccEvMsgData pcMsg29_02[1] = { { 0, 0, "게시판에 써있는\0시간의 신상에 대해 알고 있습니까?\0최근에 좀 빠져 있습니다\0" } };

ccEvMsgData pcMsg29_12[1] = { { 0, 0, "꽤 좋은 아이템을\0손에 넣을 수 있었어요\\0조금은 신이 납니다!\0" } };

ccEvMsgData pcMsg29_22[1] = { { 0, 0, "얼마 전, 창천의 발뭉크를\0봤었어요. 잠깐 이었지만…\0그 날개 갖고 싶었습니다\0" } };

ccEvMsgData pcMsg29_03[1] = { { 0, 0, "그런게 서버 장애인가요?…\0우리집 컴퓨터가 고장난건가\0했었습니다\0" } };

ccEvMsgData pcMsg29_13[1] = { { 0, 0, "서버장애도 무섭지만\0우리 집 컴퓨터 상태가 나빠서…\0언제 망가질지도 걱정이고…\0" } };

ccEvMsgData pcMsg29_23[2] = {
    { 0x1, 0, "발뭉크씨는 그 날개로 날 수\\0있다고 들었는데요\\0사실인가요?\0" },
    { 0, 0, "그렇다면\\0부럽네요\\0\0" },
};

ccEvMsgData pcMsg29_04[1] = { { 0, 0, "Λ서버가 오픈되어서\0새로운 ＰＣ가 우르르 늘어날 지도\0모르겠다\0" } };

ccEvMsgData pcMsg29_14[2] = {
    { 0x1, 0, "Λ서버의 타운은 항상 밤이죠?\0어두운건 싫어서요\\0\0" },
    { 0, 0, "필드가 밤이라면, 바로 돌아오죠\0\0\0" },
};

ccEvMsgData pcMsg29_24[1] = { { 0, 0, "차 사고가 났는데, 보험이 만료됐다\0이를 어쩌지?\0\0" } };

ccEvMsgData pcMsg29_05[1] = { { 0, 0, "얼마 전 서버다운으로\0기껏 모은 레어아이템이\0전부 날아갔습니다 (ㅡ.ㅜ)\0" } };

ccEvMsgData pcMsg29_15[1] = { { 0, 0, "The rare item I got went bye bye\0when the server crashed :-(\0\0" } };

ccEvMsgData pcMsg29_25[1] = { { 0, 0, "The rare item I got went bye bye\0when the server crashed :-(\0\0" } };

ccEvMsgData pcMsg29_06[1] = { { 0, 0, "지금 시기엔\0플레이 하지 않는 편이 좋은가…\0\0" } };

ccEvMsgData pcMsg29_16[1] = { { 0, 0, "이 세계도 상당히 망가지고 있는 것\0같습니다. 하지만 우리집 컴퓨터도 꽤 위험\\0해요… 하드에서 이상한 소리가…\0" } };

ccEvMsgData pcMsg29_26[1] = { { 0, 0, "필요하지 않은 아이템을 버리려고\\0했다가 잘못해서 치유의 물 ８４개를\0버리고 말았습니다…T.T\0" } };

ccEvMsgData pcMsg29_07[1] = { { 0, 0, "자-\0지금까지 참았던 것까지\\0맘껏 모험해야지~!!\0" } };

ccEvMsgData pcMsg29_17[2] = {
    { 0x1, 0, "우리 집 하드디스크에서 이상한\0소리가 났었는데, 최근 그 소리가\0멜로디로 들려요…\0" },
    { 0, 0, "뭐, 뭔가 있나…?\0무서워서 컴퓨터안을 볼 수도\0없어요…\0" },
};

ccEvMsgData pcMsg29_27[2] = {
    { 0x1, 0, "친구에게 받은 중요한 아이템, 소중히\\0간직하고 있었는데, 얼마 전 잘못해서\0샘에 넣고 말았습니다…\0" },
    { 0, 0, "당연히 맥빠지는 아이템이 되버려서…\0친구한테 얼굴을 들 수 없어요…ㅠㅠ\0\0" },
};

ccEvMsgData* pcMsg29[48] = {
    pcMsg29_00, pcMsg29_10, pcMsg29_20, pcMsg29_01, pcMsg29_11, pcMsg29_21,
    pcMsg29_02, pcMsg29_12, pcMsg29_22, pcMsg29_03, pcMsg29_13, pcMsg29_23,
    pcMsg29_04, pcMsg29_14, pcMsg29_24, pcMsg29_05, pcMsg29_15, pcMsg29_25,
    pcMsg29_06, pcMsg29_16, pcMsg29_26, pcMsg29_07, pcMsg29_17, pcMsg29_27,
    pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01,
    pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01,
    pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01,
    pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01, pcMsg29_01,
};

ccEvMsgData pcMsg30_00[1] = { { 0x100, 0, "잘 되가니?\0\0\0" } };

ccEvMsgData pcMsg30_10[1] = { { 0, 0, "…음, 그건그렇고…\0내가 전에 만든 고양이 귀 책\0안살래? 좀 깎아 주지\\0" } };

ccEvMsgData pcMsg30_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg30_01[1] = { { 0, 0, "에리어의 난이도를 결정하는\0워드가 있데.\0…역시\0" } };

ccEvMsgData pcMsg30_11[1] = { { 0, 0, "이렇게 보여도 고양이 귀에 관해서는\0프로급이다.  '더 월드' 에도 고양이 귀가\0있으면 좋을텐데…\0" } };

ccEvMsgData pcMsg30_21[1] = { { 0, 0, "와, 동인지 하고 있구나\0동인지는 좋지~!\0같은 취미를 가진 친구가 생기니까!\0" } };

ccEvMsgData pcMsg30_02[1] = { { 0, 0, "아이템을 파워업 하는 샘이\0어딘가에 있데.\0…그렇구나\0" } };

ccEvMsgData pcMsg30_12[1] = { { 0, 0, "우째 고양이같은 ＰＣ가 있노!\0뭐꼬, 그렇게 할 수 있다면\\0나도 하고 싶은데~\0" } };

ccEvMsgData pcMsg30_22[2] = {
    { 0x1, 0, "오보로의 원고는 항상 위험한\0내용뿐이야. 뭐, 나도 다른\0사람 얘기 할 처지는 아니지만 ^^\0" },
    { 0, 0, "\0\0\0" },
};

ccEvMsgData pcMsg30_03[1] = { { 0, 0, "좋은 아이템은 아이템 신상의\0보물상자에 있대\\0…역시\0" } };

ccEvMsgData pcMsg30_13[1] = { { 0, 0, "난 고양이야!\0프로 고양이 조련사 무츠키야!!\0그쵸 베니씨?\0" } };

ccEvMsgData pcMsg30_23[2] = {
    { 0x1, 0, "남의 일에 신경쓰고 있을 때가\0아니었지! \0\0" },
    { 0, 0, "나도 원고 마감 못맞추겠다!!\0\0\0" },
};

ccEvMsgData pcMsg30_04[1] = { { 0, 0, "아직 공사중인 서버엔\0더 좋은 아이템이 있다는데\0…역시나\0" } };

ccEvMsgData pcMsg30_14[1] = { { 0, 0, "테리아와 앨리시아 둘다 무지 예뻐!\0둘 다 내 취향이야!\0\0" } };

ccEvMsgData pcMsg30_24[2] = {
    { 0x1, 0, "난 패러디 소설을 쓰고 있는데\0좋은 아이디어가 안떠올라!\0\0" },
    { 0, 0, "마감이 코앞인데…\0너 뭔가 좋은 아이디어 없냐?\0\0" },
};

ccEvMsgData pcMsg30_05[1] = { { 0, 0, "ＰＣ하고 거래하지 않으면 입수할 수\\0없는 아이템같은 것도 있대…\0역시\0" } };

ccEvMsgData pcMsg30_15[1] = { { 0, 0, "오보로츠키요 녀석 요새 수상해\0여자한테 빠진게 아닌가 싶은데\0\0" } };

ccEvMsgData pcMsg30_25[2] = {
    { 0x1, 0, "마감까지 얼마 남지도 않았는데\0그녀석 원고를 하나도 안보냈어!\0\0" },
    { 0, 0, "같이 패러디 소설을 쓸 때는 언제나 이랬으니\0그냥 기다려 봐야지\\0\0" },
};

ccEvMsgData pcMsg30_06[1] = { { 0, 0, "이벤트 입수장비로 밖에 못쓰는\0숨겨진 스킬이 있대\\0…역시\0" } };

ccEvMsgData pcMsg30_16[2] = {
    { 0x1, 0, "어째 최근에 나의 앨리시아님에게\0찍접대는 놈이 있는듯 하단말야…\0\0" },
    { 0, 0, "저 몸놀림…\0어딘가에서 본 기억이 있는데…\0\0" },
};

ccEvMsgData pcMsg30_26[2] = {
    { 0x1, 0, "안돼…이를 어쩌지…\0동인전 참가 접수 못했다…\0책이 완성되어도 어디에 팔아야할지…\0" },
    { 0, 0, "뭐, 괜찮아어\\0우선 토라의…(이하 검열삭제)\0\0" },
};

ccEvMsgData pcMsg30_07[1] = { { 0, 0, "'더 월드' 도 좋지만\0고양이 잡는 게임도 좋은데…\0\0" } };

ccEvMsgData pcMsg30_17[2] = {
    { 0x1, 0, "앨리시아님한테 찝적대던녀석 어디선가\0본적이 있다 했더니 오보로였어!. 스토킹\0하고 있을시간 있으면 원고나 써라!\0" },
    { 0, 0, "…테리아님에게 찝적대는 놈은\0없겠지. 잠깐 보러 갈까…\0아, 나는 스토킹 하는거 아냐!\0" },
};

ccEvMsgData pcMsg30_27[2] = {
    { 0x1, 0, "오보로의 원고 오질 않아서 그냥\0인쇄하러 보냈어.앨리시아님의\0꽁무니만 쫓으니깐 이렇게 되잖아…\0" },
    { 0, 0, "저런, 나도 원고 아직 안됐는데…\0근데, 이거 누구 책…?\0\0" },
};

ccEvMsgData* pcMsg30[45] = {
    pcMsg30_00, pcMsg30_10, pcMsg30_20, pcMsg30_01, pcMsg30_11, pcMsg30_21,
    pcMsg30_02, pcMsg30_12, pcMsg30_22, pcMsg30_03, pcMsg30_13, pcMsg30_23,
    pcMsg30_04, pcMsg30_14, pcMsg30_24, pcMsg30_05, pcMsg30_15, pcMsg30_25,
    pcMsg30_06, pcMsg30_16, pcMsg30_26, pcMsg30_07, pcMsg30_17, pcMsg30_27,
    pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01,
    pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01,
    pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01, pcMsg30_01,
    pcMsg30_01, pcMsg30_01, pcMsg30_01,
};

ccEvMsgData pcMsg31_00[1] = { { 0x100, 0, "목표!\0하루에 １０개 에리어 공략!\0\0" } };

ccEvMsgData pcMsg31_10[2] = {
    { 0x1, 0, "그럼, 저는 앨리시아양에게 바칠\0사랑의 글을 짓고 있는 중이어서\0이만 실례!\0" },
    { 0, 0, "…앗, 부디 앨리시아양에게는 저의\0이 비밀스런 마음을 비밀로…\0부끄럽소!\0" },
};

ccEvMsgData pcMsg31_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg31_01[1] = { { 0, 0, "좀 레벨이 높은\0지역에 갔다가 전멸당했소…\0아직도 멀었소이다\0" } };

ccEvMsgData pcMsg31_11[1] = { { 0, 0, "조금 고양이귀 도가 높은\0사이트에 가면 가슴이 설레이오만…\0아직도 그렇소\0" } };

ccEvMsgData pcMsg31_21[2] = {
    { 0x1, 0, "잡지에 원고를 싣기로 했는데\0좀 야한 문장인데….\0뭐 괜찮지않겠소\0" },
    { 0, 0, "이걸로 보내면 분명 무츠키님 화낼텐데\0…그렇다면 인술로 어떻게든\\0마일드한 내용으로 만들면되오\0" },
};

ccEvMsgData pcMsg31_02[1] = { { 0, 0, "오르카라는 유명한 ＰＣ 얘기를 들었소\0같이 모험해 보고 싶소이다\0\0" } };

ccEvMsgData pcMsg31_12[2] = {
    { 0x1, 0, "저 여기서만 하는 얘긴데 거리에서 가끔씩\0만나는 앨리시아양이나 스테아양을 보면\\0왠지 가슴이 두근거리는구려\0" },
    { 0, 0, "이거 혹시 사랑이라는거\0아니오?\0\0" },
};

ccEvMsgData pcMsg31_22[1] = { { 0, 0, "그 유명한 오르카님이 꼭 이원고를\0읽어 주었으면 하오…\0\0" } };

ccEvMsgData pcMsg31_03[1] = { { 0, 0, "서버가 다운된 탓에 도중까지의\0모험기록이 날아갔소…\0\0" } };

ccEvMsgData pcMsg31_13[2] = {
    { 0x1, 0, "음…인술로 앨리시아양과\\0스테아양에게 여러가지를……\0\0" },
    { 0, 0, "악!\0인술의 비밀을 들어서는 아니되지!!\0\0" },
};

ccEvMsgData pcMsg31_23[2] = {
    { 0x1, 0, "그, 그렇다!\0원고가 늦은 것은 서버가 다운된\0탓으로 돌려버리면 되겠구려!\0" },
    { 0, 0, "그것 외에는 무츠키님의 화를\0잠재울 방법이 없나보오\0\0" },
};

ccEvMsgData pcMsg31_04[1] = { { 0, 0, "Λ서버도 오픈 되었고\\0오늘은 신나게 모험을 할테다\0\0" } };

ccEvMsgData pcMsg31_14[1] = { { 0, 0, "앨리시아양…\0\0\0" } };

ccEvMsgData pcMsg31_24[2] = {
    { 0x1, 0, "무츠키님에게 부탁 받은 패러디 소설\0완전히 잊어버리고 있었다!\0\0" },
    { 0, 0, "뭐 항상 있는 일이니까!\0긍정적으로 생각 하면 되는거야!\0\0" },
};

ccEvMsgData pcMsg31_05[1] = { { 0, 0, "왠지 최근\0서버트러블이\0많구나…\0" } };

ccEvMsgData pcMsg31_15[2] = {
    { 0x1, 0, "그녀에게 데이트 신청할 용기가 없다\0그래서 그녀를 멀리서 바라보는 것으로\0만족하고 있다\0" },
    { 0, 0, "닌자의 힘을 사용하면 문제 없지만\0하지만… 날 좀 내버려 둬라\\0\0" },
};

ccEvMsgData pcMsg31_25[2] = {
    { 0x1, 0, "무츠키 님에게 부탁받은 패러디 소설\0완전히 마감 기간을 넘겨버렸다\0이거 좀 위험할지도\0" },
    { 0, 0, "어쨌든 뭔가 써봐야지\\0하지만 뭘 써야할지...\0\0" },
};

ccEvMsgData pcMsg31_06[1] = { { 0, 0, "해커들은 정말이지\\0골치가 아프다…\0\0" } };

ccEvMsgData pcMsg31_16[1] = { { 0, 0, "앨리시아양을 몰래 바라보는 것이\0요즘 일과다. 뭐, 인법 은신술을\0쓰고 있으니 들키지는 않지!\0" } };

ccEvMsgData pcMsg31_26[2] = {
    { 0x1, 0, "무츠키님이 동인지에 원고를\0써달라고 했는데, 뜻밖에\0위험한 내용이 되고 말았다…\0" },
    { 0, 0, "나와 앨리시아양의 로맨스인데\0…역시 내멋대로 다른사람의 플레이어를\0동인지에 내면 위험하겠지…\0" },
};

ccEvMsgData pcMsg31_07[1] = { { 0, 0, "자, 기분을 새롭게 하고\\0모험에 도전하자!\0\0" } };

ccEvMsgData pcMsg31_17[2] = {
    { 0x1, 0, "몸을 숨기는 기술로 앨리시아양을 몰래\0훔쳐보고 있었지만, 무츠키님에게 들켜\0결국 앨리시아양이 알게 되었다…\0" },
    { 0, 0, "그러나 그런 나를 앨리시아양은 웃으며\\0용서해주었지… ㅠㅠ\0앨리시아양은 나의 태양이다!\0" },
};

ccEvMsgData pcMsg31_27[1] = { { 0, 0, "음…\0우선 카레라도 먹고\\0원고는 나중에 생각하자…\0" } };

ccEvMsgData* pcMsg31[48] = {
    pcMsg31_00, pcMsg31_10, pcMsg31_20, pcMsg31_01, pcMsg31_11, pcMsg31_21,
    pcMsg31_02, pcMsg31_12, pcMsg31_22, pcMsg31_03, pcMsg31_13, pcMsg31_23,
    pcMsg31_04, pcMsg31_14, pcMsg31_24, pcMsg31_05, pcMsg31_15, pcMsg31_25,
    pcMsg31_06, pcMsg31_16, pcMsg31_26, pcMsg31_07, pcMsg31_17, pcMsg31_27,
    pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01,
    pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01,
    pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01,
    pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01, pcMsg31_01,
};

ccEvMsgData pcMsg32_00[1] = { { 0x100, 0, "안녕~!\0난, 쌍검사 스즈야!\0\0" } };

ccEvMsgData pcMsg32_10[1] = { { 0, 0, "…내가 누군지 탄로나지는 않았지?\0아…아무것도 아냐! (^^;) \0실수 하지 않게 입에 자물쇠 찰칵!\0" } };

ccEvMsgData pcMsg32_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg32_01[1] = { { 0, 0, "너도 이게임 시작한지 얼마안됐니?\0실은 나도 마찬가지야!\0\0" } };

ccEvMsgData pcMsg32_11[1] = { { 0, 0, "너 텔레비전 같은거 보는 편이니?\0여성그룹 핑쿨이라고 아니??\0그중 유라 너무 귀엽지!\0" } };

ccEvMsgData pcMsg32_21[1] = { { 0, 0, "어휴, 바빠서 별로 못하니깐\\0도무지 레벨이 오르질 않네!\0\0" } };

ccEvMsgData pcMsg32_02[1] = { { 0, 0, "오르카라는 ＰＣ 아니?\0굉장히 유명한 사람이야!\0\0" } };

ccEvMsgData pcMsg32_12[2] = {
    { 0x1, 0, "요전에 유라의 호주횡단\000１５０００ｋｍ 투어링 봤니?\0그거 힘들었을꺼야\0" },
    { 0, 0, "가 아니라\\0무지 힘들었을거야!\0\0" },
};

ccEvMsgData pcMsg32_22[2] = {
    { 0x1, 0, "가끔 다른 사람이 이 캐릭터를\0할 때도 있으니까~ 내가 일로 바쁠 때\0레벨 좀 올려주고 있거든\\0" },
    { 0, 0, "근데, 어떤 기분으로 하고 있을까? 매…\0…! 에, 아, 그러니까…\0매… 매형이 하고 있다고!\0" },
};

ccEvMsgData pcMsg32_03[1] = { { 0, 0, "얼마 전 서버다운 되었을때\0여러가지로 힘들었었어…\0\0" } };

ccEvMsgData pcMsg32_13[1] = { { 0, 0, "정말이지 이번 로케는 피곤했어~!\0앗?…아니~…로, 로케트!\0으응…굉장한 발사였지!\0" } };

ccEvMsgData pcMsg32_23[1] = { { 0, 0, "핑쿨. 트레이딩카드 나온거 아니?\0유라는 그 카드 사진이 맘에\0안 들었나봐…하아~…\0" } };

ccEvMsgData pcMsg32_04[1] = { { 0, 0, "Λ서버가 가까스로 오픈!\0별로 갈 일이 없는데도 왠지\\0가슴 설레는데!\0" } };

ccEvMsgData pcMsg32_14[2] = {
    { 0x1, 0, "너 혹시 피규어라는거 아니?\0인형의 일종인데, 디테일이\0상당하다구!\0" },
    { 0, 0, "특히 여자 피규어 디테일이 엄청나\0하지만, 난 그런걸 일종의 \0성희롱이라고 생각하거든\\0" },
};

ccEvMsgData pcMsg32_24[2] = {
    { 0x1, 0, "카르미나 가데리카는, 지금 TV에서\0방송중인 \"Heaven's Gate\" 의\0무대세트를 생각나게 해\0" },
    { 0, 0, "주인공들이 처음 등장하는 장소거든\\0응? 넌 본적 없구나?\0\0" },
};

ccEvMsgData pcMsg32_05[1] = { { 0, 0, "힘들게 레벨 올렸는데\0서버장애! 화난다!\0\0" } };

ccEvMsgData pcMsg32_15[2] = {
    { 0x1, 0, "일이 끝나서 잠시 플레이 하고 있어\\0\0\0" },
    { 0, 0, "언제 서버다운 될지 모르니까\\0자주 세이브 해둬야 겠어\\0\0" },
};

ccEvMsgData pcMsg32_25[2] = {
    { 0x1, 0, "연예인은 편지를 많이 받기는 하지만\0그 중에서 가끔은, 정말 기분 나쁜 것들도\0있곤 해.\0" },
    { 0, 0, "언젠가, 긴 머리카락이 들어있어서\0정말로 무서웠었어\\0\0" },
};

ccEvMsgData pcMsg32_06[1] = { { 0, 0, "해커들도\0장난하지말구 나랑같이\0모험하면 좋은데!\0" } };

ccEvMsgData pcMsg32_16[2] = {
    { 0x1, 0, "유라가 있는 핑쿨이라는\0아이돌그룹 알아?\0그 프로듀서인 수민이가 말야…\0" },
    { 0, 0, "…여기서만 하는 얘긴데…\0상당히 어린 여자애래…\0비밀이야! 입에 자물쇠 채워!\0" },
};

ccEvMsgData pcMsg32_26[2] = {
    { 0x1, 0, "싫다, 요즘 계속 레코딩만 하느라 \0…앗, 아 요즘에 말야!\0아…응… 친구들이랑 밴드 하거든\\0" },
    { 0, 0, "근데, 너 이번에 나올\0유라의 솔로 앨범 살거지?\0\0" },
};

ccEvMsgData pcMsg32_07[1] = { { 0, 0, "지금부터가 진짜야!\0진짜 확실하게 보여줄꺼야\0\0" } };

ccEvMsgData pcMsg32_17[2] = {
    { 0x1, 0, "핑쿨의 멤버가 늘었는데\0저건 어린애잖아~!\0유라가 훠얼씬 귀엽지!\0" },
    { 0, 0, "…응?\0\0\0" },
};

ccEvMsgData pcMsg32_27[2] = {
    { 0x1, 0, "실은말야~…지금까지 말 안했는데…\0…우리끼리 비밀이야?\0핑쿨이라고 있잖아?\0" },
    { 0, 0, "나말야…\0음…\0에잇, 역시 됐어.비~이~밀（^^ ）\0" },
};

ccEvMsgData* pcMsg32[48] = {
    pcMsg32_00, pcMsg32_10, pcMsg32_20, pcMsg32_01, pcMsg32_11, pcMsg32_21,
    pcMsg32_02, pcMsg32_12, pcMsg32_22, pcMsg32_03, pcMsg32_13, pcMsg32_23,
    pcMsg32_04, pcMsg32_14, pcMsg32_24, pcMsg32_05, pcMsg32_15, pcMsg32_25,
    pcMsg32_06, pcMsg32_16, pcMsg32_26, pcMsg32_07, pcMsg32_17, pcMsg32_27,
    pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01,
    pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01,
    pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01,
    pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01, pcMsg32_01,
};

ccEvMsgData pcMsg33_00[1] = { { 0x100, 0, "하!\0오늘의 순찰도 기분이 좋군!\0\0" } };

ccEvMsgData pcMsg33_10[1] = { { 0, 0, "핫!\0보고는 이상입니다!!\0\0" } };

ccEvMsgData pcMsg33_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg33_01[1] = { { 0, 0, "하!\0나는 이 게임의 질서를 지키기위해\0자발적으로 순찰을 실시하고 있지\\0" } };

ccEvMsgData pcMsg33_11[1] = { { 0, 0, "하!\0나도 홍의의 기사단처럼 다른\0플레이어에게 든든한 존재가 돼야지!\0" } };

ccEvMsgData pcMsg33_21[1] = { { 0, 0, "하!\0본관은 춤이 특기다! 무슨 댄스냐면…?\0그게…코자크…\0" } };

ccEvMsgData pcMsg33_02[1] = { { 0, 0, "하!\0나의 목표는\0오르카라는 ＰＣ다!\0" } };

ccEvMsgData pcMsg33_12[2] = {
    { 0x1, 0, "하!\0본관의 파출소에 좀 이상하고 고릴라같은\0녀석이 있는데, 그렇게 되고 싶지는 않아…\0" },
    { 0, 0, "그녀석도 오르카라는 ＰＣ를\0조금은 본받았으면 한다\0\0" },
};

ccEvMsgData pcMsg33_22[2] = {
    { 0x1, 0, "핫!\0뭐…\0뭐…\0" },
    { 0, 0, "뭐냐 이건~!!!!\0사온 햄버거에 돌이 들어있다니  -ㅁ-\0\0" },
};

ccEvMsgData pcMsg33_03[1] = { { 0, 0, "핫!\0서버가 다운되는 것 만은\0나의 순찰로도 어쩔수 없다…\0" } };

ccEvMsgData pcMsg33_13[1] = { { 0, 0, "핫!\0서버는 회의실에서 다운된게 아니다\0'더 월드' 에서 다운된 것이지!\0" } };

ccEvMsgData pcMsg33_23[2] = {
    { 0x1, 0, "핫!\0회선이 너무 빠른 녀석들은\0속도위반으로 체포한다!\0" },
    { 0, 0, "본관은…아직 전화선이다…\0\0\0" },
};

ccEvMsgData pcMsg33_04[1] = { { 0, 0, "핫!\0Λ서버가 오픈된 탓으로\0순찰범위가 넓어져버렸다\0" } };

ccEvMsgData pcMsg33_14[2] = {
    { 0x1, 0, "하! 카르미나 가데리카는 밤의 거리.\0좀 더 주의해야겠다!\0\0" },
    { 0, 0, "어린아이는 밤길엔 돌아다니지마라!\0어른들도 과음은 안됩니다!\0\0" },
};

ccEvMsgData pcMsg33_24[2] = {
    { 0x1, 0, "하! 본관은 성희롱의 피해가 없는지\\0특별 조사중에 있습니다!\0\0" },
    { 0, 0, "범인은 엉덩이에 관해서 떠들고\\0다닌다고합니다. 녀석을 발견하면,\0본관에게 즉시 연락해 주십시오!\0" },
};

ccEvMsgData pcMsg33_05[1] = { { 0, 0, "핫!\0이 부자연스런 서버 장애는\0무슨 사건의 전조인가?\0" } };

ccEvMsgData pcMsg33_15[2] = {
    { 0x1, 0, "하! 서버문제의 책임자를\0체포하고 싶습니다!\0\0" },
    { 0, 0, "３일간이나 조사를 했지만, 단서라고는\0찾을 수 없었습니다.\0유감이라고 생각합니다\0" },
};

ccEvMsgData pcMsg33_25[2] = {
    { 0x1, 0, "하! 성희롱 피해를 일으킨\0범인을 잡아, 계정을 삭제했습니다!\0\0" },
    { 0, 0, "성희롱은 심각한 범죄입니다\0당신도 주의해 주십시오\0\0" },
};

ccEvMsgData pcMsg33_06[1] = { { 0, 0, "핫!\0해커놈들이 얽매여있을줄야\0정말이지 용서할 수 없는 패거리들이다!\0" } };

ccEvMsgData pcMsg33_16[1] = { { 0, 0, "그 때는…앗!\0파출소에 근무했던 때가 떠올랐을 뿐이다\0결코 흉내가 아니다!\0" } };

ccEvMsgData pcMsg33_26[1] = { { 0, 0, "핫!\0야스씨도 골칫거리다…딸까지 있으면서\0룸사롱 마담한테 홀딱빠져서…\0" } };

ccEvMsgData pcMsg33_07[1] = { { 0, 0, "핫!이상하다!\0항상 같은 모양의 마을이\0어쩐지 다르게 보이는 느낌이 든다\0" } };

ccEvMsgData pcMsg33_17[2] = {
    { 0x1, 0, "핫! 어떠냐 이 기합!\0나는 가라테 유도, 쿵후, 무용, 서예…\0가지가지 다 합쳐서 ５６단의…\0" },
    { 0, 0, "파이터다!!\0\0\0" },
};

ccEvMsgData pcMsg33_27[2] = {
    { 0x1, 0, "핫!\0아무 사건도 일어나지 않으니\0한가하다…\0" },
    { 0, 0, "너, 뭔가 일좀 저질러 봐라\\0내가 체포할테니\0\0" },
};

ccEvMsgData* pcMsg33[48] = {
    pcMsg33_00, pcMsg33_10, pcMsg33_20, pcMsg33_01, pcMsg33_11, pcMsg33_21,
    pcMsg33_02, pcMsg33_12, pcMsg33_22, pcMsg33_03, pcMsg33_13, pcMsg33_23,
    pcMsg33_04, pcMsg33_14, pcMsg33_24, pcMsg33_05, pcMsg33_15, pcMsg33_25,
    pcMsg33_06, pcMsg33_16, pcMsg33_26, pcMsg33_07, pcMsg33_17, pcMsg33_27,
    pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01,
    pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01,
    pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01,
    pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01, pcMsg33_01,
};

ccEvMsgData pcMsg34_00[1] = { { 0x100, 0, "야!\0잘있었니 훗-?\0\0" } };

ccEvMsgData pcMsg34_10[2] = {
    { 0x1, 0, "어이, 이렇게 너하고만 얘기하고 있으면\\0나의 팬들이 질투할거야 훗－\0훗, 인기있는 사람은 괴롭다 훗…\0" },
    { 0, 0, "다음에 또 얘기해 줄께 훗－\0\0\0" },
};

ccEvMsgData pcMsg34_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg34_01[1] = { { 0, 0, "모르는게 있음\0나에게 물어봐 훗－\0\0" } };

ccEvMsgData pcMsg34_11[1] = { { 0, 0, "이래봐도 '더 월드' 내에선\0아이돌적인 존재다 훗－\0\0" } };

ccEvMsgData pcMsg34_21[1] = { { 0, 0, "이 훗－이라는 어미는 아류식 말투라고\\0일부에서 유행하고 있지 훗－!\0\0" } };

ccEvMsgData pcMsg34_02[1] = { { 0, 0, "오르카라는 ＰＣ 좀 유명하지!\0하지만, 나만큼은 아니지 훗－\0\0" } };

ccEvMsgData pcMsg34_12[1] = { { 0, 0, "발뭉크도 불쌍한녀석이지 훗－\0나에게 아이돌 자리를 뺐겨서\0바로 토라졌어 훗－\0" } };

ccEvMsgData pcMsg34_22[1] = { { 0, 0, "다른 아류어를 강의한다 훗－\0“퍼스트다 훗－!”\0안녕 대신에 사용해 훗－\0" } };

ccEvMsgData pcMsg34_03[1] = { { 0, 0, "넷 게임에서 서버장애는\0기본 옵션이지 훗\0신경안써, 신경안써!\0" } };

ccEvMsgData pcMsg34_13[1] = { { 0, 0, "얼마 전, “아류를 사랑하는 모임”이란\\0모임을 가졌다 훗－너무 인기가 좋아서\0힘들다니까 훗－!\0" } };

ccEvMsgData pcMsg34_23[1] = { { 0, 0, "아류식 말은 멈출줄 몰라 훗－!\0“맘모스야훗－”\0굉장히 기쁠때 쓰는 표현이지 훗－ (-_-)\0" } };

ccEvMsgData pcMsg34_04[1] = { { 0, 0, "Λ서버 오픈!\0오늘도 실컷 모험해서\0만족 훗－!\0" } };

ccEvMsgData pcMsg34_14[2] = {
    { 0x1, 0, "아류는 유명하지 훗- 팬들이 \0돈이나 아이템을 갖다 바치니까, \0가만히만 있어도 되고 훗-\0" },
    { 0, 0, "그런데 항상 떠들기만 하니까\\0레벨은 낮지 훗-\0\0" },
};

ccEvMsgData pcMsg34_24[2] = {
    { 0x1, 0, "팬들이 대화를 엳듣는 것 같다훗-\0\0\0" },
    { 0, 0, "험담이라도 하면, 현실세계에서\0무슨 짓 당할 지 모르니까 훗-\0입조심 하라구 훗-\0" },
};

ccEvMsgData pcMsg34_05[1] = { { 0, 0, "서버트러블이 많아서\0난처하다 훗－\0한동안 접속 하지 말까봐\0" } };

ccEvMsgData pcMsg34_15[1] = { { 0, 0, "Yo, there's too many server\0problems\0Think I'm gonna stay low..\0" } };

ccEvMsgData pcMsg34_25[1] = { { 0, 0, "Yo, there's too many server\0problems\0Think I'm gonna stay low..\0" } };

ccEvMsgData pcMsg34_06[1] = { { 0, 0, "나는 해커라는 자들을\0아주 싫어한다 훗－!\0\0" } };

ccEvMsgData pcMsg34_16[1] = { { 0, 0, "분명히 나의 인기를 노리고 해커가\0몹쓸일들을 하고 있어 훗－!\0…스타는 괴로워 훗－…\0" } };

ccEvMsgData pcMsg34_26[2] = {
    { 0x1, 0, "얼마 전 잡지사에서 칼럼을 써줬으면 하는\0의뢰가 있었어 훗－…\0인기가 너무 많은 것도 골칫거리야 훗－…\0" },
    { 0, 0, "하지만 인기있는것은 아류단이지\\0현실세계에서의 나는 보통사람 훗－…\0이따금 그렇게 생각하며 쓸쓸해지지 훗－…\0" },
};

ccEvMsgData pcMsg34_07[1] = { { 0, 0, "왠지 최근에\0더 월드에 오면\\0이상하게 마음이 설레어진다 훗－\0" } };

ccEvMsgData pcMsg34_17[2] = {
    { 0x1, 0, "얼마 전 카루미나 가데리카 광장에서\0아류의 리사이틀을 열었다 훗－!\0팬이 잔뜩 모였지 훗－!\0" },
    { 0, 0, "하지만 왠지 리사이틀이후로 팬들이\0모이질 않아 훗.무슨일 있었나\0훗－?\0" },
};

ccEvMsgData pcMsg34_27[2] = {
    { 0x1, 0, "얼마 전 깜빡 현실세계에서 어미에\0훗－을 붙이고 말았다 훗－…\0\0" },
    { 0, 0, "'실례합니다 훗－. 이거 주세요 훗－'\0'…네?'\0…이제 그 가게엔 못가 훗－ ㅠ_ㅠ\0" },
};

ccEvMsgData* pcMsg34[48] = {
    pcMsg34_00, pcMsg34_10, pcMsg34_20, pcMsg34_01, pcMsg34_11, pcMsg34_21,
    pcMsg34_02, pcMsg34_12, pcMsg34_22, pcMsg34_03, pcMsg34_13, pcMsg34_23,
    pcMsg34_04, pcMsg34_14, pcMsg34_24, pcMsg34_05, pcMsg34_15, pcMsg34_25,
    pcMsg34_06, pcMsg34_16, pcMsg34_26, pcMsg34_07, pcMsg34_17, pcMsg34_27,
    pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01,
    pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01,
    pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01,
    pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01, pcMsg34_01,
};

ccEvMsgData pcMsg35_00[1] = { { 0x100, 0, "봉쥬르!\0나는 알파 이치고로입니다!\0\0" } };

ccEvMsgData pcMsg35_10[2] = {
    { 0x1, 0, "앗~…\0잠간 그 한꾹어 잘 모르습니다…\0쪼금 한꾹어 공…부 해습니다…\0" },
    { 0, 0, "나중…에 타시 얘기해주세요\\0\0\0" },
};

ccEvMsgData pcMsg35_20[1] = { { 0x100, 0, "\0\0\0" } };

ccEvMsgData pcMsg35_01[1] = { { 0, 0, "노떠세요?\0저눈 아주 좋…습니다!\0\0" } };

ccEvMsgData pcMsg35_11[1] = { { 0, 0, "이탈리아에선 매일 스파게티죠\0페페론치노 나폴리탄!\0\0" } };

ccEvMsgData pcMsg35_21[2] = {
    { 0x1, 0, "저가 태어난 것은 피렌체, 자란곳은\0서울. 완벽한 서우…르 사람이죠!\0깍두기…도 먹어요?\0" },
    { 0, 0, "저…가 제일 좋아하는 것은\0김치 피자!\0\0" },
};

ccEvMsgData pcMsg35_02[1] = { { 0, 0, "ＯＨ! 브라보!\0당신 오르카…하고 같이\0있던 사람…죠?\0" } };

ccEvMsgData pcMsg35_12[1] = { { 0, 0, "오르카하고 당신…에게 나의\0스파게티 먹게하고… 싶은데!\0알파…엑기스 듬뿍넣어서!!\0" } };

ccEvMsgData pcMsg35_22[1] = { { 0, 0, "킴치 트세요-!\0조꼬! 얼씨댕-\0\0" } };

ccEvMsgData pcMsg35_03[1] = { { 0, 0, "서버가 다운…되다니 최악임니다\0오늘…은 인찍 나갈검니다\0\0" } };

ccEvMsgData pcMsg35_13[2] = {
    { 0x1, 0, "오오…브라보…\0조금 향수병이…\0괜찮아…요, 아무러치도 않아요.^^\0" },
    { 0, 0, "아버지하고 어머니…\0잘 계실까…\0\0" },
};

ccEvMsgData pcMsg35_23[1] = { { 0, 0, "저는 건강…해도 서버가 건강 안해요…\0내 떡 먹고 힘내라!\0헤이, 기달려! 특제 잼 발라서!…\0" } };

ccEvMsgData pcMsg35_04[1] = { { 0, 0, "브라보!\0Λ서버가 오픈되었어요!\0저… 의욕도 굽상승 중임다!\0" } };

ccEvMsgData pcMsg35_14[2] = {
    { 0x1, 0, "오 예! 내 람바다춤 어때요\\0아, 게임상이라 안보이죠?\0\0" },
    { 0, 0, "Λ서버때문에 신이나서 엉덩이가\0멈추징 않아요 아미고! 트레비앙!\0\0" },
};

ccEvMsgData pcMsg35_24[2] = {
    { 0x1, 0, "드디어 알았습니다! 팝은 두공기가 기본!\0아이스크림은 세 개가 기본!!\0맞죠?\0" },
    { 0, 0, "파스타에 산낙지를 얹으면 !\0베리 굿임니다!\0\0" },
};

ccEvMsgData pcMsg35_05[1] = { { 0, 0, "왠지 최군 부란합니다\0옛날의 발근 더 월드로\0돌아올 수 있응까요?\0" } };

ccEvMsgData pcMsg35_15[2] = {
    { 0x1, 0, "람바다를 추고 있는데 고자크경관이\0그만두래요. 슬픔니다\0\0" },
    { 0, 0, "게다가 그는, 저보고 비자는 인냐고\\0묻덨슴니다. 게임에도 비자가 필요함니까?\0\0" },
};

ccEvMsgData pcMsg35_25[2] = {
    { 0x1, 0, "이럴쑤가! 파스타에 산낙지를\0넣어버렸슴니다. 트레비앙! 아미고!\0\0" },
    { 0, 0, "문화의 융합! 당신도 해보세요\\0프렌드!\0\0" },
};

ccEvMsgData pcMsg35_06[1] = { { 0, 0, "왠지 최군 부란합니다\0옛날의 발근 더 월드로\0돌아올 수 있응까요?\0" } };

ccEvMsgData pcMsg35_16[2] = {
    { 0x1, 0, "ｍｅ, 속어표현 굉장해졌어요!\0대단해, 진짜루 들어봐 들어봐요!\0\0" },
    { 0, 0, "머냐, 부라보자식!\0왜 뭐…야!\0똘또리가튼 얼궁 해가지고!!\0" },
};

ccEvMsgData pcMsg35_26[2] = {
    { 0x1, 0, "한국 싸람 정말 산낙지 좋아해요!\0속땀도 있어요. ｍｅ알아요!\0산낙지를 먹어도 마음은 아구찜'\0" },
    { 0, 0, "산낙지와 아귀\0어느 걸 먹꼬 심습니까?!\0함국사람은 역시 생손이죠!\0" },
};

ccEvMsgData pcMsg35_07[1] = { { 0, 0, "당신에게 그라치에!\0모든 ＰＣ한테도 그라치에!\0\0" } };

ccEvMsgData pcMsg35_17[2] = {
    { 0x1, 0, "얼마 전, 카르미나 가데리카 광장에쏘\\0아류 라는 사람이 불렀던 노래잉데\0\0" },
    { 0, 0, "ｍｅ~귀가 찌저지는 줄 아랐어요!\0버그가 생긴게 그 노래타시\0아닝가요?!\0" },
};

ccEvMsgData pcMsg35_27[2] = {
    { 0x1, 0, "ｍｅ~의 조국, 이탈리아는 유쾌한 나라죠!\0토마토…를 돈지거나 토마토를 먹꺼나\0토마토와 춤추고나 하지요!\0" },
    { 0, 0, "와그라노!!\0…어떻슴까, 제 부산사투리?!\0\0" },
};

ccEvMsgData* pcMsg35[48] = {
    pcMsg35_00, pcMsg35_10, pcMsg35_20, pcMsg35_01, pcMsg35_11, pcMsg35_21,
    pcMsg35_02, pcMsg35_12, pcMsg35_22, pcMsg35_03, pcMsg35_13, pcMsg35_23,
    pcMsg35_04, pcMsg35_14, pcMsg35_24, pcMsg35_05, pcMsg35_15, pcMsg35_25,
    pcMsg35_06, pcMsg35_16, pcMsg35_26, pcMsg35_07, pcMsg35_17, pcMsg35_27,
    pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01,
    pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01,
    pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01,
    pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01, pcMsg35_01,
};

ccEvMsgData tpcMsg0_01[1] = { { 0x100, 0, "트레이드 하실래요?\0\0\0" } };

ccEvMsgData tpcMsg1_01[1] = { { 0x100, 0, "트레이드 하실래요?\0\0\0" } };

ccEvMsgData tpcMsg2_01[1] = { { 0x100, 0, "트레이드 하실래요?\0\0\0" } };

ccEvMsgData tpcMsg3_01[1] = { { 0x100, 0, "트레이드 하실래요?\0\0\0" } };

ccEvMsgData tpcMsg4_01[1] = { { 0x100, 0, "트레이드 하실래요?\0\0\0" } };

ccEvMsgData tpcMsg5_01[1] = { { 0x100, 0, "트레이드 하실래요?\0\0\0" } };

ccEvMsgData tpcMsg6_01[1] = { { 0x100, 0, "트레이드 하실래요?\0\0\0" } };

ccEvMsgData tpcMsg7_01[1] = { { 0x100, 0, "트레이드 하실래요?\0\0\0" } };

ccEvMsgData spcMsg1_01[2] = {
    { 0x100, 0, "너와 함께라면\\0심심하진 않을거야\0\0" },
    { 0, 0, "네 팔찌의 힘\\0오늘도 기대하고 있을께\0\0" },
};

ccEvMsgData spcMsg1_02[2] = {
    { 0x100, 0, "너하고 함께@면\\0심심하& 않겠지\\0\0" },
    { 0, 0, "너의 @찌의힘\\0기다&겠어\\0\0" },
};

ccEvMsgData* spcMsg1[15] = {
    spcMsg1_01, spcMsg1_02, spcMsg1_01, spcMsg1_01, spcMsg1_01, spcMsg1_01,
    spcMsg1_01, spcMsg1_01, spcMsg1_01, spcMsg1_01, spcMsg1_01, spcMsg1_01,
    spcMsg1_01, spcMsg1_01, spcMsg1_01,
};

ccEvMsgData spcMsg2_01[2] = {
    { 0x100, 0, "여어!\0게임에 익숙해졌나?\0\0" },
    { 0, 0, "전투중에는 내가 보호할테니\0안심하라고!\0\0" },
};

ccEvMsgData* spcMsg2[15] = {
    spcMsg2_01, spcMsg2_01, spcMsg2_01, spcMsg2_01, spcMsg2_01, spcMsg2_01,
    spcMsg2_01, spcMsg2_01, spcMsg2_01, spcMsg2_01, spcMsg2_01, spcMsg2_01,
    spcMsg2_01, spcMsg2_01, spcMsg2_01,
};

ccEvMsgData spcMsg3_01[2] = {
    { 0x100, 0, "뭐야, 불만있나?\0\0\0" },
    { 0, 0, "너무 혼자서 앞으로 나가지마라!\0넌 약하니깐…\0\0" },
};

ccEvMsgData* spcMsg3[15] = {
    spcMsg3_01, spcMsg3_01, spcMsg3_01, spcMsg3_01, spcMsg3_01, spcMsg3_01,
    spcMsg3_01, spcMsg3_01, spcMsg3_01, spcMsg3_01, spcMsg3_01, spcMsg3_01,
    spcMsg3_01, spcMsg3_01, spcMsg3_01,
};

ccEvMsgData spcMsg4_01[2] = {
    { 0x100, 0, "여어, 무슨 일인거냐?\0\0\0" },
    { 0, 0, "검을 가지고 있다면\\0내게 주지 않겠나?\0\0" },
};

ccEvMsgData* spcMsg4[15] = {
    spcMsg4_01, spcMsg4_01, spcMsg4_01, spcMsg4_01, spcMsg4_01, spcMsg4_01,
    spcMsg4_01, spcMsg4_01, spcMsg4_01, spcMsg4_01, spcMsg4_01, spcMsg4_01,
    spcMsg4_01, spcMsg4_01, spcMsg4_01,
};

ccEvMsgData spcMsg5_01[2] = {
    { 0x100, 0, "안녕!\0사인 해줄까?\0\0" },
    { 0, 0, "내가 멋있다고 해도\0그렇게 뚫어지게 보지는 마\0\0" },
};

ccEvMsgData* spcMsg5[15] = {
    spcMsg5_01, spcMsg5_01, spcMsg5_01, spcMsg5_01, spcMsg5_01, spcMsg5_01,
    spcMsg5_01, spcMsg5_01, spcMsg5_01, spcMsg5_01, spcMsg5_01, spcMsg5_01,
    spcMsg5_01, spcMsg5_01, spcMsg5_01,
};

ccEvMsgData spcMsg6_01[2] = {
    { 0x100, 0, "잘지내나?\0\0\0" },
    { 0, 0, "레벨이 낮은 적이라도\0방심은 금물이다\0\0" },
};

ccEvMsgData* spcMsg6[15] = {
    spcMsg6_01, spcMsg6_01, spcMsg6_01, spcMsg6_01, spcMsg6_01, spcMsg6_01,
    spcMsg6_01, spcMsg6_01, spcMsg6_01, spcMsg6_01, spcMsg6_01, spcMsg6_01,
    spcMsg6_01, spcMsg6_01, spcMsg6_01,
};

ccEvMsgData spcMsg7_01[2] = {
    { 0x100, 0, "………\0\0\0" },
    { 0, 0, "더…강해지고 싶다!\0\0\0" },
};

ccEvMsgData* spcMsg7[15] = {
    spcMsg7_01, spcMsg7_01, spcMsg7_01, spcMsg7_01, spcMsg7_01, spcMsg7_01,
    spcMsg7_01, spcMsg7_01, spcMsg7_01, spcMsg7_01, spcMsg7_01, spcMsg7_01,
    spcMsg7_01, spcMsg7_01, spcMsg7_01,
};

ccEvMsgData spcMsg8_01[2] = {
    { 0x100, 0, "오오! 멋진 눈을 가진 자여!\0내가 용기를 북돋아 주길 원하는가!?\0\0" },
    { 0, 0, "유니크한 아이템이 있다면 내게 주게!\0빠짐없이 나의 감사를 선물해주지!\0\0" },
};

ccEvMsgData* spcMsg8[16] = {
    spcMsg8_01, spcMsg8_01, spcMsg8_01, spcMsg8_01, spcMsg8_01, spcMsg8_01,
    spcMsg8_01, spcMsg8_01, spcMsg8_01, spcMsg8_01, spcMsg8_01, spcMsg8_01,
    spcMsg8_01, spcMsg8_01, spcMsg8_01, spcMsg8_01,
};

ccEvMsgData spcMsg9_01[2] = {
    { 0x100, 0, "자\0자네는 내가 무엇을 해주길\\0바라는가?\0" },
    { 0, 0, "만약 괜찮다면\\0트레이드라도 해 볼까?\0\0" },
};

ccEvMsgData* spcMsg9[16] = {
    spcMsg9_01, spcMsg9_01, spcMsg9_01, spcMsg9_01, spcMsg9_01, spcMsg9_01,
    spcMsg9_01, spcMsg9_01, spcMsg9_01, spcMsg9_01, spcMsg9_01, spcMsg9_01,
    spcMsg9_01, spcMsg9_01, spcMsg9_01, spcMsg9_01,
};

ccEvMsgData spcMsg10_01[2] = {
    { 0x100, 0, "응? 뭐?\0\0\0" },
    { 0, 0, "강아지풀…\0어디 없을까?\0\0" },
};

ccEvMsgData* spcMsg10[16] = {
    spcMsg10_01, spcMsg10_01, spcMsg10_01, spcMsg10_01, spcMsg10_01, spcMsg10_01,
    spcMsg10_01, spcMsg10_01, spcMsg10_01, spcMsg10_01, spcMsg10_01, spcMsg10_01,
    spcMsg10_01, spcMsg10_01, spcMsg10_01, spcMsg10_01,
};

ccEvMsgData spcMsg11_01[2] = {
    { 0x100, 0, "네!\0무슨일입니까?\0\0" },
    { 0, 0, "더욱더 강해질수 있다면\\0좋겠습니다!\0\0" },
};

ccEvMsgData* spcMsg11[16] = {
    spcMsg11_01, spcMsg11_01, spcMsg11_01, spcMsg11_01, spcMsg11_01, spcMsg11_01,
    spcMsg11_01, spcMsg11_01, spcMsg11_01, spcMsg11_01, spcMsg11_01, spcMsg11_01,
    spcMsg11_01, spcMsg11_01, spcMsg11_01, spcMsg11_01,
};

ccEvMsgData spcMsg12_01[2] = {
    { 0x100, 0, "응, 와그라노?\0\0\0" },
    { 0, 0, "모처럼\0뭔가 선물 받을께\0\0" },
};

ccEvMsgData* spcMsg12[16] = {
    spcMsg12_01, spcMsg12_01, spcMsg12_01, spcMsg12_01, spcMsg12_01, spcMsg12_01,
    spcMsg12_01, spcMsg12_01, spcMsg12_01, spcMsg12_01, spcMsg12_01, spcMsg12_01,
    spcMsg12_01, spcMsg12_01, spcMsg12_01, spcMsg12_01,
};

ccEvMsgData spcMsg13_01[2] = {
    { 0x100, 0, "뭐야?\0\0\0" },
    { 0, 0, "특별히 할말은 없다!\0\0\0" },
};

ccEvMsgData* spcMsg13[16] = {
    spcMsg13_01, spcMsg13_01, spcMsg13_01, spcMsg13_01, spcMsg13_01, spcMsg13_01,
    spcMsg13_01, spcMsg13_01, spcMsg13_01, spcMsg13_01, spcMsg13_01, spcMsg13_01,
    spcMsg13_01, spcMsg13_01, spcMsg13_01, spcMsg13_01,
};

ccEvMsgData spcMsg14_01[2] = {
    { 0x100, 0, "네,뭘 도와드릴까요?\0\0\0" },
    { 0, 0, "당신덕분에\0길을 잃지 않게 되었습니다\0\0" },
};

ccEvMsgData* spcMsg14[16] = {
    spcMsg14_01, spcMsg14_01, spcMsg14_01, spcMsg14_01, spcMsg14_01, spcMsg14_01,
    spcMsg14_01, spcMsg14_01, spcMsg14_01, spcMsg14_01, spcMsg14_01, spcMsg14_01,
    spcMsg14_01, spcMsg14_01, spcMsg14_01, spcMsg14_01,
};

ccEvMsgData spcMsg15_01[2] = {
    { 0x100, 0, "응?\0무슨 일이니?\0\0" },
    { 0, 0, "응? 트레이드 하고 싶다고?\0시시한거 꺼내면 용서 안 할꺼야!\0\0" },
};

ccEvMsgData* spcMsg15[16] = {
    spcMsg15_01, spcMsg15_01, spcMsg15_01, spcMsg15_01, spcMsg15_01, spcMsg15_01,
    spcMsg15_01, spcMsg15_01, spcMsg15_01, spcMsg15_01, spcMsg15_01, spcMsg15_01,
    spcMsg15_01, spcMsg15_01, spcMsg15_01, spcMsg15_01,
};

ccEvMsgData spcMsg16_01[2] = {
    { 0x100, 0, "에헤헤~\0어째 두근거리는걸 (^-^)\0\0" },
    { 0, 0, "뭐, 뭐?\0트레이드 하자구?\0\0" },
};

ccEvMsgData* spcMsg16[16] = {
    spcMsg16_01, spcMsg16_01, spcMsg16_01, spcMsg16_01, spcMsg16_01, spcMsg16_01,
    spcMsg16_01, spcMsg16_01, spcMsg16_01, spcMsg16_01, spcMsg16_01, spcMsg16_01,
    spcMsg16_01, spcMsg16_01, spcMsg16_01, spcMsg16_01,
};

ccEvMsgData spcMsg17_01[2] = {
    { 0x100, 0, "무슨 일이죠?\0\0\0" },
    { 0, 0, "후후후…\0가끔은 '보통 플레이'도\0나쁘지 않군요\\0" },
};

ccEvMsgData* spcMsg17[16] = {
    spcMsg17_01, spcMsg17_01, spcMsg17_01, spcMsg17_01, spcMsg17_01, spcMsg17_01,
    spcMsg17_01, spcMsg17_01, spcMsg17_01, spcMsg17_01, spcMsg17_01, spcMsg17_01,
    spcMsg17_01, spcMsg17_01, spcMsg17_01, spcMsg17_01,
};

ccEvMsgData spcMsg18_01[2] = {
    { 0x100, 0, "맘대로 해…\0\0\0" },
    { 0, 0, "…할 말은 없어\\0\0\0" },
};

ccEvMsgData* spcMsg18[16] = {
    spcMsg18_01, spcMsg18_01, spcMsg18_01, spcMsg18_01, spcMsg18_01, spcMsg18_01,
    spcMsg18_01, spcMsg18_01, spcMsg18_01, spcMsg18_01, spcMsg18_01, spcMsg18_01,
    spcMsg18_01, spcMsg18_01, spcMsg18_01, spcMsg18_01,
};

ccEvMsgData spcMsg19_01[2] = {
    { 0x100, 0, "뭐죠?\0\0\0" },
    { 0, 0, "당신이 바라는 방향에 길은 있습니다\0반드시\0\0" },
};

ccEvMsgData* spcMsg19[16] = {
    spcMsg19_01, spcMsg19_01, spcMsg19_01, spcMsg19_01, spcMsg19_01, spcMsg19_01,
    spcMsg19_01, spcMsg19_01, spcMsg19_01, spcMsg19_01, spcMsg19_01, spcMsg19_01,
    spcMsg19_01, spcMsg19_01, spcMsg19_01, spcMsg19_01,
};

ccEvMsgData spcMsg20_01[2] = {
    { 0x100, 0, "난, 죽인다고\\0\0\0" },
    { 0, 0, "던전에 가자~\0\0\0" },
};

ccEvMsgData* spcMsg20[16] = {
    spcMsg20_01, spcMsg20_01, spcMsg20_01, spcMsg20_01, spcMsg20_01, spcMsg20_01,
    spcMsg20_01, spcMsg20_01, spcMsg20_01, spcMsg20_01, spcMsg20_01, spcMsg20_01,
    spcMsg20_01, spcMsg20_01, spcMsg20_01, spcMsg20_01,
};

ccEvMsgData** spcMsgTbl[21] = {
    0, spcMsg1, spcMsg2, spcMsg3, spcMsg4, spcMsg5,
    spcMsg6, spcMsg7, spcMsg8, spcMsg9, spcMsg10, spcMsg11,
    spcMsg12, spcMsg13, spcMsg14, spcMsg15, spcMsg16, spcMsg17,
    spcMsg18, spcMsg19, spcMsg20,
};

ccEvMsgData spcMsgPartyIn10_1 = { 0x100, 0, "좋아, 가자\0\0\0" };

ccEvMsgData spcMsgPartyIn10_2 = { 0x100, 0, "OK!\0\0\0" };

ccEvMsgData spcMsgPartyIn10_3 = { 0x100, 0, "할수없지…\0가주지!\0\0" };

ccEvMsgData spcMsgPartyIn10_4 = { 0x100, 0, "오우, 너냐\0잠깐 기다려라\\0\0" };

ccEvMsgData spcMsgPartyIn10_5 = { 0x100, 0, "나하고 놀고 싶구나?\0좋지! 바로 간다\0\0" };

ccEvMsgData spcMsgPartyIn10_6 = { 0x100, 0, "내게 맡겨라!\0\0\0" };

ccEvMsgData spcMsgPartyIn10_7 = { 0x100, 0, "……바로 간다\0\0\0" };

ccEvMsgData spcMsgPartyIn10_8 = { 0x100, 0, "오오! 멋진 눈을 가진 자여!\0끝없는 모험으로 자! 가자!\0\0" };

ccEvMsgData spcMsgPartyIn10_9 = { 0x100, 0, "아, 자넨가\0지금 그쪽으로 갈테니\0잠시 기다려주게\0" };

ccEvMsgData spcMsgPartyIn10_10 = { 0x100, 0, "저기…잘 부탁해\0\0\0" };

ccEvMsgData spcMsgPartyIn10_11 = { 0x100, 0, "연락주셔서 감사합니다!\0오늘도 최선을 다하겠습니다!\0\0" };

ccEvMsgData spcMsgPartyIn10_12 = { 0x100, 0, "불러줘서 고맙데이~\0오늘도 열심히 벌어야지~!\0\0" };

ccEvMsgData spcMsgPartyIn10_13 = { 0x100, 0, "너였군!\0…곧 간다!\0\0" };

ccEvMsgData spcMsgPartyIn10_14 = { 0x100, 0, "오늘 하루 잘 부탁 드리겠습니다\0\0\0" };

ccEvMsgData spcMsgPartyIn10_15 = { 0x100, 0, "좋아, 지금 간다!\0\0\0" };

ccEvMsgData spcMsgPartyIn10_16 = { 0x100, 0, "좋아, 가자!\0\0\0" };

ccEvMsgData spcMsgPartyIn10_17 = { 0x100, 0, "우후후…\0잘 부탁해요\\0\0" };

ccEvMsgData spcMsgPartyIn10_18 = { 0x100, 0, "…늦잖아\0\0\0" };

ccEvMsgData spcMsgPartyIn10_19 = { 0x100, 0, "…그러십니까\\0…제가 도와드릴 일이 있으신지요?\0\0" };

ccEvMsgData spcMsgPartyIn10_20 = { 0x100, 0, "그럼, 잘 부탁해요\\0\0\0" };

ccEvMsgData* spcMsgPartyIn10[21] = {
    0, &spcMsgPartyIn10_1, &spcMsgPartyIn10_2, &spcMsgPartyIn10_3, &spcMsgPartyIn10_4, &spcMsgPartyIn10_5,
    &spcMsgPartyIn10_6, &spcMsgPartyIn10_7, &spcMsgPartyIn10_8, &spcMsgPartyIn10_9, &spcMsgPartyIn10_10, &spcMsgPartyIn10_11,
    &spcMsgPartyIn10_12, &spcMsgPartyIn10_13, &spcMsgPartyIn10_14, &spcMsgPartyIn10_15, &spcMsgPartyIn10_16, &spcMsgPartyIn10_17,
    &spcMsgPartyIn10_18, &spcMsgPartyIn10_19, &spcMsgPartyIn10_20,
};

ccEvMsgData spcMsgPartyIn11_1 = { 0x100, 0, "자 @자\0\0\0" };

ccEvMsgData* spcMsgPartyIn11[21] = {
    0, &spcMsgPartyIn11_1, &spcMsgPartyIn10_2, &spcMsgPartyIn10_3, &spcMsgPartyIn10_4, &spcMsgPartyIn10_5,
    &spcMsgPartyIn10_6, &spcMsgPartyIn10_7, &spcMsgPartyIn10_8, &spcMsgPartyIn10_9, &spcMsgPartyIn10_10, &spcMsgPartyIn10_11,
    &spcMsgPartyIn10_12, &spcMsgPartyIn10_13, &spcMsgPartyIn10_14, &spcMsgPartyIn10_15, &spcMsgPartyIn10_16, &spcMsgPartyIn10_17,
    &spcMsgPartyIn10_18, &spcMsgPartyIn10_19, &spcMsgPartyIn10_20,
};

ccEvMsgData spcMsgPartyIn20_1 = { 0x100, 0, "에?\0마음이 바뀐거야?\0\0" };

ccEvMsgData spcMsgPartyIn20_2 = { 0x100, 0, "그래 그래\0내가 없으면 마음이 안놓이지?\0\0" };

ccEvMsgData spcMsgPartyIn20_3 = { 0x100, 0, "야야! 변덕 부리지마!\0정말이지 어쩔수 없구만\0\0" };

ccEvMsgData spcMsgPartyIn20_4 = { 0x100, 0, "무슨 일인가?\0역시 내가 필요한가?\0\0" };

ccEvMsgData spcMsgPartyIn20_5 = { 0x100, 0, "헤이헤이!\0언제까지고 함께할겁니다\0\0" };

ccEvMsgData spcMsgPartyIn20_6 = { 0x100, 0, "마음이 바뀐건가?\0뭐, 난 상관없지만…\0\0" };

ccEvMsgData spcMsgPartyIn20_7 = { 0x100, 0, "…또?\0\0\0" };

ccEvMsgData spcMsgPartyIn20_8 = { 0x100, 0, "역시 내가 필요한가!?\0아무렴, 아무렴!\0\0" };

ccEvMsgData spcMsgPartyIn20_9 = { 0x100, 0, "예정변경인가?\0계획은 명확하게\0\0" };

ccEvMsgData spcMsgPartyIn20_10 = { 0x100, 0, "아…또 가는 거니?\0나야 괜찮지만…\0\0" };

ccEvMsgData spcMsgPartyIn20_11 = { 0x100, 0, "네! 알겠습니다\0최선을 다하겠습니다!\0\0" };

ccEvMsgData spcMsgPartyIn20_12 = { 0x100, 0, "응, 또 하는기고?\0뭐, 괜찮지만은\0\0" };

ccEvMsgData spcMsgPartyIn20_13 = { 0x100, 0, "또 가는건가\0…알았다\0\0" };

ccEvMsgData spcMsgPartyIn20_14 = { 0x100, 0, "네, 다시 한 번이시군요\\0기꺼이 함께 하겠습니다\0\0" };

ccEvMsgData spcMsgPartyIn20_15 = { 0x100, 0, "왜에?\0내가 없으면 마음이 안놓이지?\0\0" };

ccEvMsgData spcMsgPartyIn20_16 = { 0x100, 0, "응? 또 모험하는 거야?\0잘됐다아. 아직 뭔가 좀 부족했었거든\\0\0" };

ccEvMsgData spcMsgPartyIn20_17 = { 0x100, 0, "어머?\0아직 나에게 무슨 볼일이 있나요?\0\0" };

ccEvMsgData spcMsgPartyIn20_18 = { 0x100, 0, "귀찮아 이젠!\0\0\0" };

ccEvMsgData spcMsgPartyIn20_19 = { 0x100, 0, "가겠습니다\0조금은 레벨업도 했고\\0\0" };

ccEvMsgData spcMsgPartyIn20_20 = { 0x100, 0, "어라~다시 만나는군요\\0\0\0" };

ccEvMsgData* spcMsgPartyIn20[21] = {
    0, &spcMsgPartyIn20_1, &spcMsgPartyIn20_2, &spcMsgPartyIn20_3, &spcMsgPartyIn20_4, &spcMsgPartyIn20_5,
    &spcMsgPartyIn20_6, &spcMsgPartyIn20_7, &spcMsgPartyIn20_8, &spcMsgPartyIn20_9, &spcMsgPartyIn20_10, &spcMsgPartyIn20_11,
    &spcMsgPartyIn20_12, &spcMsgPartyIn20_13, &spcMsgPartyIn20_14, &spcMsgPartyIn20_15, &spcMsgPartyIn20_16, &spcMsgPartyIn20_17,
    &spcMsgPartyIn20_18, &spcMsgPartyIn20_19, &spcMsgPartyIn20_20,
};

ccEvMsgData spcMsgPartyIn21_1 = { 0x100, 0, "에?\0마음2 바뀐5야?\0000" };

ccEvMsgData* spcMsgPartyIn21[21] = {
    0, &spcMsgPartyIn21_1, &spcMsgPartyIn20_2, &spcMsgPartyIn20_3, &spcMsgPartyIn20_4, &spcMsgPartyIn20_5,
    &spcMsgPartyIn20_6, &spcMsgPartyIn20_7, &spcMsgPartyIn20_8, &spcMsgPartyIn20_9, &spcMsgPartyIn20_10, &spcMsgPartyIn20_11,
    &spcMsgPartyIn20_12, &spcMsgPartyIn20_13, &spcMsgPartyIn20_14, &spcMsgPartyIn20_15, &spcMsgPartyIn20_16, &spcMsgPartyIn20_17,
    &spcMsgPartyIn20_18, &spcMsgPartyIn20_19, &spcMsgPartyIn20_20,
};

ccEvMsgData spcMsgPartyOut10_1 = { 0x100, 0, "오늘 즐거웠어\\0또 만나자…마음이 내키면말야\0\0" };

ccEvMsgData spcMsgPartyOut10_2 = { 0x100, 0, "안녕!\0늦잠 자서 지각하지마!\0\0" };

ccEvMsgData spcMsgPartyOut10_3 = { 0x100, 0, "안녕!\0마음이 내키면 또 게임해 줄께\0\0" };

ccEvMsgData spcMsgPartyOut10_4 = { 0x100, 0, "신세를 졌다\0또 보자!\0\0" };

ccEvMsgData spcMsgPartyOut10_5 = { 0x100, 0, "안녕!\0또 모험하자\0\0" };

ccEvMsgData spcMsgPartyOut10_6 = { 0x100, 0, "내 힘이 필요할 때는 또 불러라!\0안녕!\0\0" };

ccEvMsgData spcMsgPartyOut10_7 = { 0x100, 0, "…잘있게\0\0\0" };

ccEvMsgData spcMsgPartyOut10_8 = { 0x100, 0, "멋진 모험이었다\0안녕이다, 멋진 눈을 가진 자여!\0\0" };

ccEvMsgData spcMsgPartyOut10_9 = { 0x100, 0, "상당히 보람 있는 모험이었다\0또 불러 줘\\0\0" };

ccEvMsgData spcMsgPartyOut10_10 = { 0x100, 0, "오늘은 고마웠어\\0그럼, 바이바이…\0\0" };

ccEvMsgData spcMsgPartyOut10_11 = { 0x100, 0, "정말 고맙습니다!\0다음에도 잘 부탁드립니다!\0\0" };

ccEvMsgData spcMsgPartyOut10_12 = { 0x100, 0, "음~돈이 벌리질 않았군…\0다음엔 열심히 벌어야지!\0\0" };

ccEvMsgData spcMsgPartyOut10_13 = { 0x100, 0, "흠, 알았다\0안녕이다!\0\0" };

ccEvMsgData spcMsgPartyOut10_14 = { 0x100, 0, "정말로 신세 졌습니다\0안녕히 가세요\\0\0" };

ccEvMsgData spcMsgPartyOut10_15 = { 0x100, 0, "그럼, 이만\0다음에 모험할 때는 바로 불러줘!\0\0" };

ccEvMsgData spcMsgPartyOut10_16 = { 0x100, 0, "바이바이 (^^)/~\0오늘 즐거웠어\\0\0" };

ccEvMsgData spcMsgPartyOut10_17 = { 0x100, 0, "그럼, 또 봐요\\0\0\0" };

ccEvMsgData spcMsgPartyOut10_18 = { 0x100, 0, "이제 가도 돼?\0\0\0" };

ccEvMsgData spcMsgPartyOut10_19 = { 0x100, 0, "…안녕히 주무세요\\0\0\0" };

ccEvMsgData spcMsgPartyOut10_20 = { 0x100, 0, "다음에 연락 기다려!\0그럼,바이바이\0\0" };

ccEvMsgData* spcMsgPartyOut10[21] = {
    0, &spcMsgPartyOut10_1, &spcMsgPartyOut10_2, &spcMsgPartyOut10_3, &spcMsgPartyOut10_4, &spcMsgPartyOut10_5,
    &spcMsgPartyOut10_6, &spcMsgPartyOut10_7, &spcMsgPartyOut10_8, &spcMsgPartyOut10_9, &spcMsgPartyOut10_10, &spcMsgPartyOut10_11,
    &spcMsgPartyOut10_12, &spcMsgPartyOut10_13, &spcMsgPartyOut10_14, &spcMsgPartyOut10_15, &spcMsgPartyOut10_16, &spcMsgPartyOut10_17,
    &spcMsgPartyOut10_18, &spcMsgPartyOut10_19, &spcMsgPartyOut10_20,
};

ccEvMsgData spcMsgPartyOut11_1 = { 0x100, 0, "오늘 즐거웠어\\0또 보자…마음2 내$면\\0\0" };

ccEvMsgData* spcMsgPartyOut11[21] = {
    0, &spcMsgPartyOut11_1, &spcMsgPartyOut10_2, &spcMsgPartyOut10_3, &spcMsgPartyOut10_4, &spcMsgPartyOut10_5,
    &spcMsgPartyOut10_6, &spcMsgPartyOut10_7, &spcMsgPartyOut10_8, &spcMsgPartyOut10_9, &spcMsgPartyOut10_10, &spcMsgPartyOut10_11,
    &spcMsgPartyOut10_12, &spcMsgPartyOut10_13, &spcMsgPartyOut10_14, &spcMsgPartyOut10_15, &spcMsgPartyOut10_16, &spcMsgPartyOut10_17,
    &spcMsgPartyOut10_18, &spcMsgPartyOut10_19, &spcMsgPartyOut10_20,
};

ccEvMsgData spcMsgPresent10_1[5] = {
    { 0x100, 0, "흠\032馨\005??\0그런데 이거 어디에 쓰지?\0\0" },
    { 0x100, 0, "땡큐!\0잘 받을께\0\0" },
    { 0x100, 0, "땡큐~!\0넌 정말\0씀씀이가 좋구나\0" },
    { 0x100, 0, "넌 마치\0내가 갖고 싶었던 걸\0알고 있었던 것 같구나?\0" },
    { 0x100, 0, "고마워…\0왠지 쑥스러운데\0솔직하게 고맙다는 말을 하니\0" },
};

ccEvMsgData spcMsgPresent10_2[5] = {
    { 0x100, 0, "아아…\0기왕 주는거니 받아 둘까\\0\0" },
    { 0x100, 0, "땡큐\0잘 받을께!\0\0" },
    { 0x100, 0, "오, 꽤 씀씀이가 좋은데?\0이거, 꽤 좋은 아이템이잖아\0고마워!\0" },
    { 0x100, 0, "오옷! 럭키!\0마침 갖고 싶었는데\0\0" },
    { 0x100, 0, "정말 받아도 되나?\0멋진걸! 고마워\\0\0" },
};

ccEvMsgData spcMsgPresent10_3[5] = {
    { 0x100, 0, "치,이런거\0사람들에게 억지로 떠맡기고!\0\0" },
    { 0x100, 0, "아아,주는거라면\\0써 주지\\ 0\0" },
    { 0x100, 0, "참…\0씀씀이가 좋은 녀석이군, 네놈은\0\0" },
    { 0x100, 0, "바, 바보자식!\0이렇게 비싼걸 선물로 받아도\0인사따윈 못해\0" },
    { 0x100, 0, "제기랄, 이런거 받으면\\0말할수밖에 없잖아…\0…고, 고마워\\0" },
};

ccEvMsgData spcMsgPresent10_4[5] = {
    { 0x100, 0, "일단은 받아두지만…\0쓰레기 아이템이군\0\0" },
    { 0x100, 0, "오, 미안하군!\0\0\0" },
    { 0x100, 0, "미안하군\0고맙게 잘 쓰도록 하지\\0\0" },
    { 0x100, 0, "오오, 이 녀석은 쓸만하군\0고맙다!\0\0" },
    { 0x100, 0, "이럴 때는 감사의 표현을\0좀 더 알아 두었다면 한다네…\0고맙네\0" },
};

ccEvMsgData spcMsgPresent10_5[5] = {
    { 0x100, 0, "야!\0이런거 어디다 쓰냐\0\0" },
    { 0x100, 0, "ＯＫ!\0받아두지\\0\0" },
    { 0x100, 0, "어, 고마워\\0꽤 쓸만한데,이거\0\0" },
    { 0x100, 0, "굉장해!\0꽤 비싼 아이템이지?\0땡큐!\0" },
    { 0x100, 0, "와오~! 굉장해!\0이거 갖고싶었어!\0사례는… 출세하면 갚을께!\0" },
};

ccEvMsgData spcMsgPresent10_6[5] = {
    { 0x100, 0, "…알겠어\\0받아두지\\0\0" },
    { 0x100, 0, "흠, 고맙다\0\0\0" },
    { 0x100, 0, "고맙다\0받아두지\\0\0" },
    { 0x100, 0, "귀중한 아이템을 미안하군\0소중히 잘 쓰지!\0\0" },
    { 0x100, 0, "이런 고가품을!\0…알았다, 감사히 잘쓰마\0너와의 우정의 증표로서!\0" },
};

ccEvMsgData spcMsgPresent10_7[5] = {
    { 0x100, 0, "……휴\0\0\0" },
    { 0x100, 0, "…고맙다\0\0\0" },
    { 0x100, 0, "…대단히 고맙다\0\0\0" },
    { 0x100, 0, "…대단히 고마워\\0굉장히 기뻐\0\0" },
    { 0x100, 0, "고맙다…\0오늘 일은 평생 못잊을거야!\0\0" },
};

ccEvMsgData spcMsgPresent10_8[5] = {
    { 0x100, 0, "…이 아이템도 언젠가는\0도움이 될 날이\0오겠지\\0" },
    { 0x100, 0, "오오, 미안하군!\0멋진 눈을 가진 자여!\0\0" },
    { 0x100, 0, "고맙다!\0멋진 눈을 가진 자여!\0너의 친절이 마음속에 젖어드는군!\0" },
    { 0x100, 0, "오옷, 훌륭하다!\0고맙네!\0나의 베스트 프렌드여!!\0" },
    { 0x100, 0, "오오! 이렇게 딜리셔스 한 것을!!\0역시 너는 나의\0궁극의 친구다아아~!!\0" },
};

ccEvMsgData spcMsgPresent10_9[5] = {
    { 0x100, 0, "알았네\0…일단 받아 두지\\0\0" },
    { 0x100, 0, "고맙네\0분명히 쓸모가 있을걸세\0\0" },
    { 0x100, 0, "꽤 좋은 물건이군\0유효하게 잘 활용하겠네\0\0" },
    { 0x100, 0, "꽤 좋은 물건이군!\0이것을 무료로 주는 자네의 씀씀이에\0감탄할 뿐이네!\0" },
    { 0x100, 0, "이것은…훌륭한 물건이군!!\0고맙네!\0반드시 답례하겠네\0" },
};

ccEvMsgData spcMsgPresent10_10[5] = {
    { 0x100, 0, "아…응…\0고마워…\0\0" },
    { 0x100, 0, "아! 받아도 돼?\0…고마워\\0\0" },
    { 0x100, 0, "이렇게 좋은걸\0공짜로 받아도 되는걸까?\0…고마워\\0" },
    { 0x100, 0, "굉장해!\0이런 고가품을…\0정말 고마워\\0" },
    { 0x100, 0, "고마워…굉장히 기쁘네\0나…다른사람한테 선물 받은 적\\0거의 없었기 때문에…\0" },
};

ccEvMsgData spcMsgPresent10_11[5] = {
    { 0x100, 0, "아, 감사합니다\0\0\0" },
    { 0x100, 0, "감사합니다!\0앞으로도 열심히 하겠습니다!\0\0" },
    { 0x100, 0, "감격했습니다!\0감사합니다!\0\0" },
    { 0x100, 0, "이렇게 고가품을…\0받아도 되나요?\0정말 감사합니다!\0" },
    { 0x100, 0, "이…이렇게 귀중한 걸!!\0감사합니다!\0평생 소중히 간직하겠습니다!!\0" },
};

ccEvMsgData spcMsgPresent10_12[5] = {
    { 0x100, 0, "응~?\0주는거라면 받을께\0\0" },
    { 0x100, 0, "어,땡큐\0받아둬야지\\0\0" },
    { 0x100, 0, "음, 굿 타이밍!\0이런 아이템이\0마침 갖고 싶었었단말야\0" },
    { 0x100, 0, "미안하구나\0이렇게 좋은 아이템을\0정말 받아도 돼?\0" },
    { 0x100, 0, "야호!\0대단히 고가인 아이템이잖아!?\0정말 고마와\0" },
};

ccEvMsgData spcMsgPresent10_13[5] = {
    { 0x100, 0, "음, 받아두지!\0\0\0" },
    { 0x100, 0, "알았다!\0잘 쓰겠다!\0\0" },
    { 0x100, 0, "좋은 아이템이군\0이거라면 쓸 만 하겠다!\0\0" },
    { 0x100, 0, "비싼 아이템이군\0감사한다\0\0" },
    { 0x100, 0, "음, 훌륭한 아이템이군!\0이것과 함께 너의 마음도\0확실하게 받아두겠다!\0" },
};

ccEvMsgData spcMsgPresent10_14[5] = {
    { 0x100, 0, "대단히 감사합니다\0\0\0" },
    { 0x100, 0, "감사합니다\0소중히 보관해 두겠습니다\0\0" },
    { 0x100, 0, "대단히 감사합니다\0아주 기쁨니다!\0\0" },
    { 0x100, 0, "멋진 선물\0감사합니다\0소중히 하겠습니다!\0" },
    { 0x100, 0, "멋진 선물\0정말로 감사합니다\0료코는 행복합니다!\0" },
};

ccEvMsgData spcMsgPresent10_15[5] = {
    { 0x100, 0, "응?\0뭐야, 이 아이템?\0\0" },
    { 0x100, 0, "응, 받아둘께!\0고마워\\0\0" },
    { 0x100, 0, "상당히 눈치가 빠르잖아\0이거, 마침 갖고 싶었던 거거든\\0\0" },
    { 0x100, 0, "헤에, 씀씀이가 좋구나\0정말로 내가 가진다?\0\0" },
    { 0x100, 0, "이거 진짜 받아도 돼?\0저, 저기…아…\0…고마워\\0" },
};

ccEvMsgData spcMsgPresent10_16[5] = {
    { 0x100, 0, "웅 -ㅁ-;\0잘 모르겠지만\0어쨌든 받아둘께~\0" },
    { 0x100, 0, "땡큐!\0잘 받을께 (^-^)\0\0" },
    { 0x100, 0, "와하, 고마워!\0헤헤헤 벌었다 (*^_^*)\0\0" },
    { 0x100, 0, "굉장해 (0_0)\0이거 갖고 싶었었어~\0정말 고마워~!\0" },
    { 0x100, 0, "진짜루~!　이거 주는거야!?\0신난다~(^o^)\0또 컬렉션이 늘었네\0" },
};

ccEvMsgData spcMsgPresent10_17[5] = {
    { 0x100, 0, "사람들에게 주는 선물은\0좀더 마음이 담긴게 좋아요\\0\0" },
    { 0x100, 0, "후후…\0귀여운 선물이군요\\0\0" },
    { 0x100, 0, "고마워요\\0잘 받을께요\\0\0" },
    { 0x100, 0, "어머나?\0꽤나 값비싼 아이템이군요\\0고마워요\\0" },
    { 0x100, 0, "이런 값비싼 물건을 여성에게 주다니\0뭔가 돌아올 것을 기대하고 있는 건가요?\0후후…기분 나쁘지는 않군요\\0" },
};

ccEvMsgData spcMsgPresent10_18[5] = {
    { 0x100, 0, "필요없어\\0\0\0" },
    { 0x100, 0, "…뭐 아무래도 좋은데…\0\0\0" },
    { 0x100, 0, "엇? 그래?\0\0\0" },
    { 0x100, 0, "…내가 써도 돼?\0\0\0" },
    { 0x100, 0, "저기말야…\0나 너에게 감사해\0\0" },
};

ccEvMsgData spcMsgPresent10_19[5] = {
    { 0x100, 0, "신경 쓰지 마십시요\\0\0\0" },
    { 0x100, 0, "……당신에게 맡기겠습니다\0\0\0" },
    { 0x100, 0, "감사합니다\0\0\0" },
    { 0x100, 0, "제 고동이 들리십니까??\0\0\0" },
    { 0x100, 0, "죄송합니다, 말로 표현하면\\0눈물이 날것 같아서…\0\0" },
};

ccEvMsgData spcMsgPresent10_20[5] = {
    { 0x100, 0, "짠돌이\0\0\0" },
    { 0x100, 0, "오잉?\0\0\0" },
    { 0x100, 0, "대단하다, 대단해\0\0\0" },
    { 0x100, 0, "싫어하지 않아\0그런거\0\0" },
    { 0x100, 0, "…정말 취미가 특이하구만\0\0\0" },
};

ccEvMsgData* spcMsgPresent10[21] = {
    0, spcMsgPresent10_1, spcMsgPresent10_2, spcMsgPresent10_3, spcMsgPresent10_4, spcMsgPresent10_5,
    spcMsgPresent10_6, spcMsgPresent10_7, spcMsgPresent10_8, spcMsgPresent10_9, spcMsgPresent10_10, spcMsgPresent10_11,
    spcMsgPresent10_12, spcMsgPresent10_13, spcMsgPresent10_14, spcMsgPresent10_15, spcMsgPresent10_16, spcMsgPresent10_17,
    spcMsgPresent10_18, spcMsgPresent10_19, spcMsgPresent10_20,
};

ccEvMsgData spcMsgPresent11_1[5] = {
    { 0x100, 0, "흠\032馨\005??\0그런데 @거 어디에 $지?\0\0" },
    { 0x100, 0, "3큐!\0잘 받을&\0\0" },
    { 0x100, 0, "땡큐~!\0넌 $말\0씀씀2가 좋*나\0" },
    { 0x100, 0, "넌 마치\0내@ 갖고 싶었던 $\0알5 있었$ 것 같구@?\0" },
    { 0x100, 0, "고마워\032馨\005??\0왠지 쑥*&운데\0솔$하게 고맙다는 &을 하니\0" },
};

ccEvMsgData* spcMsgPresent11[21] = {
    0, spcMsgPresent11_1, spcMsgPresent10_2, spcMsgPresent10_3, spcMsgPresent10_4, spcMsgPresent10_5,
    spcMsgPresent10_6, spcMsgPresent10_7, spcMsgPresent10_8, spcMsgPresent10_9, spcMsgPresent10_10, spcMsgPresent10_11,
    spcMsgPresent10_12, spcMsgPresent10_13, spcMsgPresent10_14, spcMsgPresent10_15, spcMsgPresent10_16, spcMsgPresent10_17,
    spcMsgPresent10_18, spcMsgPresent10_19, spcMsgPresent10_20,
};

ccEvMsgData inuMsg0[8] = {
    { 0x100, 0, "나는 야생 쁘티쿠소 죠니라고 한다\0\0\0" },
    { 0x1, 0, "난 멈추면 죽어\\0\0\0" },
    { 0, 0, "나한테 말걸지 마!\0\0\0" },
    { 0x1, 0, "너 같은 녀석은 처음 본다\0\0\0" },
    { 0, 0, "너…뭐하는 녀석이야?\0\0\0" },
    { 0x1, 0, "록커 쿠소라고 들어본 적 없나?\0\0\0" },
    { 0x1, 0, "녀석은 우리 부족 중에서도 가장 빨랐지\\0\0\0" },
    { 0, 0, "녀석을 만날 일이 있으면\\0내 안부 좀 전해줘\\0\0" },
};

ccEvMsgData inuMsg1[7] = {
    { 0x100, 0, "나는 야생 쁘티쿠소 살마타\0라고하우\\0\0" },
    { 0x1, 0, "후미진 목장에서 키운\\0\0\0" },
    { 0, 0, "내 자식들이라우\\0소중히 잘 키워 달라우\\0\0" },
    { 0x1, 0, "이 동네는 공기가 정말 맛있지우\\0\0\0" },
    { 0, 0, "안 그런가우\\0\0\0" },
    { 0x1, 0, "아이언 쿠소라고 모르는 것 같군우\\0\0\0" },
    { 0, 0, "아니, 몰랐으면 됐구우\\0잊어 주라우\\0\0" },
};

ccEvMsgData inuMsg2[7] = {
    { 0x100, 0, "난 야생 쁘티쿠소 롯텔이야\0\0\0" },
    { 0x1, 0, "이 곳을 어슬렁거리며\\0돌아다니는걸 좋아해\0\0" },
    { 0, 0, "그러니까 그냥 혼자있게 해줘\\0\0\0" },
    { 0x1, 0, "왜그런지 여기 오는 인간들은\0침착성이 없다니까\\0\0" },
    { 0, 0, "좀 더 천천히 걸으면 좋잖아\0안 그래?\0\0" },
    { 0x1, 0, "쿠소 더 본 이라고 들은 적\\0없어?\0\0" },
    { 0, 0, "그래. 그러면 됐구\0\0\0" },
};

ccEvMsgData inuMsg3[7] = {
    { 0x100, 0, "난 야생 쁘티쿠소 수지야\0\0\0" },
    { 0x1, 0, "난 이 동네를 아주 좋아하거든\\0왜냐구?\0\0" },
    { 0, 0, "우후후\0그건 내 마음이지\\0\0" },
    { 0x1, 0, "어머, 뭐야\0뭘 그렇게 빤히 쳐다보고 있어\\0\0" },
    { 0, 0, "아무리 그렇게 빤히 쳐다봐도\0난 트레이드 따윈 할 수 없어\\0\0" },
    { 0x1, 0, "쿠소 더 아쿠아 라고 알아?\0\0\0" },
    { 0, 0, "앗? 모르니?\0그럼, 됐어!\0\0" },
};

ccEvMsgData chibiMsg[35] = {
    { 0x100, 0, "아빠!! 배고파 쁘히!\0\0\0" },
    { 0, 0, "아무거라도 좋으니까 먹고 \0싶어요 쁘히!\0\0" },
    { 0, 0, "배고파요 쁘히!\0뭐 좀 먹게 해 줘요 쁘히!\0\0" },
    { 0x1, 0, "상쾌한 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "뜨겁고 사각진 얼굴 근처에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "살아있는 매콤한 걸\0먹고 싶어요 쁘히!\0\0" },
    { 0, 0, "옛날옛날 이상한 무기 근처에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "물이 가득찬 걸 먹고싶어요 쁘히!!\0\0\0" },
    { 0, 0, "예전에 바다였던 갈비뼈 근처에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "동그랗고 단 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "조개 근처에서 잘 자라요 쁘히\\0\0\0" },
    { 0x1, 0, "차갑고 매운 것을 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "커다란 불상 근처에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "차갑고 단 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "춥디 추운 기둥 근처에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "하얗고 매운 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "미로에서 벗어난 벽 근처에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "따끈따끈한 단 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "커다란 고치 근처에서 \0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "나를 커지게 하는 것을 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "버섯들의 그늘 아래에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "시끄러운 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "고깔탑 근처에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "사각사각 단 것이\0먹고 싶어요 쁘히!\0\0" },
    { 0, 0, "초록 숲의 안쪽에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "쓴 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "어둡디 어두운 미궁 속에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "신 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "고귀하고 고귀한 긴 복도 안에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "짠 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "깊고 깊은 동굴 속에서\0잘 자라요\\0\0" },
    { 0x1, 0, "피 맛 나는 것이 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "무섭디 무서운 괴물의 뱃속에서\0잘 자라요 쁘히\\0\0" },
    { 0x1, 0, "비싼 걸 먹고 싶어요 쁘히!\0\0\0" },
    { 0, 0, "중요한 이야기를 하는 장소에서\0조금씩만 자라요 쁘히\\0\0" },
};

ccEvMsgData chibiMsgB[35] = {
    { 0x100, 0, "아버지!! 배고파 쁘히!\0\0\0" },
    { 0, 0, "아무거라도 좋으니까 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "배고파 쁘히!\0뭔가 먹게 해줘 쁘히! \0\0" },
    { 0x1, 0, "헤비쿠소민트가 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "뜨겁고 사각진 얼굴 근처에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "어니언 나이츠가 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "옛날옛날 이상한 무기 근처에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "사보헤비텐이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "예전에 바다였던 갈비뼈 근처에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "모우다 메론이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "조개 근처에서 잘 자라 쁘히\\0\0\0" },
    { 0x1, 0, "동충하초가 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "커다란 불상 근처에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "화이트 체리가 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "춥디 추운 기둥 근처에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "가브가브가 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "미로에서 벗어난 벽 근처에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "라·펌프킨이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "커다란 고치 근처에서 \0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "매직 버섯이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "버섯들의 그늘 아래에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "만드라고라가 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "고깔탑 근처에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "내플애플이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "초록 숲의 안쪽에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "미완의 알이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "어둡디 어두운 미궁 속에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "곰고양이 알이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "고귀하고 고귀한 긴 복도 안에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "아직못본 알이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "깊고 깊은 동굴 속에서\0잘 자라\\0\0" },
    { 0x1, 0, "피로물든 알이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "무섭디 무서운 괴물의 뱃속에서\0잘 자라 쁘히\\0\0" },
    { 0x1, 0, "황금 알이 먹고 싶어 쁘히!\0\0\0" },
    { 0, 0, "중요한 이야기를 하는 장소에서\0조금씩만 자라 쁘히\\0\0" },
};

ccEvMsgData pgEvoMsg[2] = {
    { 0x100, 0, "……!?\0상태가 이상합니다!\0\0" },
    { 0x100, 0, "몸 전체에서 뭔가가 일어나고 있습니다\0드디어 어른(성수)이 되었습니다.\0\0" },
};

ccEvMsgData kusoKizokuMsg[16] = {
    { 0x100, 0, "오, 앙드레?\0나에게 무슨 볼일이지?\0\0" },
    { 0x1, 0, "오, 앙드레! 고마워 아모레!\0덕분에 난 이렇게 훌륭한\0신사로 변했어\\0" },
    { 0x1, 0, "지금까지의 나에 대한 너의 사랑과\\0우정에 감사의 마음을 담아 이걸\0받아주었으면 해! ＯＫ아모레!\0" },
    { 0x1, 0, "그걸 필드에서 불어 나를\0불러주렴…아모레!!\0\0" },
    { 0, 0, "지금까지 신세진거 갚게 해주렴\0아모레!\0\0" },
    { 0x1, 0, "모처럼 신사가 될 수 있었지만…아모레\0이 도시엔 두 명의 쿠소 귀족은 필요없어…\0\0" },
    { 0, 0, "아듀! 고마워, 아모레!\0\0\0" },
    { 0x1, 0, "오, 앙드레\0내 보물하고 트레이드 안할래?\0\0" },
    { 0, 0, "나를 사랑하고 있다면 당연히 괜찮은\0물건을 꺼내 주겠지?\0\0" },
    { 0, 0, "아모레! 아모레!!\0아하하!!\0\0" },
    { 0x1, 0, "…미안\0\0\0" },
    { 0, 0, "…페르젠을 생각하고 있었어…\0…그건 그렇고. 당신 누구야?\0\0" },
    { 0x1, 0, "마리 앙뜨와네뜨에 비하면 너 따윈\0벌레보다 못하지. 넌 죽어서도 마리님에게\0최선을 다하는거야!\0" },
    { 0, 0, "나도 그렇지만! 아하하하하!!\0\0\0" },
    { 0x1, 0, "오, 앙드레! 고마워 아모레!\0덕분에 난 이렇게 훌륭한\0신사로 변했어!\0" },
    { 0, 0, "지금까지 신세진거 갚아줄께\0아모레!\0\0" },
};

ccEvMsgData kusoIronMsg[13] = {
    { 0x100, 0, "나의 주인이여! 무슨 용무인가 철컹!\0\0\0" },
    { 0x1, 0, "나의 주인이여! 감사한다 철컹!\0덕분에 성인이 되었다 철컹!\0\0" },
    { 0x1, 0, "지금까지의 애정에대한 감사를\0담아서 이것을 선물하지 철컹!\0\0" },
    { 0x1, 0, "그것을 필드에서 불어 나를\0부르도록 해 철컹!\0\0" },
    { 0, 0, "지금까지의 은혜를 갚아주지 철컹!\0\0\0" },
    { 0x1, 0, "모처럼 성인이 되었지만\0이 도시에 ２마리의 쿠소 아이언은\0필요없지 철컹!\0" },
    { 0, 0, "안녕! 감사한다 철컹!\0\0\0" },
    { 0, 0, "나의 주인이여…\0좀 쓸쓸했었다 철컹!\0트레이드 어떤가 철컹?\0" },
    { 0, 0, "언젠가 다시…\0대초원을 주인님과 함께\0달리고 싶다 철컹!\0" },
    { 0, 0, "나의 주인이여…\0내 등은 딱정벌레가 아니다 철컹!\0\0" },
    { 0, 0, "나의 주인이여…\0나의 이 딱딱한 등껍질은\0선조대대로 물려받은 것이지! 철컹\0" },
    { 0x1, 0, "나의 주인이여! 감사한다 철컹!\0덕분에 성인이 되었다 철컹!\0\0" },
    { 0, 0, "지금까지의 은혜를 갚아주지 철컹!\0\0\0" },
};

ccEvMsgData poisonGusoMsg[15] = {
    { 0x100, 0, "주인님?\0무슨일이죠 개굴!\0\0" },
    { 0x1, 0, "오오! 주인님! 고마워요 개굴!\0덕분에 어른이 되었어요 개굴!\0\0" },
    { 0x1, 0, "지금까지 키워준 답례로\0이걸 줄께요 개굴!\0\0" },
    { 0x1, 0, "그걸 필드에서 불어서 나를\0불러주세요 개굴!\0\0" },
    { 0, 0, "지금까지 신세진 것 갚을께요 개굴!\0\0\0" },
    { 0, 0, "모처럼 어른이 될 수 있었지만…\0이 도시엔 ２마리의 포이즌 쿠소\0는 필요없죠 개굴\0" },
    { 0, 0, "안녕 개굴! 고마워요 개굴!\0\0\0" },
    { 0, 0, "주인님?\0오늘따라 더욱 빨개보여요 개굴!\0트레이드라도 할까요 개굴?\0" },
    { 0x1, 0, "나는 외톨이 개굴…\0아무도 나하고 사이좋게\0지내주질 않아요 개굴\0" },
    { 0, 0, "내가 다른 애들하고 좀 다른가 개굴?\0\0\0" },
    { 0x1, 0, "이래뵈도 난 여러가지 것들이\0보여요 개굴!\0\0" },
    { 0, 0, "주인님도 계속 보고 있지요 개굴!\0\0\0" },
    { 0, 0, "좀더 나에게 말을 걸어주었으면\\0좋겠어요 개굴……주인님\0나 싫어하는 건 아니죠 개굴?\0" },
    { 0x1, 0, "오오! 주인님! 고마워요 개굴!\0덕분에 어른이 되었어요 개굴!\0\0" },
    { 0, 0, "지금까지 신세진 것 갚을께요 개굴!\0\0\0" },
};

ccEvMsgData kusoBoneMsg[17] = {
    { 0x100, 0, "마스터? 무슨 일이지 호네?\0\0\0" },
    { 0x1, 0, "마스터! 고마워 호네!\0덕분에 어른이 될 수 있었지 호네!\0\0" },
    { 0x1, 0, "지금까지 본을 길러준 보답으로\0이걸 주지 호네!\0\0" },
    { 0x1, 0, "그걸 필드에서 불어서 본을\0불러줘 호네!\0\0" },
    { 0, 0, "지금까지 신세진 것 갚을거야 호네!\0\0\0" },
    { 0x1, 0, "모처럼 어른이 될 수 있었지만\0이 도시에 ２마리 쿠소 더 본은\0필요없지!!\0" },
    { 0, 0, "안녕 호네! \0고마워 호네! \0\0" },
    { 0, 0, "본의 진하고 부드러운 아이템과\\0마스터의 진하고 맛있는 아이템\0을 트레이드하자 호네!\0" },
    { 0, 0, "본의 텅빈 몸에는 꿈이\0가득 차 있지 호네!\0\0" },
    { 0, 0, "비록 뼈만 남았을지라도 신념을 관철한다\0호네 호네!\0\0" },
    { 0, 0, "본은 아주 중심이 있는 녀석이야 호네!\0\0\0" },
    { 0, 0, "마스터! 고마워 호네!\0덕분에 어른이 될 수 있었어! 호네\0\0" },
    { 0, 0, "지금까지 신세진 것 갚을거야 호네!\0\0\0" },
    { 0, 0, "어느 것을 거래 할까?\0\0\0" },
    { 0, 0, "그걸로 괜찮겠어?\0ＯＫ!\0\0" },
    { 0, 0, "아직도 거래하니?\0\0\0" },
    { 0, 0, "다음에 또 하자!!\0\0\0" },
};

ccEvMsgData suneGusoMsg[18] = {
    { 0x100, 0, "대장? 무슨 일이야 꿈틀!\0\0\0" },
    { 0x1, 0, "대장! 고마워 꿈틀!\0덕분에 어른이 됐어 꿈틀!\0\0" },
    { 0x1, 0, "지금까지 나를 길러준 보답으로\0이걸 줄께 꿈틀!\0\0" },
    { 0, 0, "그걸 필드에서 써서 나를\0불러주기를 바래 꿈틀!\0\0" },
    { 0, 0, "난 대장을 위해 좋은 일을 할거야 꿈틀!\0\0\0" },
    { 0x1, 0, "모처럼 어른이 될 수 있었지만\0이 도시에 2마리의 스네 쿠소는\0필요없지!! 꿈틀\0" },
    { 0, 0, "잘있어 꿈틀!\0고마워 꿈틀!\0\0" },
    { 0, 0, "나와 대장의 멋진 물건들을\0트레이딩 하는거야 꿈틀!\0\0" },
    { 0, 0, "나는…\0새끼악마 꿈틀!\0\0" },
    { 0, 0, "어디 가 꿈틀?\0데리고 가줘 꿈틀!\0\0" },
    { 0x1, 0, "꿈틀꿈틀꿈틀꿈틀…\0\0\0" },
    { 0, 0, "시끄러워 꿈틀?\0난 이런 말투 밖에 못해 꿈틀!\0\0" },
    { 0x1, 0, "대장! 고마워 꿈틀!\0덕분에 어른이 됐어 꿈틀!\0\0" },
    { 0, 0, "난 대장을 위해 좋은 일을 할거야 꿈틀!\0\0\0" },
    { 0, 0, "어느 것을 거래 할래?\0\0\0" },
    { 0, 0, "그걸로 됐나?\0ＯＫ!\0\0" },
    { 0, 0, "계속 거래할래?\0\0\0" },
    { 0, 0, "또 다음에 하자!!\0\0\0" },
};

ccEvMsgData kusoAquaMsg[19] = {
    { 0, 0, "붉은 왕?　무슨 일이야,보글!\0\0\0" },
    { 0x1, 0, "붉은 왕! 고마워, 보글!\0덕분에 어른이 될 수 있었어, 보글!\0\0" },
    { 0x1, 0, "지금까지 보글이를 키워준 보답으로\0이걸 줄께,보글!\0\0" },
    { 0x1, 0, "그걸 필드에서 불고 보글이를\0불러주었으면 좋겠어,보글!\0\0" },
    { 0, 0, "지금까지 신세진 것 갚을께 보글!\0\0\0" },
    { 0x1, 0, "모처럼 어른이 될수있었지만…보글\0이 도시에 2마리의 쿠소 더 아쿠아는\0필요없지.보글!!\0" },
    { 0, 0, "잘가보글!　고마워보글!\0\0\0" },
    { 0, 0, "붉은 왕의 아이템과 보글이의\0고요한 침묵의 파도에 떠다닌\0아이템을 거래한다.보글!\0" },
    { 0, 0, "보글이의 마음은 이 몸처럼\0투명하지보글…\0\0" },
    { 0, 0, "보글이의 인생은 거품처럼\0덧없이 살지 않고 대담하\0게 살아간다보글!\0" },
    { 0x1, 0, "보글이는 밀면 당기고, 당기면 미는\0…\0\0" },
    { 0x1, 0, "…따위는 안한다\0\0\0" },
    { 0, 0, "할 땐 하는 타입이다보글!\0\0\0" },
    { 0x1, 0, "붉은 왕! 고마와요보글!\0덕분에 어른이 될 수 있었다보글!\0\0" },
    { 0, 0, "지금까지 신세진 것 갚을께보글!\0\0\0" },
    { 0, 0, "어떤걸 트레이드 할래보글?\0\0\0" },
    { 0, 0, "이걸로 됐니보글? ＯＫ보글!\0\0\0" },
    { 0, 0, "계속 트레이드 할래보글?\0\0\0" },
    { 0, 0, "다음에 또 하자보글!!\0\0\0" },
};

ccEvMsgData kusoMilkMsg[17] = {
    { 0x100, 0, "달링,무슨 일로★?\0\0\0" },
    { 0x1, 0, "달링!　고마워★!\0덕분에 어른이 될 수 있었어 음메★!\0\0" },
    { 0x1, 0, "달링의 사랑에 나도 보답해야지 음메★!\0이것 받아줘 ★!\0\0" },
    { 0x1, 0, "그걸 필드에서 불고 나를\0불러주었음 해서 음메★!\0\0" },
    { 0, 0, "충분히 지금까지 신세진거 갚을께★!\0\0\0" },
    { 0x1, 0, "모처럼 어른이 될 수 있었는데…★\0이 도시에 2마리의 밀키 쿠소는\0필요없으니. 고마워★!\0" },
    { 0, 0, "그래도\0안녕이라고 말해야겠다★\0\0" },
    { 0, 0, "어허★\0달링,나하고 트레이드 할래★?\0\0" },
    { 0, 0, "달링!　좋아해음메!!\0우후훗…★\0\0" },
    { 0, 0, "달링,바람피면 밀키 슈퍼\0울트라 그레이트 델리케트 폭탄\0먹인다★!\0" },
    { 0, 0, "어디 좀 데리고 가 줘! 달링★\0달링하고 있으면 어디라도 좋아음메★\0\0" },
    { 0x1, 0, "달링! 고마워★!\0덕분에 어른이 될 수 있었어음메★!\0\0" },
    { 0, 0, "충분히 지금까지 신세진 것 갚을께★!\0\0\0" },
    { 0, 0, "어느 걸 트레이드 하면 될까★?\0\0\0" },
    { 0, 0, "그걸로 됐어★?\0오케이★!\0\0" },
    { 0, 0, "계속 거래할래★?\0\0\0" },
    { 0, 0, "다음에 또 하자★!!\0\0\0" },
};

ccEvMsgData kusoRockerMsg[17] = {
    { 0, 0, "베이비? 무슨 일이지!\0\0\0" },
    { 0x1, 0, "땡큐!　베이비!\0덕분에 어른이 될 수 있었어!\0베이비!\0" },
    { 0x1, 0, "슬램에서 자란 이런 나한테도…\0자기는…정말 친절했어!\0이거 받아 줘 베이비!\0\0" },
    { 0x1, 0, "그걸 필드에서 불어서 나를\0언제든 불러 줘 베이비!\0\0" },
    { 0, 0, "토요일 밤은 발동 걸리기\\0시작하면 멈출 수 없지!\0\0" },
    { 0x1, 0, "모처럼 어른이 되었는데…베이비\\0이 도시에２마리의 쿠소 록커는\0필요없지 베이비!!\0" },
    { 0, 0, "굿바이 베이비! 오! 마이 허니!\0\0\0" },
    { 0, 0, "당신이 가지고 있는 뜨거운 것과\\0내 불타는 쿠소소울…\0거래할까 베이비?\0" },
    { 0, 0, "뜨거워 베이비…\0\0\0" },
    { 0, 0, "불 타오른다 베이비…\0\0\0" },
    { 0, 0, "탄다,베이비…\0\0\0" },
    { 0x1, 0, "땡큐!　베이비!\0덕분에 어른이 될 수 있었어!\0베이비!\0" },
    { 0, 0, "토요일 밤은 발동 걸리기\\0시작하면 멈출 수 없지!\0\0" },
    { 0, 0, "어느 것을 거래 할까 베이비?\0\0\0" },
    { 0, 0, "그걸로 괜찮아 베이비?\0ＯＫ베이비!\0\0" },
    { 0, 0, "계속 거래할건가 베이비?\0\0\0" },
    { 0, 0, "다음에 다시한다 베이비!!\0\0\0" },
};

ccEvMsgData kusoWoodMsg[22] = {
    { 0x100, 0, "크흐흐?　무슨 일이냐!\0\0\0" },
    { 0x1, 0, "크흐흐!　고맙네!\0덕분에 다시 살아난 기분이야!\0\0" },
    { 0x1, 0, "이제까지 사랑해 준데 대한 보답\\0으로 감사를 담아\0이거 받아 주지 않겠나…\0" },
    { 0x1, 0, "그것을 필드에서 불고 나를\0부르면 돼…\0\0" },
    { 0, 0, "왜…\0이런 나지만 자네에게\0신세진거 갚게 해주게…\0" },
    { 0x1, 0, "모처럼이나…\0이 도시에 ２마리의 쿠소 더 우드는\0필요없겠지…크흐흐!!\0" },
    { 0, 0, "잘있게나!　고맙게생각한다…!\0\0\0" },
    { 0, 0, "이런 나지만 상당히 희귀한\0아이템을 갖고있지…\0어떠냐. 하나 거래하는게?\0" },
    { 0x1, 0, "알고 있어…\0\0\0" },
    { 0, 0, "자네가 얼만큼 모험해왔는지…\0…난 알지\\0\0" },
    { 0x1, 0, "자네는…\0\0\0" },
    { 0x1, 0, "내 아들하고 꼭 닮았군!\0\0\0" },
    { 0x1, 0, "크흐흐흐…\0\0\0" },
    { 0, 0, "미안…거짓말야…\0\0\0" },
    { 0x1, 0, "크흐흐…난 자네가\0만든거나 다름없는거잖아…\0\0" },
    { 0, 0, "그런 내가 어째서 자네의 부탁을\0거절할 수 있나\0\0" },
    { 0x1, 0, "크흐흐!　고맙네!\0덕분에 다시 살아난 기분이네!\0\0" },
    { 0, 0, "왜…\0이런 나지만 자네에게\0신세진거 갚게 해주게…\0" },
    { 0, 0, "그런데…어느 것을 거래 할건가?\0\0\0" },
    { 0, 0, "그걸로 괜찮나?\0됐네!\0\0" },
    { 0, 0, "계속 거래할 건가?\0\0\0" },
    { 0, 0, "다음에 또 봄세!!\0\0\0" },
};

ccEvMsgData kiteSelfTalk[2] = {
    { 0x100, "#0", "（여긴 볼일이 없군…）\0\0\0" },
    { 0x100, "#0", "（왠지 불길한 예감이 든는 지금\0그만두자…）\0\0" },
};

ccEvMsgData pcMsg40_00[1] = { { 0x100, 0, "응?\0아저씨한테 뭐 볼일이라도?\0\0" } };

ccEvMsgData pcMsg40_10[1] = { { 0, 0, "…어,미안.아저씨의 장난말야（웃음）\0적당히 한 귀로 흘려버려\0그럼,다음에\0" } };

ccEvMsgData pcMsg40_20[1] = { { 0, 0, "\0\0\0" } };

ccEvMsgData pcMsg40_06[2] = {
    { 0x1, 0, "이 세계도 ＰＫ 를 할 수 없게 되고\\0부터 상당히 평화로워졌군…\0\0" },
    { 0, 0, "옛날엔 ＰＫ가 가능했었는데…특히\\0홍의 기사단이 해산하고 나서\0난장판이 된 모양은 무서웠었지\\0" },
};

ccEvMsgData pcMsg40_16[2] = {
    { 0x1, 0, "문제가 생겼다면 도와줄께\0…글쎄,문제가 생긴 건\0아저씨쪽인거 같은데…\0" },
    { 0, 0, "미안, 현실세계 얘기（웃음）\0마감일도 다가오고 어떻게됬었나…\0\0" },
};

ccEvMsgData pcMsg40_26[2] = {
    { 0x1, 0, "츠카사 녀석 지금쯤 뭐하고 있나…\0\0\0" },
    { 0, 0, "아아…내가 아는 사람 중에\0옛날에 그런 녀석이 있는데 말야…\0여러가지로 대단했었지…\0" },
};

ccEvMsgData pcMsg40_07[2] = {
    { 0x1, 0, "어이\0모처럼 거래하고 가지 않을래?\0\0" },
    { 0, 0, "이래봐도 베테랑 플레이어니말야\0꽤 좋은 것들을 갖춰 놓고 있지\\0\0" },
};

ccEvMsgData pcMsg40_17[2] = {
    { 0x1, 0, "이 세계에서 난 약한 도시인이 아냐\0검사로서 사고 있어…\0\0" },
    { 0, 0, "뭐,현실도피라고  하면 그럴지도\0모르지（웃음）.하지만 난 그래서\0이 세계가 꽤 맘에 들어0" },
};

ccEvMsgData pcMsg40_27[2] = {
    { 0x1, 0, "이따금 그때 일이 생각날때가 있어…\0지금 생각하면  뭔가 큰 파도같은 것이\0우릴 삼켰을지도 모르지…\0" },
    { 0, 0, "…아, 싫다\0아저씨의 혼잣말이야\0신경쓰지마（웃음）\0" },
};

ccEvMsgData* pcMsgExt40[48] = {
    pcMsg40_00, pcMsg40_10, pcMsg40_20, pcMsg40_00, pcMsg40_10, pcMsg40_20,
    pcMsg40_00, pcMsg40_10, pcMsg40_20, pcMsg40_00, pcMsg40_10, pcMsg40_20,
    pcMsg40_00, pcMsg40_10, pcMsg40_20, pcMsg40_00, pcMsg40_10, pcMsg40_20,
    pcMsg40_06, pcMsg40_16, pcMsg40_26, pcMsg40_07, pcMsg40_17, pcMsg40_27,
    pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00,
    pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00,
    pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00,
    pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00, pcMsg40_00,
};

ccEvMsgData pcMsg41_00[1] = { { 0x100, 0, "안녕!\0미미루입니닷\\0\0" } };

ccEvMsgData pcMsg41_10[2] = {
    { 0x1, 0, "…앗,미안\0메일이 왔네.다음에 보자!\0\0" },
    { 0, 0, "…뭐라구~?\0또 만날장소 변경이야?!\0\0" },
};

ccEvMsgData pcMsg41_20[1] = { { 0, 0, "\0\0\0" } };

ccEvMsgData pcMsg41_06[1] = { { 0, 0, "당신이 일행들 나하고 비슷하네~\0나도 캐릭터메이킹할 때,좀 더\\0화려한 색으로 했더라면 좋았을 텐데?\0" } };

ccEvMsgData pcMsg41_16[2] = {
    { 0x1, 0, "응, 그래\0Ａ－２０이라면 여전히 엉뚱하기만하구…\0상대방인 내입장이 되서\0생각해주면 좋겠어\\0" },
    { 0, 0, "너도 그렇게 생각하지?\0\0\0" },
};

ccEvMsgData pcMsg41_26[2] = {
    { 0x1, 0, "도시가 이렇게 되었으니\0괜찮을리 없나…\0앗,하지만 혹시 이것…\0" },
    { 0, 0, "…그놈 짓…\0…은 아니겠지…그지?\0아하핫,미안.신경쓰지마\0" },
};

ccEvMsgData pcMsg41_07[1] = { { 0, 0, "최근에 테츠아레이 같은 몬스터를\0봤다는소문을 들었는데…\0…설마…그럴리없겠지…\0" } };

ccEvMsgData pcMsg41_17[1] = { { 0, 0, "나도 진짜 꽤 오랫동안 플레이했다~\0와하하…별로 그렇게는 안보일테지만…\0기다리고 있기만 했었으니까…（웃음）\0" } };

ccEvMsgData pcMsg41_27[1] = { { 0, 0, "너무 게임만 하면 로그아웃\\0못하게 되버릴지도 몰라!\0\0" } };

ccEvMsgData* pcMsgExt41[48] = {
    pcMsg41_00, pcMsg41_10, pcMsg41_20, pcMsg41_00, pcMsg41_10, pcMsg41_20,
    pcMsg41_00, pcMsg41_10, pcMsg41_20, pcMsg41_00, pcMsg41_10, pcMsg41_20,
    pcMsg41_00, pcMsg41_10, pcMsg41_20, pcMsg41_00, pcMsg41_10, pcMsg41_20,
    pcMsg41_06, pcMsg41_16, pcMsg41_26, pcMsg41_07, pcMsg41_17, pcMsg41_27,
    pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00,
    pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00,
    pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00,
    pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00, pcMsg41_00,
};

ccEvMsgData pcMsg42_00[1] = { { 0x100, 0, "야!\0난 붉은 번개 크림!\0무슨 볼일이라도?\0" } };

ccEvMsgData pcMsg42_10[1] = { { 0, 0, "좋아!\0그럼 이제 됐나?\0나도 바빠서그래…\0" } };

ccEvMsgData pcMsg42_20[1] = { { 0, 0, "\0\0\0" } };

ccEvMsgData pcMsg42_06[1] = { { 0, 0, "나는 시대의 흐름에 유합하는 걸\0아주 싫어한다!\0넌 마음 속에 뜨거운 것을 가지고 있니??!\0" } };

ccEvMsgData pcMsg42_16[2] = {
    { 0x1, 0, "인간은 여러 고민이나 불안을 안고\\0살고 있지…그렇지만 그 해답이 실은\0마음 속에 있다는거 알고 있나?\0" },
    { 0, 0, "아무도 아냐…\0네 마음에게 물어!네 영혼에게 물어!\0그 답을 찾아!\0" },
};

ccEvMsgData pcMsg42_26[2] = {
    { 0x1, 0, "'나산…진실을 알려고 하는거라면\\0그것을 받아들일만한 용기도 필요하다는\0걸 알고 있겠지?'\0" },
    { 0, 0, "…내가 여기다라고 할 때 말하는 주문\0같은 거지.너희들 눈에서 뜨거운\\0결의를 느꼈다!　받아들여!\0" },
};

ccEvMsgData pcMsg42_07[1] = { { 0, 0, "쿠소 록커라고 아는가?\0그녀석 뜨겁지!\0나하고 같은 영혼의 소유자야!\0" } };

ccEvMsgData pcMsg42_17[2] = {
    { 0x1, 0, "아무래도 우리들이 넘긴 바톤을\0받은 건 너희들였던 같구나…\0\0" },
    { 0, 0, "…모든게 끝났어…\0하하,이것으로 다시 순수하게\0이 게임을 즐길 수 있군!\0" },
};

ccEvMsgData pcMsg42_27[1] = { { 0, 0, "'더 월드' 는 게임이야\0게임이라면 철저하게 즐겨야지!\0\0" } };

ccEvMsgData* pcMsgExt42[48] = {
    pcMsg42_00, pcMsg42_10, pcMsg42_20, pcMsg42_00, pcMsg42_10, pcMsg42_20,
    pcMsg42_00, pcMsg42_10, pcMsg42_20, pcMsg42_00, pcMsg42_10, pcMsg42_20,
    pcMsg42_00, pcMsg42_10, pcMsg42_20, pcMsg42_00, pcMsg42_10, pcMsg42_20,
    pcMsg42_06, pcMsg42_16, pcMsg42_26, pcMsg42_07, pcMsg42_17, pcMsg42_27,
    pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00,
    pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00,
    pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00,
    pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00, pcMsg42_00,
};

ccEvMsgData pcMsg43_00[1] = { { 0x100, 0, "…어라\\0\0\0" } };

ccEvMsgData pcMsg43_10[1] = { { 0, 0, "안녕, 이제 누구 만나기로 해서\0가야해\0다음엔 죽지않음 좋겠는데…\0" } };

ccEvMsgData pcMsg43_20[1] = { { 0, 0, "\0\0\0" } };

ccEvMsgData pcMsg43_06[2] = {
    { 0x1, 0, "늘 도망치기만 하니까 도무지\\0레벨이 오르질 않습니다…\0\0" },
    { 0, 0, "하지만 레벨이 낮은 곳엔 모두\0가봐서 재미없고\\0\0" },
};

ccEvMsgData pcMsg43_16[1] = { { 0, 0, "같이 게임할 사람을 찾고 있는데\0다들 어디 갈래? 하고 물으면 무서워서\0같이 게임 해주질 않고\\0" } };

ccEvMsgData pcMsg43_26[1] = { { 0, 0, "Ａ－３,아직도 황금 쁘띠쿠소 찾으러\0필사적이군요.내가 손에 넣은게\0그렇게도 분했던가요~?\0" } };

ccEvMsgData pcMsg43_07[1] = { { 0, 0, "옛날에 비해 키가 커진듯한 같은\0느낌이 드는데,기분탓일까?\0\0" } };

ccEvMsgData pcMsg43_17[1] = { { 0, 0, "나하고 거래 하지 않겠습니까?\0앗,황금쁘띠쿠소는 안돼요!\0\0" } };

ccEvMsgData pcMsg43_27[1] = { { 0, 0, "클래스의 모두도 나하고 꽤 같이\0놀아준답니다\0레벨은 여전하지만요（웃음）\0" } };

ccEvMsgData* pcMsgExt43[48] = {
    pcMsg43_00, pcMsg43_10, pcMsg43_20, pcMsg43_00, pcMsg43_10, pcMsg43_20,
    pcMsg43_00, pcMsg43_10, pcMsg43_20, pcMsg43_00, pcMsg43_10, pcMsg43_20,
    pcMsg43_00, pcMsg43_10, pcMsg43_20, pcMsg43_00, pcMsg43_10, pcMsg43_20,
    pcMsg43_06, pcMsg43_16, pcMsg43_26, pcMsg43_07, pcMsg43_17, pcMsg43_27,
    pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00,
    pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00,
    pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00,
    pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00, pcMsg43_00,
};

ccEvMsgData pcMsg44_00[1] = { { 0x100, 0, "엇,누나친구…\0아…안녕하세요\\0\0" } };

ccEvMsgData pcMsg44_10[1] = { { 0, 0, "앗,지금한 얘기 다 저희누나에겐\0비밀이예요!　누나 정말 화나면\\0말릴 수 없단말야…（웃음）\0" } };

ccEvMsgData pcMsg44_20[1] = { { 0, 0, "\0\0\0" } };

ccEvMsgData pcMsg44_07[2] = {
    { 0x1, 0, "그후로 누나한테 컴퓨터 단말기 뺐겨서\0…어쩔수 없으니까 인터네트카페에서\0게임에 접속하고 있죠…\0" },
    { 0, 0, "뭐 좀 말하려면 '너 아직 싫증도 안나냐'\0라면서 무서운 모습으로…\0…자긴 즐기고 있으면서\0" },
};

ccEvMsgData pcMsg44_17[2] = {
    { 0x1, 0, "최근 우리 누나가 하는 얘기는\0누나하고 ○○에 갔었다,○○에서\0놀았다며 누나얘기만 해요…\0" },
    { 0, 0, "…………\0…………\0…우리 누나 잘부탁해요（웃음）\0" },
};

ccEvMsgData pcMsg44_27[2] = {
    { 0x1, 0, "근데,우리누나같은 사람하고 잘\0지낼 수 있을까…\0\0" },
    { 0, 0, "만약 남매가 아니었다면 난\0사귀다 말았을거예요…（웃음）\0\0" },
};

ccEvMsgData* pcMsgExt44[48] = {
    pcMsg44_00, pcMsg44_10, pcMsg44_20, pcMsg44_00, pcMsg44_10, pcMsg44_20,
    pcMsg44_00, pcMsg44_10, pcMsg44_20, pcMsg44_00, pcMsg44_10, pcMsg44_20,
    pcMsg44_00, pcMsg44_10, pcMsg44_20, pcMsg44_00, pcMsg44_10, pcMsg44_20,
    pcMsg44_00, pcMsg44_10, pcMsg44_20, pcMsg44_07, pcMsg44_17, pcMsg44_27,
    pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00,
    pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00,
    pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00,
    pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00, pcMsg44_00,
};

ccEvMsgData pcMsg45_00[1] = { { 0x100, 0, "야,너구나\0네 덕분에 살았어!\0\0" } };

ccEvMsgData pcMsg45_10[1] = { { 0, 0, "윽…이러고 있는 동안에도 발뭉크\0하고 차가 나네!\0음…뭐 됐다?\0" } };

ccEvMsgData pcMsg45_20[1] = { { 0, 0, "\0\0\0" } };

ccEvMsgData pcMsg45_07[2] = {
    { 0x1, 0, "아~아…\0정신을 잃고 있는 동안에 또 발뭉크\0자식 차를 벌여 놓았네…\0" },
    { 0, 0, "허나,당장 쫒아가 주지!\0검을 지닌 자가 검에 휘둘려선\0볼품없잖아（웃음）\0" },
};

ccEvMsgData pcMsg45_17[2] = {
    { 0x1, 0, "근데, 미나세에게 폐를 끼쳤네…\0바이올린 발표회가 얼마 안남았는데\0제대로 연습도 못했던 같구…\0" },
    { 0, 0, "하지만 그녀석이라면 분명히 괜찮을거야!\0발표회가 끝나면 이번에야마로 미나세\0하고 같이 게임플레이 할 거다!\0" },
};

ccEvMsgData pcMsg45_27[2] = {
    { 0x1, 0, "에다지마에게 내 여자친구 소개한다고\\0약속하고 지키지 못했는데,다음엔\0미나세하고 로그인 할 땐 소개해줘야겠다\0" },
    { 0, 0, "실은말야…헤헤\\0에다지마는 미나세에게 고백하기 전에\0내 얘길 꽤 많이 들어 주었었어\\0" },
};

ccEvMsgData* pcMsgExt45[48] = {
    pcMsg45_00, pcMsg45_10, pcMsg45_20, pcMsg45_00, pcMsg45_10, pcMsg45_20,
    pcMsg45_00, pcMsg45_10, pcMsg45_20, pcMsg45_00, pcMsg45_10, pcMsg45_20,
    pcMsg45_00, pcMsg45_10, pcMsg45_20, pcMsg45_00, pcMsg45_10, pcMsg45_20,
    pcMsg45_00, pcMsg45_10, pcMsg45_20, pcMsg45_07, pcMsg45_17, pcMsg45_27,
    pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00,
    pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00,
    pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00,
    pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00, pcMsg45_00,
};

ccEvMsgData itemCompleteMsg_01[4] = {
    { 0x100, 0, "아이템 컴플리트에게 도전받은\0플레이어군요\\0\0" },
    { 0x1, 0, "여기서 아이템컴플리트의 등록이\0가능합니다\0\0" },
    { 0x1, 0, "아이템리스트를 열면 현재의소유물과\\0물품보관소에 있는 아이템을 자동적으로\0등록합니다\0" },
    { 0, 0, "모든 서버의 각 타운에서 언제든지 등록\0할 수 있습니다\0\0" },
};

ccEvMsgData* itemCompleteMsg[5] = {
    itemCompleteMsg_01, itemCompleteMsg_01, itemCompleteMsg_01, itemCompleteMsg_01, itemCompleteMsg_01,
};

ccEvMsgData itemCompleteAllCompleteMsg[3] = {
    { 0x1, 0, "축하합니다!\0아이템 컴플리트를 완료했습니다!!\0\0" },
    { 0x1, 0, "힘들고………긴 여정이었군요\\0정말 수고하셨습니다.\0\0" },
    { 0, 0, "ＣＣ사의 마음을 담은 특전 아이템을\0선물하도록 하겠습니다\0\0" },
};

ccEvMsgData* tpcMsg0[1] = { tpcMsg0_01 };

ccEvMsgData* tpcMsg1[1] = { tpcMsg1_01 };

ccEvMsgData* tpcMsg2[1] = { tpcMsg2_01 };

ccEvMsgData* tpcMsg3[1] = { tpcMsg3_01 };

ccEvMsgData* tpcMsg4[1] = { tpcMsg4_01 };

ccEvMsgData* tpcMsg5[1] = { tpcMsg5_01 };

ccEvMsgData* tpcMsg6[1] = { tpcMsg6_01 };

ccEvMsgData* tpcMsg7[1] = { tpcMsg7_01 };
