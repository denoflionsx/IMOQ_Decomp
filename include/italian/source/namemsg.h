#line 2 "D:\\usr\\RpgUS\\prog\\source\\namemsg.h"
// Each TU gets its own copies
#ifndef NAMEMSG_H
#define NAMEMSG_H

// Multiline prompts use NUL-separated lines. STR_WARNING is Shift-JIS.
static char* STR_YES = "SÌ";
static char* STR_NO = "NO";
static char* STR_YES_J = "SÌ";
static char* STR_NO_J = "NO";
static char* STR_LV = "Lv. ";
static char* STR_ALLTIME = "Tempo";
static char* STR_NODETA = "Non usato";
static char* STR_NORES = "Non rispondere";
static char* STR_SEND_COMP = "Risposta inviata.";
static char* STR_SEL_REMAIL = "Scegli la risposta.";
static char* STR_SEND_MAIL = "Vuoi inviare il messaggio?";
static char* STR_NEWMAIL = "Hai posta.";
static char* STR_MEMORYCARD = "MEMORY CARD";
static char* STR_SLOT1 = " Ingresso";
static char* STR_SLOT2 = " Ingresso";
static char* STR_SLOT1_NO = "     1";
static char* STR_SLOT2_NO = "     2";
static char* STR_DATA = "Dati";
static char* STR_CLEAR = " Marcatore dati";
static char* STR_PARODY = " Modalità parodia";
static char* STR_STR_MODE = "Modalità filmati";
static char* STR_SND_MODE = "Modalità audio";
static char* STR_NOFLG_DETA = "Nessun marcatore dati";
static char* STR_STR_LOCK = "#YFinisci il gioco#W\0per i filmati #YVol.\0#W.\0Guarda i filmati\0che hai ottenuto.\0"
                            "Cambia musica\0del Menu base.\0???\0#YFinisci il gioco#W.\0Non si può usare\0"
                            "in modalità parodia.\0Questo filmato non si può\0vedere in giapponese.\0"
                            "Per vedere i filmati di una parte\0precedente in giapponese, usa il\0disco corrispondente.\0"
                            "Altrimenti, attiva le voci in\0inglese.\0\0";
static char* STR_MAIL = "Hai \0 nuovo messaggio.\0Nessun nuovo messaggio.\0 nuovi messaggi.\0";
static char* STR_WARNING = "???????????\0";
// Unused in every unit; its text is unknown
static char* STR_AFFIRMATION;
static char* STR_NAME = "Inserisci il tuo cognome.\0\0";
static char* STR_SUR_NAME = "Inserisci il tuo nome utente.\0\0";
static char* STR_GAME_NAME = "Inserisci il nome del tuo\0personaggio.\0";
static char* STR_NAME_RESET = "Ripristino cognome.\0\0";
static char* STR_SURNAME_RESET = "Usa le impostazioni predefinite.\0\0";
static char* STR_GAMENAME_RESET = "Usa le impostazioni predefinite.\0\0";
static char* STR_ENTER2 = "\0\0";
static char* STR_ALLNAME_RESET = "Inizia dal campo precedente.\0\0";
static char* STR_ERR_NAME = "Inserisci il nome.\0Non si può indietreggiare ancora.\0Questo nome di personaggio è già\0in uso. Scegline un altro.\0";
static char* STR_AFFIRMATION2 = "Registrazione del nome.\0Vuoi procedere?\0";
static char* STR_ENTRY_NAME = "Tuo nome\0";
static char* STR_ENTRY_GAME_NAME = "Nome personaggio\0";
static char* STR_INFO_MSG_0 = "La registrazione in\0\"The World\" è conclusa.\0";
static char* STR_INFO_MSG_1 = "Riconferma del tuo nome e\0di quello del personaggio.\0";
static char* STR_INFO_MSG_2 = "Registrazione utente approvata.\0\0";
static char* STR_INFO_MSG_3 = "Per iniziare a giocare, scegli\0\"The World\" dal Menu base.\0";
static char* STR_INFO_MSG_4 = "Divertiti con \"The World\".\0\0";
static char* STR_INFO_MSG_5 = "Registrazione del tuo nome.\0\0";
static char* STR_INFO_MSG_6 = "Registrazione del nome del\0personaggio da usare nel gioco.\0";

static char* NameInfoBlock[3] = {
    "#G\0Nome utente\0Nome personaggio\0",
    "\0#GNome utente\0Nome personaggio\0",
    "\0Nome utente\0#GNome personaggio\0",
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
