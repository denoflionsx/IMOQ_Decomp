// Name-entry messages, included by every DESKTOP file. Each file gets its own
// copies: the statics land in main's .sdata, the message tables in the file's
// .data, filled by its __sinit (the initializers are not constants).
// The original header name is not in the debug info.
#ifndef NAMEMSG_H
#define NAMEMSG_H

// Messages are NUL-separated lines ending in an empty line.
static char* STR_NAME = "Please enter your last name.\0\0";
static char* STR_SUR_NAME = "Please enter your user name.\0\0";
static char* STR_GAME_NAME = "Please enter your character's\0name.\0";
static char* STR_NAME_RESET = "Resetting last name.\0\0";
static char* STR_SURNAME_RESET = "Change to default settings.\0\0";
static char* STR_GAMENAME_RESET = "Change to default settings.\0\0";
static char* STR_ERR_NAME = "Please enter name.\0Cannot return further.\0That character name is already\0in use. Choose another.\0";
static char* STR_INFO_MSG_0 = "Registration process for\0\"The World\" is finished.\0";
static char* STR_INFO_MSG_1 = "Reconfirming your name and\0character name.\0";
static char* STR_INFO_MSG_2 = "User registration is approved.\0\0";
static char* STR_INFO_MSG_3 = "To start the game, select\0\"The World\" from your desktop.\0";
static char* STR_INFO_MSG_4 = "Please enjoy \"The World.\"\0\0";
static char* STR_INFO_MSG_5 = "Registering your first name.\0\0";
static char* STR_INFO_MSG_6 = "Registering character name.\0for use in the game.\0";

static char* InfoMsg[] = {
    STR_INFO_MSG_0, STR_INFO_MSG_1, STR_INFO_MSG_2, STR_INFO_MSG_3,
    STR_INFO_MSG_4, STR_INFO_MSG_5, STR_INFO_MSG_6,
};
static char* ResetMsg[] = { STR_NAME_RESET, STR_SURNAME_RESET, STR_GAMENAME_RESET };
static char* StrMsg[] = { STR_NAME, STR_SUR_NAME, STR_GAME_NAME, STR_ERR_NAME };

#endif
