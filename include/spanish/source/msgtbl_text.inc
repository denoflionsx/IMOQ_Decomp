#line 2 "include/spanish/source/msgtbl_text.inc"
// Field, item and character messages (mode, speaker, three lines)

ccEvMsgData weaponMsg_01[3] = {
    { 0x100, 0, "Bienvenido a la Tienda de Armas." },
    { 0x1, 0, "Podrás usar técnicas especiales\0usando las armas y protecciones." },
    { 0, 0, "Cuando compres equipamiento\0presta atención a las técnicas y\0los parámetros que lleve." },
};

ccEvMsgData* weaponMsg[sMerchantServerCount] = {
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
};

ccEvMsgData fairyMsg_01[4] = {
    { 0x100, 0, "Bienvenido. Aquí puedes almacenar\0los objetos que no uses." },
    { 0x1, 0, "Pueden guardarse hasta 99 tipos\0de objetos diferentes." },
    { 0x1, 0, "Límite de 99 unidades por objeto." },
    { 0, 0, "Retira tus objetos en cualquier\0Refugio del Elfo." },
};

ccEvMsgData* fairyMsg[sMerchantServerCount] = {
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
};

ccEvMsgData itemMsg_01[3] = {
    { 0x100, 0, "¡¡Sé previsor!! ¡Tenemos muchas\0medicinas para tus necesidades!\0" },
    { 0x1, 0, "Es de sentido común llevar muchas\0pociones sanadoras." },
    { 0, 0, "¡Si llevas medicina recuperadora\0de PH, nunca deberás preocuparte\0por agotar tus técnicas!" },
};

ccEvMsgData* itemMsg[sMerchantServerCount] = {
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
};

ccEvMsgData magicMsg_01[3] = {
    { 0x100, 0, "¡Bienvenido! ¿Te interesa algún\0pergamino mágico?" },
    { 0x1, 0, "Los pergaminos tienen un solo\0uso, ¡pero no gastan PS!" },
    { 0, 0, "También es bueno comprar técnicas\0elementales que no tengas." },
};

ccEvMsgData* magicMsg[sMerchantServerCount] = {
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
};

ccEvMsgData recordMsg_01[2] = {
    { 0x100, 0, "¡Bienvenido! ¿Te gustaría guardar\0tu aventura?\0\0" },
    { 0, 0, "Puedo guardar tus datos. No\0olvides pasarte a menudo\0durante tu aventura." },
};

ccEvMsgData* recordMsg[sMerchantServerCount] = {
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
};

ccEvMsgData breedMsg_01[5] = {
    { 0x100, 0, "El Rancho Grunty de Dun Loireag." },
    { 0x1, 0, "Aquí puedes alimentar a las crías\0de los legendarios Gruntis." },
    { 0, 0, "Siempre están hambrientos.\0Consígueles comida en los campos\0y las mazmorras." },
    { 0x1, 0, "La Flauta Grunty solo llama a\0Gruntis criados en el pueblo del\0servidor en el que te encuentres." },
    { 0, 0, "Es decir que solo puedes llamar a\0un Grunty criado en el servidor \x83\xA6\0cuando estés en el servidor \x83\xA6." },
};

ccEvMsgData breedMsg_02[5] = {
    { 0x100, 0, "Bienvenido al Rancho Grunty\0de Carmina Gadelica." },
    { 0x1, 0, "Aquí puedes alimentar a las crías\0de los legendarios Gruntis." },
    { 0, 0, "Siempre están hambrientos.\0Consígueles comida en los campos\0y las mazmorras." },
    { 0x1, 0, "La Flauta Grunty solo llama a\0Gruntis criados en el pueblo del\0servidor en el que te encuentres." },
    { 0, 0, "Es decir que solo puedes llamar a\0un Grunty criado en el servidor \x83\xA9\0cuando estés en el servidor \x83\xA9." },
};

ccEvMsgData breedMsg_03[5] = {
    { 0x100, 0, "El Rancho Grunty de Fort Ouph.\0\0" },
    { 0x1, 0, "Aquí puedes alentar a las crías de\0los legendarios Gruntis." },
    { 0, 0, "Siempre están hambrientos.\0Consígueles comida en los campos\0y las mazmorras." },
    { 0x1, 0, "La Flauta Grunty solo llama a\0Gruntis criados en el pueblo del\0servidor en el que te encuentres." },
    { 0, 0, "Es decir que solo puedes llamar a\0un Grunty criado en el servidor \x83\xB0\0cuando estés en el servidor \x83\xB0." },
};

ccEvMsgData breedMsg_04[5] = {
    { 0x100, 0, "Bienvenido al Rancho Grunty\0de Lia Fail." },
    { 0x1, 0, "Aquí puedes alimentar a las crías\0de los legendarios Gruntis." },
    { 0, 0, "Siempre están hambrientos.\0Consígueles comida en los campos\0y las mazmorras." },
    { 0x1, 0, "La Flauta Grunty solo llama a\0Gruntis criados en el pueblo del\0servidor en el que te encuentres." },
    { 0, 0, "Es decir que solo puedes llamar a\0un Grunty criado en el servidor \x83\xB6\0cuando estés en el servidor \x83\xB6." },
};

ccEvMsgData* breedMsg[sMerchantServerCount] = {
    breedMsg_01,
    breedMsg_01,
    breedMsg_02,
    breedMsg_03,
    breedMsg_04,
};

ccEvMsgData breedTeachMsg0[6] = {
    { 0x1, 0, "En este mundo se les adora como\0seres divinos y son conocidos\0como \"Modelos\"." },
    { 0x1, 0, "Su número ha disminuido y se les\0considera en peligro." },
    { 0x1, 0, "Es aún más complicado ver a uno\0joven hoy en día... Tendrás suerte\0si eres capaz de criar a alguno.\0" },
    { 0x1, 0, "Los que vagan por los pueblos son\0salvajes y no querrán tu comida." },
    { 0x1, 0, "Es porque ya son adultos." },
    { 0, 0, "Dale la comida que has reunido a\0esta cría." },
};

ccEvMsgData breedTeachMsg1[5] = {
    { 0x1, 0, "Ya lo habrás notado, pero la\0comida crece en todas la zonas." },
    { 0x1, 0, "Reúne comida en los campos y\0las mazmorras y dásela al\0Grunty." },
    { 0x1, 0, "Si hablas con un Grunty, éste te\0dirá lo que quiere, así que dale\0lo que te pida." },
    { 0x1, 0, "Se comerá todo lo que le des,\0pero no hay forma de saber cómo\0madurará." },
    { 0, 0, "Por otro lado, puede ser\0buena idea darle distintos tipos\0de comida." },
};

ccEvMsgData breedTeachMsg2[5] = {
    { 0x1, 0, "Un Grunty se hará adulto si le\0alimentas lo suficiente." },
    { 0x1, 0, "Al ir madurando se incrementará su\0tamaño corporal y hablará de\0forma distinta.\0" },
    { 0x1, 0, "Al principio sus peticiones serán\0algo vagas, pero a medida que\0madure se harán más específicas." },
    { 0x1, 0, "Al comienzo solo dale de comer.\0" },
    { 0, 0, "Cuando las peticiones sean más\0concretas, seguramente debas\0darle lo que quiera." },
};

ccEvMsgData breedTeachMsg3[4] = {
    { 0x1, 0, "En este mundo se adora a los\0Gruntis como dioses y se los llama\0\"Modelos\"." },
    { 0x1, 0, "Su número ha disminuido y se les\0considera en peligro.\0Es aún más" },
    { 0x1, 0, "complicado ver a uno\0joven hoy en día... Tendrás suerte\0si eres capaz de criar a alguno.\0" },
    { 0, 0, "Los que vagan por los pueblos son\0salvajes y no querrán tu comida." },
};

ccEvMsgData* breedTeachMsgTbl[3] = {
    breedTeachMsg0,
    breedTeachMsg1,
    breedTeachMsg2,
};

ccEvMsgData* breedTeachMsgTbl2[3] = {
    breedTeachMsg3,
    breedTeachMsg1,
    breedTeachMsg2,
};

ccEvMsgData pgAdultTalkMsg[6] = {
    { 0x1, 0, "Las reglas de la Carrera de \0Banderas son simples. Sube al\0Grunty y hazte con las tres" },
    { 0x1, 0, "banderas del pueblo. Los controles\0básicos del Grunty no cambian.\0Descabalga pulsando el botón %5.\0" },
    { 0x1, 0, "Las banderas no están numeradas,\0cógelas en el orden que quieras." },
    { 0x1, 0, "Escoge entre los tres Gruntis\0mirando sus características y\0viendo cuál se te adapta mejor." },
    { 0x1, 0, "Ten cuidado con los transeúntes\0durante la carrera..." },
    { 0, 0, "Evitarles te hará ir más rápido." },
};

ccEvMsgData raceEntryMsg[2] = {
    { 0x1, 0, "Gracias por participar en la\0Carrera de Banderas." },
    { 0, 0, "Cada carrera cuesta 100 PO." },
};

ccEvMsgData raceResultMsg0[2] = {
    { 0x1, 0, "No has entrado en el ránking.\0¡Mejor suerte la próxima vez!" },
    { 0, 0, "Acepta este premio\0de consolación de nuestra parte." },
};

ccEvMsgData raceResultMsg8[2] = {
    { 0x1, 0, "¡Felicidades, acabas de batir el\0récord! ¡Eres el jinete más rápido\0de este pueblo!" },
    { 0, 0, "Éstas son imágenes especiales para\0los jugadores que son número uno\0por primera vez." },
};

ccEvMsgData raceResultMsg1[2] = {
    { 0x1, 0, "¡Felicidades! ¡Has superado\0tu propio récord!" },
    { 0, 0, "Acepta el premio por el\0primer puesto." },
};

ccEvMsgData raceResultMsg2[2] = {
    { 0x1, 0, "¡Oh, por poco! Has quedado\0segundo. Casi consigues el\0mejor tiempo." },
    { 0, 0, "Acepta el premio por el\0segundo puesto." },
};

ccEvMsgData raceResultMsg3[2] = {
    { 0x1, 0, "Impresionante velocidad. Has\0quedado tercero." },
    { 0, 0, "Acepta el premio por el\0tercer puesto." },
};

ccEvMsgData raceResultMsg4[2] = {
    { 0x1, 0, "Oh, estuviste muy cerca. Casi\0entras en el ránking.\0\0" },
    { 0, 0, "Acepta este premio\0de consolación." },
};

ccEvMsgData raceResultMsg5[2] = {
    { 0x1, 0, "¿Oh? Se han acabado todos los\0premios de esta categoría." },
    { 0, 0, "Acepta este premio en su lugar.\0" },
};

ccEvMsgData raceResultMsg6[1] = {
    { 0, 0, "Acepta también este premio por\0el primer puesto.\0" },
};

ccEvMsgData raceResultMsg7[2] = {
    { 0x1, 0, "¡Has ganado el Grand Slam de la\0Carrera de Banderas! ¡Eres el más\0rápido en todos los servidores!" },
    { 0, 0, "Por este extraordinario logro,\0nos gustaría regalarte\0esto." },
};

// The Flag Race results by placing (0 unplaced, 4 just outside, 5 prizes gone), then the
// extra first place, the Grand Slam and a first record
ccEvMsgData* raceResultMsgTbl[9] = {
    raceResultMsg0,
    raceResultMsg1,
    raceResultMsg2,
    raceResultMsg3,
    raceResultMsg4,
    raceResultMsg5,
    raceResultMsg6,
    raceResultMsg7,
    raceResultMsg8,
};

ccEvMsgData sysopeMsg[3] = {
    { 0x1, 0, "Gracias por jugar a \"The World\"." },
    { 0x1, 0, "Esta zona es inestable debido a\0configuraciones de datos corruptos." },
    { 0, 0, "Por favor, vuelve al campo de\0inmediato y regresa al\0pueblo." },
};

ccEvMsgData pcMsg0_00[1] = {
    { 0x100, 0, "Oh, ah... Hola..." },
};

ccEvMsgData pcMsg0_10[1] = {
    { 0, 0, "Hum. La verdad, no me gusta hablar\0mucho. No hay nada de qué hablar.\0\0" },
};

ccEvMsgData pcMsg0_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg0_01[1] = {
    { 0, 0, "Ho... hola... No tengo mucha\0costumbre en esto..." },
};

ccEvMsgData pcMsg0_11[1] = {
    { 0, 0, "Todo es nuevo para mí." },
};

ccEvMsgData pcMsg0_21[1] = {
    { 0, 0, "La gente se mete conmigo porque\0soy un poco torpe a veces." },
};

ccEvMsgData pcMsg0_02[2] = {
    { 0x1, 0, "Cuando empecé no sabía usar\0la Puerta del Caos.\0" },
    { 0, 0, "Pero alguien llamado Orca me\0enseñó. Me gustaría agradecérselo.\0" },
};

ccEvMsgData pcMsg0_12[2] = {
    { 0x1, 0, "No sabía cómo equiparme, así que\0le pregunté a Cima, y me respondió \0que empaquetara y abandonara" },
    { 0, 0, "\"The World\".. Los juegos en línea\0tienen gente genial y horrible..." },
};

ccEvMsgData pcMsg0_22[2] = {
    { 0x1, 0, "¿Nunca tuviste que quedarte\0después de clase cuando no te\0terminabas el almuerzo?" },
    { 0, 0, "Yo odiaba las zanahorias, así que\0las metía en mi mochila cuando\0el profe no miraba. Je je." },
};

ccEvMsgData pcMsg0_03[1] = {
    { 0, 0, "Fue una gran sorpresa que se\0cayera el servidor. No sabía que\0eso pudiera ocurrir." },
};

ccEvMsgData pcMsg0_13[1] = {
    { 0, 0, "¡¿Cima?! ¿Qué? ¡No le daría ni\0la hora! ¡Ja ja!\0" },
};

ccEvMsgData pcMsg0_23[1] = {
    { 0, 0, "¡El servidor cayó de pronto, y me\0puse histérico! Pero no importa,\0porque nadie puede verte. Parece" },
};

ccEvMsgData pcMsg0_04[1] = {
    { 0, 0, "que las cosas están volviendo a la\0normalidad. Ya puedo volver al\0servidor \x83\xA9." },
};

ccEvMsgData pcMsg0_14[2] = {
    { 1, 0, "Ahora estoy haciendo un recado.\0Cima me dijo que le llevara\0algunas Pócimas Curativas..." },
    { 0, 0, "¡Dice que soy de fiar! Todos\0tenemos que hacer lo que tenemos\0que hacer. Je je je je..." },
};

ccEvMsgData pcMsg0_24[1] = {
    { 0, 0, "Siempre es de noche en el\0Servidor \x83\xA9, pero mi madre me dijo\0que no podía jugar de noche." },
};

ccEvMsgData pcMsg0_05[1] = {
    { 0, 0, "Últimamente ha habido muchos\0problemas de servidores... ¿Es\0siempre así?" },
};

ccEvMsgData pcMsg0_15[2] = {
    { 1, 0, "Cima siempre me pide que lleve\0cosas, pero nunca me las paga. :-(" },
    { 0, 0, "Pero si es para Cima... ¡No me\0importa gastar los ahorros de mi\0vida en ella! ¡¡¡Cima!!!" },
};

ccEvMsgData pcMsg0_25[1] = {
    { 0, 0, "¡Problemas con la gente en la vida\0real, y con los servidores en el\0juego! ¡Solo tengo problemas!\0" },
};

ccEvMsgData pcMsg0_06[1] = {
    { 0, 0, "Dicen que son hackers... Me\0pregunto si será verdad." },
};

ccEvMsgData pcMsg0_16[2] = {
    { 1, 0, "¡Cima está de buen humor\0últimamente, así que lleva un\0tiempo sin gritarme! :-)\0" },
    { 0, 0, "Pero me siento raro. :-( ¡¡¡Cima,\0vuelve a pincharme, por favor!!!" },
};

ccEvMsgData pcMsg0_26[1] = {
    { 0, 0, "Creo que cuando los hackers eran\0pequeños abusaban de ellos.\0Entiendo sus sentimientos." },
};

ccEvMsgData pcMsg0_07[1] = {
    { 0, 0, "Últimamente me siento genial\0jugando a este juego." },
};

ccEvMsgData pcMsg0_17[2] = {
    { 1, 0, "\"The World\" ha vuelto a la\0normalidad, ¡y Cima también! Ya\0vuelve a gritarme...\0" },
    { 0, 0, "¡Cima! ¡¡¡Te quiero!!!" },
};

ccEvMsgData pcMsg0_27[2] = {
    { 1, 0, "¿Tomas suficiente calcio? Tu\0carácter empeora si no tomas\0bastante." },
    { 0, 0, "Quizá los abusones no toman\0bastante calcio." },
};

ccEvMsgData* pcMsg0[48] = {
    pcMsg0_00,
    pcMsg0_10,
    pcMsg0_20,
    pcMsg0_01,
    pcMsg0_11,
    pcMsg0_21,
    pcMsg0_02,
    pcMsg0_12,
    pcMsg0_22,
    pcMsg0_03,
    pcMsg0_13,
    pcMsg0_23,
    pcMsg0_04,
    pcMsg0_14,
    pcMsg0_24,
    pcMsg0_05,
    pcMsg0_15,
    pcMsg0_25,
    pcMsg0_06,
    pcMsg0_16,
    pcMsg0_26,
    pcMsg0_07,
    pcMsg0_17,
    pcMsg0_27,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
    pcMsg0_01,
};

ccEvMsgData pcMsg1_00[1] = {
    { 0x100, 0, "¡Hola! ¿De qué nivel eres?" },
};

ccEvMsgData pcMsg1_10[1] = {
    { 0, 0, "¿Qué? ¿Quieres conocer mis rutinas\0de ejercicios? Más tarde, ¿vale?" },
};

ccEvMsgData pcMsg1_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg1_01[1] = {
    { 0, 0, "Es difícil subir de nivel...\0¿o es un fallo mío?" },
};

ccEvMsgData pcMsg1_11[2] = {
    { 0x1, 0, "Estoy tratando de hacer más\0ejercicio y mantenerme sano." },
    { 0, 0, "Estoy tomando proteínas, pero son\0tan espesas... ¿sabes alguna forma\0de que entren más fácil?" },
};

ccEvMsgData pcMsg1_21[1] = {
    { 0, 0, "En fin, escucha. Siempre me entra\0el tembleque en los momentos.\0cruciales. ¿Qué problema tengo?\0" },
};

ccEvMsgData pcMsg1_02[1] = {
    { 0, 0, "Ese tipo llamado Orca me sacó de\0un apuro una vez..." },
};

ccEvMsgData pcMsg1_12[2] = {
    { 0x1, 0, "Estoy tratando de hacer más\0ejercicio y mantenerme sano." },
    { 0, 0, "Una vez comencé una disciplina de\0ejercicios muy dura y me tuvieron\0que hospitalizar." },
};

ccEvMsgData pcMsg1_22[1] = {
    { 0, 0, "Intenté mejorar mi confianza\0actuando, pero me puse tan\0nervioso que olvidaba las frases." },
};

ccEvMsgData pcMsg1_03[1] = {
    { 0, 0, "El servidor se vino abajo y con él\0mis horas subiendo\0nivel..." },
};

ccEvMsgData pcMsg1_13[2] = {
    { 0x1, 0, "Estoy tratando de hacer más\0ejercicio y mantenerme sano." },
    { 0, 0, "Me estoy haciendo todo músculos,\0pero he oído que si los ganas con\0proteínas son músculos falsos." },
};

ccEvMsgData pcMsg1_23[1] = {
    { 0, 0, "Si no puedo subir de nivel en el\0juego, lo haré en la vida real\0mediante el ejercicio..." },
};

ccEvMsgData pcMsg1_04[1] = {
    { 0, 0, "Han vuelto a abrir el\x83\xA9, así que\0voy a subir de nivel como loco." },
};

ccEvMsgData pcMsg1_14[2] = {
    { 1, 0, "No te preocupes, ¡un tipo de un\0canal de TV vio mis ejercicios y\0me ha dado mi propio programa!\0" },
    { 0, 0, "Se llamará, \"¡A Machacar, 1, 2, 3,\0Ejercicio! ¿A Qué Esperas?\"\0\0" },
};

ccEvMsgData pcMsg1_24[2] = {
    { 1, 0, "¡Estoy pensando hacer una muestra\0de ejercicios para celebrar la\0reapertura del Servidor\x83\xA9!" },
    { 0, 0, "¡Machaca, machaca! ¡Músculo,\0músculo, músculo! ¡Vamos!" },
};

ccEvMsgData pcMsg1_05[1] = {
    { 0, 0, "Con estos problemas no puedo\0preocuparme de subir de nivel..." },
};

ccEvMsgData pcMsg1_15[2] = {
    { 1, 0, "Eh, ¿viste mi programa \"¡A\0Machacar, 1, 2, 3, Ejercicio!\"?" },
    { 0, 0, "Lo cortaron después de solo dos\0programas... ¡La gente no entiende\0la belleza de los músculos!" },
};

ccEvMsgData pcMsg1_25[2] = {
    { 1, 0, "Creo que el servidor se cae cada\0vez que muestro mis ejercicios.\0\0" },
    { 0, 0, "¿El servidor no soporta mis\0ejercicios? ¡Necesita más músculo!\0\0" },
};

ccEvMsgData pcMsg1_06[1] = {
    { 0, 0, "¡¡¡Los hackers deben tener la\0culpa de que no suba de nivel!!!\0\0" },
};

ccEvMsgData pcMsg1_16[1] = {
    { 0, 0, "¡¿También será culpa de los\0hackers que esté quedándome fofo?!\0\0" },
};

ccEvMsgData pcMsg1_26[2] = {
    { 1, 0, "Últimamente me estoy poniendo muy\0fofo. Los chicos dicen que me\0están saliendo pechos." },
    { 0, 0, "Sin embargo, no es desagradable...\0" },
};

ccEvMsgData pcMsg1_07[1] = {
    { 0, 0, "Desde que formo compañías con\0amigos, ¿a quién le preocupa\0subir de nivel? =)" },
};

ccEvMsgData pcMsg1_17[2] = {
    { 1, 0, "Mi cuerpo real se ha venido\0abajo. Mis músculos están\0totalmente flácidos." },
    { 0, 0, "¡Así que me he pasado al sumo!\0\0" },
};

ccEvMsgData pcMsg1_27[2] = {
    { 1, 0, "¿Has visto a Solomon Grunty?\0\0\0" },
    { 0, 0, "Tengo un par nuevo de pantalones\0para él..." },
};

ccEvMsgData* pcMsg1[48] = {
    pcMsg1_00,
    pcMsg1_10,
    pcMsg1_20,
    pcMsg1_01,
    pcMsg1_11,
    pcMsg1_21,
    pcMsg1_02,
    pcMsg1_12,
    pcMsg1_22,
    pcMsg1_03,
    pcMsg1_13,
    pcMsg1_23,
    pcMsg1_04,
    pcMsg1_14,
    pcMsg1_24,
    pcMsg1_05,
    pcMsg1_15,
    pcMsg1_25,
    pcMsg1_06,
    pcMsg1_16,
    pcMsg1_26,
    pcMsg1_07,
    pcMsg1_17,
    pcMsg1_27,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
    pcMsg1_01,
};

ccEvMsgData pcMsg2_00[1] = {
    { 0x100, 0, "Ey, ¿cómo va eso?" },
};

ccEvMsgData pcMsg2_10[2] = {
    { 0x1, 0, "Ey, ¿qué te parece mi acento\0inglés?" },
    { 0, 0, "Dis is a pain. ¿Qué tal te suena?" },
};

ccEvMsgData pcMsg2_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg2_01[1] = {
    { 0, 0, "Eres un novato, ¿verdad?\0Lo noto en tu forma de moverte." },
};

ccEvMsgData pcMsg2_11[2] = {
    { 0x1, 0, "Ey, ¿ves mucho anime?\0Yo solo de vez en cuando.\0" },
    { 0, 0, "¿Viste \"Supernova\" esta semana?\0¡Es la leche! ¿Es Kaneto Shiozame\0el que dobla al capitán?" },
};

ccEvMsgData pcMsg2_21[1] = {
    { 0, 0, "Voy a aprender más inglés, ya que\0quiero hablar en línea\0con extranjeros." },
};

ccEvMsgData pcMsg2_02[1] = {
    { 0, 0, "Eres un novato, ¿verdad?\0Lo noto en tu forma de moverte." },
};

ccEvMsgData pcMsg2_12[2] = {
    { 0x1, 0, "Ey, ¿ves mucho anime?\0Yo solo de vez en cuando.\0" },
    { 0, 0, "¿Viste \"Magical Miss Nova\"?\0Me encanta cómo dice \"Bippity\0bop\" cuando lanza hechizos." },
};

ccEvMsgData pcMsg2_22[2] = {
    { 0x1, 0, "Mi inglés está mejorando.\0¡Escucha!" },
    { 0, 0, "Am I a flower? Yes. I am. ¿Lo ves?\0Perfecto." },
};

ccEvMsgData pcMsg2_03[1] = {
    { 0, 0, "¿Recuerdas la última caída del\0servidor? No pulses el botón de\0reinicio y mantén la calma." },
};

ccEvMsgData pcMsg2_13[2] = {
    { 0x1, 0, "Ey, ¿ves mucho anime?\0Yo solo de vez en cuando.\0" },
    { 0, 0, "Estaba viendo \"Novamon\" durante\0la caída, así que no me pasó nada.\0\0" },
};

ccEvMsgData pcMsg2_23[1] = {
    { 0, 0, "Creo que sería mejor estudiar\0en el extranjero.\0" },
};

ccEvMsgData pcMsg2_04[1] = {
    { 0, 0, "Ey, pareces un poco pálido... Es\0broma, estamos en el juego. =)\0" },
};

ccEvMsgData pcMsg2_14[2] = {
    { 1, 0, "Hubo prórroga en el partido de\0béisbol, así que me perdí \"Space\0Ship Super Nova\".\0" },
    { 0, 0, "En fin. Hachiro hizo un Home Run,\0así que no importa.\0\0" },
};

ccEvMsgData pcMsg2_24[2] = {
    { 1, 0, "Intento aprender inglés, así que\0he visto algunas telecomedias,\0pero no entiendo dónde está la" },
    { 0, 0, "gracia. ¿Será una cosa cultural?" },
};

ccEvMsgData pcMsg2_05[1] = {
    { 0, 0, "Todo está volviéndose loco. Quizá \0tú también deberías abandonar." },
};

ccEvMsgData pcMsg2_15[2] = {
    { 1, 0, "Ey, ¡¿no te parece genial la serie\0\"New Generation Novangelion\"?!" },
    { 0, 0, "¡Me encanta la animación japonesa!" },
};

ccEvMsgData pcMsg2_25[2] = {
    { 1, 0, "Ya empiezo a coger las\0telecomedias, pero...\0\0" },
    { 0, 0, "¡Aún no entiendo las\0bombillas!\0" },
};

ccEvMsgData pcMsg2_06[1] = {
    { 0, 0, "¿Lo oíste? Dicen que hay hackers\0detrás de los últimos problemas." },
};

ccEvMsgData pcMsg2_16[2] = {
    { 1, 0, "¿Has oído algo?\0" },
    { 0, 0, "Shiosame, el que dobla al capitán\0en \"Space Ship Super Nova\",\0ha fallecido." },
};

ccEvMsgData pcMsg2_26[2] = {
    { 1, 0, "El otro día grité \"I am a Hacker!\"\0para practicar mi inglés, y casi\0borran mi cuenta." },
    { 0, 0, "solo lo dije porque la gente\0estaba hablando de eso. ¿Qué \0significa, para empezar?" },
};

ccEvMsgData pcMsg2_07[2] = {
    { 0x1, 0, "¿Umm? Qué aspecto tan fresco.\0¿Te ha pasado algo bueno?" },
    { 0, 0, "Sí, claro... Es el juego... =)\0\0" },
};

ccEvMsgData pcMsg2_17[2] = {
    { 0x1, 0, "Están analizando la voz del Sr.\0Shiosame para \"Space Ship Super\0Nova\"." },
    { 0, 0, "El Sr. Shiosame es el único que\0podría doblar al capitán, así que\0es totalmente genial." },
};

ccEvMsgData pcMsg2_27[2] = {
    { 0x1, 0, "¡He conseguido un amigo en los\0Estados Unidos! ¡Espero que\0ahora mejore mi inglés!" },
    { 0, 0, "Bueno, solo hablamos de anime.\0Estamos hechos unos otakus. ;-)\0\0" },
};

ccEvMsgData* pcMsg2[48] = {
    pcMsg2_00,
    pcMsg2_10,
    pcMsg2_20,
    pcMsg2_01,
    pcMsg2_11,
    pcMsg2_21,
    pcMsg2_02,
    pcMsg2_12,
    pcMsg2_22,
    pcMsg2_03,
    pcMsg2_13,
    pcMsg2_23,
    pcMsg2_04,
    pcMsg2_14,
    pcMsg2_24,
    pcMsg2_05,
    pcMsg2_15,
    pcMsg2_25,
    pcMsg2_06,
    pcMsg2_16,
    pcMsg2_26,
    pcMsg2_07,
    pcMsg2_17,
    pcMsg2_27,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
    pcMsg2_01,
};

ccEvMsgData pcMsg3_00[1] = {
    { 0x100, 0, "Ojalá encontrara buenos objetos...\0\0" },
};

ccEvMsgData pcMsg3_10[1] = {
    { 0, 0, "Cuando oyes hablar de incidentes\0desgraciados, ¿no te sientes\0afortunado de estar aquí?" },
};

ccEvMsgData pcMsg3_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg3_01[1] = {
    { 0, 0, "Nunca he tenido suerte... parece\0que ocurre lo mismo con la zonas." },
};

ccEvMsgData pcMsg3_11[1] = {
    { 0, 0, "Hoy me pasó algo espeluznante.\0" "50 gatos negros aparecieron ante\0mí y se me quedaron mirando. ¿Qué " },
};

ccEvMsgData pcMsg3_21[2] = {
    { 0x1, 0, "te parece? ¿... ? ¡Ey! ¡Tienes\0algo en el hombro!" },
    { 0, 0, "¿Qué? ¡No, no he visto nada\0parecido a guerreros fantasmas!" },
};

ccEvMsgData pcMsg3_02[2] = {
    { 0x1, 0, "El único objeto raro que tengo..." },
    { 0, 0, "Me lo dio Orca... Me pregunto\0cómo le irá..." },
};

ccEvMsgData pcMsg3_12[2] = {
    { 0x1, 0, "Creo que soy una de esas chicas\0sobre las que pesa una maldición\0o algo, ¿sabes?" },
    { 0, 0, "Sí, eso es. Me pregunto qué será \0lo próximo que ocurra." },
};

ccEvMsgData pcMsg3_22[2] = {
    { 0x1, 0, "¿Sabes qué? Solo entre tú y yo...\0En ocasiones... veo muertos..." },
    { 0, 0, "¡¡¡Hay una chica con la cara\0blanca detrás de ti!!!\0\0" },
};

ccEvMsgData pcMsg3_03[1] = {
    { 0, 0, "Perdí mi objeto raro cuando se\0cayó el servidor... Mi mala suerte\0no tiene fin..." },
};

ccEvMsgData pcMsg3_13[1] = {
    { 0, 0, "¡Espero que el servidor no se\0cayera por mi mala suerte! ¡Oye,\0¿¡por qué miras a otro lado!?" },
};

ccEvMsgData pcMsg3_23[2] = {
    { 1, 0, "Solo entre tú y yo...\0En ocasiones... veo fantasmas..." },
    { 0, 0, "Por ejemplo, veo una estatua\0detrás de ti. ¿Qué querrá decir?" },
};

ccEvMsgData pcMsg3_04[1] = {
    { 0, 0, "Quizá encuentre cosas nuevas en\0el Servidor \x83\xA9... Uh... sí, eso\0es..." },
};

ccEvMsgData pcMsg3_14[2] = {
    { 1, 0, "Todos los platos de mi casa son de\0plástico." },
    { 0, 0, "Si fueran normales los rompería.\0Es uno de esos\0\"presentimientos\", ¿sabes?" },
};

ccEvMsgData pcMsg3_24[2] = {
    { 1, 0, "Las luces de Carmina Gadelica\0son muy hermosas. Son como\0joyas en el cielo." },
    { 0, 0, "Son demasiado brillantes para mí." },
};

ccEvMsgData pcMsg3_05[1] = {
    { 0, 0, "Me llaman \"Lady Desdichas\".\0Solo he tenido suerte en...\0coger una intoxicación..." },
};

ccEvMsgData pcMsg3_15[2] = {
    { 1, 0, "Ninguno de mis zapatos tiene\0cordones." },
    { 0, 0, "Por algún motivo se me rompen\0siempre los cordones." },
};

ccEvMsgData pcMsg3_25[2] = {
    { 1, 0, "Una vez conocí a alguien y\0estuvimos jugando juntos casi\0hasta el amanecer." },
    { 0, 0, "Pero todo el mundo me dice que ese\0día el servidor estaba caído y que\0es imposible que jugara." },
};

ccEvMsgData pcMsg3_06[1] = {
    { 0, 0, "Los virus me dan mucho miedo...\0" },
};

ccEvMsgData pcMsg3_16[2] = {
    { 1, 0, "Recibo unos 10 correos al día,\0y por los menos 4 llevan algún\0archivo adjunto." },
    { 0, 0, "Así que debería estar preparada.\0\0\0" },
};

ccEvMsgData pcMsg3_26[2] = {
    { 1, 0, "Esto es solo entre tú y yo, pero\0el otro día me quedé dormida\0mientras jugaba." },
    { 0, 0, "Desperté y pedí perdón, pero mis\0amigos dijeron: \"¿Qué? ¡Estabas\0jugando bien!\" Qué fuerte..." },
};

ccEvMsgData pcMsg3_07[2] = {
    { 0x1, 0, "¡¡Mira esto!! ¡Pese a mi horrible\0suerte conseguí un objeto raro!" },
    { 0, 0, "¡¡Ya no pueden llamarme \"Lady\0Desdichas\"!!" },
};

ccEvMsgData pcMsg3_17[2] = {
    { 0x1, 0, "Oh, antes solo me llegaba spam,\0¡pero están empezándome a llegar\0también correos con premio!" },
    { 0, 0, "¡Gané un PC nuevo por solo 200 $!\0\0\0" },
};

ccEvMsgData pcMsg3_27[2] = {
    { 0x1, 0, "Oh, el otro día hice una amiga.\0Es la chica de la falda roja que\0está siempre mirándome." },
    { 0, 0, "¿Qué? ¿Un fantasma? ¡Esas cosas\0no existen! Oh, espera. Estoy en\0el tercer piso... ¿Uh?" },
};

ccEvMsgData* pcMsg3[48] = {
    pcMsg3_00,
    pcMsg3_10,
    pcMsg3_20,
    pcMsg3_01,
    pcMsg3_11,
    pcMsg3_21,
    pcMsg3_02,
    pcMsg3_12,
    pcMsg3_22,
    pcMsg3_03,
    pcMsg3_13,
    pcMsg3_23,
    pcMsg3_04,
    pcMsg3_14,
    pcMsg3_24,
    pcMsg3_05,
    pcMsg3_15,
    pcMsg3_25,
    pcMsg3_06,
    pcMsg3_16,
    pcMsg3_26,
    pcMsg3_07,
    pcMsg3_17,
    pcMsg3_27,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
    pcMsg3_01,
};

ccEvMsgData pcMsg4_00[1] = {
    { 0x100, 0, "¡Ey, ey! ¿Estás pasándolo bien?\0" },
};

ccEvMsgData pcMsg4_10[1] = {
    { 0, 0, "¡Ey! ¡Tú no eres la hechicera! Me\0confundí por tu color rojo. Lo\0siento, pero me voy." },
};

ccEvMsgData pcMsg4_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg4_01[1] = {
    { 0, 0, "¡¡Este juego es taaaaaan genial!!\0¿Qué? No, no soy uno de los\0programadores. =)\0" },
};

ccEvMsgData pcMsg4_11[1] = {
    { 0, 0, "¡Este juego se sale! ¡La historia\0y el diseño son la bomba!" },
};

ccEvMsgData pcMsg4_21[1] = {
    { 0, 0, "Saluda a Piros por mí." },
};

