#line 2 "D:\\usr\\RpgUS\\prog\\source\\namemsg.h"
// Each TU gets its own copies
#ifndef NAMEMSG_H
#define NAMEMSG_H

// Multiline prompts use NUL-separated lines. STR_WARNING is Shift-JIS.
static char* STR_YES = "SÍ";
static char* STR_NO = "NO";
static char* STR_YES_J = "SÍ";
static char* STR_NO_J = "NO";
static char* STR_LV = "Nv.";
static char* STR_ALLTIME = "Tiempo";
static char* STR_NODETA = "Sin uso";
static char* STR_NORES = "No responder";
static char* STR_SEND_COMP = "Respuesta mandada";
static char* STR_SEL_REMAIL = "Escoger responder al mensaje.";
static char* STR_SEND_MAIL = "¿Mandar mensaje?";
static char* STR_NEWMAIL = "Tienes nuevo correo.";
static char* STR_MEMORYCARD = "MEMORY CARD";
static char* STR_SLOT1 = "Ranura para";
static char* STR_SLOT2 = "Ranura para";
static char* STR_SLOT1_NO = "      1";
static char* STR_SLOT2_NO = "      2";
static char* STR_DATA = "Datos";
static char* STR_CLEAR = " Marca de datos";
static char* STR_PARODY = " Modo parodia";
static char* STR_STR_MODE = "Modo película";
static char* STR_SND_MODE = "Modo de sonido";
static char* STR_NOFLG_DETA = "No hay marca de datos";
static char* STR_STR_LOCK = "#YAcaba y verás #W\0peliculas del #YVol.\0\0Ver las películas \0que has obtenido.\0"
                            "Cambiar la música \0del escritorio.\0???\0#YAcaba el juego#W.\0No puede usarse en \0"
                            "Modo parodia.\0Esta película no puede verse\0en Japonés.\0"
                            "Para ver películas de una parte anterior\0en japonés, usa el disco\0correspondiente.\0"
                            "De lo contrario, cambia la voces\0a inglés.\0\0";
static char* STR_MAIL = "Tienes \0 correo nuevo.\0No hay correo nuevo.\0 nuevos mensajes.\0";
static char* STR_WARNING = "???????????\0";
// Unused in every unit; its text is unknown
static char* STR_AFFIRMATION;
static char* STR_NAME = "Introduce tu apellido.\0\0";
static char* STR_SUR_NAME = "Introduce tu nombre de usuario.\0\0";
static char* STR_GAME_NAME = "Introduce el nombre de\0tu personaje.\0";
static char* STR_NAME_RESET = "Cambiar apellido.\0\0";
static char* STR_SURNAME_RESET = "Volver a predeterminados.\0\0";
static char* STR_GAMENAME_RESET = "Volver a predeterminados.\0\0";
static char* STR_ENTER2 = "\0\0";
static char* STR_ALLNAME_RESET = "Empezar desde campo anterior.\0\0";
static char* STR_ERR_NAME = "Introduce nombre.\0No puedes retroceder más.\0Este nombre ya está \0en uso. Elige otro.\0";
static char* STR_AFFIRMATION2 = "Registrar nombre.\0¿Proceder?\0";
static char* STR_ENTRY_NAME = "Tu nombre\0";
static char* STR_ENTRY_GAME_NAME = "Nombre de personaje\0";
static char* STR_INFO_MSG_0 = "El proceso de registro para\0\"The World\" ha terminado.\0";
static char* STR_INFO_MSG_1 = "Reconfirmando tu nombre y el\0de tu personaje.\0";
static char* STR_INFO_MSG_2 = "Registro de usuario aprobado.\0\0";
static char* STR_INFO_MSG_3 = "Para empezar el juego, selecciona\0\"The World\" en tu escritorio.\0";
static char* STR_INFO_MSG_4 = "Disfruta \"The World\".\0\0";
static char* STR_INFO_MSG_5 = "Registrando nombre.\0\0";
static char* STR_INFO_MSG_6 = "Registrando nombre de personaje.\0para su uso en el juego.\0";

static char* NameInfoBlock[3] = {
    "#G\0Nombre de usuario\0Nombre del personaje\0",
    "\0#GNombre de usuario\0Nombre del personaje\0",
    "\0Nombre de usuario\0#GNombre del personaje\0",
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
