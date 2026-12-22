#line 2 "D:\\usr\\RpgUS\\prog\\source\\namemsg.h"
// Each TU gets its own copies
#ifndef NAMEMSG_H
#define NAMEMSG_H

#ifdef VERSION_JP
// Multiline prompts use NUL-separated lines.
// YES
static char* STR_YES = "ＹＥＳ";
// NO
static char* STR_NO = "ＮＯ";
// Yes
static char* STR_YES_J = "はい";
// No
static char* STR_NO_J = "いいえ";
// Lv.
static char* STR_LV = "Ｌｖ．";
// Total play time
static char* STR_ALLTIME = "総プレイ時間";
// Unused
static char* STR_NODETA = "未使用";
// Don't reply
static char* STR_NORES = "返信しない";
// Reply sent
static char* STR_SEND_COMP = "返信完了しました";
// Choose the reply mail
static char* STR_SEL_REMAIL = "返信メールを選んで下さい";
// Sending the mail
static char* STR_SEND_MAIL = "メール送信します";
// New mail has arrived
static char* STR_NEWMAIL = "新しいメールが届いてます";
// Slot 1
static char* STR_SLOT1 = "差込口１";
// Slot 2
static char* STR_SLOT2 = "差込口２";
// Data
static char* STR_DATA = "データ";
// Clear flag
static char* STR_CLEAR = "クリアフラグ";
// Parody mode
static char* STR_PARODY = "パロディーモード";
// Movie mode
static char* STR_STR_MODE = "ムービーモード";
// Sound mode
static char* STR_SND_MODE = "サウンドモード";
// No clear flag
static char* STR_NOFLG_DETA = "クリアフラグ無し";
// Movie and sound mode help
static char* STR_STR_LOCK = "#YＶｏｌ．\0"
                            "#Wの映像は\0"
                            "#Yクリア後#Wに見れます\0"
                            "今までに手に入れた\0"
                            "映像が見れます\0"
                            "デスクトップの曲を\0"
                            "変更します\0"
                            "？？？\0"
                            "#Yクリア後#Wに見れます\0"
                            "パロディモードでは\0"
                            "使用できません\0";
// Unread mail count / no unread mail
static char* STR_MAIL = "件の未読メールがあります"
                        "。\0"
                        "未読メールはありません\0";