ccEvMsgData pcMsg4_02[1] = {
    { 0, 0, "¡El selector de zonas al azar es\0la repera! ¡Es súper emocionante!" },
};

ccEvMsgData pcMsg4_12[2] = {
    { 0x1, 0, "La última vez jugué con una chica,\0y parecía tan real..." },
    { 0, 0, "Parecía un encuentro predestinado.\0\0" },
};

ccEvMsgData pcMsg4_22[2] = {
    { 0x1, 0, "Me salió un sarpullido muy raro la\0semana pasada. Fui al doctor y\0era una picadura de insecto." },
    { 0, 0, "Vigila por dónde vas, amigo." },
};

ccEvMsgData pcMsg4_03[1] = {
    { 0, 0, "¿Se cayó el servidor? Es igual.\0¡¡Me parece bien!!" },
};

ccEvMsgData pcMsg4_13[1] = {
    { 0, 0, "El hecho de que el servidor se\0caiga es emocionante. ¡¿No lo\0entiendes, tío?!" },
};

ccEvMsgData pcMsg4_23[1] = {
    { 0, 0, "Qué agobio. Se me están acumulando\0los deberes, pero prefiero jugar a\0\"The World\"..." },
};

ccEvMsgData pcMsg4_04[1] = {
    { 0, 0, "¡Yuju! ¡Abren el servidor \x83\xA9!\0¡Las cosas se ponen interesantes!\0" },
};

ccEvMsgData pcMsg4_14[2] = {
    { 1, 0, "Pareces jugar mucho con chicas,\0pero esto es un juego en línea,\0así que podrían no ser chicas." },
    { 0, 0, "No es por presumir, ¡pero la chica\0con la que juego es sacerdotisa\0en la vida real!" },
};

ccEvMsgData pcMsg4_24[1] = {
    { 0, 0, "¡Me pongo tan nervioso cuando voy\0a Carmina Gadelica! Ey, no tengo\0motivos ocultos ni nada parecido." },
};

ccEvMsgData pcMsg4_05[1] = {
    { 0, 0, "Sí, parece que las cosas van mal.\0¡Pero oye, es parte de la\0diversión!" },
};

ccEvMsgData pcMsg4_15[1] = {
    { 0, 0, "¡Aunque se acabe el mundo, puedo\0vivir mientras tenga a la\0sacerdotisa!\0" },
};

ccEvMsgData pcMsg4_25[2] = {
    { 1, 0, "¡Han eliminado mi cuenta por\0algún motivo!" },
    { 0, 0, "¡Hice una cuenta de repuesto por\0si pasaba algo así, pero no puedo\0creerlo!" },
};

ccEvMsgData pcMsg4_06[1] = {
    { 0, 0, "¿Virus? ¿Hackers? ¡¿Qué más da?!\0¡¡Lo hace todo más interesante!!" },
};

ccEvMsgData pcMsg4_16[1] = {
    { 0, 0, "¡Si el hacker es una sacerdotisa,\0la perdonaría! ¡¿No sería genial\0una hacker sacerdotisa?!" },
};

ccEvMsgData pcMsg4_26[1] = {
    { 0, 0, "¡Esto no es un error! ¡Solo\0son patrones bonitos!" },
};

ccEvMsgData pcMsg4_07[1] = {
    { 0, 0, "Cuanta más gente juega, más\0divertido se hace el juego." },
};

ccEvMsgData pcMsg4_17[2] = {
    { 1, 0, "Conocí en la vida real a la chica\0que es sacerdotisa.\0\0" },
    { 0, 0, "¡Lo siento, estaba equivocado!\0\0" },
};

ccEvMsgData pcMsg4_27[1] = {
    { 0, 0, "¡Detesto que me hablen en lenguaje\0arcaico! ¡Me pone de los nervios!\0\0" },
};

ccEvMsgData* pcMsg4[48] = {
    pcMsg4_00,
    pcMsg4_10,
    pcMsg4_20,
    pcMsg4_01,
    pcMsg4_11,
    pcMsg4_21,
    pcMsg4_02,
    pcMsg4_12,
    pcMsg4_22,
    pcMsg4_03,
    pcMsg4_13,
    pcMsg4_23,
    pcMsg4_04,
    pcMsg4_14,
    pcMsg4_24,
    pcMsg4_05,
    pcMsg4_15,
    pcMsg4_25,
    pcMsg4_06,
    pcMsg4_16,
    pcMsg4_26,
    pcMsg4_07,
    pcMsg4_17,
    pcMsg4_27,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
    pcMsg4_01,
};

ccEvMsgData pcMsg5_00[1] = {
    { 0x100, 0, "... ...\0\0" },
};

ccEvMsgData pcMsg5_10[1] = {
    { 0, 0, "Uh... .Vuel... ve..a...\0... ralen... ti... zarse...\0Lue... go... ha... blamos... ." },
};

ccEvMsgData pcMsg5_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg5_01[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... Lo siento... conexión lenta...\0" },
};

ccEvMsgData pcMsg5_11[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Eh, se supone que tengo\0banda ancha..." },
};

ccEvMsgData pcMsg5_21[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "¿Pue... do... a... yudar... te?\0Lo sien... to... se va a...\0colgar... otra... vez." },
};

ccEvMsgData pcMsg5_02[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... Mi conexión... es tan lenta...\0... No... me hables...\0demasiado..." },
};

ccEvMsgData pcMsg5_12[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Hum... espera... ¿Puedes... verme?\0Esto es... tan... lento..." },
};

ccEvMsgData pcMsg5_22[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "¿Qué... significa... PING... 3000?" },
};

ccEvMsgData pcMsg5_03[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... ¿Se ha caído el servidor? A mí \0me pasa... todos los días...\0... jajajajajaja... =(" },
};

ccEvMsgData pcMsg5_13[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Uh... lo siento... Se colgó...\0así que tuve... que...\0reiniciar..." },
};

ccEvMsgData pcMsg5_23[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "¿Parezco... caminar...\0normalmente? Tengo la... sensación\0de... teletransportarme..." },
};

ccEvMsgData pcMsg5_04[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... El Servidor \x83\xA9... está abierto...\0he tardado... 20 minutos... en\0recibir ese... correo..." },
};

ccEvMsgData pcMsg5_14[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Por algún... motivo, \"The World\"\0... se come... mi memoria... De...\0bería llamar a la... CC... Corp...\0" },
};

ccEvMsgData pcMsg5_24[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Hay más... gente en los... nuevos\0... servidores... así que va...\0más lento... de lo normal..." },
};

ccEvMsgData pcMsg5_05[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "... qué cosa... más rara..." },
};

ccEvMsgData pcMsg5_15[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "El servicio al... cliente... de CC\0Corp... dice que... no saben...\0......... ." },
};

ccEvMsgData pcMsg5_25[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "... Se cuelga... siempre que...\0lucho con... monstruos...\0así que mi nivel... no subirá..." },
};

ccEvMsgData pcMsg5_06[2] = {
    { 1, 0, "........." },
    { 0, 0, "Los hackers dan... mucho miedo..." },
};

ccEvMsgData pcMsg5_16[2] = {
    { 1, 0, "........." },
    { 0, 0, "Creo que... me desconec... taré...\0antes de que... acabe... la\0descarga... del virus..." },
};

ccEvMsgData pcMsg5_26[2] = {
    { 1, 0, "........." },
    { 0, 0, "... Seguro que... los hackers...\0tienen conexiones... estupendas..." },
};

ccEvMsgData pcMsg5_07[1] = {
    { 0, 0, "¡No puedo creer lo genial que\0te sientes al hablar a esta\0velocidad. ¡¡Al fin soy libre!!" },
};

ccEvMsgData pcMsg5_17[1] = {
    { 0, 0, "Creo que estoy perdiendo la\0forma porque me paso el día\0jugando..." },
};

ccEvMsgData pcMsg5_27[2] = {
    { 1, 0, ".................. ........." },
    { 0, 0, "... Oh, ya se arregló. ¡A veces se\0ralentiza, pero va mucho mejor\0que antes!" },
};

ccEvMsgData* pcMsg5[48] = {
    pcMsg5_00,
    pcMsg5_10,
    pcMsg5_20,
    pcMsg5_01,
    pcMsg5_11,
    pcMsg5_21,
    pcMsg5_02,
    pcMsg5_12,
    pcMsg5_22,
    pcMsg5_03,
    pcMsg5_13,
    pcMsg5_23,
    pcMsg5_04,
    pcMsg5_14,
    pcMsg5_24,
    pcMsg5_05,
    pcMsg5_15,
    pcMsg5_25,
    pcMsg5_06,
    pcMsg5_16,
    pcMsg5_26,
    pcMsg5_07,
    pcMsg5_17,
    pcMsg5_27,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
    pcMsg5_01,
};

ccEvMsgData pcMsg6_00[1] = {
    { 0x100, 0, "¡Buenos días! ¿Qué tal?" },
};

ccEvMsgData pcMsg6_10[1] = {
    { 0, 0, "¡Ey, acaba de llegarme un mensaje\0de Ushiwaka! Tengo que irme.\0\0" },
};

ccEvMsgData pcMsg6_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg6_01[1] = {
    { 0, 0, "¡Los Blandidores son lentos! Debí \0escoger un Hoja Doble." },
};

ccEvMsgData pcMsg6_11[1] = {
    { 0, 0, "Bien pensado, Benkei usaba una\0lanza, no un hacha... Voy a\0rehacer mi personaje." },
};

ccEvMsgData pcMsg6_21[1] = {
    { 0, 0, "¿Vas a darme ese objeto?\0Soy Benkei; Sabes que colecciono\0armas, ¿no?\0" },
};

ccEvMsgData pcMsg6_02[1] = {
    { 0, 0, "¡Los Blandidores son lentos! Debí \0escoger un Hoja Doble." },
};

ccEvMsgData pcMsg6_12[1] = {
    { 0, 0, "Tengo un amigo llamado Ushiwaka\0que es LO MÁS. Ojalá pudiera\0ser como él." },
};

ccEvMsgData pcMsg6_22[1] = {
    { 0, 0, "Mucha gente me da objetos, pero\0son todos inútiles." },
};

ccEvMsgData pcMsg6_03[2] = {
    { 0x1, 0, "No puedes atacar a los fantasmas." },
    { 0, 0, "Debería haber traído magia...\0\0\0" },
};

ccEvMsgData pcMsg6_13[1] = {
    { 0, 0, "Cuando hablé con Hayate, me dijo\0que los Blandidores de Hacha\0molan. Sí, son poderosos, pero...\0" },
};

ccEvMsgData pcMsg6_23[1] = {
    { 0, 0, "Conseguí uno fantástico en un\0cofre, pero lo dejé en el almacén\0porque no podía llevarlo." },
};

ccEvMsgData pcMsg6_04[2] = {
    { 0x1, 0, "Una tolerancia alta de \"Cuerpo\"\0no detiene \"sueño\" ni\"amuleto\".\0" },
    { 0, 0, "Espero que mi tolerancia de\0\"Espíritu\" aumente..." },
};

ccEvMsgData pcMsg6_14[2] = {
    { 0x1, 0, "Aunque soy un personaje de\0videojuego, tengo un punto\0débil como el verdadero Benkei." },
    { 0, 0, "Creo que puedo haber cateado\0esta evaluación." },
};

ccEvMsgData pcMsg6_24[2] = {
    { 0x1, 0, "Colecciono armas, como el\0personaje real, pero él cogía\0las de sus enemigos." },
    { 0, 0, "Pero en esta versión de\0\"The World\" no puedes matar.\0\0" },
};

ccEvMsgData pcMsg6_05[2] = {
    { 0x1, 0, "Mis protecciones son de \"Fuego\"\0" },
    { 0, 0, "... pero no sirvieron de nada con\0el Dalaigon... quizá incremente el\0\"Agua\" esta vez..." },
};

ccEvMsgData pcMsg6_15[2] = {
    { 0x1, 0, "¡No suspendí los exámenes! Aunque\0estuvo cerca. :-)" },
    { 0, 0, "Si hubiera suspendido mi madre me\0habría quitado el juego, ¡pero\0ahora puedo jugar libremente!" },
};

ccEvMsgData pcMsg6_25[2] = {
    { 0x1, 0, "Ya tengo una colección muy buena\0de armas. Me pregunto cuánto\0dinero podría sacar..." },
    { 0, 0, "¡Uf! ¡No debería pensar estas\0cosas!" },
};

ccEvMsgData pcMsg6_06[2] = {
    { 0x1, 0, "Tenía todos los ataques, pero no\0podía curar a nadie y lo dejamos." },
    { 0, 0, "Es fundamental poder curar." },
};

ccEvMsgData pcMsg6_16[2] = {
    { 0x1, 0, "Ushiwaka llega tarde... Le estoy\0esperando pero aún no ha\0venido a casa." },
    { 0, 0, "¿Se habrá asustado? ¡Nunca\0será mi rival si se asusta por\0algo así!" },
};

ccEvMsgData pcMsg6_26[2] = {
    { 0x1, 0, "La gente me ha estado dando\0buenas armas desde el lío\0en la ciudad." },
    { 0, 0, "También corre un rumor muy raro.\0¡Me pregunto si la gente va a\0abandonar! En fin." },
};

ccEvMsgData pcMsg6_07[1] = {
    { 0, 0, "Los Blandidores de Hacha son\0lentos, pero realmente fiables." },
};

ccEvMsgData pcMsg6_17[1] = {
    { 0, 0, "¡Benkei tiene la fuerza y Ushiwaka\0las técnicas! ¡Somos tan buenos\0como esos tipos Azules!" },
};

ccEvMsgData pcMsg6_27[1] = {
    { 0, 0, "Ah, y tengo 100 armas, pero ahora\0mi inventario está a tope.\0¿Qué hago?" },
};

ccEvMsgData* pcMsg6[48] = {
    pcMsg6_00,
    pcMsg6_10,
    pcMsg6_20,
    pcMsg6_01,
    pcMsg6_11,
    pcMsg6_21,
    pcMsg6_02,
    pcMsg6_12,
    pcMsg6_22,
    pcMsg6_03,
    pcMsg6_13,
    pcMsg6_23,
    pcMsg6_04,
    pcMsg6_14,
    pcMsg6_24,
    pcMsg6_05,
    pcMsg6_15,
    pcMsg6_25,
    pcMsg6_06,
    pcMsg6_16,
    pcMsg6_26,
    pcMsg6_07,
    pcMsg6_17,
    pcMsg6_27,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
    pcMsg6_01,
};

ccEvMsgData pcMsg7_00[1] = {
    { 0x100, 0, "Buenas noches. ¿Qué tal?" },
};

ccEvMsgData pcMsg7_10[1] = {
    { 0, 0, "¿Qué? ¡¿Oigo un grito de socorro?!\0La bella Hoja Doble Hayate va en\0camino. ¡Aguarda!" },
};

ccEvMsgData pcMsg7_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg7_01[1] = {
    { 0, 0, "Los Hoja Doble son débiles. ¡Debí \0escoger Espada Pesada!" },
};

ccEvMsgData pcMsg7_11[2] = {
    { 0x1, 0, "Hoja Doble Rugiente, ¡Rayo Hayate!\0¡Ahora debes enfrentarte a mí, la\0bella princesa guerrera, Hayate!" },
    { 0, 0, "¡Oh! ¡¿Cuánto tiempo\0llevas ahí?!" },
};

ccEvMsgData pcMsg7_21[2] = {
    { 0x1, 0, "¡Eh, espera un segundo!\0¡Nunca he visto ese arma!" },
    { 0, 0, "Oh... espera. Ya sé... ¿No te\0gustaría tener algo\0más poderoso?\0" },
};

ccEvMsgData pcMsg7_02[1] = {
    { 0, 0, "Los Hoja Doble son débiles. ¡Debí \0escoger Espada Pesada!" },
};

ccEvMsgData pcMsg7_12[2] = {
    { 0x1, 0, "Quiero causar impacto cuando\0haga una aparición..." },
    { 0, 0, "Pero debo subir de nivel antes de\0intentar algo estúpido... De lo\0contrario será muy embarazoso." },
};

ccEvMsgData pcMsg7_22[2] = {
    { 0x1, 0, "¡Eh, espera un segundo!\0¡Nunca he visto esa arma!" },
    { 0, 0, "¿Dónde lo conseguiste? ¡Yo también\0quiero! ¡Ja ja ja!" },
};

ccEvMsgData pcMsg7_03[2] = {
    { 0x1, 0, "Las técnicas mágicas no funcionan\0muy bien en los Gólems..." },
    { 0, 0, "Debería haber potenciado las\0técnicas de ataque." },
};

ccEvMsgData pcMsg7_13[1] = {
    { 0, 0, "Cuando hablaba con Benkei, los\0dos teníamos envidia del tipo\0de personaje del otro...\0" },
};

ccEvMsgData pcMsg7_23[2] = {
    { 0x1, 0, "¡Oye, ¿tienes una nueva arma?!\0\0" },
    { 0, 0, "¡¿Cómo has conseguido tantas armas\0en tan poco tiempo?!" },
};

ccEvMsgData pcMsg7_04[2] = {
    { 0x1, 0, "Incluso con una alta tolerancia de\0espíritu, soy muy vulnerable a\0\"veneno\" y \"parálisis\"." },
    { 0, 0, "¡Argh! ¿Cómo puedo aumentar la\0tolerancia del cuerpo?" },
};

ccEvMsgData pcMsg7_14[2] = {
    { 0x1, 0, "¡Si tienes algún problema, dímelo\0y la Bella Guerrera Hayate lo\0arreglará!" },
    { 0, 0, "Oh, pero pareces más fuerte que\0yo. Contaré contigo cuando esté \0en problemas." },
};

ccEvMsgData pcMsg7_24[1] = {
    { 0, 0, "¿Cuál es la mejor arma para Hoja\0Doble en el Servidor \x83\xA9? ¡Esta\0vez la conseguiré la primera!" },
};

ccEvMsgData pcMsg7_05[2] = {
    { 0x1, 0, "¡¡Maldición!! Las técnicas de las\0protecciones de elemento\0\"Water\" fueron inútiles..." },
    { 0, 0, "... contra el Hidrosaurio. Volveré \0con el elemento \"Fuego\" para\0vengarme." },
};

ccEvMsgData pcMsg7_15[2] = {
    { 0x1, 0, "El otro día, como buena heroína,\0intenté ayudar a algunas personas." },
    { 0, 0, "¡Pero los monstruos eran\0realmente difíciles y morí!\0¡Debo hacerme más fuerte!" },
};

ccEvMsgData pcMsg7_25[1] = {
    { 0, 0, "¿Cómo? ¿De dónde sacaste esa arma?\0¡Abro todos los cofres que veo,\0pero nunca la había visto!\0" },
};

ccEvMsgData pcMsg7_06[2] = {
    { 0x1, 0, "Yo tenía mucha técnicas curativas,\0pero nos rodearon y eso significó \0el FIN DEL JUEGO..." },
    { 0, 0, "Eso demuestra que se necesitan\0ataques que metan caña\0de verdad." },
};

ccEvMsgData pcMsg7_16[1] = {
    { 0, 0, "¡Hoja Doble, Justicia Hayate!\0¡Bella Guerrera Hayate!" },
};

ccEvMsgData pcMsg7_26[2] = {
    { 0x1, 0, "¡Espera un minuto!\0¡Nunca he visto esa arma!" },
    { 0, 0, "¡Tienes muchas armas distintas!\0Estoy asombrada. ¡Dame todas\0las que no necesites! ;)" },
};

ccEvMsgData pcMsg7_07[1] = {
    { 0, 0, "Los Hoja Doble don débiles,\0¡pero tienen velocidad!" },
};

ccEvMsgData pcMsg7_17[2] = {
    { 1, 0, "¡Estoy mejorando como heroína!\0¡Bella Guerrera Hayate!" },
    { 0, 0, "Hum... Ahora quizá debería formar\0un equipo. ¡Seré el Ranger Rojo!\0\0" },
};

ccEvMsgData pcMsg7_27[2] = {
    { 1, 0, "Oye, ¿no es esa una de las armas\0más poderosas de los Hoja Doble?\0¡Eres realmente asombroso!" },
    { 0, 0, "¡Oh, lo siento! No debería\0hablarte así." },
};

ccEvMsgData* pcMsg7[48] = {
    pcMsg7_00,
    pcMsg7_10,
    pcMsg7_20,
    pcMsg7_01,
    pcMsg7_11,
    pcMsg7_21,
    pcMsg7_02,
    pcMsg7_12,
    pcMsg7_22,
    pcMsg7_03,
    pcMsg7_13,
    pcMsg7_23,
    pcMsg7_04,
    pcMsg7_14,
    pcMsg7_24,
    pcMsg7_05,
    pcMsg7_15,
    pcMsg7_25,
    pcMsg7_06,
    pcMsg7_16,
    pcMsg7_26,
    pcMsg7_07,
    pcMsg7_17,
    pcMsg7_27,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
    pcMsg7_01,
};

ccEvMsgData pcMsg8_00[1] = {
    { 0x100, 0, "¡Qué pacha!\0" },
};

ccEvMsgData pcMsg8_10[1] = {
    { 0, 0, "Te van los chismes, ¿no, chavalín?\0Pues vas a flipar con lo que van a\0soplarme dentro de ná." },
};

ccEvMsgData pcMsg8_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg8_01[2] = {
    { 0x1, 0, "¡Qué diferencia tener internet\0a toda velocidad! Creí que ni el\0parche lo arreglaría." },
    { 0, 0, "Pero CC hace un trabajo muy bueno." },
};

ccEvMsgData pcMsg8_11[1] = {
    { 0, 0, "¡Qué intenso! Para mí eso es como\0un combo de 100 golpes." },
};

ccEvMsgData pcMsg8_21[1] = {
    { 0, 0, "Tengo dudas sobre el nuevo presi.\0Parece que sabe lo que hace, pero\0no creo que arregle lo del GDO." },
};

ccEvMsgData pcMsg8_02[2] = {
    { 0x1, 0, "Ese de \x83\xB0 que estaba contra ambos,\0el del los Cielos y el del Mar\0 Azul..." },
    { 0, 0, "Oí que estaba muy excitado.\0Bueno, es solo un rumor." },
};

ccEvMsgData pcMsg8_12[2] = {
    { 0x1, 0, "¿Viste la Game Weekly? ¡Qué asco!\0Por eso odio la generación BQ." },
    { 0, 0, "Eso es lo que pasa cuando lanzas\0rayos a la gente todo el rato.\0" },
};

ccEvMsgData pcMsg8_22[1] = {
    { 0, 0, "Han vuelto a atracar al jefe de la\0Jyoto Elec. ¡¿Ese necio lleva casi\0un millón de $ en su maletín?!" },
};

ccEvMsgData pcMsg8_03[1] = {
    { 0, 0, "Sobre lo de antes... He oído que\0un par de tipos del equipo de\0mantenimiento desaparecieron." },
};

ccEvMsgData pcMsg8_13[1] = {
    { 0, 0, "¿Y qué más está pasando?\0¡¿Tienes ya mucha pasta?!\0Sí, apuesto a que sí." },
};

ccEvMsgData pcMsg8_23[1] = {
    { 0, 0, "¡Madame Cobalt no aparenta 95\0para nada! Supongo que toda esa\0cirugía sirvió de algo..." },
};

ccEvMsgData pcMsg8_04[2] = {
    { 0x1, 0, "Si \x83\xA9 está abierto, deben haber\0intensificado el NEL. Ey, sale a\0a la venta en dos meses." },
    { 0, 0, "No importa lo bien que conozcas\0el PA, no empezarían solo con\0una J, ¿no?" },
};

ccEvMsgData pcMsg8_14[2] = {
    { 0x1, 0, "El otro día fui al Comiket.\0¡\"Studio Red Frog\" tenía una\0cola enorme y vendieron todo!" },
    { 0, 0, "¡Fíjate, vendieron 10000 copias\0en una hora! Yo tengo una,\0¡y es genial!" },
};

ccEvMsgData pcMsg8_24[2] = {
    { 0x1, 0, "Va a salir este mes en\0\"Flesh!\", ¡pero Kaki y Sawa\0están liados!" },
    { 0, 0, "¡Estoy totalmente deprimida!\0No creo que lo supere.\0\0" },
};

ccEvMsgData pcMsg8_05[2] = {
    { 0x1, 0, "Hay unos tipos algo siniestros\0tras la Corp. CC, ¿pero la mitad\0no apoya a W de todos modos?" },
    { 0, 0, "No se llevan muy bien con los\0'insignias blancas.' Apuesto\0a que ya se han cargado a 2 o 3..." },
};

ccEvMsgData pcMsg8_15[2] = {
    { 0x1, 0, "¡La revista que conseguí ayer\0es increíble! ¡Ya dan 500 $ por\0ella en una subasta de internet!" },
    { 0, 0, "Supongo que todo el mundo está \0entusiasmado con ella. De verdad." },
};

ccEvMsgData pcMsg8_25[2] = {
    { 0x1, 0, "¡La novela \"Lazos de Sangre\" ha\0vendido más de 5 millones, y\0George Stevens hará una película!" },
    { 0, 0, "Antes el autor era desconocido.\0Esto sí que es el sueño americano.\0" },
};

ccEvMsgData pcMsg8_06[2] = {
    { 0x1, 0, "Los de Seguridad deben estar\0desconsolados, con Ice y PD\0fuera de circulación..." },
    { 0, 0, "Seguro que añoran los días de los\0\"firewalls\"..." },
};

ccEvMsgData pcMsg8_16[1] = {
    { 0, 0, "¡Para conseguir a Shira en \"Diario\0Centelleante\", tienes que bailar\0samba en la escuela a las 5!" },
};

ccEvMsgData pcMsg8_26[1] = {
    { 0, 0, "¡Appelly ha acercado su lunar a\0los labios con cirugía! ¡Es lo\0más!" },
};

ccEvMsgData pcMsg8_07[1] = {
    { 0, 0, "¿Una fracto fusión? Lo suponía..." },
};

ccEvMsgData pcMsg8_17[2] = {
    { 1, 0, "¿Leíste la Game 2? ¡Adoro a\0Hijiki de \"Diario Centelleante 2\"!\0\0" },
    { 0, 0, "¡La almohada de Shira estaba a\0" "2000 $ en la página de subastas!\0" },
};

ccEvMsgData pcMsg8_27[1] = {
    { 0, 0, "¡Tetsuko se está dejando\0el pelo tan largo! Me pregunto\0por qué hace eso." },
};

ccEvMsgData* pcMsg8[45] = {
    pcMsg8_00,
    pcMsg8_10,
    pcMsg8_20,
    pcMsg8_01,
    pcMsg8_11,
    pcMsg8_21,
    pcMsg8_02,
    pcMsg8_12,
    pcMsg8_22,
    pcMsg8_03,
    pcMsg8_13,
    pcMsg8_23,
    pcMsg8_04,
    pcMsg8_14,
    pcMsg8_24,
    pcMsg8_05,
    pcMsg8_15,
    pcMsg8_25,
    pcMsg8_06,
    pcMsg8_16,
    pcMsg8_26,
    pcMsg8_07,
    pcMsg8_17,
    pcMsg8_27,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
    pcMsg8_01,
};

ccEvMsgData pcMsg9_00[1] = {
    { 0x100, 0, "¿Cómo te va?" },
};

ccEvMsgData pcMsg9_10[1] = {
    { 0, 0, "Me entretengo un segundo charlando\0y tengo el buzón lleno. Espera,\0déjame organizar todo esto." },
};

ccEvMsgData pcMsg9_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg9_01[1] = {
    { 0, 0, "Acabo de empezar con este juego, y\0por fin le voy cogiendo el\0tranquillo." },
};

ccEvMsgData pcMsg9_11[1] = {
    { 0, 0, "Espero poder hacer cien amigos.\0\0" },
};

ccEvMsgData pcMsg9_21[1] = {
    { 0, 0, "Hay tantas peleas dentro de mi\0grupo... Ojalá pudiéramos\0llevarnos bien." },
};

ccEvMsgData pcMsg9_02[2] = {
    { 0x1, 0, "¿Tú no estabas con Orca\0el otro día?" },
    { 0, 0, "Impresionante, conocer a tal\0celebridad..." },
};

ccEvMsgData pcMsg9_12[2] = {
    { 0x1, 0, "Hum... si conoces a Orca,\0conocerás también a Balmung..." },
    { 0, 0, "Mmm... ¿crees que podrías\0presentármelos?" },
};

ccEvMsgData pcMsg9_22[2] = {
    { 0x1, 0, "Creo que mi prima me odia.\0Triste, ¿no?" },
    { 0, 0, "Pero voy a superar esto.\0No pienso rendirme." },
};

ccEvMsgData pcMsg9_03[1] = {
    { 0, 0, "¿Te pasó algo cuando el juego\0se colgó?" },
};

ccEvMsgData pcMsg9_13[1] = {
    { 0, 0, "¡Mi meta es tener 100 amigos! ¡Ya\0tengo 38, así que me faltan 62!" },
};

ccEvMsgData pcMsg9_23[2] = {
    { 0x1, 0, "Me enteré más tarde de que el\0servidor se había caído. Estaba\0al teléfono y eso me salvó." },
    { 0, 0, "¡Le debo una a mi amigo!" },
};

ccEvMsgData pcMsg9_04[1] = {
    { 0, 0, "¿No es estupendo que el\0servidor \x83\xA9 vuelva a funcionar?" },
};

ccEvMsgData pcMsg9_14[2] = {
    { 1, 0, "¡Vi a Lord Balmung en este pueblo\0el otro día! *ufff* ¡Es taaaaaaan\0guapo!" },
    { 0, 0, "Si alguna vez formara parte de su\0grupo creo que me desmayaría.\0" },
};

ccEvMsgData pcMsg9_24[2] = {
    { 1, 0, "La gente en este mundo es muy\0brusca y agresiva con los demás.\0\0" },
    { 0, 0, "Desearía que la gente pensara más\0en los otros. Estar en paz\0es lo mejor." },
};

ccEvMsgData pcMsg9_05[1] = {
    { 0, 0, "He conectado pero el servidor no\0funciona bien, así que no creo\0que vaya a ninguna zona..." },
};

ccEvMsgData pcMsg9_15[1] = {
    { 0, 0, "¡Lista de los 100 amigos! ¡Llevo\0" "54! ¡Ya he pasado de la mitad!\0" },
};

ccEvMsgData pcMsg9_25[2] = {
    { 1, 0, "El otro día fui de paseo en coche\0con un amigo. ¡Fue genial! ¡Adoro\0los descapotables cuando hace sol!" },
    { 0, 0, "Por desgracia estuvo lloviendo\0todo el camino de vuelta. :)" },
};

ccEvMsgData pcMsg9_06[1] = {
    { 0, 0, "No puedo entender a los hackers...\0Ir por ahí extendiendo virus..." },
};

ccEvMsgData pcMsg9_16[2] = {
    { 1, 0, "¡Lista de los 100 amigos! ¡Ya\0llevo 70! ¡Solo 30 para los 100!\0\0" },
    { 0, 0, "Últimamente hay muchos menos\0jugadores, así que no sé si lo\0lograré." },
};

ccEvMsgData pcMsg9_26[2] = {
    { 1, 0, "El PC de mi prima fue infectado\0por un virus. Creía que le caía\0mal, así que es bueno hablar," },
    { 0, 0, "pero... En mi PC solo juego, y no\0tengo ni idea. ¿Qué debería hacer?" },
};

ccEvMsgData pcMsg9_07[1] = {
    { 0, 0, "Me alegro de que los servidores\0estén funcionando bien." },
};

ccEvMsgData pcMsg9_17[2] = {
    { 1, 0, "¡Lista de los 100 amigos! ¡Por fin\0llegué a los 100! ¡Síiii!" },
    { 0, 0, "Pero me llegan tantos correos a\0diario que se me va un día entero\0respondiendo.\0" },
};

ccEvMsgData pcMsg9_27[2] = {
    { 1, 0, "¡Un amigo me enseñó cosas sobre el\0PC, y he podido reparar el\0ordenador de mi prima!" },
    { 0, 0, "Supongo que yo era la única que\0creía que no le caía bien.\0Estoy tan contenta." },
};

ccEvMsgData* pcMsg9[48] = {
    pcMsg9_00,
    pcMsg9_10,
    pcMsg9_20,
    pcMsg9_01,
    pcMsg9_11,
    pcMsg9_21,
    pcMsg9_02,
    pcMsg9_12,
    pcMsg9_22,
    pcMsg9_03,
    pcMsg9_13,
    pcMsg9_23,
    pcMsg9_04,
    pcMsg9_14,
    pcMsg9_24,
    pcMsg9_05,
    pcMsg9_15,
    pcMsg9_25,
    pcMsg9_06,
    pcMsg9_16,
    pcMsg9_26,
    pcMsg9_07,
    pcMsg9_17,
    pcMsg9_27,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
    pcMsg9_01,
};

ccEvMsgData pcMsg10_00[1] = {
    { 0x100, 0, "¡Buenos días!\0\0\0" },
};

ccEvMsgData pcMsg10_10[1] = {
    { 0, 0, "Espero que los polis no oigan\0nuestra conversación. Bueno, me\0largo. Hasta luego." },
};

ccEvMsgData pcMsg10_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg10_01[1] = {
    { 0, 0, "¡Tu personaje es fantástico!\0\0" },
};

ccEvMsgData pcMsg10_11[1] = {
    { 0, 0, "Aunque solo sea un juego, esto\0es genial. Estoy disfrutando cada\0minuto." },
};

ccEvMsgData pcMsg10_21[1] = {
    { 0, 0, "Impresiona ver a algunos." },
};

ccEvMsgData pcMsg10_02[2] = {
    { 0x1, 0, "He visto a dos jugadores\0extraordinarios. Les llamaban los\0\"Descendientes de Fianna\"..." },
    { 0, 0, "Me gustaría verles de nuevo." },
};

ccEvMsgData pcMsg10_12[1] = {
    { 0, 0, "Estoy encantado con la función de\0reconocimiento de voz. Era un asco\0usar ese estúpido teclado.\0" },
};

ccEvMsgData pcMsg10_22[1] = {
    { 0, 0, "Entrenamos matando. Ése es el\0código de conducta de este mundo.\0" },
};

ccEvMsgData pcMsg10_03[1] = {
    { 0, 0, "Algo debe haber ocurrido." },
};

ccEvMsgData pcMsg10_13[1] = {
    { 0, 0, "Me pregunto si podré sacar dinero\0de algún otro lado..." },
};

ccEvMsgData pcMsg10_23[1] = {
    { 0, 0, "¿Qué más hay en \"The World?\"" },
};

ccEvMsgData pcMsg10_04[1] = {
    { 0, 0, "Acaban de exterminarme. El\0servidor \x83\xA9 es un poco duro\0para mí... (TT)" },
};

ccEvMsgData pcMsg10_14[1] = {
    { 0, 0, "Malditos monstruos del \x83\xA9... ¡Si\0esto fuera el mundo real no\0perdería con esos mequetrefes!" },
};

ccEvMsgData pcMsg10_24[2] = {
    { 1, 0, "Al salir del \"hotel\" la familia\0ya se había disuelto. La vida\0va a ser dura." },
    { 0, 0, "Y tratar de estar limpio...\0En fin, va a ser duro." },
};

ccEvMsgData pcMsg10_05[1] = {
    { 0, 0, "Me siento un poco traicionado con\0todos estos problemas... Solía\0gustarme este juego." },
};

ccEvMsgData pcMsg10_15[1] = {
    { 0, 0, "¿Hace la Corp. CC su trabajo?\0Quizá debería ir allí y preguntar." },
};

ccEvMsgData pcMsg10_25[2] = {
    { 1, 0, "El otro día me encontré con uno\0de los chicos jóvenes. Ahora está \0limpio y tiene dos hijos.\0" },
    { 0, 0, "Es difícil mantenerse limpio\0cuando entras en este mundo.\0Estoy orgulloso de él." },
};

ccEvMsgData pcMsg10_06[1] = {
    { 0, 0, "Ni siquiera saben cuándo volverá \0a estar operativo el \x83\xB6... No\0puedo creerlo..." },
};

ccEvMsgData pcMsg10_16[1] = {
    { 0, 0, "¿Pero es realmente cierto que todo\0esto es culpa de un virus?" },
};

