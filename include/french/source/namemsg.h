#line 2 "D:\\usr\\RpgUS\\prog\\source\\namemsg.h"
// Each TU gets its own copies
#ifndef NAMEMSG_H
#define NAMEMSG_H

// Multiline prompts use NUL-separated lines. STR_WARNING is Shift-JIS.
static char* STR_YES = "OUI";
static char* STR_NO = "NON";
static char* STR_YES_J = "OUI";
static char* STR_NO_J = "NON";
static char* STR_LV = "Nv.";
static char* STR_ALLTIME = "Temps";
static char* STR_NODETA = "Inutilisé";
static char* STR_NORES = "Ne pas répondre";
static char* STR_SEND_COMP = "Réponse envoyée.";
static char* STR_SEL_REMAIL = "Répondre e-mail.";
static char* STR_SEND_MAIL = "Envoyer e-mail ?";
static char* STR_NEWMAIL = "Nouveau message.";
static char* STR_MEMORYCARD = "MEMORY CARD";
static char* STR_SLOT1 = "Fente pour";
static char* STR_SLOT2 = "Fente pour";
static char* STR_SLOT1_NO = "    N°1";
static char* STR_SLOT2_NO = "    N°2";
static char* STR_DATA = "Données ";
static char* STR_CLEAR = " Drapeau données";
static char* STR_PARODY = " Mode Parodie";
static char* STR_STR_MODE = "Mode ciné";
static char* STR_SND_MODE = "Mode son";
static char* STR_NOFLG_DETA = "Sans drapeau données";
static char* STR_STR_LOCK = "#YFinir le jeu#W\0pour cinés #YVol.\0#W.\0Regarder cinés \0obtenues.\0Changer musique\0bureau.\0"
                            "???\0#YFinir le jeu#W.\0Inutilisable en\0Mode Parodie.\0Ciné non visionnable\0en japonais.\0"
                            "Pour voir cinés d'une partie\0précédente en japonais, utiliser\0le disque correspondant,\0"
                            "Ou choisir le voiceover\0en anglais.\0\0";
static char* STR_MAIL = "\0 nouveau message.\0Pas de nouveau message.\0 nouveaux messages.\0";
static char* STR_WARNING = "???????????\0";
// Unused in every unit; its text is unknown
static char* STR_AFFIRMATION;
static char* STR_NAME = "Entre ton nom de famille.\0\0";
static char* STR_SUR_NAME = "Entre ton nom d'utilisateur.\0\0";
static char* STR_GAME_NAME = "Entre le nom de ton\0personnage.\0";
static char* STR_NAME_RESET = "Réinitialisation nom\0de famille.\0\0";
static char* STR_SURNAME_RESET = "Utiliser paramètres par défaut.\0\0";
static char* STR_GAMENAME_RESET = "Utiliser paramètres par défaut.\0\0";
static char* STR_ENTER2 = "\0\0";
static char* STR_ALLNAME_RESET = "Commencer au champ précédent.\0\0";
static char* STR_ERR_NAME = "Entre ton nom.\0Retour impossible.\0Nom de personnage déjà\0utilisé. Le changer.\0";
static char* STR_AFFIRMATION2 = "Enregistrement du nom.\0Continuer ?\0";
static char* STR_ENTRY_NAME = "Ton nom\0";
static char* STR_ENTRY_GAME_NAME = "Nom personnage\0";
static char* STR_INFO_MSG_0 = "Processus d'enregistrement à\0\"The World\" terminé.\0";
static char* STR_INFO_MSG_1 = "Reconfirmation de ton nom et\0nom de personnage.\0";
static char* STR_INFO_MSG_2 = "Enregistrement utilisateur\0approuvé.\0\0";
static char* STR_INFO_MSG_3 = "Pour commencer, choisis\0\"The World\" sur ton bureau.\0";
static char* STR_INFO_MSG_4 = "Amuse-toi bien.\0\0";
static char* STR_INFO_MSG_5 = "Enregistrement de ton prénom.\0\0";
static char* STR_INFO_MSG_6 = "Enregistrement du nom de\0personnage utilisé dans le jeu.\0";

static char* NameInfoBlock[3] = {
    "#G\0Utilisateur\0Nom personnage\0",
    "\0#GUtilisateur\0Nom personnage\0",
    "\0Utilisateur\0#GNom personnage\0",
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