// Enter the Chinese reading
static char* STR_WARNING = "音読み入力してください\0";
#elif defined(VERSION_KR)
// Multiline prompts use NUL-separated lines.
static char* STR_YES = "ＹＥＳ";
static char* STR_NO = "ＮＯ";
static char* STR_YES_J = "예";
static char* STR_NO_J = "아니오";
static char* STR_LV = "Ｌｖ．";
static char* STR_ALLTIME = "총 플레이 시간";
static char* STR_NODETA = "미사용";
static char* STR_NORES = "답장을 보내지 않는다";
static char* STR_SEND_COMP = "답장을 보냈습니다";
static char* STR_SEL_REMAIL = "답장을 선택해 주십시오";
static char* STR_SEND_MAIL = "메일을 송신합니다";
static char* STR_NEWMAIL = "새로운 메일이 도착했습니다";
static char* STR_MEMORYCARD = "MEMORY CARD\0(메모리 카드)";
static char* STR_SLOT1 = "슬롯 １";
static char* STR_SLOT2 = "슬롯 ２";
static char* STR_DATA = "데이터";
static char* STR_CLEAR = "클리어 플래그";
static char* STR_PARODY = "패러디 모드";
static char* STR_STR_MODE = "무비 모드";
static char* STR_SND_MODE = "사운드 모드";
static char* STR_NOFLG_DETA = "클리어 플래그 없음";
static char* STR_STR_LOCK = "#YＶｏｌ．\0　\0#Y클리어 후#W에 관람가능\0지금까지 입수한 \0영상을 관람\\0바탕화면의 ＢＧＭ을 \0변경\\0？？？\0#Y클리어 후#W에 관람가능\0패러디모드에서는\0 사용할 수 없습니다\0음성을 영어로 설정한 상태에서는\0본 영상을 볼 수 없습니다\0본 영상을 보기 위해서는\0옵션 메뉴에서 「음성」을\0「일본어」로 설정하여 주십시오\0또는, 해당되는 영상이 들어있는\0디스크를 삽입해 주십시오\0";
static char* STR_MAIL = "새로운 메일이 있습니다\0새로운 메일은 없습니다\0";
static char* STR_WARNING = "音?み入力してください\0";
#else
// Multiline prompts use NUL-separated lines. STR_WARNING is Shift-JIS.
static char* STR_YES = "YES";
static char* STR_NO = "NO";
static char* STR_YES_J = "YES";
static char* STR_NO_J = "NO";
static char* STR_LV = "Lv. ";
static char* STR_ALLTIME = "Time";
static char* STR_NODETA = "Unused";
static char* STR_NORES = "Don't reply";
static char* STR_SEND_COMP = "Reply sent.";
static char* STR_SEL_REMAIL = "Choose reply e-mail.";
static char* STR_SEND_MAIL = "Send e-mail?";
static char* STR_NEWMAIL = "You have new mail.";
static char* STR_MEMORYCARD = "MEMORY CARD";
static char* STR_SLOT1 = "slot 1";
static char* STR_SLOT2 = "slot 2";
static char* STR_DATA = "Data";
static char* STR_CLEAR = " Data Flag";
static char* STR_PARODY = " Parody Mode";
static char* STR_STR_MODE = "Movie Mode";
static char* STR_SND_MODE = "Sound Mode";
static char* STR_NOFLG_DETA = "No Data Flag";
static char* STR_STR_LOCK = "#YClear the game#W\0for #YVol.\0#W movies.\0Watch movies \0you've obtained.\0"
#ifdef VERSION_PAL
                            "Change desktop \0music.\0???\0#YClear the game#W.\0Cannot be used in\0Parody Mode.\0"
                            "This movie cannot be viewed\0in Japanese.\0To view movies from a previous part\0"
                            "in Japanese, please use the\0corresponding disc.\0Otherwise switch the voiceover\0"
                            "to English.\0\0";
#else
                            "Change desktop \0music.\0???\0#YClear the game#W.\0Cannot be used in\0Parody Mode.\0";
#endif
static char* STR_MAIL = "You have \0 new mail.\0No new mail.\0 new mails.\0";
static char* STR_WARNING = "\x89\xB9\x93\xC7\x82\xDD\x93\xFC\x97\xCD\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\0";
#endif
// Original text unknown.
static char* STR_AFFIRMATION;
#ifdef VERSION_JP
// Enter your last name
static char* STR_NAME = "あなたの名前（姓）を入力"
                        "してください\0\0";
// Enter your first name
static char* STR_SUR_NAME = "あなたの名前（名）を入力"
                            "してください\0\0";
// Enter the name of your game character (PC)
static char* STR_GAME_NAME = "あなたのゲームキャラクタ"
                             "ー（ＰＣ）\0"
                             "の名前を入力してください\0";
// Resetting the last name
static char* STR_NAME_RESET = "姓入力をリセットします\0\0";
// Resetting the first name
static char* STR_SURNAME_RESET = "名前入力をリセットします\0\0";
// Resetting the character name
static char* STR_GAMENAME_RESET = "キャラクター名をリセット"
                                  "します\0\0";
// Confirming
static char* STR_ENTER2 = "決定します\0\0";
// Starting again from the previous field
static char* STR_ALLNAME_RESET = "１つ前の入力からやり直し"
                                 "ます\0\0";
// Enter characters first / cannot go back further / name in use, choose another
static char* STR_ERR_NAME = "文字を入力してから決定し"
                            "てください\0"
                            "これ以上は戻れません\0"
                            "そのＰＣ名はすでに使われ"
                            "ています\0"
                            "他の名前を入れてください\0";
// Registering this name, is that all right?
static char* STR_AFFIRMATION2 = "この名前で登録確認します\0"
                                "いいですか？\0";