ccEvMsgData pcMsg10_26[1] = {
    { 0, 0, "¡Malditos hackers! ¡Solo necesito\0una palabra del jefe, y se\0llevarán una lección!\0" },
};

ccEvMsgData pcMsg10_07[1] = {
    { 0, 0, "¡Tu personaje es fantástico!\0guao, \"deja vu\"...\0" },
};

ccEvMsgData pcMsg10_17[2] = {
    { 1, 0, "Los polis me esperan fuera\0en el mundo real." },
    { 0, 0, "Me pregunto qué aspecto tendrá \0\"The World\" dentro de\0siete años." },
};

ccEvMsgData pcMsg10_27[1] = {
    { 0, 0, "¡Veámonos la próxima vez\0que salga!\0\0\0" },
};

ccEvMsgData* pcMsg10[48] = {
    pcMsg10_00,
    pcMsg10_10,
    pcMsg10_20,
    pcMsg10_01,
    pcMsg10_11,
    pcMsg10_21,
    pcMsg10_02,
    pcMsg10_12,
    pcMsg10_22,
    pcMsg10_03,
    pcMsg10_13,
    pcMsg10_23,
    pcMsg10_04,
    pcMsg10_14,
    pcMsg10_24,
    pcMsg10_05,
    pcMsg10_15,
    pcMsg10_25,
    pcMsg10_06,
    pcMsg10_16,
    pcMsg10_26,
    pcMsg10_07,
    pcMsg10_17,
    pcMsg10_27,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
    pcMsg10_01,
};

ccEvMsgData pcMsg11_00[1] = {
    { 0x100, 0, "¿Sabes qué?" },
};

ccEvMsgData pcMsg11_10[1] = {
    { 0, 0, "¿Qué? ¿Qué quieres? Deja de\0seguirme. Estoy ocupado." },
};

ccEvMsgData pcMsg11_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg11_01[1] = {
    { 0, 0, "Los objetos de este pueblo son\0bastante cutres.\0" },
};

ccEvMsgData pcMsg11_11[1] = {
    { 0, 0, "Hay gente realmente inaguantable\0ahí fuera. ¡¿Qué le pasa a esa\0Yuckey?! Es una plasta." },
};

ccEvMsgData pcMsg11_21[1] = {
    { 0, 0, "Hay un profesor en el colegio al\0que todos odiamos. Veremos cómo se\0siente si le lanzan una goma." },
};

ccEvMsgData pcMsg11_02[1] = {
    { 0, 0, "Los objetos de este pueblo son\0bastante cutres.\0" },
};

ccEvMsgData pcMsg11_12[1] = {
    { 0, 0, "Luego hay otro que habla como un\0yakuza. Seguro que es repartidor\0de periódicos o algo así." },
};

ccEvMsgData pcMsg11_22[1] = {
    { 0, 0, "Un chica me ha pedido salir. Pero\0es una cara de bollo, espero no\0encontrármela." },
};

ccEvMsgData pcMsg11_03[1] = {
    { 0, 0, "\"The World\" siempre tiene\0fallos en los servidores." },
};

ccEvMsgData pcMsg11_13[1] = {
    { 0, 0, "Ey, seguro que el servidor se cayó \0por culpa de ellos. Es rarísimo..." },
};

ccEvMsgData pcMsg11_23[1] = {
    { 0, 0, "¿Qué pasa esta noche?" },
};

ccEvMsgData pcMsg11_04[1] = {
    { 0, 0, "Deberían abrir todos, y no\0solo el \x83\xA9..." },
};

ccEvMsgData pcMsg11_14[2] = {
    { 1, 0, "¿No te fastidia Grid? ¡Siempre\0está farfullando!" },
    { 0, 0, "¡Si no te diviertes, no te\0conectes en primer lugar! ¡Idiota!" },
};

ccEvMsgData pcMsg11_24[2] = {
    { 1, 0, "¡Le pregunté a TASK cómo se leía \0\x83\xA9 y no tenía ni idea! ¡No presta\0suficiente atención!" },
    { 0, 0, "¿Cómo? ¿Qué si yo sé leerlo? ¡Por\0supuesto, se dice... como ya\0sabes!\0\0" },
};

ccEvMsgData pcMsg11_05[1] = {
    { 0, 0, "Quiero decir, tendrían que\0habernos enganchado al servicio\0gratuito o algo así... por favor." },
};

ccEvMsgData pcMsg11_15[2] = {
    { 1, 0, "¡Hay una jugadora llamada Hayate\0que dice ser una heroína pero roba\0monstruos! ¡Maldita cobarde!" },
    { 0, 0, "¡Quiero decir, venga! ¡Heroína?\0¡Ha leído demasiados cómics!" },
};

ccEvMsgData pcMsg11_25[2] = {
    { 1, 0, "Ya tengo suficientes problemas.\0No quiero ninguno en el juego.\0\0" },
    { 0, 0, "Tengo que llamar a Kenji o se\0molesta. Odio a los tipos celosos." },
};

ccEvMsgData pcMsg11_06[1] = {
    { 0, 0, "Tendrían que haber perfeccionado\0la seguridad antes de lo del virus." },
};

ccEvMsgData pcMsg11_16[1] = {
    { 0, 0, "¿No crees que Yuji está de la\0olla? ¡Es un psicópata! Seguro que\0está haciendo virus y cosas así." },
};

ccEvMsgData pcMsg11_26[1] = {
    { 0, 0, "¡Tengo tantas puntas abiertas!\0Me he alisado el pelo y me han\0salido muchas." },
};

ccEvMsgData pcMsg11_07[1] = {
    { 0, 0, "Aunque me quejo mucho, aún me\0gusta este juego, ¿sabes?" },
};

ccEvMsgData pcMsg11_17[1] = {
    { 0, 0, "La verdad es que toda la gente es\0muy maja. ¿Quién estará \0extendiendo esos rumores?" },
};

ccEvMsgData pcMsg11_27[2] = {
    { 1, 0, "El tipo que me pidió salir el\0otro día no estaba mal, pero\0no era muy guapo." },
    { 0, 0, "¿Qué? ¿Qué no debería juzgar a la\0gente por su aspecto? Qué tópico." },
};

ccEvMsgData* pcMsg11[48] = {
    pcMsg11_00,
    pcMsg11_10,
    pcMsg11_20,
    pcMsg11_01,
    pcMsg11_11,
    pcMsg11_21,
    pcMsg11_02,
    pcMsg11_12,
    pcMsg11_22,
    pcMsg11_03,
    pcMsg11_13,
    pcMsg11_23,
    pcMsg11_04,
    pcMsg11_14,
    pcMsg11_24,
    pcMsg11_05,
    pcMsg11_15,
    pcMsg11_25,
    pcMsg11_06,
    pcMsg11_16,
    pcMsg11_26,
    pcMsg11_07,
    pcMsg11_17,
    pcMsg11_27,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
    pcMsg11_01,
};

ccEvMsgData pcMsg12_00[1] = {
    { 0x100, 0, "Qué aburrimiento.\0\0\0" },
};

ccEvMsgData pcMsg12_10[1] = {
    { 0, 0, "Puff... Estoy cansado, así que\0me voy. Adiós.\0\0" },
};

ccEvMsgData pcMsg12_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg12_01[1] = {
    { 0, 0, "... y cansado... necesito\0dormir...\0" },
};

ccEvMsgData pcMsg12_11[2] = {
    { 0x1, 0, "¡Hoy ponen ese programa de radio!" },
    { 0, 0, "¿Conoces \"Sigue Hablando\"?\0Es bueníiisimo. ¡¡Sigue hablando!!\0¡Adelante!" },
};

ccEvMsgData pcMsg12_21[2] = {
    { 0x1, 0, "Lalalala. ¿Qué canción es ésa?!\0Dice: \"Lalalala...\"." },
    { 0, 0, "Llevo horas tarareándola.\0Pero no puedo recordar\0cómo se llama.\0" },
};

ccEvMsgData pcMsg12_02[1] = {
    { 0, 0, "... y cansado... necesito\0 dormir...\0" },
};

ccEvMsgData pcMsg12_12[2] = {
    { 0x1, 0, "Hablando de radio, el pasado fin\0de semana leyeron mi carta.\0¡Fue increíble, chaval!" },
    { 0, 0, "¡Sigue hablando! ¡Sí!\0\0" },
};

ccEvMsgData pcMsg12_22[2] = {
    { 0x1, 0, "Lalalala... ¡ya sabes, ESA\0canción! ¿Sabes de qué te hablo?" },
    { 0, 0, "Es la única parte que consigo\0recordar." },
};

ccEvMsgData pcMsg12_03[1] = {
    { 0, 0, "Me está entrando algo de hambre.\0Creo que voy a salir..." },
};

ccEvMsgData pcMsg12_13[2] = {
    { 0x1, 0, "¡Oh no, está a punto de empezar!\0Me voy, nos vemos." },
    { 0, 0, "¡Sigue hablando eternamente!" },
};

ccEvMsgData pcMsg12_23[2] = {
    { 0x1, 0, "Lalalala..." },
    { 0, 0, "¡Oh! ¡¡Ahora recuerdo!! ¿Sabes? Es\0la canción de la serie ésa...\0¿¿¿Cómo se llamaba???" },
};

ccEvMsgData pcMsg12_04[1] = {
    { 0, 0, "Maldición... Creo que es hora\0de desconectar...\0" },
};

ccEvMsgData pcMsg12_14[2] = {
    { 1, 0, "Oh, sí. Creo que aún tengo\0postales para mandar a la emisora\0de radio." },
    { 0, 0, "El correo electrónico es la norma,\0pero aún me gusta el normal.\0" },
};

ccEvMsgData pcMsg12_24[1] = {
    { 0, 0, "¿Sabes? Juego porque no tengo\0mucho que hacer, pero aquí no\0hay mucha actividad tampoco." },
};

ccEvMsgData pcMsg12_05[1] = {
    { 0, 0, "Los servidores no van muy bien...\0Me parece que voy a desconectar..." },
};

ccEvMsgData pcMsg12_15[2] = {
    { 1, 0, "A nuestra zona no llega\0\"Sumi Sumi Night\"." },
    { 0, 0, "Pero creo que si muevo la antena\0puedo oírlo. No está tan mal.\0\0" },
};

ccEvMsgData pcMsg12_25[2] = {
    { 1, 0, "Los servidores no están muy\0estables, pero yo tampoco.\0" },
    { 0, 0, "Parece que soy un cabeza hueca\0y tal, pero también pienso... En\0la comida de mañana y cosas así." },
};

ccEvMsgData pcMsg12_06[1] = {
    { 0, 0, "Me alegro de que arreglaran el\0problema... Bueno, ahora me\0desconecto..." },
};

ccEvMsgData pcMsg12_16[2] = {
    { 1, 0, "Oye, debería estar escribiendo\0postales. Mando unas 50 al\0mes." },
    { 0, 0, "Aunque claro, nadie me\0responde..." },
};

ccEvMsgData pcMsg12_26[2] = {
    { 1, 0, "Pero tengo que encontrar trabajo.\0No me queda mucho dinero.\0\0" },
    { 0, 0, "Me estoy hartando de los fideos\0instantáneos, y también tengo\0que pagar las facturas.\0" },
};

ccEvMsgData pcMsg12_07[1] = {
    { 0, 0, "Creo que es hora de irse... Pero\0no puedo parar..." },
};

ccEvMsgData pcMsg12_17[2] = {
    { 1, 0, "Tengo que descubrir por qué estoy\0tan aburrido y solucionarlo.\0Veamos..." },
    { 0, 0, "Sin trabajo, sin dinero, mi novia\0me dejó y tampoco tengo amigos.\0Vale, estoy deprimido." },
};

ccEvMsgData pcMsg12_27[2] = {
    { 1, 0, "Tengo hambre. Estoy parado, así \0que tampoco tengo ingresos. No\0tengo ni para comida." },
    { 0, 0, "A veces deseo que las PO que tengo\0en \"The World\" fueran dinero real." },
};

ccEvMsgData* pcMsg12[48] = {
    pcMsg12_00,
    pcMsg12_10,
    pcMsg12_20,
    pcMsg12_01,
    pcMsg12_11,
    pcMsg12_21,
    pcMsg12_02,
    pcMsg12_12,
    pcMsg12_22,
    pcMsg12_03,
    pcMsg12_13,
    pcMsg12_23,
    pcMsg12_04,
    pcMsg12_14,
    pcMsg12_24,
    pcMsg12_05,
    pcMsg12_15,
    pcMsg12_25,
    pcMsg12_06,
    pcMsg12_16,
    pcMsg12_26,
    pcMsg12_07,
    pcMsg12_17,
    pcMsg12_27,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
    pcMsg12_01,
};

ccEvMsgData pcMsg13_00[1] = {
    { 0x100, 0, "Esto me desasosiega..." },
};

ccEvMsgData pcMsg13_10[1] = {
    { 0, 0, "Tantas preguntas en esta vida..\0¿Por qué, por qué, por qué? Ésa\0es la pregunta infinita." },
};

ccEvMsgData pcMsg13_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg13_01[1] = {
    { 0, 0, "Siempre hay gente aquí...\0¿Cómo se ganan la vida?\0" },
};

ccEvMsgData pcMsg13_11[1] = {
    { 0, 0, "¿Por qué no subo de nivel?\0He luchado con tantos enemigos..." },
};

ccEvMsgData pcMsg13_21[1] = {
    { 0, 0, "Antes pasaban muchos barcos por\0este río, pero ya no veo ninguno.\0¿Qué ha pasado?" },
};

ccEvMsgData pcMsg13_02[1] = {
    { 0, 0, "Orca del Mar Azul... hace tiempo\0que no le veo... ¿Por qué será?" },
};

ccEvMsgData pcMsg13_12[1] = {
    { 0, 0, "Entré a las 8 AM, y cuando miré \0el reloj, eran las 8 AM otra\0vez... Es muy fuerte." },
};

ccEvMsgData pcMsg13_22[1] = {
    { 0, 0, "Oye, ¿crees que las solapas de\0Balmung están inspiradas en Elvis?" },
};

ccEvMsgData pcMsg13_03[1] = {
    { 0, 0, "Aún no hace mucho que el servidor\0se colgó... Pero hay tanta gente\0todavía..." },
};

ccEvMsgData pcMsg13_13[1] = {
    { 0, 0, "El día que se cayó el servidor,\0mi relación también lo hizo." },
};

ccEvMsgData pcMsg13_23[1] = {
    { 0, 0, "Oye, ¿los Gruntis comen verdura\0Grunti cruda? ¡¿Eh, tío?!" },
};

ccEvMsgData pcMsg13_04[1] = {
    { 0, 0, "Han abierto el servidor \x83\xA9, ¿pero\0cuándo abrirán el \x83\xB0 y el \x83\xB6?\0\0" },
};

ccEvMsgData pcMsg13_14[1] = {
    { 0, 0, "Carmina Gadelica está llena de\0edificios, pero no podemos\0entrar en ninguno." },
};

ccEvMsgData pcMsg13_24[1] = {
    { 0, 0, "Me pregunto cómo vuelan esos\0vehículos de Carmina Gadelica." },
};

ccEvMsgData pcMsg13_05[1] = {
    { 0, 0, "¿Por qué siguen teniendo problemas\0de servidores?" },
};

ccEvMsgData pcMsg13_15[1] = {
    { 0, 0, "¿Por qué hay problemas de\0servidores el día que puedo jugar?\0Maldita Ley de Murphy... :(" },
};

ccEvMsgData pcMsg13_25[1] = {
    { 0, 0, "¿Por qué rebajan cosas que quiero\0comprar cuando no tengo dinero?" },
};

ccEvMsgData pcMsg13_06[1] = {
    { 0, 0, "Con el virus aún activo, ¿por qué \0hay todavía tanta gente aquí?" },
};

ccEvMsgData pcMsg13_16[1] = {
    { 0, 0, "Me sorprende que los servidores\0aún funcionen.\0\0" },
};

ccEvMsgData pcMsg13_26[1] = {
    { 0, 0, "Los fondos están totalmente \0difuminados, pero los personajes\0no. ¿Por qué será?" },
};

ccEvMsgData pcMsg13_07[1] = {
    { 0, 0, "Se diría que hay algo totalmente\0distinto... Me pregunto qué ha\0pasado en \"The World\"" },
};

ccEvMsgData pcMsg13_17[1] = {
    { 0, 0, "Parece que faltara algo.\0¿Por qué será?" },
};

ccEvMsgData pcMsg13_27[1] = {
    { 0, 0, "¿Por qué cayó en coma toda\0esa gente?" },
};

ccEvMsgData* pcMsg13[48] = {
    pcMsg13_00,
    pcMsg13_10,
    pcMsg13_20,
    pcMsg13_01,
    pcMsg13_11,
    pcMsg13_21,
    pcMsg13_02,
    pcMsg13_12,
    pcMsg13_22,
    pcMsg13_03,
    pcMsg13_13,
    pcMsg13_23,
    pcMsg13_04,
    pcMsg13_14,
    pcMsg13_24,
    pcMsg13_05,
    pcMsg13_15,
    pcMsg13_25,
    pcMsg13_06,
    pcMsg13_16,
    pcMsg13_26,
    pcMsg13_07,
    pcMsg13_17,
    pcMsg13_27,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
    pcMsg13_01,
};

ccEvMsgData pcMsg14_00[1] = {
    { 0x100, 0, "¡Los gatos son tan monos!" },
};

ccEvMsgData pcMsg14_10[1] = {
    { 0, 0, "¡Miau! Oh, espera, mis gatos me\0están llamando. Debo irme." },
};

ccEvMsgData pcMsg14_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg14_01[1] = {
    { 0, 0, "Me encantan sus patas..." },
};

ccEvMsgData pcMsg14_11[2] = {
    { 0x1, 0, "¡Ho-miau! Ése es mi nuevo saludo.\0\0" },
    { 0, 0, "¿Qué te parece? Es medio humano\0medio gato. Mola, ¿eh?" },
};

ccEvMsgData pcMsg14_21[1] = {
    { 0, 0, "Déjame presentarte a mis gatos.\0Maine, un Maine Coon y Azul, un\0Azul Ruso. Nombres creativos, ¿eh?" },
};

ccEvMsgData pcMsg14_02[1] = {
    { 0, 0, "Los gatos sentados al sol siempre\0parecen perfectamente satisfechos." },
};

ccEvMsgData pcMsg14_12[2] = {
    { 0x1, 0, "Seguramente todos los amantes de\0los gatos lo usarán. Será muy\0popular." },
    { 0, 0, "¿Tú crees que tendrá éxito?\0\0" },
};

ccEvMsgData pcMsg14_22[1] = {
    { 0, 0, "Los gatos parecen bebés cuando\0maúllan de noche. ¡Da algo de\0miedo! Pero es agradable a la vez.\0" },
};

ccEvMsgData pcMsg14_03[1] = {
    { 0, 0, "Mi gato me acompaña cuando\0bebo. Sé que lo hace por la\0comida, pero me gusta." },
};

ccEvMsgData pcMsg14_13[1] = {
    { 0, 0, "¡Siempre compro los mejores\0juguetes gatunos, 100%% pelo de\0gato. Adoro a los gatos." },
};

ccEvMsgData pcMsg14_23[1] = {
    { 0, 0, "Me gustaría ser más mono y felino.\0¿Los chicos pueden llevar orejas\0de gato de ésas? ¿Las has visto?" },
};

ccEvMsgData pcMsg14_04[1] = {
    { 0, 0, "Mi gato siempre me muerde... =)\0" },
};

ccEvMsgData pcMsg14_14[1] = {
    { 0, 0, "Tengo tendencia a encorvarme, y mi\0madre siempre me regaña." },
};

ccEvMsgData pcMsg14_24[1] = {
    { 0, 0, "Cuando voy a algún sitio nuevo,\0solo necesito pasar algo de tiempo\0con los gatos." },
};

ccEvMsgData pcMsg14_05[1] = {
    { 0, 0, "No hay que darle cebollas ni\0puerros a los gatos." },
};

ccEvMsgData pcMsg14_28[2] = {
    { 0x1, 0, "¡En realidad soy muy ágil porque\0me encantan los gatos!\0\0" },
    { 0, 0, "¡He estado practicando el arte\0marcial china Puño de Gato!\0Pero no es tan poderosa..." },
};

ccEvMsgData pcMsg14_29[1] = {
    { 0, 0, "Mi gato se durmió en el coche de\0mi padre y yo me eché a su lado,\0pero me echaron la bronca." },
};

ccEvMsgData pcMsg14_15[1] = {
    { 0, 0, "No hay que darle cebollas ni\0puerros a los gatos." },
};

ccEvMsgData pcMsg14_30[1] = {
    { 0, 0, "No puedo comer cosas calientes,\0igual que mis gatos. Tienen que\0enfriarse antes." },
};

ccEvMsgData pcMsg14_31[1] = {
    { 0, 0, "El otro día salí con orejas de\0gato y me sentí GENIAL." },
};

ccEvMsgData pcMsg14_07[1] = {
    { 0, 0, "Últimamente creo que entiendo lo\0que dicen los gatos..." },
};

ccEvMsgData pcMsg14_17[2] = {
    { 1, 0, "La verdad es que hay una chica\0que me gusta bastante." },
    { 0, 0, "¡Tenemos unas conversaciones\0geniales sobre gatos! Pero no te\0voy a decir quién es." },
};

ccEvMsgData pcMsg14_27[2] = {
    { 1, 0, "zzzxsssssssssssssssssssssssssssss\0sssssssssssssssssssssssssssssssss\0ssoookiiiiiiiiiiiiiii" },
    { 0, 0, "... ...\0¡Maldición, mi gato sigue pisando\0el teclado! ¡Miau!" },
};

ccEvMsgData* pcMsg14[48] = {
    pcMsg14_00,
    pcMsg14_10,
    pcMsg14_20,
    pcMsg14_01,
    pcMsg14_11,
    pcMsg14_21,
    pcMsg14_02,
    pcMsg14_12,
    pcMsg14_22,
    pcMsg14_03,
    pcMsg14_13,
    pcMsg14_23,
    pcMsg14_04,
    pcMsg14_14,
    pcMsg14_24,
    pcMsg14_05,
    pcMsg14_28,
    pcMsg14_29,
    pcMsg14_15,
    pcMsg14_30,
    pcMsg14_31,
    pcMsg14_07,
    pcMsg14_17,
    pcMsg14_27,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
    pcMsg14_01,
};

ccEvMsgData pcMsg15_00[1] = {
    { 0x100, 0, "¡Buenas! ¿Quieres cambiar?" },
};

ccEvMsgData pcMsg15_10[2] = {
    { 0x1, 0, "... ¿Cómo? ¡¿Nada?! ¡Creí que\0había escrito el guión entero!\0¡Debe haber sido un sueño!\0" },
    { 0, 0, "Definitivamente algo va mal. Será \0mejor que empiece de inmediato.\0Te veo luego." },
};

ccEvMsgData pcMsg15_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg15_01[2] = {
    { 0x1, 0, "Cuando trabajaba en la oficina, la\0cena era un problema, pero ahora\0que trabajo en casa..." },
    { 0, 0, "... el almuerzo también lo es..." },
};

ccEvMsgData pcMsg15_11[2] = {
    { 0x1, 0, "La verdad es que no debería estar\0aquí. Tengo una fecha de entrega." },
    { 0, 0, "Pero no puedo evitarlo... Esto es\0tan adictivo..." },
};

ccEvMsgData pcMsg15_21[2] = {
    { 0x1, 0, "Oye, ¿qué vas a cenar?\0Veamos, ayer tomé arroz frito\0y hoy curry..." },
    { 0, 0, "¡Eh, un segundo! ¡¿Qué tal curry\0con arroz frito?! A partir de\0ahora llámame Chef Gyokuro.\0" },
};

ccEvMsgData pcMsg15_02[2] = {
    { 0x1, 0, "Trabajo en casa, pero han empezado\0unas obras y no consigo hacer\0nada de día...\0" },
    { 0, 0, "Así que decidí trabajar de noche.\0¿Pero cuándo voy a dormir?" },
};

ccEvMsgData pcMsg15_12[2] = {
    { 0x1, 0, "He oído que la gente se está \0sacando un pastón por objetos\0raros. La CC lo prohíbe, pero..." },
    { 0, 0, "No lo ansío tanto... Ya me cuesta\0bastante el alquiler. Ojalá pueda\0pagar todas las facturas este mes." },
};

ccEvMsgData pcMsg15_22[2] = {
    { 0x1, 0, "Si tuviera novia no tendría que\0preocuparme por comer\0fuera solo..." },
    { 0, 0, "Y también podríamos darnos de\0comer el uno al otro...\0Detesto comer solo..." },
};

ccEvMsgData pcMsg15_03[1] = {
    { 0, 0, "Tengo un maldito herpes." },
};

ccEvMsgData pcMsg15_13[2] = {
    { 0x1, 0, "Bueno, mejor vuelvo al trabajo.\0..." },
    { 0, 0, "Bueno, solo un nivel más..." },
};

ccEvMsgData pcMsg15_23[2] = {
    { 0x1, 0, "Oh sí, le puse curry al arroz \0y fue genial. Revolucionará los\0menús de ahora en adelante." },
    { 0, 0, "Debí estudiar cocina. ¿Crees que\0es tarde para convertirme en Chef?" },
};

ccEvMsgData pcMsg15_04[1] = {
    { 0, 0, "¿Sabes algún sitio bueno\0de fideos?" },
};

ccEvMsgData pcMsg15_14[2] = {
    { 1, 0, "No se siente lo mismo cuando\0te pasas la noche trabajando que\0cuando estás en el juego.\0" },
    { 0, 0, "Me pregunto si la gente que depura\0los juegos se siente igual.\0\0" },
};

ccEvMsgData pcMsg15_24[2] = {
    { 1, 0, "La verdad es que me gusta esta\0terapia del hogar. Pero no sé si\0funciona realmente.\0" },
    { 0, 0, "Por supuesto, una novia sería\0la mejor terapia. Je je." },
};

ccEvMsgData pcMsg15_05[1] = {
    { 0, 0, "Tenía guardado un pelo de la\0nariz muy grande, pero lo perdí...\0¿Qué voy a hacer?" },
};

ccEvMsgData pcMsg15_15[1] = {
    { 0, 0, "Han cambiado a la persona que\0ilustra mis columnas. Los artistas\0son tíos rarísimos." },
};

ccEvMsgData pcMsg15_25[2] = {
    { 1, 0, "¿Puedes teclear sin mirar? Yo soy\0bastante bueno gracias a mi\0trabajo, aunque no perfecto." },
    { 0, 0, "A veces necesito mirar para\0asegurarme de que tengo los dedos\0en las teclas correctas..." },
};

ccEvMsgData pcMsg15_06[1] = {
    { 0, 0, "¿No odias que te empiece\0a picar la nariz cuando\0estás fuera?" },
};

ccEvMsgData pcMsg15_16[1] = {
    { 0, 0, "Sería genial que mi trabajo fuera\0jugar a \"The World\"." },
};

ccEvMsgData pcMsg15_26[1] = {
    { 0, 0, "Me estoy aburriendo de la comida\0normal, he creado nuevos menús.\0¡Los fideos de anguila son buenos!" },
};

ccEvMsgData pcMsg15_07[1] = {
    { 0, 0, "Je je je, me he echado novia.\0La conocí aquí." },
};

ccEvMsgData pcMsg15_17[2] = {
    { 1, 0, "¿Eh? ¿Debería estar\0trabajando? Oh, el trabajo..." },
    { 0, 0, "Me alegro de no haber tenido que\0testear este juego..." },
};

ccEvMsgData pcMsg15_27[2] = {
    { 1, 0, "¡Me encanta tener novia! Ya no\0tengo que preocuparme por la\0cena y cosas así." },
    { 0, 0, "Aunque aún no la he conocido en la\0vida real, pero seguro que es\0genial... .Espero.\0" },
};

ccEvMsgData* pcMsg15[48] = {
    pcMsg15_00,
    pcMsg15_10,
    pcMsg15_20,
    pcMsg15_01,
    pcMsg15_11,
    pcMsg15_21,
    pcMsg15_02,
    pcMsg15_12,
    pcMsg15_22,
    pcMsg15_03,
    pcMsg15_13,
    pcMsg15_23,
    pcMsg15_04,
    pcMsg15_14,
    pcMsg15_24,
    pcMsg15_05,
    pcMsg15_15,
    pcMsg15_25,
    pcMsg15_06,
    pcMsg15_16,
    pcMsg15_26,
    pcMsg15_07,
    pcMsg15_17,
    pcMsg15_27,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
    pcMsg15_01,
};

ccEvMsgData pcMsg16_00[1] = {
    { 0x100, 0, "¡Buenos días! ¿O son buenas\0tardes?" },
};

ccEvMsgData pcMsg16_10[1] = {
    { 0, 0, "No tendría que hablar de esto...\0Es muy embarazoso.\0Solo empeorará las cosas." },
};

ccEvMsgData pcMsg16_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg16_01[2] = {
    { 0x1, 0, "Durante el verano, añoro el\0crudo frío del invierno." },
    { 0, 0, "Y en invierno, añoro el cálido y\0brillante sol... ¿Soy egoísta?\0" },
};

ccEvMsgData pcMsg16_11[2] = {
    { 0x1, 0, "Te juro que estaba cargado de\0dinero, pero apenas queda ya\0nada en mi cartera..." },
    { 0, 0, "¿Nunca sueñas que te pasa\0algo semejante?" },
};

ccEvMsgData pcMsg16_21[1] = {
    { 0, 0, "A veces me pongo a echar la siesta\0y acabo durmiendo todo el día." },
};

ccEvMsgData pcMsg16_02[2] = {
    { 0x1, 0, "En invierno como helados junto a\0la estufa..." },
    { 0, 0, "Y en verano como guisos junto al\0aire acondicionado. ¿Eso está mal?" },
};

ccEvMsgData pcMsg16_12[1] = {
    { 0, 0, "Sí, como cuando estás buscando\0algo y lo tienes en tu\0propia mano." },
};

ccEvMsgData pcMsg16_22[1] = {
    { 0, 0, "Fui de compras ayer, pero\0salí con los zapatos cambiados\0de pie." },
};

ccEvMsgData pcMsg16_03[1] = {
    { 0, 0, "Salí a comer y no podía decidir\0qué pedir, y después olvidé lo que\0había pedido..." },
};

ccEvMsgData pcMsg16_13[1] = {
    { 0, 0, "A veces se me olvida desayunar,\0pienso que lo compensaré en el\0almuerzo, y al final no como nada." },
};

ccEvMsgData pcMsg16_23[2] = {
    { 0x1, 0, "Escucha esto, soy tan romántico...\0Miro al cielo del verano lleno\0de... fuegos artificiales y..." },
    { 0, 0, "Me detengo en mis pasos para...\0... tocar los copos que se\0arremolinan en el cielo invernal..\0" },
};

ccEvMsgData pcMsg16_04[1] = {
    { 0, 0, "¿Alguna vez no has podido dormir\0intentando recordar algo y luego\0te pasaste durmiendo todo el día?" },
};

ccEvMsgData pcMsg16_14[1] = {
    { 0, 0, "Sé qué hay tíos jugando como\0chicas, ¿pero ocurrirá al revés?" },
};

ccEvMsgData pcMsg16_24[1] = {
    { 0, 0, "¿Alguna vez has comprado la\0versión normal de un DVD cuando\0querías la de pantalla ancha?" },
};

ccEvMsgData pcMsg16_05[1] = {
    { 0, 0, "¿Alguna vez creíste que habías\0perdido una lentilla y luego\0tenías las dos en el mismo ojo?" },
};

ccEvMsgData pcMsg16_15[1] = {
    { 0, 0, "En cuanto puse el pie fuera de\0casa empezó a llover. Odio\0la vida." },
};

ccEvMsgData pcMsg16_25[1] = {
    { 0, 0, "¿Por qué pican los peces cuando\0estoy a punto de irme? ¿Me pasa\0solo a mí?" },
};

ccEvMsgData pcMsg16_06[1] = {
    { 0, 0, "El otro día me salió una agradable\0lata templada de zumo de naranja\0de la máquina expendedora...\0" },
};

ccEvMsgData pcMsg16_16[1] = {
    { 0, 0, "La última vez que fui de compras\0metí el helado en la nevera\0por error." },
};

ccEvMsgData pcMsg16_26[1] = {
    { 0, 0, "Cuando estaba lavándome los\0dientes empezó a sangrarme la\0nariz. ¡Debiste ver el baño!" },
};

ccEvMsgData pcMsg16_07[1] = {
    { 0, 0, "¿A veces no terminas con curry\0cuando intentas hacer estofado?\0... ¿O soy yo el único?" },
};

ccEvMsgData pcMsg16_17[1] = {
    { 0, 0, "Levanté la mano para llamar a un\0taxi y un tipo en la acera de\0enfrente me devolvió el saludo." },
};

ccEvMsgData pcMsg16_27[2] = {
    { 1, 0, "¿Cómo tienes el pelo por las\0mañanas? ¡Yo tengo que ducharme\0siempre o se me queda de punta!" },
    { 0, 0, "No estoy perdiendo pelo\0en la coronilla,\0¿verdad?" },
};

ccEvMsgData* pcMsg16[48] = {
    pcMsg16_00,
    pcMsg16_10,
    pcMsg16_20,
    pcMsg16_01,
    pcMsg16_11,
    pcMsg16_21,
    pcMsg16_02,
    pcMsg16_12,
    pcMsg16_22,
    pcMsg16_03,
    pcMsg16_13,
    pcMsg16_23,
    pcMsg16_04,
    pcMsg16_14,
    pcMsg16_24,
    pcMsg16_05,
    pcMsg16_15,
    pcMsg16_25,
    pcMsg16_06,
    pcMsg16_16,
    pcMsg16_26,
    pcMsg16_07,
    pcMsg16_17,
    pcMsg16_27,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
    pcMsg16_01,
};

ccEvMsgData pcMsg17_00[1] = {
    { 0x100, 0, "¡Hola! ¿Ya te has acostumbrado\0al juego?" },
};

ccEvMsgData pcMsg17_10[1] = {
    { 0, 0, "Hum... Tengo que ir al baño.\0Luego te veo." },
};

ccEvMsgData pcMsg17_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg17_01[2] = {
    { 0x1, 0, "Las palabras aleatorias son\0prácticas, pero puedes caer en\0zonas de alto nivel sin quererlo." },
    { 0, 0, "Al principio, mejor usar palabras\0que controlen los niveles." },
};

ccEvMsgData pcMsg17_11[2] = {
    { 0x1, 0, "¿Tienes animales? ¡¡Yo tengo una\0una gata y es adorable!!" },
    { 0, 0, "¡Oh no! ¡¡¡He olvidado darle de\0comer!!! ¡¡¡Adiós!!!" },
};

ccEvMsgData pcMsg17_21[1] = {
    { 0, 0, "He pasado noches sin dormir con\0este juego. Ahora me muevo\0por pura adrenalina.\0" },
};

ccEvMsgData pcMsg17_02[2] = {
    { 0x1, 0, "Las palabras aleatorias son\0prácticas, pero puedes caer en\0zonas de alto nivel sin quererlo." },
    { 0, 0, "Al principio mejor usar palabras\0que controlen los niveles." },
};

ccEvMsgData pcMsg17_12[2] = {
    { 0x1, 0, "¿Tienes animales? Yo una gata.\0\0" },
    { 0, 0, "Estuve hablando con Miauman de\0gatos el otro día ¡¿Crees que yo\0estoy mal?! ¡Pues habla con él!\0" },
};

ccEvMsgData pcMsg17_22[1] = {
    { 0, 0, "Intento batir el récord. ¡48 horas\0sin parar! Pero no sé cuánto\0más puedo aguantar." },
};

ccEvMsgData pcMsg17_03[1] = {
    { 0, 0, "A veces veo una cosa extraña en el\0cielo... ¿sabes qué puede ser?" },
};

ccEvMsgData pcMsg17_13[1] = {
    { 0, 0, "No me importa que se cayera el\0servidor, pero perdí mis datos y\0tuve que empezar de cero... En fin." },
};

ccEvMsgData pcMsg17_23[1] = {
    { 0, 0, "Para mí también era duro cuando me\0pasaba la noche jugando, pero...\0¡\"The World\" es tan divertido!" },
};

