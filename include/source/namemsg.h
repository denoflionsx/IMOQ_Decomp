#ifndef NAMEMSG_H
#define NAMEMSG_H

// Multiline prompts use NUL-separated lines.
static const char* const importSource[] = {
    "Load IMOQ", "Import Infection clear data", "Import Mutation clear data", "Import Outbreak clear data",
};
static const char* const importHelp = "Left/Right to change source.";
static const char* const nameActions[] = { "Default", "One Back", "Enter" };
static const char* const STR_YES = "YES";
static const char* const STR_NO = "NO";
static const char* const STR_YES_J = "YES";
static const char* const STR_NO_J = "NO";
static const char* const STR_LV = "Lv. ";
static const char* const STR_ALLTIME = "Time";
static const char* const STR_NODETA = "Unused";
static const char* const STR_NORES = "Don't reply";
static const char* const STR_SEND_COMP = "Reply sent.";
static const char* const STR_SEL_REMAIL = "Choose reply e-mail.";
static const char* const STR_SEND_MAIL = "Send e-mail?";
static const char* const STR_NEWMAIL = "You have new mail.";
static const char* const STR_MEMORYCARD = "MEMORY CARD";
static const char* const STR_SLOT1 = "slot 1";
static const char* const STR_SLOT2 = "slot 2";
static const char* const STR_DATA = "Data";
static const char* const STR_CLEAR = " Data Flag";
static const char* const STR_PARODY = " Parody Mode";
static const char* const STR_STR_MODE = "Movie Mode";
static const char* const STR_SND_MODE = "Sound Mode";
static const char* const STR_NOFLG_DETA = "No Data Flag";
static const char* const STR_STR_LOCK = "#YClear the game#W\0for #YVol.\0#W movies.\0Watch movies \0you've obtained.\0"
                            "Change desktop \0music.\0???\0#YClear the game#W.\0Cannot be used in\0Parody Mode.\0";
static const char* const STR_MAIL = "You have \0 new mail.\0No new mail.\0 new mails.\0";
static const char* const STR_WARNING = "Enter the kanji reading.";
static const char* const STR_NAME = "Please enter your last name.\0\0";
static const char* const STR_SUR_NAME = "Please enter your user name.\0\0";
static const char* const STR_GAME_NAME = "Please enter your character's\0name.\0";
static const char* const STR_NAME_RESET = "Resetting last name.\0\0";
static const char* const STR_SURNAME_RESET = "Change to default settings.\0\0";
static const char* const STR_GAMENAME_RESET = "Change to default settings.\0\0";
static const char* const STR_ENTER2 = "\0\0";
static const char* const STR_ALLNAME_RESET = "Start from previous field.\0\0";
static const char* const STR_ERR_NAME = "Please enter name.\0Cannot return further.\0That character name is already\0in use. Choose another.\0";
static const char* const STR_AFFIRMATION2 = "Registering name.\0Proceed?\0";
static const char* const STR_ENTRY_NAME = "Your Name\0";
static const char* const STR_ENTRY_GAME_NAME = "Character Name\0";
static const char* const STR_INFO_MSG_0 = "Registration process for\0\"The World\" is finished.\0";
static const char* const STR_INFO_MSG_1 = "Reconfirming your name and\0character name.\0";
static const char* const STR_INFO_MSG_2 = "User registration is approved.\0\0";
static const char* const STR_INFO_MSG_3 = "To start the game, select\0\"The World\" from your desktop.\0";
static const char* const STR_INFO_MSG_4 = "Please enjoy \"The World.\"\0\0";
static const char* const STR_INFO_MSG_5 = "Registering your first name.\0\0";
static const char* const STR_INFO_MSG_6 = "Registering character name.\0for use in the game.\0";

inline const char* NameInfoBlock[3] = {
    "#G\0User Name\0Character Name\0",
    "\0#GUser Name\0Character Name\0",
    "\0User Name\0#GCharacter Name\0",
};

static const char* const InfoMsg[] = {
    STR_INFO_MSG_0, STR_INFO_MSG_1, STR_INFO_MSG_2, STR_INFO_MSG_3, STR_INFO_MSG_4, STR_INFO_MSG_5, STR_INFO_MSG_6,
};
static const char* const ResetMsg[] = { STR_NAME_RESET, STR_SURNAME_RESET, STR_GAMENAME_RESET };
static const char* const StrMsg[] = { STR_NAME, STR_SUR_NAME, STR_GAME_NAME, STR_ERR_NAME };

#endif