// Your name
static char* STR_ENTRY_NAME = "あなたの名前\0";
// Your PC name
static char* STR_ENTRY_GAME_NAME = "あなたのＰＣ名\0";
// User registration for The World is complete
static char* STR_INFO_MSG_0 = "ザ・ワールドのユーザー登"
                              "録は\0"
                              "完了しました\0";
// Finally, confirming your name and PC name
static char* STR_INFO_MSG_1 = "最後にお客様のお名前とＰ"
                              "Ｃ名を\0"
                              "確認させていただきます\0";
// The user registration was approved
static char* STR_INFO_MSG_2 = "ユーザーの登録が承認され"
                              "ました\0\0";
// Choose The World from the desktop menu to start the game
static char* STR_INFO_MSG_3 = "デスクトップメニューのザ"
                              "・ワールドを\0"
                              "選択することでゲームを開"
                              "始します\0";
// Please enjoy the world of The World
static char* STR_INFO_MSG_4 = "それではザ・ワールドの世"
                              "界を\0"
                              "存分にお楽しみください\0";
// Next, registering your first name
static char* STR_INFO_MSG_5 = "次にお客様の名前（名）を"
                              "登録します\0\0";
// Finally, registering the name of your game character
static char* STR_INFO_MSG_6 = "最後にゲームキャラクター"
                              "（ＰＣ）\0"
                              "の名前を登録します\0";

// Last name, first name and character name, with the current one highlighted

static char* NameInfoBlock[3] = {
    "#G姓\0名前\0キャラクター名\0",
    "姓\0#G名前\0キャラクター名\0",
    "姓\0名前\0#Gキャラクター名\0",
};
// Hiragana, katakana, alphanumerics, symbols and kanji, with the current one highlighted
static char* ModeBlock[5] = {
    "#Gひらがな#W　カタカナ　　英"
    "数　　　記号　　　漢字",
    "ひらがな　#Gカタカナ#W　　英"
    "数　　　記号　　　漢字",
    "ひらがな　カタカナ　　#G英"
    "数#W　　　記号　　　漢字",
    "ひらがな　カタカナ　　英"
    "数　　　#G記号#W　　　漢字",
    "ひらがな　カタカナ　　英"
    "数　　　記号　　　#G漢字#W",
};
// Reset, back and enter, with the current one highlighted
static char* MenuBlock[4] = {
    "リセット　　　　１つ前に"
    "戻る　　　　決定",
    "#Gリセット#W　　　　１つ前に"
    "戻る　　　　決定",
    "リセット　　　　#G１つ前に"
    "戻る#W　　　　決定",
    "リセット　　　　１つ前に"
    "戻る　　　　#G決定",
};
#elif defined(VERSION_KR)
static char* STR_NAME = "당신의 성을 입력해 주세요\\0\0";
static char* STR_SUR_NAME = "당신의 이름을 입력해 주세요\\0\0";
static char* STR_GAME_NAME = "당신의 게임 캐릭터(ＰＣ)\0의 이름을 입력해주십시오\0";
static char* STR_NAME_RESET = "성 입력을 리셋합니다\0\0";
static char* STR_SURNAME_RESET = "이름 입력을 리셋합니다\0\0";
static char* STR_GAMENAME_RESET = "캐릭터의 이름을 리셋합니다\0\0";
static char* STR_ENTER2 = "결정합니다\0\0";
static char* STR_ALLNAME_RESET = "전 항목의 입력부터 다시합니다\0\0";
static char* STR_ERR_NAME = "문자를 입력하고 결정해 주십시오\0더 이상은 돌아갈 수 없습니다\0그 ＰＣ명은 이미 사용되고 있습니다\0다른 이름을 넣어주십시오\0";
static char* STR_AFFIRMATION2 = "등록을 확인합니다\0괜찮습니까？\0";
static char* STR_ENTRY_NAME = "당신의 이름\0";
static char* STR_ENTRY_GAME_NAME = "당신의 ＰＣ명\\0";
static char* STR_INFO_MSG_0 = "더 월드의 유저등록을\0종료합니다\0";
static char* STR_INFO_MSG_1 = "마지막으로 손님의 이름과 ＰＣ명을\0확인하겠습니다\0";
static char* STR_INFO_MSG_2 = "유저등록이 승인되었습니다\0\0";
static char* STR_INFO_MSG_3 = "바탕화면 메뉴의 더 월드를\0선택하는 것으로 게임을 시작합니다\0";
static char* STR_INFO_MSG_4 = "그러면 더 월드의 세계를\0마음껏 즐기십시오\0";
static char* STR_INFO_MSG_5 = "다음 손님의 이름을 등록합니다\0\0";
static char* STR_INFO_MSG_6 = "마지막으로 게임 캐릭터(ＰＣ)의\0이름을 등록합니다\0";