ccEvMsgData pcMsg17_04[1] = {
    { 0, 0, "Si quieres usar armas poderosas\0necesitas aumentar\0tu nivel." },
};

ccEvMsgData pcMsg17_14[1] = {
    { 0, 0, "¡Parece que mi gata y el gato del\0vecino se llevan bien! Si tienen\0gatitos puedes quedarte uno.\0" },
};

ccEvMsgData pcMsg17_24[1] = {
    { 0, 0, "Ojalá \"The World\" tuviera gatos.\0Los Gruntis son bonitos, pero no\0me gustan sus eructos. :-)" },
};

ccEvMsgData pcMsg17_05[1] = {
    { 0, 0, "Guardar es útil por si los gatos\0pisan el botón de reinicio...\0\0" },
};

ccEvMsgData pcMsg17_28[1] = {
    { 0, 0, "¡Los gatos son tan suaves y\0calientes! Siempre duermo con\0ellos. Bueno, en verano no." },
};

ccEvMsgData pcMsg17_29[1] = {
    { 0, 0, "Parece que mi conexión es lenta.\0Supongo que es la hora de ponerse\0una conexión cohete o lineal." },
};

ccEvMsgData pcMsg17_15[1] = {
    { 0, 0, "Guardar es útil por si los gatos\0pisan el botón de reinicio...\0\0" },
};

ccEvMsgData pcMsg17_30[2] = {
    { 0x1, 0, "¿Te he dicho el nombre de mi gato?\0¡Es Bon Soir Francois! ¿No te \0parece elegante?\0" },
    { 0, 0, "Evidentemente, nació en Japón,\0pero..." },
};

ccEvMsgData pcMsg17_31[1] = {
    { 0, 0, "¡He puesto una conexión cohete, y\0es ultrarrápida! ¡1 GB por\0segundo!" },
};

ccEvMsgData pcMsg17_07[1] = {
    { 0, 0, "¡solo juego una hora al día!\0... A partir de mañana =)" },
};

ccEvMsgData pcMsg17_17[2] = {
    { 1, 0, "¡Nekoski y yo hemos estado\0hablando de gatos! ¡Está muy\0loco y es muy divertido!" },
    { 0, 0, "Dice: \"Si te gustan los gatos,\0¿yo también?\" Es para mondarse,\0¿no?" },
};

ccEvMsgData pcMsg17_27[2] = {
    { 1, 0, "¡Ah, he comprado el WC para gatos!\0Creí que estaría bien, pero...\0" },
    { 0, 0, "¡Los gatos odian el agua, así que\0no lo usan! :-(" },
};

ccEvMsgData* pcMsg17[48] = {
    pcMsg17_00,
    pcMsg17_10,
    pcMsg17_20,
    pcMsg17_01,
    pcMsg17_11,
    pcMsg17_21,
    pcMsg17_02,
    pcMsg17_12,
    pcMsg17_22,
    pcMsg17_03,
    pcMsg17_13,
    pcMsg17_23,
    pcMsg17_04,
    pcMsg17_14,
    pcMsg17_24,
    pcMsg17_05,
    pcMsg17_28,
    pcMsg17_29,
    pcMsg17_15,
    pcMsg17_30,
    pcMsg17_31,
    pcMsg17_07,
    pcMsg17_17,
    pcMsg17_27,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
    pcMsg17_01,
};

ccEvMsgData pcMsg18_00[1] = {
    { 0x100, 0, "Ey, ¿qué pasa?\0\0" },
};

ccEvMsgData pcMsg18_10[1] = {
    { 0, 0, "Tengo problemas con mi última\0canción. No consigo que rime.\0Voy a dejarla por un rato." },
};

ccEvMsgData pcMsg18_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg18_01[1] = {
    { 0, 0, "Es bueno acumular pergaminos al\0principio, ya que no se tienen\0muchas técnicas.\0" },
};

ccEvMsgData pcMsg18_11[1] = {
    { 0, 0, "He empezado a rapear. Es estupendo\0para relajarse. Prueba, prueba." },
};

ccEvMsgData pcMsg18_21[1] = {
    { 0, 0, "Viví en Rusia durante un año. Sé \0algo de ruso, ya te enseñaré un\0día de éstos.\0" },
};

ccEvMsgData pcMsg18_02[1] = {
    { 0, 0, "Ir a menudo al Grabador a Guardar\0es de sentido común. ¡Oh, mierda,\0tengo deberes!" },
};

ccEvMsgData pcMsg18_12[2] = {
    { 0x1, 0, "Pero soy un principiante, así que\0aún no me dejan girar\0los platos." },
    { 0, 0, "¡¿QUÉ?! ¡¿Los raperos y los DJ no\0son lo mismo?!" },
};

ccEvMsgData pcMsg18_22[2] = {
    { 0x1, 0, "Ésta es la palabra rusa del día:\0Vodka. ¿Qué te parece?" },
    { 0, 0, "No hay cosas mucho más rusas\0que ésa." },
};

ccEvMsgData pcMsg18_03[2] = {
    { 0x1, 0, "El otro día conocí a un tipo\0llamado Kikurin, ¡y resultó que YA\0ERA mi amigo!" },
    { 0, 0, "¿A que tiene gracia?" },
};

ccEvMsgData pcMsg18_13[1] = {
    { 0, 0, "Como el servidor estaba caído, me\0he dedicado a rapear. Me llamo\0Borscht, escríbeme.\0" },
};

ccEvMsgData pcMsg18_23[2] = {
    { 0x1, 0, "Ésta es la palabra rusa del día:\0Gorbachov. ¿Qué te parece?" },
    { 0, 0, "Suena totalmente ruso." },
};

ccEvMsgData pcMsg18_04[1] = {
    { 0, 0, "Mi grupo favorito va a\0separarse... Déjame en paz..." },
};

ccEvMsgData pcMsg18_28[1] = {
    { 0, 0, "¡TOSHIKI, gracias por los sueños!" },
};

ccEvMsgData pcMsg18_29[1] = {
    { 0, 0, "Es triste que HEX se separe, pero\0nos quedarán los recuerdos." },
};

ccEvMsgData pcMsg18_14[1] = {
    { 0, 0, "Mi grupo favorito va a\0separarse... Déjame en paz..." },
};

ccEvMsgData pcMsg18_30[1] = {
    { 0, 0, "Me encantan todas sus canciones,\0pero la mejor es \"Lluvia\0Silenciosa\".. Es una obra maestra." },
};

ccEvMsgData pcMsg18_31[1] = {
    { 0, 0, "¡Me deprimí tanto que no pude\0comer nada en tres días! Pero\0ya estoy bien." },
};

ccEvMsgData pcMsg18_06[1] = {
    { 0, 0, "Mi amigo se muda... Ahora que\0habíamos logrado conocernos..." },
};

ccEvMsgData pcMsg18_16[2] = {
    { 1, 0, "Unos amigos me dijeron que fuera a\0ver su ensayo, pero solo estaban\0ahí, sentados en la oscuridad." },
    { 0, 0, "Entro, ¡y empieza a salir un\0sonido de la nada!\0Qué susto, tío.\0" },
};

ccEvMsgData pcMsg18_26[2] = {
    { 1, 0, "Quiero la gorra de Tetsuya, de los\0Oregon Ash, ¡pero no tengo dinero!\0" },
    { 0, 0, "Quiero decir que, jolín, no puedo\0llevar la del año pasado!" },
};

ccEvMsgData pcMsg18_07[1] = {
    { 0, 0, "¡La red es genial! ¡Puedo ver a\0mis amigos aquí, no importa lo\0lejos que vivan!\0" },
};

ccEvMsgData pcMsg18_17[2] = {
    { 1, 0, "¡Me han llamado para entrar en\0los Oregon Ash de Tetsuya!" },
    { 0, 0, "¡Es la leche! ¡Voy a ser grande,\0ya verás!" },
};

ccEvMsgData pcMsg18_27[2] = {
    { 1, 0, "Me empecé a dejar perilla, ¡pero\0todos mis amigos se reían de mí!" },
    { 0, 0, "¡Son incapaces de entender\0su belleza!\0\0\0" },
};

ccEvMsgData* pcMsg18[48] = {
    pcMsg18_00,
    pcMsg18_10,
    pcMsg18_20,
    pcMsg18_01,
    pcMsg18_11,
    pcMsg18_21,
    pcMsg18_02,
    pcMsg18_12,
    pcMsg18_22,
    pcMsg18_03,
    pcMsg18_13,
    pcMsg18_23,
    pcMsg18_04,
    pcMsg18_28,
    pcMsg18_29,
    pcMsg18_14,
    pcMsg18_30,
    pcMsg18_31,
    pcMsg18_06,
    pcMsg18_16,
    pcMsg18_26,
    pcMsg18_07,
    pcMsg18_17,
    pcMsg18_27,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
    pcMsg18_01,
};

ccEvMsgData pcMsg19_00[1] = {
    { 0x100, 0, "Je je je." },
};

ccEvMsgData pcMsg19_10[2] = {
    { 0x1, 0, "Je je. ¿Cómo podría aprovecharme\0de ellos la próxima vez?" },
    { 0, 0, "¡Eh! ¡No escuches! ¡Aún estoy\0trabajando en ello!\0\0" },
};

ccEvMsgData pcMsg19_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg19_01[1] = {
    { 0, 0, "He oído que si caminas por aquí \0tus defensas suben,\0je je je." },
};

ccEvMsgData pcMsg19_11[1] = {
    { 0, 0, "El puente de Mac Anu es muy\0viejo, así que podrías caer a\0través. Ten cuidado al cruzar..." },
};

ccEvMsgData pcMsg19_21[2] = {
    { 0x1, 0, "Oye, ¡¿ése no es Balmung?!" },
    { 0, 0, "¡Has mirado! Ja ja, qué pringao.\0\0" },
};

ccEvMsgData pcMsg19_02[1] = {
    { 0, 0, "He oído que si caminas por aquí \0tu ataque aumenta,\0je je je." },
};

ccEvMsgData pcMsg19_12[2] = {
    { 0x1, 0, "Hay tanta gente que miente...\0A los novatos les engañan mucho\0" },
    { 0, 0, "Eh, tú también deberías tener\0cuidado, ¿sabes?\0\0" },
};

ccEvMsgData pcMsg19_22[1] = {
    { 0, 0, "Ey, he visto 10.000 PO tirados \0en el suelo en el fondo de un\0callejón. ¡De verdad, ve a mirar!\0" },
};

ccEvMsgData pcMsg19_03[1] = {
    { 0, 0, "He oído que si caminas por aquí \0suben tus PS,\0je je je." },
};

ccEvMsgData pcMsg19_13[1] = {
    { 0, 0, "Eh, ¿sabías que si tu compañía\0muere en el campo debes llevar\0a casa la tierra de ese campo?" },
};

ccEvMsgData pcMsg19_23[1] = {
    { 0, 0, "Eh, es solo un rumor, pero\0\"The World\" va a cerrar\0este mes.\0" },
};

ccEvMsgData pcMsg19_04[1] = {
    { 0, 0, "He oído que si caminas por aquí \0encuentras una puerta secreta,\0je je je.\0" },
};

ccEvMsgData pcMsg19_25[2] = {
    { 0x1, 0, "¿Conoces la entrada a la mazmorra\0de los campos de champiñones?\0" },
    { 0, 0, "¡Esa cosa está viva y a veces se\0come a la gente!\0Je je je." },
};

ccEvMsgData pcMsg19_26[2] = {
    { 0x1, 0, "Solo entre nosotros, yo no soy\0humano. Uso este juego para\0investigar a los humanos." },
    { 0, 0, "¡Es verdad! Sois tan\0desconfiados... Je je je.\0\0" },
};

ccEvMsgData pcMsg19_14[1] = {
    { 0, 0, "He oído que si caminas por aquí \0consigues más dinero,\0je je je." },
};

ccEvMsgData pcMsg19_27[2] = {
    { 0x1, 0, "¿Conoces el campo del gigante\0sumergido? El que mueve\0los dedos." },
    { 0, 0, "¡Si te acercas demasiado, a veces\0coge a tu Grunty y se lo come!" },
};

ccEvMsgData pcMsg19_28[2] = {
    { 0x1, 0, "¡Coge a todas tus amigas\0y ve a \x83\xA6 Inmaculado Embarazoso\0Prohibido!" },
    { 0, 0, "¡Allí sus ropas se vuelven \0transparentes! Je je je." },
};

ccEvMsgData pcMsg19_24[1] = {
    { 0, 0, "He oído que si caminas por aquí,\0estás perdiendo el tiempo,\0je je je." },
};

ccEvMsgData pcMsg19_29[1] = {
    { 0, 0, "¡Para usar Sabbath pon el cursor\0en tu menú de técnicas y teclea\0D, U, R, L, en la batalla! Je je." },
};

ccEvMsgData pcMsg19_30[1] = {
    { 0, 0, "¡El virus ha corrompido los datos\0ya no se puede guardar! ¡Estoy\0otra vez en nivel 1!" },
};

ccEvMsgData pcMsg19_05[1] = {
    { 0, 0, "He oído que si caminas por aquí,\0tus defensas suben,\0je je je." },
};

ccEvMsgData pcMsg19_31[2] = {
    { 0x1, 0, "La \"Llave del Crepúsculo\" está en\0\x83\xB6 ¡Paraíso Decepcionante\0Debilucho!" },
    { 0, 0, "¡No se lo cuentes a nadie!\0¡Je je je!\0" },
};

ccEvMsgData pcMsg19_32[2] = {
    { 0x1, 0, "\"The World\" es un juego\0en línea falso donde todos menos\0tú son Jugadores No Controlables." },
    { 0, 0, "Por ejemplo, no paro de repetir\0la misma frase, ¿no?\0Je je je." },
};

ccEvMsgData* pcMsg19[48] = {
    pcMsg19_00,
    pcMsg19_10,
    pcMsg19_20,
    pcMsg19_01,
    pcMsg19_11,
    pcMsg19_21,
    pcMsg19_02,
    pcMsg19_12,
    pcMsg19_22,
    pcMsg19_03,
    pcMsg19_13,
    pcMsg19_23,
    pcMsg19_04,
    pcMsg19_25,
    pcMsg19_26,
    pcMsg19_14,
    pcMsg19_27,
    pcMsg19_28,
    pcMsg19_24,
    pcMsg19_29,
    pcMsg19_30,
    pcMsg19_05,
    pcMsg19_31,
    pcMsg19_32,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
    pcMsg19_01,
};

ccEvMsgData pcMsg20_00[1] = {
    { 0x100, 0, "Oye, oye, oye, ¿cómo te va?" },
};

ccEvMsgData pcMsg20_10[1] = {
    { 0, 0, "Oye, oye, oye, oye. Eres un\0plasta. ¿Tienes que hablarme\0ahora?\0" },
};

ccEvMsgData pcMsg20_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg20_01[1] = {
    { 0, 0, "Oye, oye, oye, ¿qué te gusta más,\0el curry o los fideos?" },
};

ccEvMsgData pcMsg20_11[1] = {
    { 0, 0, "¡Oye, oye, oye, oye! ¿Prefieres el\0pan o el arroz?" },
};

ccEvMsgData pcMsg20_21[2] = {
    { 0x1, 0, "Oyeoyeoyeoyeoyeoye\0Oyeoyeoyeoyeoyeoye\0Oyeoyeoyeoyeoyeoye" },
    { 0, 0, "Bueno, ¿cuántas veces he dicho,\0\"oye\"?" },
};

ccEvMsgData pcMsg20_02[1] = {
    { 0, 0, "Ey, ey, ey, ¿has visto un objeto\0muy raro en el cielo?" },
};

ccEvMsgData pcMsg20_12[1] = {
    { 0, 0, "¡Oye, oye, oye, oye! ¿No hay por\0ahí un pelmazo que no deja de\0hacer preguntas?\0" },
};

ccEvMsgData pcMsg20_22[1] = {
    { 0, 0, "¡Oye, oye, oye, oye! ¿Te caigo\0bien o me odias?\0\0" },
};

ccEvMsgData pcMsg20_03[1] = {
    { 0, 0, "Oye, oye, oye, he oído un\0ruido extraño.\0¿Sabes qué ha podido ser?" },
};

ccEvMsgData pcMsg20_13[1] = {
    { 0, 0, "¡Oye, oye, oye, oye! ¿Te\0molesto?" },
};

ccEvMsgData pcMsg20_23[1] = {
    { 0, 0, "¡Oye, oye, oye, oye! ¡O bien,\0ey, ey, ey, ey! ¿Qué prefieres?" },
};

ccEvMsgData pcMsg20_04[1] = {
    { 0, 0, "Oye, oye, oye, he estado siglos\0sin tocar el juego y luego me han\0abroncado por jugar demasiado." },
};

ccEvMsgData pcMsg20_14[2] = {
    { 1, 0, "Oye, oye, oye..." },
    { 0, 0, "... espera, ¿qué quería preguntar?" },
};

ccEvMsgData pcMsg20_24[1] = {
    { 0, 0, "Oye, oye, oye, ¿es verdad que los\0japoneses solo comen sushi y los\0americanos solo bistecs?" },
};

ccEvMsgData pcMsg20_05[1] = {
    { 0, 0, "Oye, oye, oye, ¿alguna vez han\0grabado sobre tu partida?" },
};

ccEvMsgData pcMsg20_15[1] = {
    { 0, 0, "Oye, oye, oye, ¿alguna vez uno\0de tu familia se ha comido las\0sobras que tú querías?" },
};

ccEvMsgData pcMsg20_25[1] = {
    { 0, 0, "Oye, oye, oye, ¿el ojo del huracán\0tiene una visión de 20/20?" },
};

ccEvMsgData pcMsg20_06[1] = {
    { 0, 0, "Oye, oye, oye, ¿sabes lo de la\0caída del servidor?" },
};

ccEvMsgData pcMsg20_16[2] = {
    { 1, 0, "¡Oye, oye, oye, dame eso! ¡Eso!\0" },
    { 0, 0, "Oh, espera. Olvidé qué era eso.\0" },
};

ccEvMsgData pcMsg20_26[1] = {
    { 0, 0, "Oye, oye, oye, olvídalo. ¡No\0pareces demasiado fiable!" },
};

ccEvMsgData pcMsg20_07[1] = {
    { 0, 0, "Oye, oye, oye, ¿a los fritos les\0pones salsa de soja o picante?\0" },
};

ccEvMsgData pcMsg20_17[1] = {
    { 0, 0, "Oye, oye, oye, ¿qué quieres?" },
};

ccEvMsgData pcMsg20_27[2] = {
    { 1, 0, "¡Encuentra a Wally!" },
    { 0, 0, "Oye, oye, oye, oye, oye, oye, oye,\0oye, oye, oye, oye, oye, oye, oye,\0oye, oye, oye, oye, oye, oye, oye." },
};

ccEvMsgData* pcMsg20[48] = {
    pcMsg20_00,
    pcMsg20_10,
    pcMsg20_20,
    pcMsg20_01,
    pcMsg20_11,
    pcMsg20_21,
    pcMsg20_02,
    pcMsg20_12,
    pcMsg20_22,
    pcMsg20_03,
    pcMsg20_13,
    pcMsg20_23,
    pcMsg20_04,
    pcMsg20_14,
    pcMsg20_24,
    pcMsg20_05,
    pcMsg20_15,
    pcMsg20_25,
    pcMsg20_06,
    pcMsg20_16,
    pcMsg20_26,
    pcMsg20_07,
    pcMsg20_17,
    pcMsg20_27,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
    pcMsg20_01,
};

ccEvMsgData pcMsg21_00[1] = {
    { 0x100, 0, "Hum... ¿Nos conocemos?" },
};

ccEvMsgData pcMsg21_10[1] = {
    { 0, 0, "Hum. ¿Tú eras? Tengo tu nombre en\0la punta de la lengua. Oh, bueno,\0ya me acordaré la próxima vez." },
};

ccEvMsgData pcMsg21_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg21_01[1] = {
    { 0, 0, "Matar enemigos débiles no mejora\0mucho tu EXP.\0\0" },
};

ccEvMsgData pcMsg21_11[2] = {
    { 0x1, 0, "Lo siento , estoy algo olvidadizo.\0Me acordaré. Espera un segundo.\0\0" },
    { 0, 0, "Hum, ¿te conozco de la vida real?\0" },
};

ccEvMsgData pcMsg21_21[2] = {
    { 0x1, 0, "Me empieza a doler el cuello de\0jugar tanto. Mi madre me dice\0que lo deje." },
    { 0, 0, "Pero eso no va a ocurrir." },
};

ccEvMsgData pcMsg21_02[1] = {
    { 0, 0, "Deberías mirar el Foro a menudo." },
};

ccEvMsgData pcMsg21_12[2] = {
    { 0x1, 0, "Oye, eres Yoshida, ¿no? Siempre\0soy así. No lo tomes como algo\0personal, ¿vale?\0" },
    { 0, 0, "Siento haberme ido la última vez.\0... Di algo.\0\0" },
};

ccEvMsgData pcMsg21_22[2] = {
    { 0x1, 0, "¡Espera un minuto! ¡¡Oh no,\0mi espalda!! ¡Otra vez el lumbago!\0\0" },
    { 0, 0, "Tío, esto es un asco..." },
};

ccEvMsgData pcMsg21_03[1] = {
    { 0, 0, "Deberías tratar bien a la gente\0que quieres unir a tu compañía.\0" },
};

ccEvMsgData pcMsg21_13[2] = {
    { 1, 0, "Uumm... Quizá no sea bueno tener\0demasiados amigos... no puedo\0recordar quién es quién..." },
    { 0, 0, "Oh, lo siento. Parece que tú no \0tienes muchos amigos, ¿sabes?\0\0" },
};

ccEvMsgData pcMsg21_23[2] = {
    { 0x1, 0, "Últimamente la espalda me está \0matando. Espero no estar enfermo\0ni nada..." },
    { 0, 0, "Será mejor tener cuidado y\0tomármelo con calma..." },
};

ccEvMsgData pcMsg21_04[1] = {
    { 0, 0, "He oído que van a abrir más\0servidores aparte del \x83\xA9." },
};

ccEvMsgData pcMsg21_28[2] = {
    { 0x1, 0, "¡Eh, qué oportuno! ¡No me has\0devuelto las 3000 PO que te presté \0el otro día!" },
    { 0, 0, "¿Cómo? ¿No fue a ti? Umm... No\0debí prestárselo a un chico. Nunca\0consigo recordar sus nombres.\0" },
};

ccEvMsgData pcMsg21_29[2] = {
    { 0x1, 0, "¡El otro día me compré un coche\0nuevo! ¡Es europeo! ¡Yupiii!" },
    { 0, 0, "Pero tiene el volante a la\0derecha. Hay que conducir por la\0izquierda, ¿no?" },
};

ccEvMsgData pcMsg21_14[1] = {
    { 0, 0, "He oído que van a abrir más\0servidores aparte del \x83\xA9." },
};

ccEvMsgData pcMsg21_30[2] = {
    { 0x1, 0, "Los únicos personajes masculinos\0que recuerdo son Balmung y Orca.\0\0" },
    { 0, 0, "¿Cómo? ¿No se llama así? Qué \0más da. No tiene importancia." },
};

ccEvMsgData pcMsg21_31[2] = {
    { 0x1, 0, "Estaba conduciendo por el puerto\0el otro día con una chica que\0acababa de conocer." },
    { 0, 0, "Estaba quedando como Dios hasta\0que se acabó la gasolina. Eso no\0le hizo mucha gracia." },
};

ccEvMsgData pcMsg21_06[1] = {
    { 0, 0, "Oí que este juego... es peligroso." },
};

ccEvMsgData pcMsg21_16[2] = {
    { 1, 0, "¡Ya sé! Eres Nishikawa, ¿verdad?\0Aún compras esas estúpidas\0cartas?" },
    { 0, 0, "¿Cómo? ¿No eres Nishikawa? ¡Oh, el\0otro día también te confundí con\0otra persona! ¡Lo siento!" },
};

ccEvMsgData pcMsg21_26[2] = {
    { 1, 0, "Lo siento, soy malísimo\0recordando caras. En la última\0reunión de alumnos..." },
    { 0, 0, "... mi profesor se me acercó y le\0dije: \"¿Quién demonios es Ud.?\"\0El pobre puso una cara muy triste." },
};

ccEvMsgData pcMsg21_07[1] = {
    { 0, 0, "He oído que el juego continúa\0aunque te lo acabes." },
};

ccEvMsgData pcMsg21_17[2] = {
    { 1, 0, "Estoy muy olvidadizo últimamente.\0Hasta he olvidado mi nombre real." },
    { 0, 0, "No, de verdad. ¿Quién soy?" },
};

ccEvMsgData pcMsg21_27[2] = {
    { 1, 0, "Recuerdo nombres de chicas.\0Meg, Yuki, Shoko, Kana, Sayaka...\0¡Me acuerdo de todas!" },
    { 0, 0, "¡Eh! Tú eres el otro personaje de\0Kaori, ¿verdad? Hablas igual.\0¿Cómo? ¿Que no? Ummm..." },
};

ccEvMsgData* pcMsg21[48] = {
    pcMsg21_00,
    pcMsg21_10,
    pcMsg21_20,
    pcMsg21_01,
    pcMsg21_11,
    pcMsg21_21,
    pcMsg21_02,
    pcMsg21_12,
    pcMsg21_22,
    pcMsg21_03,
    pcMsg21_13,
    pcMsg21_23,
    pcMsg21_04,
    pcMsg21_28,
    pcMsg21_29,
    pcMsg21_14,
    pcMsg21_30,
    pcMsg21_31,
    pcMsg21_06,
    pcMsg21_16,
    pcMsg21_26,
    pcMsg21_07,
    pcMsg21_17,
    pcMsg21_27,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
    pcMsg21_01,
};

ccEvMsgData pcMsg22_00[1] = {
    { 0x100, 0, "¿Quieres saber algo?" },
};

ccEvMsgData pcMsg22_10[1] = {
    { 0, 0, "¿Entonces te gustan los secretos\0de Hirami? Tendré más la próxima\0vez que nos veamos ¿qué te parece?" },
};

ccEvMsgData pcMsg22_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg22_01[1] = {
    { 0, 0, "Solo puedes llevar un número\0limitado de objetos, así que \0guárdalos en el Refugio del Elfo." },
};

ccEvMsgData pcMsg22_11[1] = {
    { 0, 0, "Si quieres ahorrar dinero, tendrás\0que vender tus objetos." },
};

ccEvMsgData pcMsg22_21[1] = {
    { 0, 0, "Hirami dice: Ten cuidado\0con los jugadores extraños...\0Cuidado con lo que te rodea." },
};

ccEvMsgData pcMsg22_02[2] = {
    { 0x1, 0, "Si cambias tu equipamiento también\0cambian tus técnicas." },
    { 0, 0, "Al escoger el equipamiento\0deberías fijarte en las técnicas\0y no en los parámetros." },
};

ccEvMsgData pcMsg22_12[1] = {
    { 0, 0, "Oí que hay un objeto raro llamado\0\"Hyakkidouran\". ¿Qué idioma\0es ése? Suena genial." },
};

ccEvMsgData pcMsg22_22[2] = {
    { 0x1, 0, "Hirami cree que el jugador Wing\0es muy raro. ¿Qué aconseja Hirami?\0Mantente lejos. MUY lejos." },
    { 0, 0, "También hablé con Cima... ésa\0estaba en trance. ¡Vaya dos\0bichos raros!\0" },
};

ccEvMsgData pcMsg22_03[1] = {
    { 0, 0, "He oído que hay un hechizo para\0convocar a un góblin gigante.\0" },
};

ccEvMsgData pcMsg22_13[2] = {
    { 0x1, 0, "La versión japonesa de \"The\0World\" es la 2.75.\0\0" },
    { 0, 0, "Supongo que los parches de los\0distintos países llevan un tiempo." },
};

ccEvMsgData pcMsg22_23[2] = {
    { 0x1, 0, "¡Según la investigación de\0Hirami, las ondas venenosas fueron\0extraídas de Henako!" },
    { 0, 0, "Figúrate." },
};

ccEvMsgData pcMsg22_04[1] = {
    { 0, 0, "Hay objetos llamados \"Libros\"\0que pueden mejorar tu estado\0permanentemente." },
};

ccEvMsgData pcMsg22_28[2] = {
    { 0x1, 0, "Hay un arma rara llamada\0\"Alma de Géminis\" en algún sitio." },
    { 0, 0, "Asumo que es una Hoja Doble\0por lo de \"Géminis\".\0\0" },
};

ccEvMsgData pcMsg22_29[2] = {
    { 0x1, 0, "¡No quiero que TASK me gane\0como informador!" },
    { 0, 0, "¡Todas sus informaciones son\0timos! ¡Yo quiero decir la verdad!\0" },
};

ccEvMsgData pcMsg22_30[1] = {
    { 0, 0, "Hay Gruntis adultos con objetos\0inútiles, y también los hay con\0objetos raros." },
};

ccEvMsgData pcMsg22_31[2] = {
    { 0x1, 0, "¡He oído que el legendario objeto\0\"Grunty dorado\", existe realmente!" },
    { 0, 0, "Quería guardarlo en secreto, pero\0como informador tengo que\0decírselo a la gente." },
};

ccEvMsgData pcMsg22_32[1] = {
    { 0, 0, "Bell es muy rara. Tengo el\0presentimiento de que es una\0actriz o alguien famoso." },
};

// Unused
ccEvMsgData pcMsg22_05[1];
ccEvMsgData pcMsg22_15[1];
ccEvMsgData pcMsg22_25[1];

ccEvMsgData pcMsg22_06[1] = {
    { 0, 0, "He oído que hay un objeto llamado\0Asesinas de damas." },
};

ccEvMsgData pcMsg22_16[1] = {
    { 0, 0, "¡He oído que si reúnes un conjunto\0de equipamiento, puedes convocar\0algo! ¡Y que es muy bonito!\0" },
};

ccEvMsgData pcMsg22_26[2] = {
    { 1, 0, "Desde mi punto de vista, M-78\0es un gran mentiroso." },
    { 0, 0, "Casi me creí que\0era de otro planeta." },
};

ccEvMsgData pcMsg22_07[1] = {
    { 0, 0, "Los creadores del juego están\0realmente agradecidos de que\0hayas llegado tan lejos." },
};

ccEvMsgData pcMsg22_17[1] = {
    { 0, 0, "¡He oído que están creando nuevas\0clases de personajes para escoger!" },
};

ccEvMsgData pcMsg22_27[2] = {
    { 1, 0, "Oí que alguien tiene un arma para\0convocar a un \"Guerrero Herido\"." },
    { 0, 0, "Aparentemente hay una gran\0explosión. Da miedo, ¿eh?\0" },
};

ccEvMsgData* pcMsg22[48] = {
    pcMsg22_00,
    pcMsg22_10,
    pcMsg22_20,
    pcMsg22_01,
    pcMsg22_11,
    pcMsg22_21,
    pcMsg22_02,
    pcMsg22_12,
    pcMsg22_22,
    pcMsg22_03,
    pcMsg22_13,
    pcMsg22_23,
    pcMsg22_04,
    pcMsg22_28,
    pcMsg22_29,
    pcMsg22_30,
    pcMsg22_31,
    pcMsg22_32,
    pcMsg22_06,
    pcMsg22_16,
    pcMsg22_26,
    pcMsg22_07,
    pcMsg22_17,
    pcMsg22_27,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
    pcMsg22_01,
};

ccEvMsgData pcMsg23_00[1] = {
    { 0x100, 0, "¡Sí, eso es! ¡Vamos! ¡Adelante!\0" },
};

ccEvMsgData pcMsg23_10[1] = {
    { 0, 0, "Henako está cansada... Henako no\0tiene energía. Henako se va a\0dormir. Buenas noches, dice Henako." },
};

ccEvMsgData pcMsg23_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg23_01[1] = {
    { 0, 0, "Eres todo un caballero. ¿Te\0funcionan las hormonas? ¡Me\0estás poniendo a cien!" },
};

ccEvMsgData pcMsg23_11[1] = {
    { 0, 0, "¡Soy Henako, la diosa del amor!\0" },
};

ccEvMsgData pcMsg23_21[1] = {
    { 0, 0, "Lalalalalala Lalalalalala\0Lalalalalala" },
};

ccEvMsgData pcMsg23_02[1] = {
    { 0, 0, "Me llega, no sé, un aura\0muy fuerte de ti." },
};

ccEvMsgData pcMsg23_12[2] = {
    { 0x1, 0, "Déjame lanzar el rayo del amor\0sobre los que recorren\0ese camino." },
    { 0, 0, "¿Lo ves? ¿Sientes el amor ahora?" },
};

ccEvMsgData pcMsg23_22[1] = {
    { 0, 0, "¡Tú! ¡Identifícate en 16\0caracteres o menos!" },
};

ccEvMsgData pcMsg23_03[1] = {
    { 0, 0, "Sí, me fijo en esas extrañas\0vibraciones, pero tú... Tú tienes\0algo más." },
};

ccEvMsgData pcMsg23_13[2] = {
    { 0x1, 0, "Tócame y te achicharrarás. ¡Soy\0caliente, caliente, caliente! ¡SOY\0la Bomba Henako 2002!" },
    { 0, 0, "¡¡Eeeey!! ¿Te encuentras bien?\0¿Quién haría algo así?\0\0" },
};

ccEvMsgData pcMsg23_23[2] = {
    { 0x1, 0, "¡¡Estoy tan feliz!! Por favor,\0conoce al padre de Henako!\0\"Así que tú eres el novio\"." },
    { 0, 0, "Papá, ¿podemos casarnos esta\0noche? \"Vale\". ¡¡¡¡Guaaaay!!!!\0¡Gracias, papá!" },
};

ccEvMsgData pcMsg23_04[1] = {
    { 0, 0, "Oye, ¿sabes lo que significa \x83\xA9?\0¡¡Creo que tiene algo que ver con\0el cosmos!!" },
};

ccEvMsgData pcMsg23_28[2] = {
    { 0x1, 0, "¿Eres el paciente? ¡Tus síntomas\0son muy malos, así que tendremos\0que llevarte al quirófano!" },
    { 0, 0, "¡Abridle el pecho! ¡Qué corazón\0tan bonito! ¡Dadle Henamina C! ¡Si\0te gusta Henako lo hemos logrado!" },
};

ccEvMsgData pcMsg23_29[2] = {
    { 0x1, 0, "¿Un deux trois? ¡Oh no! ¡Mis pies\0se aflojan! ¡Abrázame, por favor!" },
    { 0, 0, "¡Tú! ¡Has puesto algo en mis \0zapatos! ¡Ahora sé bailar! ¡Sí!" },
};

ccEvMsgData pcMsg23_30[1] = {
    { 0, 0, "¡Te digo que la última caída del\0servidor se debió a mis ondas!\0¿Lo has entendido?" },
};

ccEvMsgData pcMsg23_31[2] = {
    { 0x1, 0, "¡Aquí tienes! ¡Una Henako fresca!\0¡Ponle esencia de amor como aliño!" },
    { 0, 0, "¡Los ingredientes son buenísimos!\0¡Puedes comerla tal cual!" },
};

ccEvMsgData pcMsg23_32[2] = {
    { 0x1, 0, "¡Chuu chuuu! ¡Sale el tren Henako!\0¡Última parada, tu corazón!\0\0" },
    { 0, 0, "¡Si no lo coges morirán varias\0personas! Es un tren, así que por\0supuesto tú morirás también." },
};

// Unused
ccEvMsgData pcMsg23_05[1];
ccEvMsgData pcMsg23_15[1];
ccEvMsgData pcMsg23_25[1];

ccEvMsgData pcMsg23_06[1] = {
    { 0, 0, "¡Los hackers y los rockeros son\0gente que te hace vibrar!" },
};

ccEvMsgData pcMsg23_16[2] = {
    { 1, 0, "¡Festival Henako! ¡Eh, tú!\0¡Vamos, a bailar!" },
    { 0, 0, "¡Canción Henako! Hena, Hena\0(¡biiip!) ¡Hena, Canta y Hena!" },
};

ccEvMsgData pcMsg23_26[2] = {
    { 1, 0, "¡Bienvenido al Grand Prix Henako!\0¡Ciudado con la Curva Henapin!\0¡¿Será una maldición de Hena?!\0" },
    { 0, 0, "¡Oh no! ¡Despierta! ¡Despierta con\0un beso de Henako!" },
};

