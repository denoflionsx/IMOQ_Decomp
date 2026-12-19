#line 2 "D:\\usr\\RpgUS\\prog\\source\\namemsg.h"
// Each TU gets its own copies
#ifndef NAMEMSG_H
#define NAMEMSG_H

// Multiline prompts use NUL-separated lines. STR_WARNING is Shift-JIS.
static char* STR_YES = "JA";
static char* STR_NO = "NEIN";
static char* STR_YES_J = "JA";
static char* STR_NO_J = "NEIN";
static char* STR_LV = "Lv. ";
static char* STR_ALLTIME = "Zeit";
static char* STR_NODETA = "Unbenutzt";
static char* STR_NORES = "Nicht antworten";
static char* STR_SEND_COMP = "Antwort gesendet.";
static char* STR_SEL_REMAIL = "E-Mail beantworten auswählen.";
static char* STR_SEND_MAIL = "E-Mail senden?";
static char* STR_NEWMAIL = "Neue E-Mail.       ";
static char* STR_MEMORYCARD = "MEMORY CARD";
static char* STR_SLOT1 = "-Steckplatz";
static char* STR_SLOT2 = "-Steckplatz";
static char* STR_SLOT1_NO = "      1";
static char* STR_SLOT2_NO = "      2";
static char* STR_DATA = "Daten";
static char* STR_CLEAR = " Datenflagge";
static char* STR_PARODY = " Parodie-Modus";
static char* STR_STR_MODE = "Film-Modus";
static char* STR_SND_MODE = "Ton-Modus";
static char* STR_NOFLG_DETA = "Keine Datenflagge";
static char* STR_STR_LOCK = "#YSpiel durchspielen#W\0für #YVol.\0#W movies.\0Erhaltene Filme\0ansehen.\0Desktop-Musik\0"
                            "ändern.\0???\0#YSpiel durchspielen#W\0Kann im Parodie-Modus\0nicht verwendet werden.\0"
                            "Dieser Film kann nicht in\0japanisch angesehen werden.\0Um Filme eines früheren Teils in\0"
                            "japanisch anzusehen, muss die\0entsprechende CD eingelegt werden.\0"
                            "Andernfalls können die Stimmen auch\0auf englisch umgestellt werden.\0\0";
static char* STR_MAIL = "Du hast \0 neue E-Mail.\0Keine neuen E-Mail.\0 neue E-Mails.\0";
static char* STR_WARNING = "???????????\0";
// Unused in every unit; its text is unknown
static char* STR_AFFIRMATION;
static char* STR_NAME = "Bitte Nachname eingeben.\0\0";
static char* STR_SUR_NAME = "Bitte Nutzernamen eingeben.\0\0";
static char* STR_GAME_NAME = "Bitte Namen der Charakters\0eingeben.\0";
static char* STR_NAME_RESET = "Nachname wird zurückgesetzt.\0\0";
static char* STR_SURNAME_RESET = "Auf Standardeinstellungen setzen.\0\0";
static char* STR_GAMENAME_RESET = "Auf Standardeinstellungen setzen.\0\0";
static char* STR_ENTER2 = "\0\0";
static char* STR_ALLNAME_RESET = "Von letztem Feld starten.\0\0";
static char* STR_ERR_NAME = "Bitte Namen eingeben.\0Weiter zurückgehen nicht möglich.\0Charaktername wird schon verwendet.\0Bitte anderen Namen wählen.\0";
static char* STR_AFFIRMATION2 = "Name wird registriert.\0Weiter?\0";
static char* STR_ENTRY_NAME = "Name\0";
static char* STR_ENTRY_GAME_NAME = "Charaktername\0";
static char* STR_INFO_MSG_0 = "Registrierungsprozess für\0\"The World\" ist beendet.\0";
static char* STR_INFO_MSG_1 = "Name und Charaktername\0werden bestätigt.\0";
static char* STR_INFO_MSG_2 = "Nutzer-Registrierung\0wurde akzeptiert.\0\0";
static char* STR_INFO_MSG_3 = "Zum Starten des Spiels \"The World\"\0auf dem Desktop anklicken.\0";
static char* STR_INFO_MSG_4 = "Viel Spaß in \"The World\".\0\0";
static char* STR_INFO_MSG_5 = "Vorname wird registriert.\0\0";
static char* STR_INFO_MSG_6 = "Charaktername wird zur Verwendung\0im Spiel registriert.\0";

static char* NameInfoBlock[3] = {
    "#G\0Nutzername\0Charaktername\0",
    "\0#GNutzername\0Charaktername\0",
    "\0Nutzername\0#GCharaktername\0",
};
// Unused in every unit; their contents are unknown
static char* ModeBlock[5];
static char* MenuBlock[4];

static char* InfoMsg[] = {
    STR_INFO_MSG_0, STR_INFO_MSG_1, STR_INFO_MSG_2, STR_INFO_MSG_3, STR_INFO_MSG_4, STR_INFO_MSG_5, STR_INFO_MSG_6,
};
static char* ResetMsg[] = { STR_NAME_RESET, STR_SURNAME_RESET, STR_GAMENAME_RESET };
static char* StrMsg[] = { STR_NAME, STR_SUR_NAME, STR_GAME_NAME, STR_ERR_NAME };

#endif