static char* NameInfoBlock[3] = {
    "#G성\0이름\0캐릭터 이름\0",
    "성\0#G이름\0캐릭터 이름\0",
    "성\0이름\0#G캐릭터 이름\0",
};
static char* ModeBlock[3] = {
    "#G한국어　　#W영어　　　기호",
    "한국어　　#G영어　　　#W기호",
    "한국어　　영어　　　#G기호",
};
static char* MenuBlock[4] = {
    "리셋　　　앞으로 돌아간다　　　결정",
    "#G리셋#W　　　앞으로 돌아간다　　　결정",
    "리셋　　　#G앞으로 돌아간다#W　　　결정",
    "리셋　　　앞으로 돌아간다　　　#G결정",
};
#else
static char* STR_NAME = "Please enter your last name.\0\0";
static char* STR_SUR_NAME = "Please enter your user name.\0\0";
static char* STR_GAME_NAME = "Please enter your character's\0name.\0";
static char* STR_NAME_RESET = "Resetting last name.\0\0";
static char* STR_SURNAME_RESET = "Change to default settings.\0\0";
static char* STR_GAMENAME_RESET = "Change to default settings.\0\0";
static char* STR_ENTER2 = "\0\0";
static char* STR_ALLNAME_RESET = "Start from previous field.\0\0";
static char* STR_ERR_NAME = "Please enter name.\0Cannot return further.\0That character name is already\0in use. Choose another.\0";
static char* STR_AFFIRMATION2 = "Registering name.\0Proceed?\0";
static char* STR_ENTRY_NAME = "Your Name\0";
static char* STR_ENTRY_GAME_NAME = "Character Name\0";
static char* STR_INFO_MSG_0 = "Registration process for\0\"The World\" is finished.\0";
static char* STR_INFO_MSG_1 = "Reconfirming your name and\0character name.\0";
static char* STR_INFO_MSG_2 = "User registration is approved.\0\0";
static char* STR_INFO_MSG_3 = "To start the game, select\0\"The World\" from your desktop.\0";
#ifdef VERSION_PAL
static char* STR_INFO_MSG_4 = "Please enjoy \"The World\".\0\0";
#else
static char* STR_INFO_MSG_4 = "Please enjoy \"The World.\"\0\0";
#endif
static char* STR_INFO_MSG_5 = "Registering your first name.\0\0";
static char* STR_INFO_MSG_6 = "Registering character name.\0for use in the game.\0";

static char* NameInfoBlock[3] = {
    "#G\0User Name\0Character Name\0",
    "\0#GUser Name\0Character Name\0",
    "\0User Name\0#GCharacter Name\0",
};
// Only JP and KR reference these tables.
static char* ModeBlock[5];
static char* MenuBlock[4];
#endif

static char* InfoMsg[] = {
    STR_INFO_MSG_0, STR_INFO_MSG_1, STR_INFO_MSG_2, STR_INFO_MSG_3, STR_INFO_MSG_4, STR_INFO_MSG_5, STR_INFO_MSG_6,
};
static char* ResetMsg[] = { STR_NAME_RESET, STR_SURNAME_RESET, STR_GAMENAME_RESET };
static char* StrMsg[] = { STR_NAME, STR_SUR_NAME, STR_GAME_NAME, STR_ERR_NAME };

#endif