ccEvMsgData pcMsg23_07[2] = {
    { 0x1, 0, "Parece que la vibración se fue y\0ahora soy una chica normal.%9%A" },
    { 0, 0, "¡Pero sin esta vibración el aura\0del cosmos se debilita y eso hace\0que te desee! ¡¡Beso, beso!!\0" },
};

ccEvMsgData pcMsg23_17[2] = {
    { 0x1, 0, "¡Eh, tú! ¡Ven a que Henako te lea\0la fortuna!" },
    { 0, 0, "¿Lo ves? ¡Yo sí lo veo! ¡Os veo\0a ti y a Henako enamorados!" },
};

ccEvMsgData pcMsg23_27[2] = {
    { 0x1, 0, "¡Henamonstruo! Henapi (Nivel 5)\0Ataques: Hena Vibra, Hena Agarre." },
    { 0, 0, "¡Te atacaré con el Hena Vibra y te\0cogeré con el Hena Agarre!" },
};

ccEvMsgData* pcMsg23[48] = {
    pcMsg23_00,
    pcMsg23_10,
    pcMsg23_20,
    pcMsg23_01,
    pcMsg23_11,
    pcMsg23_21,
    pcMsg23_02,
    pcMsg23_12,
    pcMsg23_22,
    pcMsg23_03,
    pcMsg23_13,
    pcMsg23_23,
    pcMsg23_04,
    pcMsg23_28,
    pcMsg23_29,
    pcMsg23_30,
    pcMsg23_31,
    pcMsg23_32,
    pcMsg23_06,
    pcMsg23_16,
    pcMsg23_26,
    pcMsg23_07,
    pcMsg23_17,
    pcMsg23_27,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
    pcMsg23_01,
};

ccEvMsgData pcMsg24_00[1] = {
    { 0x100, 0, "......... .\0... 10 513N70... .\0H3 3574d0 P3N54nd0 4190..." },
};

ccEvMsgData pcMsg24_10[1] = {
    { 0, 0, "UMM... ¿p0dR145 d3j4rm3 5014 p0r\0uN 713mp0? n0 pu3d0 c0nc3n7r4rm3\0cu4nd0 h4y a19U13n c3Rc4." },
};

ccEvMsgData pcMsg24_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg24_01[1] = {
    { 0, 0, "¿Cuánto tiempo llevas jugando\0a este juego?" },
};

ccEvMsgData pcMsg24_11[1] = {
    { 0, 0, "¿Cómo? ¿Qué es lo que quieres?\0\0" },
};

ccEvMsgData pcMsg24_21[2] = {
    { 0x1, 0, "Eh... espera un segundo... Um...\0uh... ¡Tío, he olvidado lo que iba\0a decir!" },
    { 0, 0, "Espera, no me hables ahora.\0Recordaré lo que iba a decir.\0Dame un segundo." },
};

ccEvMsgData pcMsg24_02[1] = {
    { 0, 0, "Oí un rumor muy malo sobre el\0juego una vez... espero que solo\0sea un rumor...\0" },
};

ccEvMsgData pcMsg24_12[1] = {
    { 0, 0, "¿Quieres saber cómo conseguir\0objetos? No es tan difícil,\0piensa." },
};

ccEvMsgData pcMsg24_22[2] = {
    { 0x1, 0, "Uh... espera un segundo... Um...\0¡Tío, he olvidado lo que iba\0a decir!" },
    { 0, 0, "¡Ah, sí, ya me acuerdo! Es sobre\0el objeto. Eh... creo.\0\0" },
};

ccEvMsgData pcMsg24_03[1] = {
    { 0, 0, "Ese ruido... Es..." },
};

ccEvMsgData pcMsg24_13[1] = {
    { 0, 0, "Vale, ya lo entiendo. Buff, este\0juego es muy inestable." },
};

ccEvMsgData pcMsg24_23[2] = {
    { 0x1, 0, "¡Ah, vale! Lo entiendo..." },
    { 0, 0, "Pero espera... No puede ser eso...\0\0" },
};

ccEvMsgData pcMsg24_04[1] = {
    { 0, 0, "El servidor cerrado se reabre...\0Espero que sea solo yo..." },
};

ccEvMsgData pcMsg24_14[2] = {
    { 1, 0, "El Servidor \x83\xA9 se reabre sin\0respuestas sobre los problemas." },
    { 0, 0, "Tengo la sensación de que\0ocultan algo a los usuarios desde\0que el servidor se cayó." },
};

ccEvMsgData pcMsg24_24[2] = {
    { 1, 0, "He escrito una opinión sobre estos\0problemas en mi web. Pásate\0y léela.\0" },
    { 0, 0, "Está en http://www.grandes_c ...\0¿Uh? Oh, lo siento, me despisté \0un segundo, luego te la digo.\0" },
};

ccEvMsgData pcMsg24_05[1] = {
    { 0, 0, "La red está llena de rumores...\0Pero aún no entiendo..." },
};

ccEvMsgData pcMsg24_15[2] = {
    { 1, 0, "Ummm... Me pregunto..." },
    { 0, 0, "Tengo la sensación de que abren\0nuevos servidores para ocultar\0los problemas." },
};

ccEvMsgData pcMsg24_25[2] = {
    { 1, 0, "La página de la que te hablé el\0otro día ha desaparecido." },
    { 0, 0, "Usaba un proveedor gratuito, pero\0se ha esfumado. Supongo que las\0cosas no salen como uno quiere." },
};

ccEvMsgData pcMsg24_06[1] = {
    { 0, 0, "31 4nUnC10 d3 14 CC 713N3\0" "53n71d0... p3r0... 70d0 3nc4j4\0d3m4si4d0." },
};

ccEvMsgData pcMsg24_16[2] = {
    { 1, 0, "L4 cc c0Rp., h4Ck3R5, viRu5, y\0\"7h3 W0R1d\". ¡4190 0cUrr3\0c0n 3573 jU390! ¡¡¡¡P3r0 n0 53\0" },
    { 0, 0, "10 9u3 3s!!!!\0\0\0" },
};

ccEvMsgData pcMsg24_26[2] = {
    { 1, 0, "¿Mmm? ¿9u3 3R4? ¡m41d1ci0n, 10\0h3 01v1d4d0! V4m05, ¿9u3 3R4?" },
    { 0, 0, "¡4h, 51! ¡¡¡¡M4ñ4n4 5413n 145 \0nu3v45 f0705 d3 yuk4!!!!" },
};

ccEvMsgData pcMsg24_07[1] = {
    { 0, 0, "35t0y p3n5and0 35CR181r un4\0n0v314 d5 n0-f1cc10n 508r3 lo\09u3 p450 3N \"7h3 W0R1d\"." },
};

ccEvMsgData pcMsg24_17[2] = {
    { 1, 0, "H3 11394d0 a un4 c0nc1U51oN 508r3\0" "105 C0M45 y 105 3RR0r35." },
    { 0, 0, "¡¡¡¡¡¡N0 3n713nd0 813n N4d4\0d3 3570!!!!!!" },
};

ccEvMsgData pcMsg24_27[2] = {
    { 1, 0, "¿Mmm? ¿9u3 3R4? ¡m41d1ci0n, 10\0h3 01v1d4d0! V4m05, ¿9u3 3R4?" },
    { 0, 0, "UMM... ¡4H, 51! ¡h0y 35 3\0cUmp134ñ0s d3 mi 35p054! ¡¡T10, 51\0m3 01v1d0 d3 350 m3 m474!!\0" },
};

ccEvMsgData* pcMsg24[48] = {
    pcMsg24_00,
    pcMsg24_10,
    pcMsg24_20,
    pcMsg24_01,
    pcMsg24_11,
    pcMsg24_21,
    pcMsg24_02,
    pcMsg24_12,
    pcMsg24_22,
    pcMsg24_03,
    pcMsg24_13,
    pcMsg24_23,
    pcMsg24_04,
    pcMsg24_14,
    pcMsg24_24,
    pcMsg24_05,
    pcMsg24_15,
    pcMsg24_25,
    pcMsg24_06,
    pcMsg24_16,
    pcMsg24_26,
    pcMsg24_07,
    pcMsg24_17,
    pcMsg24_27,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
    pcMsg24_01,
};

ccEvMsgData pcMsg25_00[1] = {
    { 0x100, 0, "Oh, hola." },
};

ccEvMsgData pcMsg25_10[2] = {
    { 0x1, 0, "Oye oye, ¿podrías mirarme sin esos\0ojos de cachorrito desvalido?" },
    { 0, 0, "Por si te sirve de algo, creo que\0los genios están un poco \0pirados... Ja ja." },
};

ccEvMsgData pcMsg25_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg25_01[1] = {
    { 0, 0, "He jugado mucho a este juego, pero\0es como los demás RPG.\0¿Existe un verdadero RPG?" },
};

ccEvMsgData pcMsg25_11[2] = {
    { 0x1, 0, "A todo el mundo le gusta la\0estabilidad. Los RPG, la sociedad,\0todo es siempre lo mismo." },
    { 0, 0, "Eso es lo que la gente quiere.\0\0" },
};

ccEvMsgData pcMsg25_21[1] = {
    { 0, 0, "Hay demasiada tranquilidad.\0¿Entonces vamos a vivir así? ¿O\0vamos a poner nuestras propias" },
};

ccEvMsgData pcMsg25_02[1] = {
    { 0, 0, "reglas? Si no pasa nada distinto\0en el juego, creo que no conectaré \0por una temporada. Es una pena..." },
};

ccEvMsgData pcMsg25_12[1] = {
    { 0, 0, "No hace falta una revolución, pero\0si tienes miedo del cambio, ¿cómo\0vas a evolucionar y avanzar?" },
};

ccEvMsgData pcMsg25_22[1] = {
    { 0, 0, "¿En qué cosas crees? Yo digo:\0Sigue tu instinto." },
};

ccEvMsgData pcMsg25_03[1] = {
    { 0, 0, "¡No sabía que había una prueba\0oculta como ésta! El juego parece\0más profundo de lo que creía." },
};

ccEvMsgData pcMsg25_13[1] = {
    { 0, 0, "Creo que algo va a ocurrir.\0Derramamiento de sangre. Créeme.\0Sin dolor no hay ganancia." },
};

ccEvMsgData pcMsg25_23[1] = {
    { 0, 0, "No sé si es un acontecimiento\0aislado o el comienzo de algo\0grande... ¿quién sabe?" },
};

ccEvMsgData pcMsg25_04[1] = {
    { 0, 0, "No sabía que habían añadido\0efectos por si se caía el servidor.\0Debo reevaluar este juego." },
};

ccEvMsgData pcMsg25_14[2] = {
    { 1, 0, "Creo que la apertura del nuevo\0servidor es el resultado de\0nuestra victoria. ¿Me equivoco?" },
    { 0, 0, "Pero si es así, ¿qué provocó la\0caída del servidor en primer\0lugar?" },
};

ccEvMsgData pcMsg25_24[2] = {
    { 1, 0, "Esos idiotas pacifistas se rasgan\0las vestiduras por lo que ha\0pasado últimamente." },
    { 0, 0, "¡Pero ésta es la verdadera\0naturaleza de un juego online! ¡El\0mito ALTIMIT ha sido destruido!\0" },
};

ccEvMsgData pcMsg25_05[1] = {
    { 0, 0, "Esto se pone bien. ¡Así debería\0ser un RPG!" },
};

ccEvMsgData pcMsg25_15[2] = {
    { 1, 0, "Las continuas caídas de servidores\0parecen un ominoso signo para \0\"The World\"." },
    { 0, 0, "¡El saturado mundo está \0comenzando a borrar todo! ¡Ja ja\0ja ja ja! ¡Interesante!" },
};

ccEvMsgData pcMsg25_25[2] = {
    { 1, 0, "¡El preludio a la destrucción ha\0comenzado! ¡Que suene la serenata\0de la destrucción!" },
    { 0, 0, "¡Destruye! ¡Destrúyelo todo!\0¡La destrucción es el principio\0de la creación!" },
};

ccEvMsgData pcMsg25_06[1] = {
    { 0, 0, "Este caos es justo lo que he\0estado esperando. ¡Tomaré \0la iniciativa!" },
};

ccEvMsgData pcMsg25_16[1] = {
    { 0, 0, "¡Ja ja ja ja! ¡Este caos es el\0preludio de la revolución! ¡Coged\0las armas! ¡Escuchad mi voz!" },
};

ccEvMsgData pcMsg25_26[2] = {
    { 1, 0, "¡El hombre es un ser pecador! ¡Los\0dioses devuelven todo al origen\0para crear una nueva utopía!\0" },
    { 0, 0, "¡Eso no es malo!" },
};

ccEvMsgData pcMsg25_07[1] = {
    { 0, 0, "Sueños fracasados... Esperanzas y\0ambición perdidas... ¡No!\0¡¡¡Recrearé el caos!!!" },
};

ccEvMsgData pcMsg25_17[2] = {
    { 1, 0, "La gente me llama rebelde, y quizá \0sea verdad para los que viven en\0las templadas aguas de la paz." },
    { 0, 0, "¡Sin embargo! No. No importa lo\0que diga, solo parecerá el ladrido\0del perdedor. Ahora me marcho." },
};

ccEvMsgData pcMsg25_27[1] = {
    { 0, 0, "Este mundo es un sueño pasajero.\0Sin embargo, el tiempo pasará,\0¡y la historia se repetirá!" },
};

ccEvMsgData* pcMsg25[48] = {
    pcMsg25_00,
    pcMsg25_10,
    pcMsg25_20,
    pcMsg25_01,
    pcMsg25_11,
    pcMsg25_21,
    pcMsg25_02,
    pcMsg25_12,
    pcMsg25_22,
    pcMsg25_03,
    pcMsg25_13,
    pcMsg25_23,
    pcMsg25_04,
    pcMsg25_14,
    pcMsg25_24,
    pcMsg25_05,
    pcMsg25_15,
    pcMsg25_25,
    pcMsg25_06,
    pcMsg25_16,
    pcMsg25_26,
    pcMsg25_07,
    pcMsg25_17,
    pcMsg25_27,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
    pcMsg25_01,
};

ccEvMsgData pcMsg26_00[1] = {
    { 0x100, 0, "¡Os queda un largo camino antes\0de poder hablarme!" },
};

ccEvMsgData pcMsg26_10[2] = {
    { 0x1, 0, "¿Aún aquí? ¡¿Cuál es el problema?!\0¡¿Es tan complicado de entender?!" },
    { 0, 0, "Si está entendido, entonces largo." },
};

ccEvMsgData pcMsg26_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg26_01[1] = {
    { 0, 0, "Últimamente no hay más que\0palurdos. ¿No saben que este juego\0es demasiado denso para ellos?" },
};

ccEvMsgData pcMsg26_11[1] = {
    { 0, 0, "Todo el mundo está siempre con\0Balmung o con Orca. \"The World\"\0no gira alrededor de ELLOS." },
};

ccEvMsgData pcMsg26_21[1] = {
    { 0, 0, "¡Con quién te crees que hablas!\0Seguro de que has oído sobre mí...\0... ¡¿Que no?!" },
};

ccEvMsgData pcMsg26_02[1] = {
    { 0, 0, "Umm, ¿seré el más fuerte ahora?\0No he visto a ese dichoso Orca\0últimamente..." },
};

ccEvMsgData pcMsg26_12[1] = {
    { 0, 0, "¡Ja ja ja ja! Tenemos\0prácticamente la misma fuerza." },
};

ccEvMsgData pcMsg26_22[2] = {
    { 0x1, 0, "Llevo jugando desde que Blamung\0era un niño de teta..." },
    { 0, 0, "¡Te pillé, en los juegos nadie\0\"crece\" en la pantalla!\0Ya deberías saber eso.\0" },
};

ccEvMsgData pcMsg26_03[1] = {
    { 0, 0, "Últimamente esto está interesante.\0Los usuarios normales empezaban\0a aburrirme.\0" },
};

ccEvMsgData pcMsg26_13[1] = {
    { 0, 0, "¿Qué está pasando?" },
};

ccEvMsgData pcMsg26_23[1] = {
    { 0, 0, "Wing es un inútil pero tiene algo.\0Logra despertar los instintos\0maternales." },
};

ccEvMsgData pcMsg26_04[1] = {
    { 0, 0, "Parece que el \x83\xA9 no es normal.\0Bueno, eso demuestra mi fuerza.\0\0" },
};

ccEvMsgData pcMsg26_14[2] = {
    { 1, 0, "Últimamente uso Wing para\0comprar objetos. No es tan malo." },
    { 0, 0, "Digo cualquier cosa agradable y es\0feliz. Es como un perro." },
};

ccEvMsgData pcMsg26_24[2] = {
    { 1, 0, "Balmung ahora va de guay, pero\0el personaje que tiene es uno\0especial que ganó en una prueba." },
    { 0, 0, "¡Su antiguo cuerpo era tan vulgar!\0Te reirías si lo vieras ahora." },
};

ccEvMsgData pcMsg26_05[1] = {
    { 0, 0, "¡No te creerías el monstruo que\0me encontré el otro día! ¡¿De\0dónde vendría?!" },
};

ccEvMsgData pcMsg26_15[2] = {
    { 1, 0, "¡Wing es idiota! ¡Tarda 15 min.\0solo para traerme una\0Poción Curativa!" },
    { 0, 0, "¡Casi muero por su culpa! Llegó \0en el último segundo, así que le\0usé como señuelo para huir." },
};

ccEvMsgData pcMsg26_25[2] = {
    { 1, 0, "Todo es una locura, con esos raros\0monstruos y las caídas de\0servidores." },
    { 0, 0, "¡Pero según cómo lo mires,\0también es interesante!\0\0" },
};

ccEvMsgData pcMsg26_06[1] = {
    { 0, 0, "¡Muerte y destrucción! ¡Solo yo\0quedaré vivo! ¡Sí! Solo yo...\0Jajajajaja..." },
};

ccEvMsgData pcMsg26_16[2] = {
    { 1, 0, "¡Tú, perro! ¡Inclínate ante mí!\0" },
    { 0, 0, "¡El caos y la destrucción me\0rodean! ¡Este éxtasis es\0increíble!" },
};

ccEvMsgData pcMsg26_26[1] = {
    { 0, 0, "¡Lo siento, no tengo tiempo de\0hablar con un perro! ¡Aparta\0de mi vista!" },
};

ccEvMsgData pcMsg26_07[1] = {
    { 0, 0, "Ya no es divertido... Todo vuelve\0a ser como antes...\0\0" },
};

ccEvMsgData pcMsg26_17[1] = {
    { 0, 0, "¡Qué aburrimiento! ¡Ha vuelto la\0rutina diaria! Creo que iré a\0burlarme de Wing." },
};

ccEvMsgData pcMsg26_27[2] = {
    { 1, 0, "¿Qué? ¿Quieres algo de mí?\0me? Estoy aburrido, así que te\0escucharé." },
    { 0, 0, "¡Pero si es aburrido, te costará \0" "50000! Si es interesante, 3000." },
};

ccEvMsgData* pcMsg26[48] = {
    pcMsg26_00,
    pcMsg26_10,
    pcMsg26_20,
    pcMsg26_01,
    pcMsg26_11,
    pcMsg26_21,
    pcMsg26_02,
    pcMsg26_12,
    pcMsg26_22,
    pcMsg26_03,
    pcMsg26_13,
    pcMsg26_23,
    pcMsg26_04,
    pcMsg26_14,
    pcMsg26_24,
    pcMsg26_05,
    pcMsg26_15,
    pcMsg26_25,
    pcMsg26_06,
    pcMsg26_16,
    pcMsg26_26,
    pcMsg26_07,
    pcMsg26_17,
    pcMsg26_27,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
    pcMsg26_01,
};

ccEvMsgData pcMsg27_00[1] = {
    { 0x100, 0, "Estoy bien, gracias." },
};

ccEvMsgData pcMsg27_10[1] = {
    { 0, 0, "¿Qué? Sí, ¿puedo ayudarte?" },
};

ccEvMsgData pcMsg27_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg27_01[1] = {
    { 0, 0, "Acabo de empezar a jugar, pero\0ya me gusta, gracias." },
};

ccEvMsgData pcMsg27_11[1] = {
    { 0, 0, "Correcto. Hay algunos enemigos\0tremendos." },
};

ccEvMsgData pcMsg27_21[1] = {
    { 0, 0, "Me confunden mucho con un\0policía cosaco." },
};

ccEvMsgData pcMsg27_02[1] = {
    { 0, 0, "Creo que ya me estoy acostumbrando\0al juego, gracias." },
};

ccEvMsgData pcMsg27_12[1] = {
    { 0, 0, "Correcto. Parece que no puedo\0conseguir buenas armas." },
};

ccEvMsgData pcMsg27_22[1] = {
    { 0, 0, "Correcto, no tengo sentido de la\0orientación, pero eso lo hace más\0emocionante también." },
};

ccEvMsgData pcMsg27_03[1] = {
    { 0, 0, "El servidor se cayó, pero no tuve\0ningún problema, gracias." },
};

ccEvMsgData pcMsg27_13[2] = {
    { 0x1, 0, "La caída no provocó problemas,\0pero el relámpago causó un\0apagón en el barrio." },
    { 0, 0, "Correcto. Perdí unas 6 horas de\0datos del juego..." },
};

ccEvMsgData pcMsg27_23[1] = {
    { 0, 0, "Voy a desconectar pronto. Tengo\0que madrugar." },
};

ccEvMsgData pcMsg27_04[1] = {
    { 0, 0, "Hay más aventura ahora que el \x83\xA9\0ha abierto, gracias." },
};

ccEvMsgData pcMsg27_14[1] = {
    { 0, 0, "La Corp. CC es una empresa que\0siempre pone al cliente primero,\0¡así que arriba la Corp. CC!" },
};

ccEvMsgData pcMsg27_24[1] = {
    { 0, 0, "Debería dejar de usar ciertas\0palabras. Sueno como un idiota." },
};

ccEvMsgData pcMsg27_05[1] = {
    { 0, 0, "Hay muchos problemas de\0servidores, pero sé que los\0repararán, gracias." },
};

ccEvMsgData pcMsg27_15[1] = {
    { 0, 0, "Me encantaba ese juego de la CC\0Corp. donde atrapabas gatos." },
};

ccEvMsgData pcMsg27_25[2] = {
    { 1, 0, "Es muy difícil quitarse un hábito." },
    { 0, 0, "¡Ya lo estoy haciendo otra vez!\0" },
};

ccEvMsgData pcMsg27_06[1] = {
    { 0, 0, "Hackers... me preocupan...\0gracias." },
};

ccEvMsgData pcMsg27_16[1] = {
    { 0, 0, "¿Dónde aprenden los hackers?\0No creo que enseñen esas cosas\0en el colegio." },
};

ccEvMsgData pcMsg27_26[1] = {
    { 0, 0, "Mi apellido no es Watanabe ni\0Okada ni Jokura.\0\0" },
};

ccEvMsgData pcMsg27_07[1] = {
    { 0, 0, "Ha vuelto a la normalidad, pero\0siento algo diferente, gracias.\0" },
};

ccEvMsgData pcMsg27_17[2] = {
    { 1, 0, "¡Correr por la mañana es una gran\0forma de empezar el día!\0" },
    { 0, 0, "¡El otro día me choqué con la\0chica que me gusta!" },
};

ccEvMsgData pcMsg27_27[1] = {
    { 0, 0, "¡Tengo una nueva tarjeta de vídeo!\0¡Los gráficos son fantásticos!" },
};

ccEvMsgData* pcMsg27[48] = {
    pcMsg27_00,
    pcMsg27_10,
    pcMsg27_20,
    pcMsg27_01,
    pcMsg27_11,
    pcMsg27_21,
    pcMsg27_02,
    pcMsg27_12,
    pcMsg27_22,
    pcMsg27_03,
    pcMsg27_13,
    pcMsg27_23,
    pcMsg27_04,
    pcMsg27_14,
    pcMsg27_24,
    pcMsg27_05,
    pcMsg27_15,
    pcMsg27_25,
    pcMsg27_06,
    pcMsg27_16,
    pcMsg27_26,
    pcMsg27_07,
    pcMsg27_17,
    pcMsg27_27,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
    pcMsg27_01,
};

ccEvMsgData pcMsg28_00[1] = {
    { 0x100, 0, "¿Edad, sexo?... Oh, hola,\0#0." },
};

ccEvMsgData pcMsg28_10[2] = {
    { 0x1, 0, "Tras hablar contigo, ansío\0investigar un poco..." },
    { 0, 0, "Eso es todo lo que ocupa mi\0mente ahora. Luego\0hablamos." },
};

ccEvMsgData pcMsg28_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg28_01[1] = {
    { 0, 0, "Éste es mi primer juego en línea,\0así que aún no lo entiendo bien..." },
};

ccEvMsgData pcMsg28_11[1] = {
    { 0, 0, "Soy licenciado en biología, así \0que no tengo ni idea de\0ordenadores." },
};

ccEvMsgData pcMsg28_21[1] = {
    { 0, 0, "Esto me ronda la cabeza hace\0tiempo. ¿Por qué solo hay 5 notas,\0desde insu a sobresaliente?" },
};

ccEvMsgData pcMsg28_02[1] = {
    { 0, 0, "Hasta hace poco no usaba las\0palabras clave." },
};

ccEvMsgData pcMsg28_12[2] = {
    { 0x1, 0, "Ummm... la estructura evolutiva de\0los organismos de este mundo\0es asombrosa.\0" },
    { 0, 0, "¿Cómo se reproducen los monstruos?\0Me encantaría escribir una tesis." },
};

ccEvMsgData pcMsg28_22[2] = {
    { 0x1, 0, "Nunca he hablado con nadie del\0sexo opuesto, porque me he\0pasado la vida estudiando." },
    { 0, 0, "Esto es embarazoso, pero espero\0que pueda conducir a algo en\0el futuro." },
};

ccEvMsgData pcMsg28_03[1] = {
    { 0, 0, "Fue una gran impresión cuando se\0cayó el servidor." },
};

ccEvMsgData pcMsg28_13[2] = {
    { 0x1, 0, "¿Cómo se cae un servidor? ¿Lo\0está sosteniendo alguien o algo\0así? ¿Qué es lo que ocurre?" },
    { 0, 0, "¡¿Cómo?! ¡¿Que no es así?! ¡Qué \0vergüenza! La verdad es que\0no sé nada." },
};

ccEvMsgData pcMsg28_23[2] = {
    { 0x1, 0, "¡Lo que me dejó pasmado es que la\0chica con la que hablé el otro día\0en realidad era un chico!" },
    { 0, 0, "¡Esto es demasiado fuerte! ¡¿A\0dónde va a llegar el mundo?! Pero\0por ese motivo investigamos." },
};

ccEvMsgData pcMsg28_28[1] = {
    { 0, 0, "Ni siquiera he visitado las zonas\0de \x83\xA9 aún. Parece que allí los\0enemigos son más fuertes." },
};

ccEvMsgData pcMsg28_29[2] = {
    { 0x1, 0, "Supongo que ahora mucha gente\0juega en el Servidor \x83\xA9." },
    { 0, 0, "Es muy divertido. Oh, acabo de\0imaginar una gran migración al\0estilo de los Diez Mandamientos." },
};

ccEvMsgData pcMsg28_30[1] = {
    { 0, 0, "He oído que tus notas bajan cuando\0te pones a jugar, ¡pero eso es\0totalmente falso!" },
};

ccEvMsgData pcMsg28_31[1] = {
    { 0, 0, "Ni siquiera he visitado las zonas\0de \x83\xA9 aún. Parece que allí los\0enemigos son más fuertes." },
};

ccEvMsgData pcMsg28_32[2] = {
    { 0x1, 0, "El otro día me topé con un nuevo\0monstruo, pero me mató antes de\0poder observarlo o experimentar." },
    { 0, 0, "Muy agresivo. Pero estoy seguro de\0que si me aproximo con amor, se\0abrirá a mí.\0" },
};

ccEvMsgData pcMsg28_33[2] = {
    { 0x1, 0, "Las criaturas pequeñas nunca\0muestran sus debilidades, porque\0supondría la muerte." },
    { 0, 0, "Ruido y caídas del servidor. \"The\0World\" es muy auténtico. Espero\0que lo arreglen pronto." },
};

ccEvMsgData pcMsg28_06[1] = {
    { 0, 0, "¿Un simple virus de un hacker\0influye tanto en el juego?" },
};

ccEvMsgData pcMsg28_16[1] = {
    { 0, 0, "Soy biólogo, así que si se tratara\0de un virus real sabría algo,\0pero éste es digital." },
};

ccEvMsgData pcMsg28_26[1] = {
    { 0, 0, "Henako me ha dicho que a los\0hackers que están extendiendo el\0virus también les gusta el fútbol." },
};

ccEvMsgData pcMsg28_07[1] = {
    { 0, 0, "¿Qué estaría ocurriendo... ?" },
};

ccEvMsgData pcMsg28_17[2] = {
    { 1, 0, "¿Has oído hablar de los travestis\0de internet? El otro día me\0encontré con alguien así." },
    { 0, 0, "Me pregunto si la causa son las\0frustraciones de la vida real.\0Una investigación interesante...\0" },
};

ccEvMsgData pcMsg28_27[2] = {
    { 1, 0, "Henako me ha leído la fortuna,\0¡y dice que me casaré!" },
    { 0, 0, "No creo en cosas no científicas\0como el destino, pero espero que\0se convierta en realidad." },
};

ccEvMsgData* pcMsg28[48] = {
    pcMsg28_00,
    pcMsg28_10,
    pcMsg28_20,
    pcMsg28_01,
    pcMsg28_11,
    pcMsg28_21,
    pcMsg28_02,
    pcMsg28_12,
    pcMsg28_22,
    pcMsg28_03,
    pcMsg28_13,
    pcMsg28_23,
    pcMsg28_28,
    pcMsg28_29,
    pcMsg28_30,
    pcMsg28_31,
    pcMsg28_32,
    pcMsg28_33,
    pcMsg28_06,
    pcMsg28_16,
    pcMsg28_26,
    pcMsg28_07,
    pcMsg28_17,
    pcMsg28_27,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
    pcMsg28_01,
};

ccEvMsgData pcMsg29_00[1] = {
    { 0x100, 0, "Muy buenas." },
};

ccEvMsgData pcMsg29_10[2] = {
    { 0x1, 0, ".................. ..." },
    { 0, 0, "¡Lo sien... to! El servidor se\0ha... vuelto a... caer... Luego...\0hablamos..." },
};

ccEvMsgData pcMsg29_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg29_01[1] = {
    { 0, 0, "Siento como si fuera al mismo\0lugar una y otra vez...\0\0" },
};

ccEvMsgData pcMsg29_11[1] = {
    { 0, 0, "Cuando le dije a Yuckey que me\0curry, solo respondió: \"Ah\".\0¿Qué significa eso?\0" },
};

ccEvMsgData pcMsg29_21[1] = {
    { 0, 0, "Cuando le dije a Yuckey que me\0pan, solo respondió: \"Ah\".\0¿Qué significa eso?" },
};

ccEvMsgData pcMsg29_02[1] = {
    { 0, 0, "¿Conoces la Estatua Zeit del Foro?\0Me estoy aficionando mucho\0últimamente." },
};

ccEvMsgData pcMsg29_12[1] = {
    { 0, 0, "¡Tengo un objeto genial! ¡Bieeeen!" },
};

ccEvMsgData pcMsg29_22[1] = {
    { 0, 0, "He visto a Balmung hace poco. Me\0encantaría tener esas alas...\0\0" },
};

ccEvMsgData pcMsg29_03[1] = {
    { 0, 0, "Así que fue por el servidor...\0Creí que era mi ordenador" },
};

ccEvMsgData pcMsg29_13[1] = {
    { 0, 0, "El problema del servidor asusta,\0pero mi ordenador también falla.\0¡Espero que no se estropee!" },
};

ccEvMsgData pcMsg29_23[2] = {
    { 0x1, 0, "He oído que Blamung puede volar\0con esas alas. ¿Es cierto?" },
    { 0, 0, "Si es así, le envidio mucho...\0\0" },
};

ccEvMsgData pcMsg29_04[1] = {
    { 0, 0, "Como han reabierto el servidor \x83\xA9,\0quizá consigamos más jugadores." },
};

ccEvMsgData pcMsg29_14[2] = {
    { 1, 0, "Siempre es de noche en el pueblo\0del Servidor\x83\xA9. Odio la oscuridad." },
    { 0, 0, "Me doy la vuelta de inmediato si\0es de noche en un campo." },
};

ccEvMsgData pcMsg29_24[1] = {
    { 0, 0, "He tenido un accidente de coche\0y mi seguro acababa de caducar.\0¿Qué puedo hacer?" },
};

ccEvMsgData pcMsg29_05[1] = {
    { 0, 0, "El objeto raro que tenía se esfumó \0con la caída del servidor :-(" },
};

ccEvMsgData pcMsg29_15[1] = {
    { 0, 0, "¿No te parece mala señal que\0los servidores se sigan cayendo?" },
};

ccEvMsgData pcMsg29_25[1] = {
    { 0, 0, "Conseguí llegar a un acuerdo en\0el accidente que tuve el otro día.\0Qué alivio." },
};

ccEvMsgData pcMsg29_06[1] = {
    { 0, 0, "Quizá no sea buena idea estar\0jugando ahora...\0\0" },
};

ccEvMsgData pcMsg29_16[1] = {
    { 0, 0, "Este mundo está bastante jorobado,\0pero mi máquina tampoco está bien.\0El disco duro mete ruido.\0" },
};

ccEvMsgData pcMsg29_26[1] = {
    { 0, 0, "Estaba descartando objetos\0inservibles y tiré 84 Pociones\0Curativas por error." },
};

ccEvMsgData pcMsg29_07[1] = {
    { 0, 0, "Muy bien. ¡Voy a sacar todo lo\0que tenía almacenado\0y divertirme!" },
};

ccEvMsgData pcMsg29_17[2] = {
    { 1, 0, "Mi disco duro hace ruidos raros\0que suenan como una canción." },
    { 0, 0, "¿Crees que habrá algo ahí dentro?\0Me da demasiado miedo abrirlo." },
};

ccEvMsgData pcMsg29_27[2] = {
    { 1, 0, "Tiré al manantial un objeto que me\0había dado un amigo por error." },
    { 0, 0, "Se convirtió en un objeto vulgar.\0No sé qué voy a decirle." },
};

ccEvMsgData* pcMsg29[48] = {
    pcMsg29_00,
    pcMsg29_10,
    pcMsg29_20,
    pcMsg29_01,
    pcMsg29_11,
    pcMsg29_21,
    pcMsg29_02,
    pcMsg29_12,
    pcMsg29_22,
    pcMsg29_03,
    pcMsg29_13,
    pcMsg29_23,
    pcMsg29_04,
    pcMsg29_14,
    pcMsg29_24,
    pcMsg29_05,
    pcMsg29_15,
    pcMsg29_25,
    pcMsg29_06,
    pcMsg29_16,
    pcMsg29_26,
    pcMsg29_07,
    pcMsg29_17,
    pcMsg29_27,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
    pcMsg29_01,
};

ccEvMsgData pcMsg30_00[1] = {
    { 0x100, 0, "¿Cómo va eso?\0\0\0" },
};

ccEvMsgData pcMsg30_10[1] = {
    { 0, 0, "Um... ¿Puede interesarte un libro\0de orejas de gatos que he hecho?\0Creo que te gustará." },
};

ccEvMsgData pcMsg30_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg30_01[1] = {
    { 0, 0, "Dicen que una de las palabras\0clave controlan la dificultad de\0la zona... Ya lo sabía." },
};

ccEvMsgData pcMsg30_11[1] = {
    { 0, 0, "Eh, cuando se trata de gatos soy\0un profesional. Espero que haya \0cantidad de ellos en \"The World\"." },
};

ccEvMsgData pcMsg30_21[1] = {
    { 0, 0, "¡Una revista sobre grupos!\0¡Genial! Se puede conocer a\0cantidad de gente con algo así." },
};

ccEvMsgData pcMsg30_02[1] = {
    { 0, 0, "Dicen que hay un manantial que\0potencia los objetos... Ya lo\0sabía." },
};

ccEvMsgData pcMsg30_12[1] = {
    { 0, 0, "¡¿No hay un jugador gato?! Yo\0también quiero... ¿Cómo se hace?\0\0" },
};

ccEvMsgData pcMsg30_22[2] = {
    { 0x1, 0, "Yo escribo en la misma revista,\0pero lo que él escribe es\0realmente picante, ¿sabes?\0" },
    { 0, 0, "Bueno, yo no debería\0hablar... jajaja." },
};

ccEvMsgData pcMsg30_03[1] = {
    { 0, 0, "Dicen que los objetos buenos están\0junto a la estatua... Ya lo sabía." },
};

ccEvMsgData pcMsg30_13[1] = {
    { 0, 0, "¡Soy un gato!\0¡Un gato profesional!" },
};

ccEvMsgData pcMsg30_23[2] = {
    { 0x1, 0, "Se acerca la fecha de entrega en\0la revista. Será mejor que se dé \0prisa con su guión..." },
    { 0, 0, "Bueno, yo también debo terminar\0mi guión, así que será mejor que\0me calle y me ponga a trabajar." },
};

ccEvMsgData pcMsg30_04[1] = {
    { 0, 0, "Dicen que en los servidores no\0abiertos hay mejores objetos...\0Ya lo sabía." },
};

ccEvMsgData pcMsg30_14[1] = {
    { 0, 0, "¡Teria y Alicia son tan monas!\0¡Las dos son mi tipo!" },
};

ccEvMsgData pcMsg30_24[2] = {
    { 1, 0, "Estoy escribiendo una fanficción,\0pero no me vienen buenas ideas." },
    { 0, 0, "Se acerca la fecha de entrega.\0¿Tienes alguna idea interesante?\0" },
};

ccEvMsgData pcMsg30_05[1] = {
    { 0, 0, "Dicen que algunos objetos solo\0se consiguen intercambiando...\0Ya lo sabía." },
};

ccEvMsgData pcMsg30_15[1] = {
    { 0, 0, "Oboro se está portando de una\0forma muy rara. Me pregunto si\0está interesado en alguien." },
};

ccEvMsgData pcMsg30_25[2] = {
    { 1, 0, "Leches, se me acaba el tiempo.\0Pero Oboro tampoco mandó nada." },
    { 0, 0, "Le esperaré, pero siempre pasa\0esto cuando trato de hacer una\0fanficción.\0" },
};

ccEvMsgData pcMsg30_06[1] = {
    { 0, 0, "Dicen que hay técnicas que solo\0dan objetos ganados en pruebas...\0Ya lo sabía." },
};

ccEvMsgData pcMsg30_16[2] = {
    { 1, 0, "Últimamente hay un tipo rondando\0alrededor de mi Alicia." },
    { 0, 0, "Creo haberle visto en algún lado.\0\0" },
};

ccEvMsgData pcMsg30_26[2] = {
    { 1, 0, "Maldición. He perdido mi espacio.\0¿Dónde lo voy a subir?" },
    { 0, 0, "Oh, bueno, iré a subirlo\0a... (mensaje borrado)\0" },
};

ccEvMsgData pcMsg30_07[1] = {
    { 0, 0, "... Sabes..\"The World\" está \0bien, pero también me gusta\0el juego de perseguir gatos..." },
};

ccEvMsgData pcMsg30_17[2] = {
    { 1, 0, "El tipo que estaba rondando a\0Alicia era Oboro. ¡Debería\0trabajar si le sobra tanto tiempo!" },
    { 0, 0, "¿Molestará alguien a Teria?\0Creo que echaré un vistazo.\0¡Eh, no soy un acosador!" },
};

ccEvMsgData pcMsg30_27[2] = {
    { 1, 0, "Oboro al final no mandó nada, yo\0ya he subido lo mio. Debería dejar\0de perseguir a Alicia." },
    { 0, 0, "Bueno, yo tampoco he terminado\0aún, pero en fin. Ey, espera,\0¿de quién es esta página?" },
};

ccEvMsgData* pcMsg30[45] = {
    pcMsg30_00,
    pcMsg30_10,
    pcMsg30_20,
    pcMsg30_01,
    pcMsg30_11,
    pcMsg30_21,
    pcMsg30_02,
    pcMsg30_12,
    pcMsg30_22,
    pcMsg30_03,
    pcMsg30_13,
    pcMsg30_23,
    pcMsg30_04,
    pcMsg30_14,
    pcMsg30_24,
    pcMsg30_05,
    pcMsg30_15,
    pcMsg30_25,
    pcMsg30_06,
    pcMsg30_16,
    pcMsg30_26,
    pcMsg30_07,
    pcMsg30_17,
    pcMsg30_27,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
    pcMsg30_01,
};

ccEvMsgData pcMsg31_00[1] = {
    { 0x100, 0, "¡¡Mi meta: conquistar diez\0zonas en un día!!" },
};

ccEvMsgData pcMsg31_10[2] = {
    { 0x1, 0, "Ahora debo excusarme, pues\0estoy redactando una carta de\0amor a mi adorada Alicia." },
    { 0, 0, "Te ruego te abstengas de\0comunicarle mis sentimientos.\0Es embarazoso." },
};

ccEvMsgData pcMsg31_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg31_01[1] = {
    { 0, 0, "Fui a una zona ligeramente más\0difícil y me dieron hasta en el\0carné... Aún me queda mucho." },
};

ccEvMsgData pcMsg31_11[1] = {
    { 0, 0, "Oooh, me emociono tanto al\0visitar páginas de gatos..." },
};

ccEvMsgData pcMsg31_21[2] = {
    { 0x1, 0, "Me asignaron un artículo, pero me\0ha salido muy subido de tono.\0Espero que no pase nada..." },
    { 0, 0, "Pero si mando esto a Mitsuki no le\0hará gracia. Usaré mis técnicas\0ninja para suavizarlo un poco." },
};

ccEvMsgData pcMsg31_02[1] = {
    { 0, 0, "He oído hablar de un famoso\0jugador llamado Orca. Ojalá \0pudiera jugar con él." },
};

ccEvMsgData pcMsg31_12[2] = {
    { 0x1, 0, "Oh, a veces cuando me cruzo con\0Alicia y Stare, siento un\0cosquilleo en el estómago.\0\0\0\0" },
    { 0, 0, "Es amor, creo.\0\0" },
};

ccEvMsgData pcMsg31_22[1] = {
    { 0, 0, "Umm... mis cómics de orejas de\0gato... Me gustaría que el famoso\0Orca los leyese...\0" },
};

ccEvMsgData pcMsg31_03[1] = {
    { 0, 0, "Perdí mis datos cuando se cayó \0el servidor." },
};

ccEvMsgData pcMsg31_13[2] = {
    { 0x1, 0, "Ummm, cómo me gustaría usar\0mis técnicas ninja...\0" },
    { 0, 0, "¡Oh! ¡No debes escuchar esto!\0\0\0" },
};

ccEvMsgData pcMsg31_23[2] = {
    { 0x1, 0, "¡Ya sé! ¡Puedo echar la culpa del\0retraso a la caída del servidor!\0" },
    { 0, 0, "solo eso puede impedir la bronca\0de Mutsuki." },
};

ccEvMsgData pcMsg31_04[1] = {
    { 0, 0, "Han abierto el servidor \x83\xA9,\0así que pienso jugar como\0un poseso.\0\0\0\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg31_14[1] = {
    { 0, 0, "Lady Alicia...\0\0" },
};

ccEvMsgData pcMsg31_24[2] = {
    { 1, 0, "¡Me he olvidado totalmente de la\0fanficción que me pidió Mutsuki!" },
    { 0, 0, "Oh, bueno. ¡No es la primera vez!\0¡Hay que pensar positivamente!" },
};

ccEvMsgData pcMsg31_05[1] = {
    { 0, 0, "Parece que hay muchos\0problemas de servidores..." },
};

ccEvMsgData pcMsg31_15[2] = {
    { 1, 0, "¡No tengo el valor de pedirle\0salir, así que solo la miraré \0desde la distancia!" },
    { 0, 0, "Si uso técnicas ninja no lo sabrá,\0pero... Oh, no me hagas caso." },
};

ccEvMsgData pcMsg31_25[2] = {
    { 1, 0, "La fecha de entrega de la \0fanficción de Mutsuki ha pasado\0totalmente. Eso no es bueno." },
    { 0, 0, "Debería escribir algo...\0Pero qué puedo escribir..." },
};

ccEvMsgData pcMsg31_06[1] = {
    { 0, 0, "Estos hackers\0son un latazo...\0\0" },
};

ccEvMsgData pcMsg31_16[1] = {
    { 0, 0, "Es mi rutina diaria observar a\0Alicia desde las sombra. ¡Mis\0poderes ninja me ocultan!" },
};

ccEvMsgData pcMsg31_26[2] = {
    { 1, 0, "Me pidieron una fanficción para\0Mutsuki pero... ¡es demasiado\0personal!" },
    { 0, 0, "Es un romance amoroso entre Lady\0Alicia y yo, pero creo que es\0demasiado arriesgado mostrarlo." },
};

ccEvMsgData pcMsg31_07[1] = {
    { 0, 0, "¡¡Voy a jugar con espíritu\0renovado!!" },
};

ccEvMsgData pcMsg31_17[2] = {
    { 1, 0, "Mutsuki descubrió que había estado\0mirando a Alicia, ¡y se lo contó!" },
    { 0, 0, "Pero Alicia solo se rió y me\0perdonó. ¡Lady Alicia es mi\0lucero!" },
};

ccEvMsgData pcMsg31_27[1] = {
    { 0, 0, "Bueno, voy a cenar y a pensar lo\0que voy a escribir." },
};

ccEvMsgData* pcMsg31[48] = {
    pcMsg31_00,
    pcMsg31_10,
    pcMsg31_20,
    pcMsg31_01,
    pcMsg31_11,
    pcMsg31_21,
    pcMsg31_02,
    pcMsg31_12,
    pcMsg31_22,
    pcMsg31_03,
    pcMsg31_13,
    pcMsg31_23,
    pcMsg31_04,
    pcMsg31_14,
    pcMsg31_24,
    pcMsg31_05,
    pcMsg31_15,
    pcMsg31_25,
    pcMsg31_06,
    pcMsg31_16,
    pcMsg31_26,
    pcMsg31_07,
    pcMsg31_17,
    pcMsg31_27,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
    pcMsg31_01,
};

ccEvMsgData pcMsg32_00[1] = {
    { 0x100, 0, "¡Buenas tardes! ¡Soy Bell, una\0Hoja Doble!" },
};

ccEvMsgData pcMsg32_10[1] = {
    { 0, 0, "Tú... no sabes quién soy, ¿verdad?\0¿Qué? Eh... oh... um, nada.\0Creo que me voy a callar." },
};

ccEvMsgData pcMsg32_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg32_01[1] = {
    { 0, 0, "¿Llevas poco tiempo? ¡Como yo!\0\0" },
};

ccEvMsgData pcMsg32_11[1] = {
    { 0, 0, "¿Ves mucho la tele? ¿Qué te\0parecen esos \"reality shows\"?" },
};

ccEvMsgData pcMsg32_21[1] = {
    { 0, 0, "Estoy tan liada que no puedo\0ni subir de nivel. ¡Qué horror!" },
};

ccEvMsgData pcMsg32_02[1] = {
    { 0, 0, "¿Has oído hablar de Orca? ¡Es\0un jugador muy famoso!" },
};

ccEvMsgData pcMsg32_12[2] = {
    { 0x1, 0, "¿Has visto el que hicieron en\0Australia? ¡Qué fuerte, tío!" },
    { 0, 0, "Tengo que admitir que soy adicta\0a esos programas." },
};

ccEvMsgData pcMsg32_22[2] = {
    { 0x1, 0, "Cuando estoy demasiado ocupada\0otra persona coge mi personaje\0y le sube el nivel por mí." },
    { 0, 0, "Está en el paro, así que tiene\0todo el tiempo del mundo." },
};

ccEvMsgData pcMsg32_03[1] = {
    { 0, 0, "Hubo cantidad de problemas cuando\0el servidor de cayó..." },
};

ccEvMsgData pcMsg32_13[1] = {
    { 0, 0, "¡La sesión rocket fue impactante!\0¿Estabas ahí?\0" },
};

ccEvMsgData pcMsg32_23[1] = {
    { 0, 0, "He oído que sacan juegos de cartas\0esos \"reality shows\"... ¡¿Quién\0los compra?!\0" },
};

ccEvMsgData pcMsg32_04[1] = {
    { 0, 0, "¡Por fin han abierto el\0servidor\x83\xA9! ¡Aunque yo no vaya,\0es excitante!" },
};

ccEvMsgData pcMsg32_14[2] = {
    { 1, 0, "¿Sabes lo que es una figura?\0¡Básicamente es un muñeco,\0pero muy detallado!" },
    { 0, 0, "Sobre todo las femeninas. Creo que\0es acoso sexual." },
};

ccEvMsgData pcMsg32_24[2] = {
    { 1, 0, "Carmina Gadelica me recuerda el\0decorado de \"La Puerta del Cielo\"\0que está saliendo en la tele ahora." },
    { 0, 0, "Donde aparece por primera vez\0el protagonista... ¿Cómo? ¡¿No la\0has visto?!" },
};

ccEvMsgData pcMsg32_05[1] = {
    { 0, 0, "¡¡Después de tanto esfuerzo para\0subir de nivel, todo perdido por\0problemas del servidor!! ¡Aargh!" },
};

ccEvMsgData pcMsg32_15[2] = {
    { 1, 0, "Acabo de terminar el trabajo, así \0que puedo jugar un rato." },
    { 0, 0, "No sé cuándo puede colgarse,\0así que debo guardar a menudo.\0" },
};

ccEvMsgData pcMsg32_25[2] = {
    { 1, 0, "Los famosos reciben muchas cartas,\0pero algunas dan auténtico miedo." },
    { 0, 0, "¡El otro día había un mechón muy\0largo de pelo! ¡Vaya susto me dio!" },
};

ccEvMsgData pcMsg32_06[1] = {
    { 0, 0, "¡Esos hackers deberían dejar de\0causar líos y jugar conmigo!" },
};

ccEvMsgData pcMsg32_16[2] = {
    { 1, 0, "¿Sabes en qué compañía está Yuka?" },
    { 0, 0, "He oído que a su manager le gustan\0las chicas muy jovencitas. ¡Es un\0secreto, no se lo cuentes a nadie!" },
};

ccEvMsgData pcMsg32_26[2] = {
    { 1, 0, "He estado en el estudio de\0grabación todo el día, así, que...\0¡Viendo grabar a un grupo, eso es!" },
    { 0, 0, "Pero bueno, vas a comprar el disco\0en solitario de Yuka, ¿verdad?" },
};

ccEvMsgData pcMsg32_07[1] = {
    { 0, 0, "¡Ha llegado lo bueno! ¡Vamos allá!\0\0" },
};

ccEvMsgData pcMsg32_17[2] = {
    { 1, 0, "¡Han vuelto a añadir una chica al\0grupo! ¡Yuka es mucho más mona!" },
    { 0, 0, "¿Verdad?\0\0" },
};

ccEvMsgData pcMsg32_27[2] = {
    { 1, 0, "Oye, no se lo he contado nadie,\0pero... sabes, Yuka..." },
    { 0, 0, "Yo... eh... es igual. Una chica\0debe tener sus secretos. :)" },
};

ccEvMsgData* pcMsg32[48] = {
    pcMsg32_00,
    pcMsg32_10,
    pcMsg32_20,
    pcMsg32_01,
    pcMsg32_11,
    pcMsg32_21,
    pcMsg32_02,
    pcMsg32_12,
    pcMsg32_22,
    pcMsg32_03,
    pcMsg32_13,
    pcMsg32_23,
    pcMsg32_04,
    pcMsg32_14,
    pcMsg32_24,
    pcMsg32_05,
    pcMsg32_15,
    pcMsg32_25,
    pcMsg32_06,
    pcMsg32_16,
    pcMsg32_26,
    pcMsg32_07,
    pcMsg32_17,
    pcMsg32_27,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
    pcMsg32_01,
};

ccEvMsgData pcMsg33_00[1] = {
    { 0x100, 0, "¡Ja! ¡La patrulla de hoy es\0genial!" },
};

ccEvMsgData pcMsg33_10[1] = {
    { 0, 0, "¡Sí, señor! ¡Sin novedad señor!\0" },
};

ccEvMsgData pcMsg33_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg33_01[1] = {
    { 0, 0, "¡Ja! Mi intención es patrullar\0para hacer seguro este juego." },
};

ccEvMsgData pcMsg33_11[1] = {
    { 0, 0, "¡Uah, quiero ser fuerte como los\0Caballeros Carmesíes!" },
};

ccEvMsgData pcMsg33_21[1] = {
    { 0, 0, "Bah, me encanta bailar. Ya sabes,\0como las danzas cosacas." },
};

ccEvMsgData pcMsg33_02[1] = {
    { 0, 0, "¡Ja! ¡Mi meta es ser un jugador\0como Orca!" },
};

ccEvMsgData pcMsg33_12[2] = {
    { 0x1, 0, "Bah, hay un jugador muy raro\0cerca de mi base... No quiero\0ser nunca así.\0" },
    { 0, 0, "Debería aprender un par de cosas\0de Orca..." },
};

ccEvMsgData pcMsg33_22[2] = {
    { 0x1, 0, "¡Uah! ¡¿Qué de...?!\0\0" },
    { 0, 0, "¡¡Una piedra en mi hamburguesa!!\0\0\0" },
};

ccEvMsgData pcMsg33_03[1] = {
    { 0, 0, "¡Ja! Ni la caída del servidor\0puede impedirme patrullar..." },
};

ccEvMsgData pcMsg33_13[1] = {
    { 0, 0, "Bah, el servidor no se colgó en la\0sala de reuniones. Se colgó en\0\"The World\"." },
};

ccEvMsgData pcMsg33_23[2] = {
    { 0x1, 0, "¡Uah! Los módems por cable superan\0los límites de velocidad. ¡Todos\0los usuarios serán arrestados!" },
    { 0, 0, "Aún uso la conexión telefónica..." },
};

ccEvMsgData pcMsg33_04[1] = {
    { 0, 0, "¡Ja! He expandido la patrulla\0ahora que el servidor \x83\xA9 está \0abierto." },
};

ccEvMsgData pcMsg33_28[2] = {
    { 0x1, 0, "¡Ja, en Carmina Gadelica siempre\0es de noche y debo ser más cauto!" },
    { 0, 0, "¡Los niños no deberían jugar de\0noche! ¡Ni los adultos beber!\0\0" },
};

ccEvMsgData pcMsg33_29[2] = {
    { 0x1, 0, "¡Ja! ¡Estoy buscando a un\0individuo por acoso sexual!" },
    { 0, 0, "¡El tipo no deja de hablar de\0sacerdotisas! ¡Si le encuentras,\0dímelo!" },
};

ccEvMsgData pcMsg33_14[1] = {
    { 0, 0, "¡Ja! ¿Los problemas de los\0servidores son un aviso?" },
};

ccEvMsgData pcMsg33_30[2] = {
    { 0x1, 0, "¡Ja! Me encantaría arrestar al\0responsable de los problemas\0en los servidores, pero...\0" },
    { 0, 0, "He sido incapaz de averiguar nada\0en tres días de interrogatorios.\0Es muy decepcionante." },
};

ccEvMsgData pcMsg33_31[2] = {
    { 0x1, 0, "¡Ja! ¡He cogido al individuo que\0acosaba a otros, y cancelado\0su cuenta!" },
    { 0, 0, "¡El acoso es un grave crimen! ¡Tú \0también deberías tener cuidado!\0" },
};

ccEvMsgData pcMsg33_24[1] = {
    { 0, 0, "¡Ja! ¡No puedo creer que los\0hackers anduvieran tras esto!\0\0" },
};

ccEvMsgData pcMsg33_32[1] = {
    { 0, 0, "En aquellos días... ¡Ja! ¡Estaba\0recordando esos tiempos en\0los que patrullaba!\0" },
};

ccEvMsgData pcMsg33_33[1] = {
    { 0, 0, "¡Ja! ¡Yasu debe espabilarse!\0¡Tiene una familia!" },
};

ccEvMsgData pcMsg33_07[1] = {
    { 0, 0, "¡Ja! ¡Qué raro! ¡La vieja ciudad\0parece distinta por\0algún motivo!" },
};

ccEvMsgData pcMsg33_17[2] = {
    { 1, 0, "¡Ja! ¡Qué opinas, tengo cinturones\0de kárate, judo y kenpo!" },
    { 0, 0, "¡Soy un luchador!\0\0" },
};

ccEvMsgData pcMsg33_27[2] = {
    { 1, 0, "¡Ja! Es muy aburrido cuando no\0ocurre nada." },
    { 0, 0, "Tú, haz algo. Así podré \0arrestarte." },
};

ccEvMsgData* pcMsg33[48] = {
    pcMsg33_00,
    pcMsg33_10,
    pcMsg33_20,
    pcMsg33_01,
    pcMsg33_11,
    pcMsg33_21,
    pcMsg33_02,
    pcMsg33_12,
    pcMsg33_22,
    pcMsg33_03,
    pcMsg33_13,
    pcMsg33_23,
    pcMsg33_04,
    pcMsg33_28,
    pcMsg33_29,
    pcMsg33_14,
    pcMsg33_30,
    pcMsg33_31,
    pcMsg33_24,
    pcMsg33_32,
    pcMsg33_33,
    pcMsg33_07,
    pcMsg33_17,
    pcMsg33_27,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
    pcMsg33_01,
};

ccEvMsgData pcMsg34_00[1] = {
    { 0x100, 0, "¡Eh! ¿Cómo estás?" },
};

ccEvMsgData pcMsg34_10[2] = {
    { 0x1, 0, "Oye, si sigo hablando contigo mis\0fans se van a alborotar. La regla\0es: 3 minutos por persona." },
    { 0, 0, "Estoy seguro de que tendré tiempo\0libre en el futuro. Pide una cita\0a mi secretaria." },
};

ccEvMsgData pcMsg34_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg34_01[1] = {
    { 0, 0, "Ey, si tienes cualquier pregunta\0dímela." },
};

ccEvMsgData pcMsg34_11[1] = {
    { 0, 0, "Quizá no lo parezca, pero soy un\0ídolo en \"The World\", ¿sabes?\0\0" },
};

ccEvMsgData pcMsg34_21[1] = {
    { 0, 0, "Pon \"sabes\" al final de tus\0frases y podrás hablar como yo,\0¿sabes?" },
};

ccEvMsgData pcMsg34_02[1] = {
    { 0, 0, "Tío, Orca es famoso, pero no\0tanto como yo." },
};

ccEvMsgData pcMsg34_12[1] = {
    { 0, 0, "Balmung está celoso porque ahora\0me llevo toda la atención, ¿sabes?\0" },
};

ccEvMsgData pcMsg34_22[1] = {
    { 0, 0, "Esto se va a extender como el\0fuego, ¿sabes? Conquistará toda\0la nación, ¿sabes?" },
};

ccEvMsgData pcMsg34_03[1] = {
    { 0, 0, "Tío, los problemas de servidores\0son normales en los juegos en\0línea... ¡No te preocupes!" },
};

ccEvMsgData pcMsg34_13[1] = {
    { 0, 0, "La semana pasada hubo una\0prueba llamada \"Rodead a Alue\".\0Soy muy popular, ¿sabes?" },
};

ccEvMsgData pcMsg34_23[1] = {
    { 0, 0, "Puedes decir que conoces al que\0comenzó todo esto, ¿sabes?" },
};

ccEvMsgData pcMsg34_04[1] = {
    { 0, 0, "¡Tío, el servidor \x83\xA9 está abierto!\0¡Voy a pasarme el día explorando!" },
};

ccEvMsgData pcMsg34_14[2] = {
    { 1, 0, "Alue es popular, así que no tiene\0que hacer nada porque sus fans le\0traerán dinero y objetos." },
    { 0, 0, "Pero solo hablo, así que mi\0nivel es aún muy bajo.\0" },
};

ccEvMsgData pcMsg34_24[2] = {
    { 1, 0, "Seguro que algunos fans están\0tratando de oír la conversación.\0\0" },
    { 0, 0, "Di algo negativo e irán tras de ti\0en la vida real, así que\0sé cuidadoso." },
};

ccEvMsgData pcMsg34_05[1] = {
    { 0, 0, "Tío, hay demasiados problemas de\0servidores. Creo que voy a\0seguir con nivel bajo..." },
};

ccEvMsgData pcMsg34_15[1] = {
    { 0, 0, "Todos quieren venir conmigo, así \0que no me gusta ir a ningún sitio." },
};

ccEvMsgData pcMsg34_25[1] = {
    { 0, 0, "Han hecho algunas fanficciones\0sobre mí. Son buenas, menos las\0que me critican. Esas no molan." },
};

ccEvMsgData pcMsg34_06[1] = {
    { 0, 0, "¡¡Eh, odio a los hackers!!" },
};

ccEvMsgData pcMsg34_16[1] = {
    { 0, 0, "¡Los hackers están celosos de mí,\0por eso hacen esto!" },
};

ccEvMsgData pcMsg34_26[2] = {
    { 1, 0, "Game 2 me pidió que les escribiera\0una columna. Supongo que ser\0popular está bien." },
    { 0, 0, "Pero es Alue el popular, no mi\0verdadero yo. ¿No es eso\0deprimente?" },
};

ccEvMsgData pcMsg34_07[1] = {
    { 0, 0, "¡Tío, me emociono al venir a\0\"The World\"!" },
};

ccEvMsgData pcMsg34_17[2] = {
    { 1, 0, "El otro día di un concierto en\0Carmina Gadelica." },
    { 0, 0, "Desde entonces ya no se reúnen\0mis fans. Me pregunto por qué." },
};

ccEvMsgData pcMsg34_27[2] = {
    { 1, 0, "Estoy empezando a actuar como\0Alue en la vida real." },
    { 0, 0, "Es tan embarazoso... No creo que\0pueda volver a esa tienda." },
};

ccEvMsgData* pcMsg34[48] = {
    pcMsg34_00,
    pcMsg34_10,
    pcMsg34_20,
    pcMsg34_01,
    pcMsg34_11,
    pcMsg34_21,
    pcMsg34_02,
    pcMsg34_12,
    pcMsg34_22,
    pcMsg34_03,
    pcMsg34_13,
    pcMsg34_23,
    pcMsg34_04,
    pcMsg34_14,
    pcMsg34_24,
    pcMsg34_05,
    pcMsg34_15,
    pcMsg34_25,
    pcMsg34_06,
    pcMsg34_16,
    pcMsg34_26,
    pcMsg34_07,
    pcMsg34_17,
    pcMsg34_27,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
    pcMsg34_01,
};

ccEvMsgData pcMsg35_00[1] = {
    { 0x100, 0, "¡Bonjour! ¡Soy Alfa Ichigoro!\0\0\0" },
};

ccEvMsgData pcMsg35_10[2] = {
    { 0x1, 0, "Ah... No entiendo lo que dices.\0Estudio lo que dices ahora." },
    { 0, 0, "Habla conmigo después. Voy\0estudiar ahora. Adiós." },
};

ccEvMsgData pcMsg35_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg35_01[1] = {
    { 0, 0, "¿Cómo estás? Yo estoy maravilloso." },
};

ccEvMsgData pcMsg35_11[1] = {
    { 0, 0, "¡En Italia tomamos pasta siempre!\0Desayuno, comida y cena.\0Pasta, pasta. Todo el día pasta." },
};

ccEvMsgData pcMsg35_21[2] = {
    { 0x1, 0, "Nací en Roma, pero vivo en\0Tokyo. ¿Conoces Sushi Co.?" },
    { 0, 0, "Los rollos son mis preferidos.\0\0" },
};

ccEvMsgData pcMsg35_02[1] = {
    { 0, 0, "¡Oh! Bravo! Tú eres el que estaba\0con Orca, ¿no?" },
};

ccEvMsgData pcMsg35_12[1] = {
    { 0, 0, "Otro día tú y Orca coméis\0spaghetti que yo cocino, ¿sí?" },
};

ccEvMsgData pcMsg35_22[1] = {
    { 0, 0, "Sushi, mangia mangia." },
};

ccEvMsgData pcMsg35_03[1] = {
    { 0, 0, "¡Es horrible! ¡El servidor se\0cayó! No voy a quedarme\0mucho." },
};

ccEvMsgData pcMsg35_13[2] = {
    { 0x1, 0, "Tengo nostalgia un poco... Como se\0dice... Ah... OK. Estoy OK.\0\0" },
    { 0, 0, "Espero que mis padres OK también." },
};

ccEvMsgData pcMsg35_23[1] = {
    { 0, 0, "Yo estoy OK, pero servidor no.\0Ahora como sushi para ser feliz.\0¡Sushi de mermelada y mantequilla!" },
};

ccEvMsgData pcMsg35_04[1] = {
    { 0, 0, "¡Bravo! ¡Bravíssimo! ¡El Servidor\0\x83\xA9 abre su puerta! ¡Mi pasión\0arde de nuevo!" },
};

ccEvMsgData pcMsg35_14[2] = {
    { 1, 0, "¡Oh yeah! ¿Te gusta mi lambada?\0Oh... es un juego, no puedes\0verla." },
    { 0, 0, "¡Desde que abrió el \x83\xA9 muevo\0mis caderas, amigo! ¡Es tres bien!\0" },
};

ccEvMsgData pcMsg35_24[2] = {
    { 1, 0, "¡Tuve una epifanía! ¡El sushi\0debe ser doble y triple como los\0helados, ¿no?" },
    { 0, 0, "¡Aguacate y anguila con atún!\0¡Muy bueno!" },
};

ccEvMsgData pcMsg35_05[1] = {
    { 0, 0, "Últimamente estoy preocupado. Me\0pregunto si podemos volver a los\0viejos tiempos de \"The World\"..." },
};

ccEvMsgData pcMsg35_28[2] = {
    { 0x1, 0, "Estaba con la lambada y el cosaco\0me dijo que parara. Muy triste." },
    { 0, 0, "¡También me pidió el visado! ¿Hace\0falta visado en un juego?" },
};

ccEvMsgData pcMsg35_29[2] = {
    { 0x1, 0, "¡Mama mia! He puesto sushi en la\0pasta! ¡Fue tres bien, amigo!\0\0" },
    { 0, 0, "¡Diversidad cultural! ¡Deberías\0probar, amigo!\0\0" },
};

ccEvMsgData pcMsg35_15[1] = {
    { 0, 0, "Últimamente estoy preocupado. Me\0pregunto si podemos volver a los\0viejos tiempos de \"The World\"..." },
};

ccEvMsgData pcMsg35_30[2] = {
    { 0x1, 0, "Estoy aprendiendo habla callejera.\0¡Escucha, escucha!\0" },
    { 0, 0, "¿Estás hablando conmigo? Sí, tu.\0¿Estás hablando conmigo?\0" },
};

ccEvMsgData pcMsg35_31[2] = {
    { 0x1, 0, "¡A los japoneses les encanta el\0atún, ne! ¡Come atún con carpa!\0" },
    { 0, 0, "¿Qué quieres comer, atún o carpa?\0¡Japoneses, mucho pez!" },
};

ccEvMsgData pcMsg35_07[1] = {
    { 0, 0, "¡Grazie a ti!\0¡Grazie a TODOS vosotros!" },
};

ccEvMsgData pcMsg35_17[2] = {
    { 1, 0, "¡Persona llamada Alue estaba\0cantando en Carmina Gadelica!" },
    { 0, 0, "Era malo. Muy malo." },
};

ccEvMsgData pcMsg35_27[2] = {
    { 1, 0, "¡País mío, Italia, es grande!\0¡Comer tomates, lanzar tomates,\0y bailes con tomates!" },
    { 0, 0, "¡Sí, eso es! ¿Qué tal ha estado?\0\0\0" },
};

ccEvMsgData* pcMsg35[48] = {
    pcMsg35_00,
    pcMsg35_10,
    pcMsg35_20,
    pcMsg35_01,
    pcMsg35_11,
    pcMsg35_21,
    pcMsg35_02,
    pcMsg35_12,
    pcMsg35_22,
    pcMsg35_03,
    pcMsg35_13,
    pcMsg35_23,
    pcMsg35_04,
    pcMsg35_14,
    pcMsg35_24,
    pcMsg35_05,
    pcMsg35_28,
    pcMsg35_29,
    pcMsg35_15,
    pcMsg35_30,
    pcMsg35_31,
    pcMsg35_07,
    pcMsg35_17,
    pcMsg35_27,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
    pcMsg35_01,
};

// Town players' messages
ccEvMsgData tpcMsg0_01[1] = {
    { 0x100, 0, "¿Quieres cambiar?" },
};

ccEvMsgData* tpcMsg0[1] = { tpcMsg0_01 };

ccEvMsgData tpcMsg1_01[1] = {
    { 0x100, 0, "¿Quieres cambiar?" },
};

ccEvMsgData* tpcMsg1[1] = { tpcMsg1_01 };

ccEvMsgData tpcMsg2_01[1] = {
    { 0x100, 0, "¿Quieres cambiar?" },
};

ccEvMsgData* tpcMsg2[1] = { tpcMsg2_01 };

ccEvMsgData tpcMsg3_01[1] = {
    { 0x100, 0, "¿Quieres cambiar?" },
};

ccEvMsgData* tpcMsg3[1] = { tpcMsg3_01 };

ccEvMsgData tpcMsg4_01[1] = {
    { 0x100, 0, "¿Quieres cambiar?" },
};

ccEvMsgData* tpcMsg4[1] = { tpcMsg4_01 };

ccEvMsgData tpcMsg5_01[1] = {
    { 0x100, 0, "¿Quieres cambiar?" },
};

ccEvMsgData* tpcMsg5[1] = { tpcMsg5_01 };

ccEvMsgData tpcMsg6_01[1] = {
    { 0x100, 0, "¿Quieres cambiar?" },
};

ccEvMsgData* tpcMsg6[1] = { tpcMsg6_01 };

ccEvMsgData tpcMsg7_01[1] = {
    { 0x100, 0, "¿Quieres cambiar?" },
};

ccEvMsgData* tpcMsg7[1] = { tpcMsg7_01 };

// Unused
ccEvMsgData tpcMsg8_01[1];
ccEvMsgData* tpcMsg8[1] = { tpcMsg8_01 };
ccEvMsgData tpcMsg9_01[1];
ccEvMsgData* tpcMsg9[1] = { tpcMsg9_01 };
ccEvMsgData tpcMsg10_01[1];
ccEvMsgData* tpcMsg10[1] = { tpcMsg10_01 };
ccEvMsgData tpcMsg11_01[1];
ccEvMsgData* tpcMsg11[1] = { tpcMsg11_01 };
ccEvMsgData tpcMsg12_01[1];
ccEvMsgData* tpcMsg12[1] = { tpcMsg12_01 };
ccEvMsgData tpcMsg13_01[1];
ccEvMsgData* tpcMsg13[1] = { tpcMsg13_01 };

ccEvMsgData spcMsg1_01[2] = {
    { 0x100, 0, "Contigo no hay momentos\0aburridos." },
    { 0, 0, "No puedo esperar para ver el\0poder del brazalete hoy." },
};

ccEvMsgData spcMsg1_02[2] = {
    { 0x100, 0, "Condigo no ai bobentoz abudidoz." },
    { 0, 0, "No buedo ezpedad a ved el\0poded ded bazadete hoi." },
};

ccEvMsgData* spcMsg1[15] = {
    spcMsg1_01,
    spcMsg1_02,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
    spcMsg1_01,
};

ccEvMsgData spcMsg2_01[2] = {
    { 0x100, 0, "¡Ey! ¿Acostumbrado al juego?\0\0\0" },
    { 0, 0, "¡No te preocupes! Yo te cubro.\0\0\0" },
};

ccEvMsgData* spcMsg2[15] = {
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
    spcMsg2_01,
};

ccEvMsgData spcMsg3_01[2] = {
    { 0x100, 0, "¿Cómo, tienes un problema?" },
    { 0, 0, "No te alejes mucho. Eres débil,\0¿sabes?" },
};

ccEvMsgData* spcMsg3[15] = {
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
    spcMsg3_01,
};

ccEvMsgData spcMsg4_01[2] = {
    { 0x100, 0, "Ey, ¿cuál es el problema?" },
    { 0, 0, "Si tienes espadas, dámelas,\0¿vale?\0\0" },
};

ccEvMsgData* spcMsg4[15] = {
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
    spcMsg4_01,
};

ccEvMsgData spcMsg5_01[2] = {
    { 0x100, 0, "¡Buenas! ¿Quieres mi autógrafo?\0" },
    { 0, 0, "No me odies por ser hermoso." },
};

ccEvMsgData* spcMsg5[15] = {
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
    spcMsg5_01,
};

ccEvMsgData spcMsg6_01[2] = {
    { 0x100, 0, "¿Qué tal te va?\0" },
    { 0, 0, "Mantén la guardia incluso ante\0enemigos débiles.\0\0" },
};

ccEvMsgData* spcMsg6[15] = {
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
    spcMsg6_01,
};

ccEvMsgData spcMsg7_01[2] = {
    { 0x100, 0, "... oh.\0" },
    { 0, 0, "Debo hacerme... más fuerte." },
};

ccEvMsgData* spcMsg7[15] = {
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
    spcMsg7_01,
};

ccEvMsgData spcMsg8_01[2] = {
    { 0x100, 0, "¡Oh, ojos claros! ¿Deseas\0prestarme tu coraje?\0\0" },
    { 0, 0, "¡Dame tus objetos raros, y recibe\0como recompensa mi gratitud!\0\0" },
};

ccEvMsgData* spcMsg8[16] = {
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
    spcMsg8_01,
};

ccEvMsgData spcMsg9_01[2] = {
    { 0x100, 0, "Y bien, ¿qué puedo hacer por ti?" },
    { 0, 0, "Podemos intercambiar, si quieres." },
};

ccEvMsgData* spcMsg9[16] = {
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
    spcMsg9_01,
};

ccEvMsgData spcMsg10_01[2] = {
    { 0x100, 0, "Sí, ¿qué deseas?" },
    { 0, 0, "Hierba aromática... ¿sabes\0dónde hay?" },
};

ccEvMsgData* spcMsg10[16] = {
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
    spcMsg10_01,
};

ccEvMsgData spcMsg11_01[2] = {
    { 0x100, 0, "¡Sí! ¿Puedo ayudarte?" },
    { 0, 0, "¡Espero ser mucho más fuerte!\0\0\0" },
};

ccEvMsgData* spcMsg11[16] = {
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
    spcMsg11_01,
};

ccEvMsgData spcMsg12_01[2] = {
    { 0x100, 0, "Sí, ¿hay algún problema?" },
    { 0, 0, "Ya que estamos aquí,\0acepto un regalo.\0\0" },
};

ccEvMsgData* spcMsg12[16] = {
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
    spcMsg12_01,
};

ccEvMsgData spcMsg13_01[2] = {
    { 0x100, 0, "¿Qué?\0\0\0" },
    { 0, 0, "No tengo nada que decir." },
};

ccEvMsgData* spcMsg13[16] = {
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
    spcMsg13_01,
};

ccEvMsgData spcMsg14_01[2] = {
    { 0x100, 0, "Sí, ¿cómo puedo ayudarte?" },
    { 0, 0, "Gracias a ti, ya\0no me pierdo.\0\0\0\0\0\0\0\0\0\0" },
};

ccEvMsgData* spcMsg14[16] = {
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
    spcMsg14_01,
};

ccEvMsgData spcMsg15_01[2] = {
    { 0x100, 0, "¿Sí? ¿Qué hay?\0\0" },
    { 0, 0, "¿Qué, quieres cambiar algo?\0¡Mejor que no me des porquería!" },
};

ccEvMsgData* spcMsg15[16] = {
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
    spcMsg15_01,
};

ccEvMsgData spcMsg16_01[2] = {
    { 0x100, 0, "Ja ja ja :) ¡Esto es excitante! ;D" },
    { 0, 0, "¿Y ahora qué? ¿Quieres cambiar?\0" },
};

ccEvMsgData* spcMsg16[16] = {
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
    spcMsg16_01,
};

ccEvMsgData spcMsg17_01[2] = {
    { 0x100, 0, "¿Puedo ayudarte?\0" },
    { 0, 0, "Éste es un cambio agradable.\0\0" },
};

ccEvMsgData* spcMsg17[16] = {
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
    spcMsg17_01,
};

ccEvMsgData spcMsg18_01[2] = {
    { 0x100, 0, "¿Qué quieres?\0\0\0" },
    { 0, 0, "No hay nada de lo que hablar...\0" },
};

ccEvMsgData* spcMsg18[16] = {
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
    spcMsg18_01,
};

ccEvMsgData spcMsg19_01[2] = {
    { 0x100, 0, "¿Qué pasa?" },
    { 0, 0, "Hay un sendero en la dirección\0que buscas... Estoy seguro." },
};

ccEvMsgData* spcMsg19[16] = {
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
    spcMsg19_01,
};

ccEvMsgData spcMsg20_01[2] = {
    { 0x100, 0, "73 53R3 d3 4yUd4." },
    { 0, 0, "V4m05 4 14 m4Zm0RR4." },
};

ccEvMsgData* spcMsg20[16] = {
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
    spcMsg20_01,
};

ccEvMsgData** spcMsgTbl[21] = {
    0,
    spcMsg1,
    spcMsg2,
    spcMsg3,
    spcMsg4,
    spcMsg5,
    spcMsg6,
    spcMsg7,
    spcMsg8,
    spcMsg9,
    spcMsg10,
    spcMsg11,
    spcMsg12,
    spcMsg13,
    spcMsg14,
    spcMsg15,
    spcMsg16,
    spcMsg17,
    spcMsg18,
    spcMsg19,
    spcMsg20,
};

ccEvMsgData spcMsgPartyIn10_1 = { 0x100, 0, "Bien, vamos allá.\0\0\0\0\0\0\0" };

ccEvMsgData spcMsgPartyIn10_2 = { 0x100, 0, "¡De acuerdo!" };

ccEvMsgData spcMsgPartyIn10_3 = { 0x100, 0, "Ah, vale... ¡No te muevas de ahí!" };

ccEvMsgData spcMsgPartyIn10_4 = { 0x100, 0, "Ah, eres tú. Un minuto." };

ccEvMsgData spcMsgPartyIn10_5 = { 0x100, 0, "Quieres jugar conmigo, ¿eh?\0¡Guay! ¡Ahora mismo voy!" };

ccEvMsgData spcMsgPartyIn10_6 = { 0x100, 0, "¡Yo me encargo!\0\0\0\0\0\0\0\0\0" };

ccEvMsgData spcMsgPartyIn10_7 = { 0x100, 0, "... Allá voy.\0\0\0" };

ccEvMsgData spcMsgPartyIn10_8 = { 0x100, 0, "¡Escucha! ¡Ojos claros! ¡Unámonos\0en la aventura!" };

ccEvMsgData spcMsgPartyIn10_9 = { 0x100, 0, "Ey, qué pasa. Dame un segundo,\0enseguida voy." };

ccEvMsgData spcMsgPartyIn10_10 = { 0x100, 0, "Um... de acuerdo." };

ccEvMsgData spcMsgPartyIn10_11 = { 0x100, 0, "¡Gracias por escogerme! ¡Me\0esforzaré al máximo!" };

ccEvMsgData spcMsgPartyIn10_12 = { 0x100, 0, "Gracias por invitarme. ¡Hoy\0haré una fortuna!" };

ccEvMsgData spcMsgPartyIn10_13 = { 0x100, 0, "Eres tú... Voy de camino." };

ccEvMsgData spcMsgPartyIn10_14 = { 0x100, 0, "Muchísimas gracias por invitarme\0hoy." };

ccEvMsgData spcMsgPartyIn10_15 = { 0x100, 0, "¡Muy bien, allá voy!" };

ccEvMsgData spcMsgPartyIn10_16 = { 0x100, 0, "¡Chachi, ahora voy!" };

ccEvMsgData spcMsgPartyIn10_17 = { 0x100, 0, "¡Vamos a divertirnos!" };

ccEvMsgData spcMsgPartyIn10_18 = { 0x100, 0, "... Sí, hoy puedo ir...\0Creo...\0" };

ccEvMsgData spcMsgPartyIn10_19 = { 0x100, 0, "Veamos... ¿Hay algo en lo que\0pueda ayudarte?\0" };

ccEvMsgData spcMsgPartyIn10_20 = { 0x100, 0, "¡3! 4h0R4 v0y p4R4 4114. ¡V4m05\0" "4 JU94R!" };

ccEvMsgData* spcMsgPartyIn10[21] = {
    0,
    &spcMsgPartyIn10_1,
    &spcMsgPartyIn10_2,
    &spcMsgPartyIn10_3,
    &spcMsgPartyIn10_4,
    &spcMsgPartyIn10_5,
    &spcMsgPartyIn10_6,
    &spcMsgPartyIn10_7,
    &spcMsgPartyIn10_8,
    &spcMsgPartyIn10_9,
    &spcMsgPartyIn10_10,
    &spcMsgPartyIn10_11,
    &spcMsgPartyIn10_12,
    &spcMsgPartyIn10_13,
    &spcMsgPartyIn10_14,
    &spcMsgPartyIn10_15,
    &spcMsgPartyIn10_16,
    &spcMsgPartyIn10_17,
    &spcMsgPartyIn10_18,
    &spcMsgPartyIn10_19,
    &spcMsgPartyIn10_20,
};

ccEvMsgData spcMsgPartyIn11_1 = { 0x100, 0, "Muy bien, vamoz allá." };

ccEvMsgData* spcMsgPartyIn11[21] = {
    0,
    &spcMsgPartyIn11_1,
    &spcMsgPartyIn10_2,
    &spcMsgPartyIn10_3,
    &spcMsgPartyIn10_4,
    &spcMsgPartyIn10_5,
    &spcMsgPartyIn10_6,
    &spcMsgPartyIn10_7,
    &spcMsgPartyIn10_8,
    &spcMsgPartyIn10_9,
    &spcMsgPartyIn10_10,
    &spcMsgPartyIn10_11,
    &spcMsgPartyIn10_12,
    &spcMsgPartyIn10_13,
    &spcMsgPartyIn10_14,
    &spcMsgPartyIn10_15,
    &spcMsgPartyIn10_16,
    &spcMsgPartyIn10_17,
    &spcMsgPartyIn10_18,
    &spcMsgPartyIn10_19,
    &spcMsgPartyIn10_20,
};

ccEvMsgData spcMsgPartyIn20_1 = { 0x100, 0, "¿Eh?\0¿Has cambiado de idea?" };

ccEvMsgData spcMsgPartyIn20_2 = { 0x100, 0, "Lo sabía, lo sabía.\0Estás perdido sin mí, ¿verdad?" };

ccEvMsgData spcMsgPartyIn20_3 = { 0x100, 0, "¡Eh, aclárate de una maldita vez,\0¡¿vale?!" };

ccEvMsgData spcMsgPartyIn20_4 = { 0x100, 0, "¿Qué?\0¿Me necesitas después de todo?" };

ccEvMsgData spcMsgPartyIn20_5 = { 0x100, 0, "¡Sí, sí!\0¡Siempre apetece una partida!\0\0" };

ccEvMsgData spcMsgPartyIn20_6 = { 0x100, 0, "¿Has cambiado de idea?\0Bueno... No me opondré.\0\0\0\0\0\0\0\0\0\0" };

ccEvMsgData spcMsgPartyIn20_7 = { 0x100, 0, "... ¿Otra vez?\0\0" };

ccEvMsgData spcMsgPartyIn20_8 = { 0x100, 0, "¡Así que me necesitas finalmente!\0¡Sí, por supuesto!" };

ccEvMsgData spcMsgPartyIn20_9 = { 0x100, 0, "¿Cambio de planes?\0Asegúrate de tus decisiones.\0\0" };

ccEvMsgData spcMsgPartyIn20_10 = { 0x100, 0, "¿Eh? ¿Vamos otra vez?\0Buen, no me importa..." };

ccEvMsgData spcMsgPartyIn20_11 = { 0x100, 0, "¡Sí! ¡Entiendo!\0¡Vamos a darlo todo!" };

ccEvMsgData spcMsgPartyIn20_12 = { 0x100, 0, "¿Eh? ¿Salimos otra vez?\0Me parece bien." };

ccEvMsgData spcMsgPartyIn20_13 = { 0x100, 0, "¿Vamos otra vez?\0... De acuerdo." };

ccEvMsgData spcMsgPartyIn20_14 = { 0x100, 0, "¿Una vez más, pues?\0Sería un placer." };

ccEvMsgData spcMsgPartyIn20_15 = { 0x100, 0, "¿Qué?\0Asustado de salir sin mí, ¿eh?" };

ccEvMsgData spcMsgPartyIn20_16 = { 0x100, 0, "¿Um? ¿Otra aventura? ¡Muy bien!\0¡Quería jugar más!" };

ccEvMsgData spcMsgPartyIn20_17 = { 0x100, 0, "¿Eh?\0¿Aún me necesitas?\0\0" };

ccEvMsgData spcMsgPartyIn20_18 = { 0x100, 0, "Eres un plasta.\0\0" };

ccEvMsgData spcMsgPartyIn20_19 = { 0x100, 0, "¿Entonces vamos allá? Entendido." };

ccEvMsgData spcMsgPartyIn20_20 = { 0x100, 0, "N0 v1v1R45 mUch0 51\0" "3R35 1nd3c150." };

ccEvMsgData* spcMsgPartyIn20[21] = {
    0,
    &spcMsgPartyIn20_1,
    &spcMsgPartyIn20_2,
    &spcMsgPartyIn20_3,
    &spcMsgPartyIn20_4,
    &spcMsgPartyIn20_5,
    &spcMsgPartyIn20_6,
    &spcMsgPartyIn20_7,
    &spcMsgPartyIn20_8,
    &spcMsgPartyIn20_9,
    &spcMsgPartyIn20_10,
    &spcMsgPartyIn20_11,
    &spcMsgPartyIn20_12,
    &spcMsgPartyIn20_13,
    &spcMsgPartyIn20_14,
    &spcMsgPartyIn20_15,
    &spcMsgPartyIn20_16,
    &spcMsgPartyIn20_17,
    &spcMsgPartyIn20_18,
    &spcMsgPartyIn20_19,
    &spcMsgPartyIn20_20,
};

ccEvMsgData spcMsgPartyIn21_1 = { 0x100, 0, "¿E?\0¿Cambiazte de iDea?" };

ccEvMsgData* spcMsgPartyIn21[21] = {
    0,
    &spcMsgPartyIn21_1,
    &spcMsgPartyIn20_2,
    &spcMsgPartyIn20_3,
    &spcMsgPartyIn20_4,
    &spcMsgPartyIn20_5,
    &spcMsgPartyIn20_6,
    &spcMsgPartyIn20_7,
    &spcMsgPartyIn20_8,
    &spcMsgPartyIn20_9,
    &spcMsgPartyIn20_10,
    &spcMsgPartyIn20_11,
    &spcMsgPartyIn20_12,
    &spcMsgPartyIn20_13,
    &spcMsgPartyIn20_14,
    &spcMsgPartyIn20_15,
    &spcMsgPartyIn20_16,
    &spcMsgPartyIn20_17,
    &spcMsgPartyIn20_18,
    &spcMsgPartyIn20_19,
    &spcMsgPartyIn20_20,
};

ccEvMsgData spcMsgPartyOut10_1 = { 0x100, 0, "Hoy lo pasamos bien.\0Hasta la próxima... quizá.\0" };

ccEvMsgData spcMsgPartyOut10_2 = { 0x100, 0, "¡Adiós, no llegues tarde a clase!" };

ccEvMsgData spcMsgPartyOut10_3 = { 0x100, 0, "¡Hasta luego! ¡Quizá volvamos\0a vernos!" };

ccEvMsgData spcMsgPartyOut10_4 = { 0x100, 0, "Gracias por todo. ¡Nos vemos!\0\0\0" };

ccEvMsgData spcMsgPartyOut10_5 = { 0x100, 0, "¡Nos vemos! ¡Repitamos otro día!" };

ccEvMsgData spcMsgPartyOut10_6 = { 0x100, 0, "Llámame si necesitas mi ayuda.\0¡Adiós!\0\0" };

ccEvMsgData spcMsgPartyOut10_7 = { 0x100, 0, "... Adiós." };

ccEvMsgData spcMsgPartyOut10_8 = { 0x100, 0, "¡Una espléndida aventura! ¡Adiós,\0ojos claros!\0\0" };

ccEvMsgData spcMsgPartyOut10_9 = { 0x100, 0, "Una aventura remarcable.\0Vuelve a invitarme." };

ccEvMsgData spcMsgPartyOut10_10 = { 0x100, 0, "Gracias por todo. Bueno, adiós..." };

ccEvMsgData spcMsgPartyOut10_11 = { 0x100, 0, "¡Muchas gracias! ¡Vuelve a\0invitarme por favor!\0" };

ccEvMsgData spcMsgPartyOut10_12 = { 0x100, 0, "Ummm, no he ganado mucho... ¡La\0próxima vez hagámonos ricos!" };

ccEvMsgData spcMsgPartyOut10_13 = { 0x100, 0, "¡Umph! Pues muy bien. Adiós." };

ccEvMsgData spcMsgPartyOut10_14 = { 0x100, 0, "Gracias por todo. Cuídate.\0" };

ccEvMsgData spcMsgPartyOut10_15 = { 0x100, 0, "¡Hasta pronto! ¡Llámame lo antes\0que puedas cuando salgas!" };

ccEvMsgData spcMsgPartyOut10_16 = { 0x100, 0, "Nos vemos. Ha sido muy diver. :)" };

ccEvMsgData spcMsgPartyOut10_17 = { 0x100, 0, "Bueno, hasta pronto.\0\0\0\0\0" };

ccEvMsgData spcMsgPartyOut10_18 = { 0x100, 0, "¿Puedo irme ahora?\0\0\0" };

ccEvMsgData spcMsgPartyOut10_19 = { 0x100, 0, "Un viaje muy gratificante.\0Volvamos a vernos." };

ccEvMsgData spcMsgPartyOut10_20 = { 0x100, 0, "35p3R0 14 pR0x1m4 114m4d4.\0¡4d10005!" };

ccEvMsgData* spcMsgPartyOut10[21] = {
    0,
    &spcMsgPartyOut10_1,
    &spcMsgPartyOut10_2,
    &spcMsgPartyOut10_3,
    &spcMsgPartyOut10_4,
    &spcMsgPartyOut10_5,
    &spcMsgPartyOut10_6,
    &spcMsgPartyOut10_7,
    &spcMsgPartyOut10_8,
    &spcMsgPartyOut10_9,
    &spcMsgPartyOut10_10,
    &spcMsgPartyOut10_11,
    &spcMsgPartyOut10_12,
    &spcMsgPartyOut10_13,
    &spcMsgPartyOut10_14,
    &spcMsgPartyOut10_15,
    &spcMsgPartyOut10_16,
    &spcMsgPartyOut10_17,
    &spcMsgPartyOut10_18,
    &spcMsgPartyOut10_19,
    &spcMsgPartyOut10_20,
};

ccEvMsgData spcMsgPartyOut11_1 = { 0x100, 0, "Lo d oi fue dived tido.\0Hazta da pódzima... quizás." };

ccEvMsgData* spcMsgPartyOut11[21] = {
    0,
    &spcMsgPartyOut11_1,
    &spcMsgPartyOut10_2,
    &spcMsgPartyOut10_3,
    &spcMsgPartyOut10_4,
    &spcMsgPartyOut10_5,
    &spcMsgPartyOut10_6,
    &spcMsgPartyOut10_7,
    &spcMsgPartyOut10_8,
    &spcMsgPartyOut10_9,
    &spcMsgPartyOut10_10,
    &spcMsgPartyOut10_11,
    &spcMsgPartyOut10_12,
    &spcMsgPartyOut10_13,
    &spcMsgPartyOut10_14,
    &spcMsgPartyOut10_15,
    &spcMsgPartyOut10_16,
    &spcMsgPartyOut10_17,
    &spcMsgPartyOut10_18,
    &spcMsgPartyOut10_19,
    &spcMsgPartyOut10_20,
};

ccEvMsgData spcMsgPresent10_1[5] = {
    { 0x100, 0, "Ummm... ¿y bien, qué es esto?\0\0\0" },
    { 0x100, 0, "¡Gracias! Lo acepto con gusto.\0\0" },
    { 0x100, 0, "¡Gracias! Eres un tipo muy amable." },
    { 0x100, 0, "Es como si supieras justo lo que\0necesito." },
    { 0x100, 0, "Gracias... Esto me resulta\0algo embarazoso.\0" },
};

ccEvMsgData spcMsgPresent10_2[5] = {
    { 0x100, 0, "Bueno... Claro, lo cogeré." },
    { 0x100, 0, "¡Gracias tío! ¡Me lo quedo!" },
    { 0x100, 0, "Muy generoso por tu parte, éste\0es un gran objeto. ¡Gracias!" },
    { 0x100, 0, "¡Guau, qué suerte! Justo lo que\0necesitaba, tío." },
    { 0x100, 0, "¿Me lo puedo quedar de verdad?\0¡Vaya! ¡Gracias, tío!" },
};

ccEvMsgData spcMsgPresent10_3[5] = {
    { 0x100, 0, "Sí, claro. ¡¿Qué se supone que\0voy a hacer con esto?!" },
    { 0x100, 0, "Ya que lo regalas,\0me lo quedo.\0" },
    { 0x100, 0, "De verdad... Eres un tío grande." },
    { 0x100, 0, "¡Maldito idiota! ¡No hay forma de\0que pueda compensarte por esto!" },
    { 0x100, 0, "Diablos... Supongo que debo\0decir... G... gracias..." },
};

ccEvMsgData spcMsgPresent10_4[5] = {
    { 0x100, 0, "Supongo que lo cogeré...\0Aunque es una porquería...\0\0\0\0\0" },
    { 0x100, 0, "¡Ey, gracias!\0\0\0" },
    { 0x100, 0, "Gracias. Lo utilizaré." },
    { 0x100, 0, "guao, qué bien me viene. ¡Gracias!" },
    { 0x100, 0, "Ojalá pudiera mostrar un poco\0mejor mi gratitud. Muchas gracias.\0\0" },
};

ccEvMsgData spcMsgPresent10_5[5] = {
    { 0x100, 0, "¡Eh, espera un segundo! ¿Para qué \0voy a usar esto?\0\0" },
    { 0x100, 0, "¡Muy bien! ¡Me lo quedo!" },
    { 0x100, 0, "Eh, gracias. Me vendrá \0estupendamente." },
    { 0x100, 0, "¡Asombroso! ¡Esto es carísimo!\0¡Muchas gracias!\0" },
    { 0x100, 0, "¡Oooooh! ¡Asombroso! ¡Me moría por\0tener esto! ¡Te... te compensaré!" },
};

ccEvMsgData spcMsgPresent10_6[5] = {
    { 0x100, 0, "... Muy bien. Me lo quedo." },
    { 0x100, 0, "Um, gracias.\0\0" },
    { 0x100, 0, "¡Gracias! Lo acepto.\0\0" },
    { 0x100, 0, "Gracias por un objeto tan raro.\0Lo usaré con gran cuidado.\0\0" },
    { 0x100, 0, "¡¿Un objeto tan caro?! Gracias.\0Lo aceptaré como símbolo de\0de nuestra amistad.\0" },
};

ccEvMsgData spcMsgPresent10_7[5] = {
    { 0x100, 0, "Mmm...\0\0" },
    { 0x100, 0, "Gracias." },
    { 0x100, 0, "Mi agradecimiento." },
    { 0x100, 0, "Gracias. Estoy muy agradecido.\0\0\0" },
    { 0x100, 0, "Gracias... Nunca olvidaré \0este día." },
};

ccEvMsgData spcMsgPresent10_8[5] = {
    { 0x100, 0, "Quizá encuentre un uso para\0este objeto algún día..." },
    { 0x100, 0, "¡Oh, gracias, ojos claros!\0" },
    { 0x100, 0, "¡Mis gracias, ojos claros! ¡Tu\0amabilidad me conmueve!" },
    { 0x100, 0, "¡Qué espléndido! Toda mi gratitud.\0¡¡Eres el mejor de los amigos!!" },
    { 0x100, 0, "¡guao, qué delicioso objeto!\0¡¡Eres el amigo definitivo!!" },
};

ccEvMsgData spcMsgPresent10_9[5] = {
    { 0x100, 0, "Entendido. Cogeré esto por ahora." },
    { 0x100, 0, "Gracias. Seguro que\0resultará útil." },
    { 0x100, 0, "No es mal objeto. Le\0daré un uso efectivo.\0\0" },
    { 0x100, 0, "¡Vaya objeto! Tan solo puedo\0admirar tu generosidad." },
    { 0x100, 0, "¡Esto es... un objeto increíble!\0¡Gracias! Sin duda\0te compensaré." },
};

ccEvMsgData spcMsgPresent10_10[5] = {
    { 0x100, 0, "Yo... eh... um... Gracias." },
    { 0x100, 0, "Eh... ¿Entonces esto es para mí?\0Gracias." },
    { 0x100, 0, "¿Puedo quedarme esto gratis?\0Muchas gracias." },
    { 0x100, 0, "¡Oh, Guau! un objeto tan bueno...\0Muchísimas gracias." },
    { 0x100, 0, "Gracias... Soy tan feliz...\0No... normalmente la gente\0no me hace regalos." },
};

ccEvMsgData spcMsgPresent10_11[5] = {
    { 0x100, 0, "Oh, muchas gracias." },
    { 0x100, 0, "¡Muchas gracias! ¡Me esforzaré \0al máximo!" },
    { 0x100, 0, "¡Qué atento por tu parte!\0¡Muchas gracias!" },
    { 0x100, 0, "Un objeto tan preciado... ¿De\0verdad me lo puedo quedar?\0Muchísimas gracias." },
    { 0x100, 0, "¡Qué objeto tan maravilloso!\0¡Gracias, lo guardaré siempre!" },
};

ccEvMsgData spcMsgPresent10_12[5] = {
    { 0x100, 0, "¿Umm? Ya que me lo ofreces,\0me lo quedo." },
    { 0x100, 0, "Oh, gracias. Lo cogeré." },
    { 0x100, 0, "¡Qué oportuno! Precisamente\0estaba buscando algo así." },
    { 0x100, 0, "Jo, gracias. ¿Seguro que puedo\0coger un objeto tan bueno?" },
    { 0x100, 0, "¡Oh, Guau! ¡Qué pedazo de objeto!\0¡Un millón de gracias!" },
};

ccEvMsgData spcMsgPresent10_13[5] = {
    { 0x100, 0, "¡Umph! Lo cogeré." },
    { 0x100, 0, "¡Lo tengo! ¡Lo usaré bien!" },
    { 0x100, 0, "Muy buen objeto. Me vendrá \0bien." },
    { 0x100, 0, "Un objeto caro. Gracias.\0\0\0" },
    { 0x100, 0, "¡Mmm, maravilloso objeto! Acepto\0tu sinceridad junto con el regalo." },
};

ccEvMsgData spcMsgPresent10_14[5] = {
    { 0x100, 0, "Muchas gracias.\0" },
    { 0x100, 0, "¡Muchas gracias! Atesoraré \0esto siempre.\0" },
    { 0x100, 0, "Muchas gracias. ¡Soy muy feliz!\0" },
    { 0x100, 0, "¡Un maravilloso regalo! ¡Muchas\0gracias! ¡Lo atesoraré!" },
    { 0x100, 0, "¡Un maravilloso regalo! Muchísimas\0gracias. ¡Me has hecho tan feliz!" },
};

ccEvMsgData spcMsgPresent10_15[5] = {
    { 0x100, 0, "¿Eh? ¿Qué objeto es éste?" },
    { 0x100, 0, "Sí, me lo quedaré. Gracias." },
    { 0x100, 0, "Eh, me lees la mente. Esto es\0justo lo que quería." },
    { 0x100, 0, "Vaya, qué amable de tu parte.\0Me lo quedaré." },
    { 0x100, 0, "¿Seguro que me lo puedo quedar?\0Yo... eh... um... Gracias." },
};

ccEvMsgData spcMsgPresent10_16[5] = {
    { 0x100, 0, "Ummm... :/ No estoy seguro de lo\0que es, pero lo cogeré, supongo." },
    { 0x100, 0, "¡Gracias! Lo cogeré. :)" },
    { 0x100, 0, "¡Oh, Guau! ¡Gracias! Je je, qué \0suerte tengo ;)" },
    { 0x100, 0, "¡Ey, tío, estaba buscando esto!\0¡Muchas gracias! :D" },
    { 0x100, 0, "¡¡No fastidies! ¿Me das esto?\0¡Yaaaaay! :* ¡Otro más para la\0colección!" },
};

ccEvMsgData spcMsgPresent10_17[5] = {
    { 0x100, 0, "Quizá puedas ser un poco más\0considerado al dar un regalo.\0\0" },
    { 0x100, 0, "Qué regalo tan bonito." },
    { 0x100, 0, "Gracias. Lo tomaré." },
    { 0x100, 0, "¡Fiu! Un objeto tan caro. Vaya,\0gracias." },
    { 0x100, 0, "¿Esperas algo a cambio de\0este precioso objeto?\0Me lo pregunto...\0\0\0\0\0\0\0" },
};

ccEvMsgData spcMsgPresent10_18[5] = {
    { 0x100, 0, "No lo quiero.\0\0\0" },
    { 0x100, 0, "No importa...\0\0\0\0" },
    { 0x100, 0, "Umm... gracias.\0\0" },
    { 0x100, 0, "¿De verdad... puedo usar esto?\0\0" },
    { 0x100, 0, "Um... Te lo agradezco." },
};

ccEvMsgData spcMsgPresent10_19[5] = {
    { 0x100, 0, "No te preocupes por mí." },
    { 0x100, 0, "Entiendo. Lo usaré." },
    { 0x100, 0, "Muchas gracias. Lo\0atesoraré." },
    { 0x100, 0, "Un magnífico objeto como éste...\0No olvidaré este día." },
    { 0x100, 0, "Lo siento... no sé cómo transmitir\0mis sentimientos de gratitud." },
};

ccEvMsgData spcMsgPresent10_20[5] = {
    { 0x100, 0, "B4R470.\0\0" },
    { 0x100, 0, "V413, 10 U54R3.\0" },
    { 0x100, 0, "350 35 muy 8U3N0." },
    { 0x100, 0, "N0 m3 d3549R4d4." },
    { 0x100, 0, "¡U4u!... 3R35 muy 93n3R050." },
};

ccEvMsgData* spcMsgPresent10[21] = {
    0,
    spcMsgPresent10_1,
    spcMsgPresent10_2,
    spcMsgPresent10_3,
    spcMsgPresent10_4,
    spcMsgPresent10_5,
    spcMsgPresent10_6,
    spcMsgPresent10_7,
    spcMsgPresent10_8,
    spcMsgPresent10_9,
    spcMsgPresent10_10,
    spcMsgPresent10_11,
    spcMsgPresent10_12,
    spcMsgPresent10_13,
    spcMsgPresent10_14,
    spcMsgPresent10_15,
    spcMsgPresent10_16,
    spcMsgPresent10_17,
    spcMsgPresent10_18,
    spcMsgPresent10_19,
    spcMsgPresent10_20,
};

ccEvMsgData spcMsgPresent11_1[5] = {
    { 0x100, 0, "Fiu, mmm... ¿Ke adeD Te Ezto?\0\0\0" },
    { 0x100, 0, "¡Gaciaz! ¿Te ade Ga que do coja?" },
    { 0x100, 0, "¡Gaciaz! Edez un tipo mu Y majo." },
    { 0x100, 0, "Ez jud To do que dezezitaba." },
    { 0x100, 0, "Gaziaz... Ezto ez un poco\0emba Dazoso pada mí.\0\0" },
};

ccEvMsgData* spcMsgPresent11[21] = {
    0,
    spcMsgPresent11_1,
    spcMsgPresent10_2,
    spcMsgPresent10_3,
    spcMsgPresent10_4,
    spcMsgPresent10_5,
    spcMsgPresent10_6,
    spcMsgPresent10_7,
    spcMsgPresent10_8,
    spcMsgPresent10_9,
    spcMsgPresent10_10,
    spcMsgPresent10_11,
    spcMsgPresent10_12,
    spcMsgPresent10_13,
    spcMsgPresent10_14,
    spcMsgPresent10_15,
    spcMsgPresent10_16,
    spcMsgPresent10_17,
    spcMsgPresent10_18,
    spcMsgPresent10_19,
    spcMsgPresent10_20,
};

ccEvMsgData inuMsg0[8] = {
    { 0x100, 0, "Soy Johnny, el Grunty callejero." },
    { 0x1, 0, "Si me paro me moriré." },
    { 0, 0, "¡Deja de hablarme!" },
    { 0x1, 0, "Nunca te he visto antes\0por aquí." },
    { 0, 0, "¿Quién... eres?\0" },
    { 0x1, 0, "¿Has oído hablar del Grunty\0Rockero?" },
    { 0x1, 0, "Era el más rápido de nuestra\0tribu." },
    { 0, 0, "Si te lo encuentras, salúdale\0de mi parte." },
};

ccEvMsgData inuMsg1[7] = {
    { 0x100, 0, "Soy Sal, el Grunty callejero,\0qué pacha." },
    { 0x1, 0, "¿Estás criando chiquis en\0el establo aquel de allá?" },
    { 0, 0, "Yo soy su papi, ¿sabes? ¡Más\0te vale cuidarles dabuti!" },
    { 0x1, 0, "El aire de este pueblo es\0limpio y puro." },
    { 0, 0, "¿Que no?" },
    { 0x1, 0, "¿Conoces al Grunty de hierro, eh?" },
    { 0, 0, "Si no te suena da igual,\0olvídalo, colegui.\0" },
};

ccEvMsgData inuMsg2[7] = {
    { 0x100, 0, "¿Soy como Lottel, el Grunty\0callejero?" },
    { 0x1, 0, "¿Me gusta como, caminar por aquí?" },
    { 0, 0, "¿Así que, como, déjame en paz?\0\0\0" },
    { 0x1, 0, "¿Parece como, si la gente no\0supiera relajarse?\0" },
    { 0, 0, "¿Deberían como, caminar más\0despacio, no crees?\0" },
    { 0x1, 0, "¿Como, has oído hablar del\0Grunty Huesudo?" },
    { 0, 0, "¿De verdad? Pues como, lo que sea." },
};

ccEvMsgData inuMsg3[7] = {
    { 0x100, 0, "Soy Suzie, el Grunty callejero.\0" },
    { 0x1, 0, "Me encanta este pueblo. ¿Por qué?" },
    { 0, 0, "Je je je... No es asunto\0tuyo.\0\0" },
    { 0x1, 0, "¿Pasa algo? ¿Qué es\0lo que miras?" },
    { 0, 0, "Puedes mirar todo lo que quieras,\0pero no cambiaré contigo." },
    { 0x1, 0, "¿Conoces al Aqua Grunty?" },
    { 0, 0, "¿No, dices? Bueno, es lo mismo.\0" },
};

ccEvMsgData chibiMsg[35] = {
    { 0x100, 0, "¡Papá! ¡Tengo hambre, oink!" },
    { 0, 0, "¡Me comería cualquier cosa!" },
    { 0, 0, "¡Tengo hambre, oink! ¡Dame algo de\0comer, oink!\0" },
    { 0x1, 0, "¡Quiero algo con sabor a menta,\0oink!" },
    { 0, 0, "¡Crece junto a una cara cuadrada\0muy caliente, oink!" },
    { 0x1, 0, "¡Quiero comer algo crudo y\0picante, oink!" },
    { 0, 0, "¡Crece junto a un arma muy\0antigua y rara, oink!" },
    { 0x1, 0, "¡Quiero comer algo jugoso, oink!" },
    { 0, 0, "¡Crece junto a unas costillas que\0solían ser un océano, oink!" },
    { 0x1, 0, "¡Quiero comer algo muy dulce\0y redondo, oink!" },
    { 0, 0, "¡Crece junto a un percebe, oink!\0\0" },
    { 0x1, 0, "¡Quiero comer algo frío y\0picante, oink!" },
    { 0, 0, "¡Crece junto a una gran estatua\0de Buda, oink!\0\0" },
    { 0x1, 0, "¡Quiero comer algo frío y muy\0dulce, oink!" },
    { 0, 0, "¡Crece junto a una columna muy\0fría, oink!" },
    { 0x1, 0, "¡Quiero comer algo blanco y\0picante, oink!" },
    { 0, 0, "¡Crece junto a una pared al final\0de un laberinto, oink!\0" },
    { 0x1, 0, "¡Quiero comer algo muy\0dulce, oink!" },
    { 0, 0, "¡Crece junto a un gran capullo!\0" },
    { 0x1, 0, "¡Quiero comer algo que me haga\0grande, oink!\0\0" },
    { 0, 0, "¡Crece a la sombra de una\0piedra redonda, oink!\0" },
    { 0x1, 0, "¡Quiero comer algo ruidoso, oink!" },
    { 0, 0, "¡Crece junto a una torre en punta!" },
    { 0x1, 0, "¡Quiero comer algo crujiente y\0dulce, oink!" },
    { 0, 0, "¡Crece en las profundidades del\0bosque verde, oink!" },
    { 0x1, 0, "¡Quiero comer algo\0muy agrio, oink!" },
    { 0, 0, "¡Crece en las profundidades de un\0laberinto muy oscuro, oink!" },
    { 0x1, 0, "¡Quiero comer algo\0muy amargo, oink!" },
    { 0, 0, "¡Crece en las profundidades de una\0galería muy elegante, oink!\0\0" },
    { 0x1, 0, "¡Quiero comer algo muy\0salado, oink!" },
    { 0, 0, "¡Crece en una cueva muy\0profunda, oink!" },
    { 0x1, 0, "¡Quiero comer algo que sepa a\0sangre, oink!" },
    { 0, 0, "¡Crece en el estómago de un\0monstruo espeluznante, oink!" },
    { 0x1, 0, "¡Quiero comer algo\0muy caro, oink!" },
    { 0, 0, "¡Hay cosas así creciendo dentro de\0una importante historia, oink!" },
};

ccEvMsgData chibiMsgB[35] = {
    { 0x100, 0, "¡Padre! ¡Tengo hambre, oink!" },
    { 0, 0, "¡Me comería cualquier cosa!" },
    { 0, 0, "¡Tengo hambre, oink! ¡Dame algo\0de comer, oink!\0" },
    { 0x1, 0, "¡Quiero comer mentolados, oink!\0" },
    { 0, 0, "¡Crecen junto a una cara cuadrada\0muy caliente, oink!" },
    { 0x1, 0, "¡Quiero Cebollas del Ocaso!" },
    { 0, 0, "¡Crecen junto a un arma muy\0antigua y rara, oink!" },
    { 0x1, 0, "¡Quiero Cactus Serpenteante, oink!" },
    { 0, 0, "¡Crece junto a unas costillas que\0solían ser un océano, oink!" },
    { 0x1, 0, "¡Quiero comer Melón Oh No, oink!\0\0" },
    { 0, 0, "¡Crecen junto a percebes, oink!\0" },
    { 0x1, 0, "¡Quiero comer Cordyceps, oink!\0\0" },
    { 0, 0, "¡Crecen junto a una gran estatua\0de Buda, oink!\0\0" },
    { 0x1, 0, "¡Quiero Cerezas Blancas, oink!\0\0" },
    { 0, 0, "¡Crecen junto a una columna muy\0fría, oink!" },
    { 0x1, 0, "¡Quiero comer Tubérculos, oink!\0" },
    { 0, 0, "¡Crece junto a una pared al final\0de un laberinto, oink!\0" },
    { 0x1, 0, "¡Quiero comer Calabazas La, oink!\0\0" },
    { 0, 0, "¡Crecen junto a un gran capullo!" },
    { 0x1, 0, "¡Quiero comer champiñones, oink!" },
    { 0, 0, "¡Crecen a la sombra de una\0piedra redonda, oink!" },
    { 0x1, 0, "¡Quiero comer Mandrágoras, oink!\0\0" },
    { 0, 0, "¡Crecen junto a torres en punta!" },
    { 0x1, 0, "¡Quiero comer Piñas de Pino, oink!\0" },
    { 0, 0, "¡Crecen en las profundidades del\0bosque verde, oink!" },
    { 0x1, 0, "¡Quiero comer Huevos Inmaduros!\0" },
    { 0, 0, "¡Crecen en las profundidades de un\0laberinto muy oscuro, oink!\0\0" },
    { 0x1, 0, "¡Quiero Huevos de Binturong, oink!" },
    { 0, 0, "¡Crecen en lo profundo de una\0galería muy elegante, oink!" },
    { 0x1, 0, "¡Quiero Huevos Invisibles, oink!" },
    { 0, 0, "¡Crecen dentro de una cueva muy\0profunda, oink!\0" },
    { 0x1, 0, "¡Quiero Huevos Sangrientos, oink!\0\0" },
    { 0, 0, "¡Crecen en el estómago de un\0monstruo espeluznante, oink!" },
    { 0x1, 0, "¡Quiero Huevos Dorados, oink!\0\0\0" },
    { 0, 0, "¡Hay un puñado creciendo dentro de\0una importante historia, oink!" },
};

ccEvMsgData pgEvoMsg[2] = {
    { 0x100, 0, "¡¿Eh?! ¡Está pasando algo!" },
    { 0x100, 0, "Algo cambia dentro de su cuerpo.\0¡Se está convirtiendo en\0adulto!" },
};

ccEvMsgData kusoKizokuMsg[16] = {
    { 0x100, 0, "¿Oh, mon ami? ¿Me necesitas?" },
    { 0x1, 0, "¡Oh, mon ami! ¡Gracias! Soy un\0perfecto caballero gracias a ti.\0" },
    { 0x1, 0, "¡Para agradecerte todos tus\0amorosos cuidados, quiero\0darte esto, mon ami!" },
    { 0x1, 0, "¡Usa esto en el campo para\0llamarme, mon ami!" },
    { 0, 0, "¡Pagaré la deuda que tengo\0contigo, mon ami!" },
    { 0x1, 0, "Aunque ahora soy un caballero...\0No hay necesidad de dos Gruntis\0nobles en este pueblo." },
    { 0, 0, "¡Adieu! ¡Gracias, mon ami!" },
    { 0x1, 0, "¡Oh, mon ami! ¿Me darías algo\0a cambio de mi tesoro?" },
    { 0, 0, "Si me adoras, por supuesto me\0darás algo fantástico, ¿oui?\0" },
    { 0, 0, "¡Mon ami! Mon ami! ¡¡¡Jajaja!!!\0" },
    { 0x1, 0, "Perdóname...\0\0\0" },
    { 0, 0, "... Estaba pensando en Felzen...\0En cualquier caso, ¿quién eres tú?" },
    { 0x1, 0, "Comparado con María Antonieta,\0no eres nada. Estarás sirviéndola\0por toda la eternidad." },
    { 0, 0, "¡Y a mí también! ¡AJAJAJAJAJA!\0\0" },
    { 0x1, 0, "¡Oh, mon ami! ¡Gracias! ¡Soy un\0perfecto caballero gracias a ti!" },
    { 0, 0, "¡Pagaré la deuda que tengo\0contigo, mon ami!" },
};

ccEvMsgData kusoIronMsg[13] = {
    { 0x100, 0, "Amo, ¿cómo puedo servirte? ¡Clang!" },
    { 0x1, 0, "¡Oh, amo! ¡Muchas gracias!\0¡Gracias a ti soy un adulto,\0clang!" },
    { 0x1, 0, "¡Para compensar tus amorosos\0cuidados, acepta esto, clang!" },
    { 0x1, 0, "¡Utiliza eso en el campo para\0llamarme, clang!\0\0" },
    { 0, 0, "¡Debo pagar mi deuda, clang!" },
    { 0x1, 0, "¡Aunque ya soy un adulto, no hay\0necesidad de dos Gruntis de hierro\0en este pueblo, clang!" },
    { 0, 0, "¡Gracias clang! ¡Adiós, clang!\0\0" },
    { 0, 0, "Amo... ¡Te eché de menos, clang!\0¿Intercambiamos, clang?" },
    { 0, 0, "¡Algún día... quiero correr por el\0campo contigo de nuevo, clang!\0" },
    { 0, 0, "Mi Amo... ¡Mi espalda no es un\0escarabajo, clang!" },
    { 0, 0, "¡Oh amo... La armadura que llevo\0es de mi antiguo amo, clang!" },
    { 0x1, 0, "¡Oh, amo! ¡Muchas gracias!\0¡Gracias a ti soy un adulto,\0clang!" },
    { 0, 0, "¡Debo pagar mi deuda, clang!" },
};

ccEvMsgData poisonGusoMsg[15] = {
    { 0x100, 0, "¿Amo? ¿Qué ocurre, ribbit?" },
    { 0x1, 0, "¡Oh, amo! ¡Gracias, ribbit!\0¡Gracias a ti, soy un\0adulto, ribbit!" },
    { 0x1, 0, "¡Para darte las gracias por\0criarme, acepta esto, ribbit!" },
    { 0x1, 0, "¡Quiero que lo uses en el campo\0para llamarme, ribbit!" },
    { 0, 0, "¡Debo pagarte mi deuda, ribbit!\0" },
    { 0, 0, "¡Aunque soy un adulto, no hay\0necesidad de dos Gruntis\0Venenosos en este pueblo, ribbit!" },
    { 0, 0, "¡Adiós, ribbit! ¡Gracias, ribbit!" },
    { 0, 0, "¿Amo? ¡Hoy estás super rojo,\0ribbit! ¿Intercambiamos, ribbit?\0" },
    { 0x1, 0, "Estoy solo, ribbit... Nadie\0será mi amigo, ribbit." },
    { 0, 0, "¿Qué me diferencia de todos los\0demás, ribbit?\0\0" },
    { 0x1, 0, "¡A pesar mío, puedo ver muchas\0cosas, ribbit!" },
    { 0, 0, "¡Siempre estoy mirándote, amo,\0ribbit!" },
    { 0, 0, "Quiero que me hables más,\0ribbit... Amo, ¿no te gusto,\0ribbit?" },
    { 0x1, 0, "¡Ooh, amo! ¡Gracias, ribbit!\0¡Gracias a ti, soy un\0adulto, ribbit!" },
    { 0, 0, "¡Debo pagarte mi deuda, ribbit!\0" },
};

ccEvMsgData kusoBoneMsg[17] = {
    { 0x100, 0, "¿Amo? ¡¿Qué ocurre, raca?!" },
    { 0x1, 0, "¡Amo! ¡Gracias, raca! ¡Gracias\0a ti, he crecido, raca!" },
    { 0x1, 0, "¡Gracias por criarme, te doy\0esto, raca!" },
    { 0x1, 0, "¡Utiliza eso en el campo para\0llamarme, raca!" },
    { 0, 0, "¡Debo pagarte mi deuda, raca!\0\0\0" },
    { 0x1, 0, "Aunque ya he crecido, raca,\0no hay necesidad de dos Gruntis\0Huesudos en este pueblo, raca." },
    { 0, 0, "Adiós, raca. Gracias, raca." },
    { 0, 0, "¡Te daré un objeto lujoso y suave\0por uno gordo y sabroso, raca!" },
    { 0, 0, "¡Mi cuerpo huesudo está lleno de\0sueños, raca!\0\0" },
    { 0, 0, "¡Aunque solo queden mis huesos,\0los cumpliré, raca! ¿Raca?" },
    { 0, 0, "¡Pase lo que pase, siempre tendré \0mis huesos, raca!" },
    { 0, 0, "¡Amo! ¡Gracias, raca! ¡Gracias\0ti, he crecido, raca!" },
    { 0, 0, "¡Debo pagarte mi deuda, raca!\0\0\0" },
    { 0, 0, "¿Intercambiamos, raca?" },
    { 0, 0, "¿Te parece bien, raca?\0¡De acuerdo, raca!" },
    { 0, 0, "¿Quieres cambiar de nuevo, raca?" },
    { 0, 0, "¡Volvamos a cambiar pronto, raca!" },
};

ccEvMsgData suneGusoMsg[18] = {
    { 0x100, 0, "¿Jefe? ¿Qué ocurre? ¡Hisss!" },
    { 0x1, 0, "¡Jefe! ¡Gracias, hisss! ¡Gracias\0a ti, soy un adulto, hisss!\0\0" },
    { 1, 0, "¡Para agradecerte que me criaras,\0toma esto, hisss!" },
    { 0, 0, "¡Utiliza eso en el campo para\0llamarme, hisss!\0\0" },
    { 0, 0, "¡Hago muy buen trabajo, hisss!\0\0" },
    { 0x1, 0, "¡Aunque ya soy adulto, no hay\0necesidad de dos Gruntis\0Víbora en este pueblo, hisss!" },
    { 0, 0, "¡Adiós, hisss! ¡Gracias, hisss!\0" },
    { 0, 0, "¡Cambiemos mis buenos objetos por\0los buenos objetos del jefe, hiss!" },
    { 0, 0, "¡Soy un... pequeño diablo, hisss!\0\0" },
    { 0, 0, "¿A dónde? ¡Deberíamos ir juntos,\0hisss!\0" },
    { 0x1, 0, "Hisss..." },
    { 0, 0, "¿Demasiado ruido, hisss? ¡Ésta\0es mi única forma de hablar,\0hisss!" },
    { 0x1, 0, "¡¡Jefe!! ¡Gracias, hisss! ¡Gracias\0a ti, soy un adulto, hisss!\0\0" },
    { 0, 0, "¡Hago muy buen trabajo, hisss!\0\0" },
    { 0, 0, "¿Quieres intercambiar, hisss?\0\0\0" },
    { 0, 0, "¿Te parece bien? ¡Vale, hisss!\0\0" },
    { 0, 0, "¿Quieres cambiar de nuevo, hisss?" },
    { 0, 0, "¡Nos vemos, hisss!" },
};

ccEvMsgData kusoAquaMsg[19] = {
    { 0, 0, "¿Rey Rojo? ¿Necesitas algo,\0glubglub?" },
    { 0x1, 0, "¡Rey Rojo, gracias, glubglub!\0¡Gracias a ti, he madurado\0glubglub!" },
    { 0x1, 0, "¡Para agradecerte haberme criado,\0quiero darte esto, glubglub!\0\0" },
    { 0x1, 0, "¡Utiliza eso en el campo para\0llamarme, glubglub!" },
    { 0, 0, "¡Debo pagarte mi deuda,\0llamarme, glubglub!" },
    { 0x1, 0, "¡Aunque ya he madurado, este \0pueblo no tiene necesidad de dos \0Aqua Gruntes, glubglub!" },
    { 0, 0, "¡Adiós, glubglub! ¡Gracias,\0glubglub!" },
    { 0, 0, "¡Cambiemos el objeto del Rey Rojo\0por este objeto flotando en el\0mar, glubglub!\0" },
    { 0, 0, "Mi corazón es tan puro... igual\0que mi cuerpo, glubglub...\0\0" },
    { 0, 0, "¡Mi vida no será como espuma a la\0deriva, viviré con fiereza,\0glubglub!" },
    { 0x1, 0, "Olas... Empujo y después tiro...\0empujo y tiro... glubglub..." },
    { 0x1, 0, "... no es lo que yo hago." },
    { 0, 0, "¡Iré cuando vaya, glubglub!\0\0" },
    { 0x1, 0, "¡Rey Rojo, gracias, glubglub!\0¡Gracias a ti, he madurado\0glubglub!" },
    { 0, 0, "¡Debo pagarte mi deuda,\0mar, glubglub!" },
    { 0, 0, "¿Qué quieres cambiar? ¿Glubglub?" },
    { 0, 0, "¿Te parece bien? ¡Vale, glubglub!" },
    { 0, 0, "¿Quieres cambiar de nuevo, glub?\0\0\0" },
    { 0, 0, "¡Repitamos pronto, glubglub!\0\0" },
};

ccEvMsgData kusoMilkMsg[17] = {
    { 0x100, 0, "Oh cielos, ¿qué ocurre,\0cariño%9%A?\0" },
    { 0x1, 0, "¡Oh, cariño! ¡Gracias%9%A!\0¡Gracias a ti, ya soy un\0adulto%9%A!\0" },
    { 0x1, 0, "¡Oh cielos, ahora puedo responder\0al amor de mi cielo%9%A!\0¡Toma esto%9%A!" },
    { 0x1, 0, "¡Oh cielos, utiliza eso en el\0campo para llamarme%9%A!" },
    { 0, 0, "¡Oh cielos, pagaré mi deuda con\0creces%9%A!" },
    { 0x1, 0, "Aunque ya soy un adulto...\0¡No hay espacio para dos Gruntis\0Lechosos! Gracias%9%A." },
    { 0, 0, "Pero esto no es el adiós%9%A.\0\0\0" },
    { 0, 0, "Oh cielos, ¿quieres intercambiar,\0cariño%9%A?" },
    { 0, 0, "¡¡Cariño, te quiero!! Ji ji\0ji ji... %9%A" },
    { 0, 0, "¡Cariño, si me engañas, te\0lanzaré el golpe super-ultra-mega\0atómico! ¡¿Entendido%9%A?!" },
    { 0, 0, "Cariño, sácame por ahí, porfa%9%A.\0Oh cielos, iría a cualquier parte\0si es contigo, cariño%9%A.\0" },
    { 0x1, 0, "¡Oh, cariño! ¡Gracias%9%A!\0¡Gracias a ti, ya soy un\0adulto%9%A!\0" },
    { 0, 0, "¡Oh cielos, pagaré mi deuda con\0creces%9%A!" },
    { 0, 0, "¿Oh cielos, ¿qué cambiamos%9%A?\0" },
    { 0, 0, "¿Te parece bien%9%A?\0¡De acuerdo%9%A!" },
    { 0, 0, "Oh cielos, ¿cambiamos de\0nuevo%9%A?\0" },
    { 0, 0, "¡Oh cielos, hasta la próxima%9%A!" },
};

ccEvMsgData kusoRockerMsg[17] = {
    { 0, 0, "¡Baby! ¿Qué necesitas?" },
    { 0x1, 0, "¡Gracias, baby! ¡Gracias a ti\0estoy hecho un mozo, baby!" },
    { 0x1, 0, "¡Aunque solo soy un chico del\0barrio pobre fuiste amable, baby!\0¡Acepta esto, baby!" },
    { 0x1, 0, "¡Úsalo en el campo para llamarme\0cuando quieras, baby!" },
    { 0, 0, "¡El sábado noche, cuando me pongo\0en marcha nada me detiene, baby!\0" },
    { 0x1, 0, "¡Aunque ya soy un mozo...\0baby, no hay necesidad de dos\0Gruntis Rockeros, baby!\0" },
    { 0, 0, "¡Adiós, baby! ¡Mi dulce amor!\0\0\0" },
    { 0, 0, "¿Qué tal si cambiamos mi alma\0ardiente por tu fuego, baby?" },
    { 0, 0, "Muy caliente, baby..." },
    { 0, 0, "Estoy ardiendo, baby..." },
    { 0, 0, "Estoy encendiéndome, baby..." },
    { 0x1, 0, "¡Gracias, baby! ¡Gracias a ti,\0estoy hecho un mozo, baby!" },
    { 0, 0, "¡El sábado noche, cuando me pongo\0en marcha nada me detiene, baby!\0" },
    { 0, 0, "¿Qué cambiarás, baby?" },
    { 0, 0, "¿Estás de acuerdo baby? ¡OK, baby!\0\0\0" },
    { 0, 0, "¿Quieres cambiar de nuevo, baby?" },
    { 0, 0, "¡¡Hasta la próxima, baby!!" },
};

ccEvMsgData kusoWoodMsg[22] = {
    { 0x100, 0, "¡Je je! ¿Puedo ayudarte?" },
    { 0x1, 0, "¡Je je! ¡Gracias chaval! ¡Me\0siento como un hombre nuevo!\0\0" },
    { 0x1, 0, "En pago por tus amables cuidados,\0¿aceptarás esto?" },
    { 0x1, 0, "Utiliza eso en el campo\0para llamarme." },
    { 0, 0, "No te preocupes... Permite a un\0anciano pagar su deuda...\0" },
    { 0x1, 0, "Es una pena... Pero en este pueblo\0basta con un Grunty de Madera." },
    { 0, 0, "¡Adiós! Tienes mi gratitud...\0\0\0" },
    { 0, 0, "Hasta un viejales como yo tiene un\0\"objeto raro\" o dos... Bueno\0bueno, ¿te gustaría cambiar?" },
    { 0x1, 0, "Ya sé..." },
    { 0, 0, "Chico, mis viejos huesos saben\0por todo lo que has pasado." },
    { 0x1, 0, "Tú..." },
    { 0x1, 0, "¡Eres la viva imagen de\0mi hijo!\0\0\0" },
    { 0x1, 0, "Je je je...\0\0" },
    { 0, 0, "He mentido. Perdóname." },
    { 0x1, 0, "Es como si... este viejo hubiera\0sido creado por ti..." },
    { 0, 0, "¿Así que cómo podría rechazar\0tu petición?" },
    { 0x1, 0, "¡Je je! ¡Gracias! ¡Me siento\0como un hombre nuevo!\0\0" },
    { 0, 0, "No te preocupes... Permite a un\0anciano pagar su deuda...\0" },
    { 0, 0, "Y bien... ¿Qué vas a cambiar?\0\0\0" },
    { 0, 0, "¿Ese quieres? ¡Excelente!\0" },
    { 0, 0, "¿Quieres hacer un nuevo cambio?\0" },
    { 0, 0, "¡¡Hasta la próxima, pues!!" },
};

ccEvMsgData kiteSelfTalk[2] = {
    { 0x100, "#0", "(No tiene sentido estar aquí...)" },
    { 0x100, "#0", "(Tengo un mal presentimiento... No\0hagamos nada por ahora.)" },
};

ccEvMsgData bearMsg_00[1] = {
    { 0x100, 0, "¿Umm? ¿Deseas algo de este\0anciano?" },
};

ccEvMsgData bearMsg_01[1] = {
    { 0, 0, "Oh, lo siento. Son solo los\0desvaríos de un viejo. Olvídalos.\0Bueno, hasta luego." },
};

ccEvMsgData bearMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData bearMsg_03[2] = {
    { 0x1, 0, "Ahora que no se puede matar\0jugadores esto está muy tranquilo.\0\0" },
    { 0, 0, "Antes se podía matar jugadores...\0Lo peor vino cuando se disolvieron\0los Caballeros Carmesíes..." },
};

ccEvMsgData bearMsg_04[2] = {
    { 0x1, 0, "Si estás atascado te ayudaré.\0No... Supongo que es este viejo el\0que está atascado..." },
    { 0, 0, "Lo siento, es por el mundo real.\0Se acerca mi fecha de entrega..." },
};

ccEvMsgData bearMsg_05[2] = {
    { 0x1, 0, "Me pregunto qué hará Tsukasa.\0\0\0" },
    { 0, 0, "Oh... es un jugador que conozco.\0Ocurrieron un montón de\0cosas..." },
};

ccEvMsgData bearMsg_06[2] = {
    { 0x1, 0, "Ya que estás aquí, ¿por qué no\0intercambiamos?\0\0" },
    { 0, 0, "Llevo aquí ya un tiempo, así que\0tengo buenas cosas." },
};

ccEvMsgData bearMsg_07[2] = {
    { 0x1, 0, "En este mundo no soy un oficinista\0gilipollas... sino un espadachín.\0" },
    { 0, 0, "Bueno, quizá sea solo una huida\0de la realidad, pero por eso me\0gusta este mundo." },
};

ccEvMsgData bearMsg_08[2] = {
    { 0x1, 0, "Pienso en lo que ocurrió... Quizá \0fuimos tragados por una\0especie de enorme ola..." },
    { 0, 0, "Oh, soy solo un viejo mascullando\0para mí mismo. No me hagas caso." },
};

ccEvMsgData* bearMsg[48] = {
    bearMsg_00,
    bearMsg_01,
    bearMsg_02,
    bearMsg_00,
    bearMsg_01,
    bearMsg_02,
    bearMsg_00,
    bearMsg_01,
    bearMsg_02,
    bearMsg_00,
    bearMsg_01,
    bearMsg_02,
    bearMsg_00,
    bearMsg_01,
    bearMsg_02,
    bearMsg_00,
    bearMsg_01,
    bearMsg_02,
    bearMsg_03,
    bearMsg_04,
    bearMsg_05,
    bearMsg_06,
    bearMsg_07,
    bearMsg_08,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
    bearMsg_00,
};

ccEvMsgData mimiruMsg_00[1] = {
    { 0x100, 0, "¡Hola! ¡Es Mimiru!" },
};

ccEvMsgData mimiruMsg_01[2] = {
    { 0x1, 0, "Oh, lo siento. ¡Tengo un correo,\0hablaremos más tarde!" },
    { 0, 0, "¿Cómo? ¡¿Volvemos a cambiar el\0lugar de reunión?!\0\0" },
};

ccEvMsgData mimiruMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData mimiruMsg_03[1] = {
    { 0, 0, "Tu amigo se parece a mí. Quizá \0debí escoger colores vivos al\0crear a este personaje..." },
};

ccEvMsgData mimiruMsg_04[2] = {
    { 0x1, 0, "Sí. A-20 sigue con ese loco\0plan suyo. ¡¿Por qué no \0piensa en mí?!" },
    { 0, 0, "¿No estás de acuerdo?" },
};

ccEvMsgData mimiruMsg_05[2] = {
    { 0x1, 0, "Supongo que ha pasado algo, ya\0el pueblo está hecho un desastre.\0Oh, ¿pero esto está..." },
    { 0, 0, "... causado por...? Oh, lo siento.\0No me hagas caso." },
};

ccEvMsgData mimiruMsg_06[1] = {
    { 0, 0, "He oído rumores sobre un\0monstruo con forma de pesas...\0No es posible... ¡¿verdad?" },
};

ccEvMsgData mimiruMsg_07[1] = {
    { 0, 0, "Llevo jugando a este juego\0bastante tiempo. Sé que no lo\0parece. Solo estaba esperando..." },
};

ccEvMsgData mimiruMsg_08[1] = {
    { 0, 0, "¡Si sigues jugando videojuegos, es\0posible que no logres desconectar!" },
};

ccEvMsgData* mimiruMsg[48] = {
    mimiruMsg_00,
    mimiruMsg_01,
    mimiruMsg_02,
    mimiruMsg_00,
    mimiruMsg_01,
    mimiruMsg_02,
    mimiruMsg_00,
    mimiruMsg_01,
    mimiruMsg_02,
    mimiruMsg_00,
    mimiruMsg_01,
    mimiruMsg_02,
    mimiruMsg_00,
    mimiruMsg_01,
    mimiruMsg_02,
    mimiruMsg_00,
    mimiruMsg_01,
    mimiruMsg_02,
    mimiruMsg_03,
    mimiruMsg_04,
    mimiruMsg_05,
    mimiruMsg_06,
    mimiruMsg_07,
    mimiruMsg_08,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
    mimiruMsg_00,
};

ccEvMsgData crimMsg_00[1] = {
    { 0x100, 0, "¡Qué tal! Soy Crim, el Trueno\0Rojo. ¿Querías algo?" },
};

ccEvMsgData crimMsg_01[1] = {
    { 0, 0, "¡Muy bien! ¿Qué, hemos terminado?\0Buf, qué lío tengo estos días..." },
};

ccEvMsgData crimMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData crimMsg_03[1] = {
    { 0, 0, "Odio lo que tú llamas modas.\0¿Tienes un alma ardiente?\0\0" },
};

ccEvMsgData crimMsg_04[2] = {
    { 0x1, 0, "La gente vive con muchos problemas\0de ansiedad... ¿Pero sabes que la\0respuesta reside en el corazón?" },
    { 0, 0, "Escúchate a ti mismo... ¡Escucha a\0tu alma y tu corazón y encuentra\0la respuesta allí!" },
};

ccEvMsgData crimMsg_05[2] = {
    { 0x1, 0, "Nashan. Si deseas conocer la\0verdad debes saber que también\0necesitas el coraje para aceptarla.\0" },
    { 0, 0, "... Es como mi hechizo personal.\0¡Puedo ver algo grande en\0tus ojos!" },
};

ccEvMsgData crimMsg_06[1] = {
    { 0, 0, "¿Conoces al Grunty Rockero? ¡Tiene\0un alma ardiente como la mía!" },
};

ccEvMsgData crimMsg_07[2] = {
    { 0x1, 0, "Supongo que vosotros sois los que\0entregamos a..." },
    { 0, 0, "Supongo que se acabó... ¡Ya podemos\0disfrutar el juego tal cual!" },
};

ccEvMsgData crimMsg_08[1] = {
    { 0, 0, "\"The World\" es un juego! ¡Si\0es un juego, debes disfrutarlo!" },
};

ccEvMsgData* crimMsg[48] = {
    crimMsg_00,
    crimMsg_01,
    crimMsg_02,
    crimMsg_00,
    crimMsg_01,
    crimMsg_02,
    crimMsg_00,
    crimMsg_01,
    crimMsg_02,
    crimMsg_00,
    crimMsg_01,
    crimMsg_02,
    crimMsg_00,
    crimMsg_01,
    crimMsg_02,
    crimMsg_00,
    crimMsg_01,
    crimMsg_02,
    crimMsg_03,
    crimMsg_04,
    crimMsg_05,
    crimMsg_06,
    crimMsg_07,
    crimMsg_08,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
    crimMsg_00,
};

ccEvMsgData a20Msg_00[1] = {
    { 0x100, 0, "Je je..." },
};

ccEvMsgData a20Msg_01[1] = {
    { 0, 0, "Bueno, tengo que ver a alguien,\0así que me voy. Con suerte esta\0vez no moriré..." },
};

ccEvMsgData a20Msg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData a20Msg_03[2] = {
    { 0x1, 0, "Estoy huyendo todo el rato, así \0que mi nivel no aumenta..." },
    { 0, 0, "Pero ya he estado en todos los\0lugares de nivel bajo, me aburro." },
};

ccEvMsgData a20Msg_04[1] = {
    { 0, 0, "Busco a gente para ir conmigo,\0pero cuando descubren a dónde\0quiero ir se echan atrás." },
};

ccEvMsgData a20Msg_05[1] = {
    { 0, 0, "A-3 aún busca el Grunty dorado.\0Debe fastidiarle que yo\0tenga uno..." },
};

ccEvMsgData a20Msg_06[1] = {
    { 0, 0, "Me parece que he crecido, pero\0quizá solo sea mi imaginación." },
};

ccEvMsgData a20Msg_07[1] = {
    { 0, 0, "¿Quieres cambiar conmigo? ¡Ah,\0pero no cambio el Grunty dorado!\0" },
};

ccEvMsgData a20Msg_08[1] = {
    { 0, 0, "La gente de la clase ha empezado\0a jugar conmigo, aunque mi nivel\0no ha cambiado >_<" },
};

ccEvMsgData* a20Msg[48] = {
    a20Msg_00,
    a20Msg_01,
    a20Msg_02,
    a20Msg_00,
    a20Msg_01,
    a20Msg_02,
    a20Msg_00,
    a20Msg_01,
    a20Msg_02,
    a20Msg_00,
    a20Msg_01,
    a20Msg_02,
    a20Msg_00,
    a20Msg_01,
    a20Msg_02,
    a20Msg_00,
    a20Msg_01,
    a20Msg_02,
    a20Msg_03,
    a20Msg_04,
    a20Msg_05,
    a20Msg_06,
    a20Msg_07,
    a20Msg_08,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
    a20Msg_00,
};

ccEvMsgData kazMsg_00[1] = {
    { 0x100, 0, "Oh, eres el amigo de mi hermana...\0um... eh... hola." },
};

ccEvMsgData kazMsg_01[1] = {
    { 0, 0, "¡Oh, no le cuentes a mi hermana\0lo que dije! ¡Se pone imposible\0cuando se enfada! :)" },
};

ccEvMsgData kazMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData kazMsg_03[2] = {
    { 0x1, 0, "Mi hermana se llevó mi terminal,\0así que ahora me conecto desde\0un cibercafé...\0" },
    { 0, 0, "Se cabrea y dice: \"¡Mira lo que\0pasó la última vez!\"... Pero ella\0sí puede jugar..." },
};

ccEvMsgData kazMsg_04[2] = {
    { 0x1, 0, "Mi hermana no deja de hablar de\0ti. Que si fuisteis aquí y allá,\0que si esto y aquello..." },
    { 0, 0, "............\0............\0Cuida a mi hermana por mí... :)" },
};

ccEvMsgData kazMsg_05[2] = {
    { 0x1, 0, "¿Pero cómo puedes aguantarla?\0\0\0" },
    { 0, 0, "Si no fuera mi hermana, ni me\0molestaría en tratar con\0ella... :)" },
};

ccEvMsgData* kazMsg[48] = {
    kazMsg_00,
    kazMsg_01,
    kazMsg_02,
    kazMsg_00,
    kazMsg_01,
    kazMsg_02,
    kazMsg_00,
    kazMsg_01,
    kazMsg_02,
    kazMsg_00,
    kazMsg_01,
    kazMsg_02,
    kazMsg_00,
    kazMsg_01,
    kazMsg_02,
    kazMsg_00,
    kazMsg_01,
    kazMsg_02,
    kazMsg_00,
    kazMsg_01,
    kazMsg_02,
    kazMsg_03,
    kazMsg_04,
    kazMsg_05,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
    kazMsg_00,
};

ccEvMsgData siegMsg_00[1] = {
    { 0x100, 0, "Oh, eres tú. ¡Muchas gracias!\0\0\0" },
};

ccEvMsgData siegMsg_01[1] = {
    { 0, 0, "¡Seguro que Balmung sube de nivel\0mientras hablamos! ¿Puedo irme ya?" },
};

ccEvMsgData siegMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData siegMsg_03[2] = {
    { 0x1, 0, "Balmung se hizo más fuerte\0mientras yo dormía..." },
    { 0, 0, "¡Pero le cogeré! ¡Es un asco\0que una espada sea mejor\0que tú! :-)" },
};

ccEvMsgData siegMsg_04[2] = {
    { 0x1, 0, "Debería pedir disculpas a Mai...\0Tenía un concurso de violín\0y no pudo practicar para él." },
    { 0, 0, "¡Pero seguro que está bien!\0¡Cuando haya participado,\0jugaremos juntos!" },
};

ccEvMsgData siegMsg_05[2] = {
    { 0x1, 0, "Prometí a Edajima presentarle a\0mi novia, así que espero verle\0cuando entre con Mai..." },
    { 0, 0, "Él me ayudó con algunas cosas\0antes de pedirla salir..." },
};

ccEvMsgData* siegMsg[48] = {
    siegMsg_00,
    siegMsg_01,
    siegMsg_02,
    siegMsg_00,
    siegMsg_01,
    siegMsg_02,
    siegMsg_00,
    siegMsg_01,
    siegMsg_02,
    siegMsg_00,
    siegMsg_01,
    siegMsg_02,
    siegMsg_00,
    siegMsg_01,
    siegMsg_02,
    siegMsg_00,
    siegMsg_01,
    siegMsg_02,
    siegMsg_00,
    siegMsg_01,
    siegMsg_02,
    siegMsg_03,
    siegMsg_04,
    siegMsg_05,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
    siegMsg_00,
};

ccEvMsgData registMsg_00[4] = {
    { 0x100, 0, "¿Quieres participar en la\0Recopilación de Objetos?" },
    { 0x1, 0, "Puedes registrarte para la\0Recopilación de Objetos aquí.\0\0" },
    { 0x1, 0, "Cuando abras tu Lista de Objetos,\0todos los objetos que poseas se\0introducirán automáticamente.\0" },
    { 0, 0, "Puedes registrarte en cualquiera\0de los pueblos." },
};

ccEvMsgData* registMsg[5] = {
    registMsg_00,
    registMsg_00,
    registMsg_00,
    registMsg_00,
    registMsg_00,
};

ccEvMsgData registCompleteMsg[3] = {
    { 0x1, 0, "¡Felicidades! ¡¡Has completado\0la Recopilación de Objetos!!" },
    { 0x1, 0, "Fue un camino difícil. Gracias\0por tu esfuerzo. Has invertido\0demasiado tiempo en este juego." },
    { 0, 0, "La Corp. CC te ofrece estos\0como muestra de su\0agradecimiento." },
};
