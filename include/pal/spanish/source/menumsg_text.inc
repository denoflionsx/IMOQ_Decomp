#line 2 "include/spanish/source/menumsg_text.inc"
// Menu labels, help and warnings; an embedded \0 splits lines

char* personalMenuHelp[10] = {
    "Selecciona una habilidad a usar.\0\0\0",
    "Selecciona un objeto.\0\0\0",
    "Selecciona objeto clave.\0\0",
    "Descarta un objeto.\0\0\0",
    "Comprueba estado personaje.\0\0\0",
    "Cambia equipamiento.\0\0\0",
    "Forma un grupo con jugadores que\0te han dado su dirección.\0\0",
    "Regresa al pueblo desde el campo.\0\0\0",
    "Desconecta y vuelve a \"The World\"\0Pantalla de conexión.\0\0",
    "Información de la zona.\0\0\0",
};

char* optionMenuHelp[8] = {
    "Configuración del mando.\0\0\0",
    "Activa o desactiva la vibración.\0\0\0",
    "Ajusta posición de pantalla.\0\0\0",
    "Configuración de sonido.\0\0\0",
    "Act./Desact. demo de Absorción\0de Datos.\0\0\0",
    "Idioma de las voces.\0\0\0",
    "Activar ventana de diálogo\0en películas.\0\0",
    "Abandonar juego y volver a\0pantalla del título.\0\0",
};

char* resetMenuInfo[2] = {
    "#YAbandonar#W y volver a #Ypantalla\0#Ydel título#W.\0\0\0",
    "#YLos datos sin guardar se perderán.#W\0¿Proceder?\0\0",
};

char* vibrationMenuInfo[2] = {
    "Vibración #YACTIVADA#W.\0\0\0",
    "Vibración #YDESACTIVADA#W.\0\0\0",
};

char* datadrainDemoMenuInfo[2] = {
    "Se verá la demo durante\0la absorción.\0\0\0",
    "No se verá la demo durante\0la absorción.\0\0",
};

// Second line of the controller help, shown under ctrlMenuHelp
char* ctrlMenuCameraHelp[4] = {
    "",
    "Rotación de la cámara opuesta a A-1.",
    "",
    "Rotación de la cámara opuesta a B-1.",
};

char* ctrlMenuHelp[4] = {
    "Configuración act.: #YA-1#W.",
    "Configuración act.: #YA-2#W.",
    "Configuración act.: #YB-1#W.",
    "Configuración act.: #YB-2#W.",
};

char* voiceMenuInfo[2] = {
    "Diálogos en #YInglés#W.\0\0\0",
    "Diálogos en #YJaponés#W.\0\0\0",
};

char* strwinMenuInfo[2] = {
    "Ventana diálogos #YACTIVADA#W.\0\0\0",
    "Ventana diálogos #YDESACTIVADA#W.\0\0\0",
};

char* ctrlMenuStr = "A-1             A-2             B-1             B-2             ";

char* soundMenuStr = "Vol. Principal  Volumen Fondo   Volumen Efectos Salida          Mono            Estereo";

char* ctrlMenuStrBtn = " Menú Personal   Menú Chat       Acción/Ejecutar Cancelar        Opciones        Modo Mapa      ";

char* ctrlMenuStrCam = " Acercar         Alejar          Rotar           Cambiar Vista   Valores inic.   ";

char* ctrlMenuStrMov = " Mover Jugador   Selecc. Menú    ";

char* dialogDefault = "Aceptar         Cancelar        ";

char* dialogOnOff = "ACT.            DESACT.         ";

char* dialogVoice = "Inglés          Japonés         ";

char* chatMenuStr = "¡Técnicas!\0¡Curación!\0¡Debilitar!\0¡Fortalecer!\0¡No usar técnicas!\0¡Ataque!\0¡Magia!\0¡Usa la Ocarina Duende!\0Oper. Superbatalla\0Oper. Batalla Unida\0Oper. Seguidme\0Oper. Recuperación\0Designar Blanco\0Designar Técnica\0Unirse\0Reposar\0¡Reunión!\0¡Separémonos!\0Cambiar Equipamiento\0";

char* chatMenuTag = "Uso Técnicas    \0Estrategia      \0Miembros        \0";

char* chatMenuHelp[19] = {
    "Usa ataques físicos y\0mágicos en esta batalla.\0Si no tienes técnicas, usa objetos.\0",
    "Usa técnicas de recuperación.\0Si no tienes técnicas, usa objetos.\0\0",
    "Usa técnicas debilitadoras.\0Si no tienes técnicas, usa objetos.\0\0",
    "Usa técnicas fortalecedoras\0en tus aliados.\0Si no tienes técnicas, usa objetos.\0",
    "No uses técnicas ni objetos.\0\0\0",
    "Usa técnicas de ataque físico\0en esta batalla.\0\0",
    "Usa técnicas de ataque mágico\0en esta batalla.\0Si no tienes técnicas, usa objetos.\0",
    "Usa la Ocarina Duende.\0\0\0",
    "Ataca al enemigo más cercano. \0No uses técnicas ni objetos.\0\0",
    "Todos contra el mismo enemigo.\0No uses técnicas ni objetos.\0\0",
    "Avanzad todos juntos en formación.\0Si se os acercan, atacad.\0No uses técnicas ni objetos.\0",
    "No te muevas y recupérate.\0\0\0",
    "Escoge tu objetivo\0\0",
    "Escoge la técnica a usar.\0\0\0",
    "Reúne a todos.\0\0\0",
    "Todos lucharán por su cuenta.\0\0\0",
    "Selecciona el miembro a controlar.\0\0\0",
    "Cambia equipamiento del miembro\0escogido.\0\0",
    "Usa técnicas de recuperación.\0Si no tienes técnicas, usa objetos.\0\0",
};

char* chatMenuWarn[3] = {
    "No puedes usar ninguna técnica.\0\0\0",
    "No puedes cambiar equipamiento\0mientras ejecutas técnicas.\0\0",
    "No puedes cambiar equipamiento.\0\0\0",
};

char* chatActionStr[1] = {
    ", \0¡ ataca a \0 sobre ti!\0\0 usa \0Para todos, \0\0ven aquí!\0¡espera!\0¡curación!\0!\0",
};

char* skillMenuTag = "Ataque \0Magia \0Recuperación \0Reforzar \0Debilitar \0Absorción datos\0";

char* skillMenuHelp[4] = {
    "No puedes usar técnicas\0en los pueblos.\0\0\0",
    "No hay bastantes PH.\0\0\0",
    "Lo prometí.\0No puedo usarlo.\0\0",
    "No puedes usar la Absorción.\0\0\0",
};

char* itemMenuTag = "Objetos         \0Rollos          \0Libros          \0Tesoro          \0Equipamiento    \0Objetos clave   \0";

char* impItemMenuTag = "Objeto de suceso\0Comida de grunty\0Núcleo de virus \0Libro de 1.000\0";

char* itemMenuHelp[10] = {
    "No puedes usar este objeto.\0\0\0",
    "No puedes usar este objeto\0en pueblos.\0\0\0",
    "Solo puedes usar este objeto en\0los campos.\0\0",
    "Solo puedes usar este objeto en\0mazmorras.\0\0",
    "No puedes usar este objeto aquí.\0\0\0",
    "No puedes usarlo en la batalla.\0\0\0",
    "¿Cuántos quieres descartar?\0\0\0",
    "Descarta: \0\0\0",
    "Solo puedes usar esto\0en pueblos.\0\0",
    "Vuelve al campo.\0\0\0",
};

char* targetMenuInfo = "Selecciona el blanco a usar \0.\0\0";

char* targetMenuWarn = "No hay blancos cerca.\0\0\0";

char* targetMenuDrainWarn = "¡No puedes absorber!\0¡Debes #YROMPER LA DEFENSA#W\0del enemigo!";

char* dataDrainWarn = "¡#YEl virus#W se ha extendido!\0#Y¡Absorción datos fuera de control!#W\0¡Los #YPH y PS de todos al máximo#W!\0¡#YAtaque Físico#W inutilizado!\0¡#YDefensa Mágica#W inutilizada!\0¡#YPrecisión Física#W inutilizada!\0¡#YAtaque Mágico#W inutilizado!\0¡#YDefensa Mágica#W inutilizada!\0¡#YPrecisión Mágica #W inutilizada!\0¡Lanzado #YDuk Lei#W!\0¡Lanzado #YSuvi Lei#W!\0¡Lanzado #YDek Do#W!\0¡Lanzado #YMiu Lei#W!\0¡Lanzado #YRanki Lei#W!\0¡Lanzado #YMumyn Lei#W!\0¡Lanzado #YMaj Lei#W!\0¡#YDuk Lei#W sobre todos!\0¡#YSuvi Lei#W sobre todos!\0¡#YDek Do#W sobre todos!\0¡#YMiu Lei#W sobre todos!\0¡#YRanki Lei#W sobre todos!\0¡#YMumyn Lei#W sobre todos!\0¡#YMaj Lei#W sobre todos!\0¡#YPS absorbidos#W de todos!\0¡#YPH absorbidos#W de todos!\0¡#Y200 EXP#W perdidos!\0¡#Y400 EXP#W perdidos!\0¡#Y600 EXP#W perdidos!\0¡#Y800 EXP#W perdidos!\0¡#Y1000 EXP#W perdidos!\0¡Los #YPS y PH de todos 1#W!\0 ¡ desaparece!\0#RERROR DEL SISTEMA#W\0¡¡¡¡¡Pero no ha pasado nada\0";

char* dataDrainEvolutionStr[11][4] = {
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "El brazalete ha generado\0el #GLibro Ryu I#W.\0\0", "#GEl Libro Ryu I#W se une a la\0lista de #YObjetos Clave#W.\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "El brazalete ha generado\0el #GLibro Ryu II#W.\0\0", "#GEl Libro Ryu II#W se une a la\0lista de #YObjetos Clave#W.\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "El brazalete ha generado\0el #GLibro Ryu III#W.\0\0", "#GEl Libro Ryu III#W se une a la\0lista de #YObjetos Clave#W.\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "El brazalete ha generado\0el #GLibro Ryu IV#W.\0\0", "#GEl Libro Ryu IV#W se une a la\0lista de #YObjetos Clave#W.\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "El brazalete ha generado\0el #GLibro Ryu V#W.\0\0", "#GEl Libro Ryu V#W se une a la\0lista de #YObjetos Clave#W.\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "El brazalete ha generado\0el #GLibro Ryu VI#W.\0\0", "#GEl Libro Ryu VI#W se une a la\0lista de #YObjetos Clave#W.\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "El brazalete ha generado\0el #GLibro Ryu VII#W.\0\0", "#GEl Libro Ryu VII#W se une a la\0lista de #YObjetos Clave#W.\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "El brazalete ha generado\0el #GLibro Ryu VIII#W.\0\0", "#GEl Libro Ryu VIII#W se une a la\0lista de #YObjetos Clave#W.\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Brazalete mejorado por el\0Libro de 1.000!\0\0\0", "Puedes usar el #YArco de Absorción#W.\0\0\0", "¡¡¡¡¡Selecciónalo dentro de\0#YAbs. de Datos#W en \"Técnicas\"\0!!!!! \0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Nueva mejora del Libro\0de las 1.000!\0\0\0", "Puedes usar #Yla Abs. 2128#W.\0\0\0", "¡¡¡¡¡Selecciónalo dentro de\0#YAbs. de Datos#W en \"Técnicas\"\0!!!!!\0\0" },
    { "\0¡¡¡El brazalete brilla...!!!\0\0", "¡Mejora final del Libro\0de las 1.000!\0\0\0", "Puedes usar el #YCorazón de Abs.#W.\0\0\0", "Selecciónalo dentro de\0#YAbs. de Datos#W en \"Técnicas\"\0\0" },
};

char* statusBeffStr[5] = {
    "Efecto añadido en la batalla\0Posibilidad de absorber los\0PS del oponente.\0Absorción Vida\0",
    "Efecto añadido en la batalla\0Posibilidad de absorber los\0PH del oponente.\0Abs. de Técnica\0",
    "Efecto añadido en la batalla\0Posibilidad de infligir daño\0doble.\0Golpe Crítico\0",
    "Efecto añadido en la batalla\0Posibilidad de llevar al enemigo\0al borde de la muerte.\0Muerte\0",
    "Efecto añadido en la batalla\0Posibilidad de no ser afectado\0por los ataques enemigos.\0Invulnerable\0",
};

char* statusMenuStr[6] = {
    "Nivel           EXP             Dinero          Clase           ",
    "Física:         Mágica:         Ataque          Defensa         Precisión       Evasión         Otros:          ",
    "Técnicas:       ",
    "Efect. añadidos:",
    "Equipamiento:   ",
    "Objetos         ",
};

char* statusClassStr = "Doble hoja\0Espadachín\0Espada pesada\0Blandidor hacha\0Brazo largo\0Amo de ondas\0";

char* statusMenuHelp[5][15] = {
    { "Arma equipada\0Botón %6: ver estado arma.\0", "Incorporada prot. cabeza\0Botón %6: ver estado armadura.\0", "Incorporada prot. cuerpo\0Botón %6: ver estado armadura.\0", "Incorporada prot. mano\0Botón %6: ver estado armadura.\0", "Incorporada prot. pierna\0Botón %6: ver estado armadura.\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Poder de ataque.\0\0", "Defensa contra los ataques\0enemigos.\0", "Precisión de ataque.\0\0", "Esquiva los ataques enemigos.\0\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Poder mágico.\0\0", "Defensa contra la magia\0enemiga.\0", "Precisión mágica.\0\0", "Evita la magia enemiga.\0\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Afecta ataque y defensa\0del Elemento Tierra.\0", "Afecta ataque y defensa\0del Elemento Agua.\0", "Afecta ataque y defensa\0del Elemento Fuego.\0", "Afecta ataque y defensa\0del Elemento Madera.\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Afecta ataque y defensa\0del Elemento Trueno.\0", "Afecta ataque y defensa\0del Elemento Oscuridad.\0", "Evita maldición, sueño, hechizo,\0confusión, y bajada de magia.\0", "Evita veneno, parálisis, lentitud,\0y bajada de físico y elementos.\0" },
    { "Botón %6: ver estado.\0\0", "Botón \x81\x7E: cambiar equipamiento.\0Botón %6: ver estado.\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Poder de ataque.\0\0", "Defensa contra los ataques\0enemigos.\0", "Precisión de ataque.\0\0", "Esquiva los ataques\0enemigos.\0" },
};

char* equipChangeStr[5] = {
    "Arma equipada:                  Arma disponible:                ",
    "Prot. cabeza equip.:            Prot. cabeza disp.:             ",
    "Prot. cuerpo equip.:            Prot. cuerpo disp.:             ",
    "Protección mano equip.:         Protección mano disp.:          ",
    "Prot. pierna equip.:            Prot. pierna disp.:             ",
};

// Unused
char* equipMenuHelp[5];

char* equipMenuWarn[2] = {
    "No puedes llevar más de 40 objetos\0diferentes.\0Imposible cambiar equipamiento.\0",
    "No puedes llevar más 99 unidades\0del objeto.\0Imposible cambiar equipamiento.\0",
};

char* partyMenuHelp[3] = {
    "Añade jug. con direcc. de socio\0a tu compañía.\0\0",
    "Quita un miembro de la compañía.\0\0\0",
    "Disuelve la compañía y te separa\0de todos los miembros.\0\0",
};

char* partyMenuWarn[5] = {
    "Solo puedes formar compañía\0en los pueblos.\0\0",
    "No puedes usar este comando\0si no estás en grupo.\0\0",
    "Solo 3 miembros por compañía.\0Elimina a este miembro escogiendo\0\"Eliminar\" o \"Disgregar\".\0",
    "No hay miembros para unirse\0a tu compañía.\0\0",
    "No hay respuesta al\0Correo Flash.\0El jugador no está en \"The World\".\0",
};

char* partyInMenuInfo[2] = {
    "Añadir \0 a tu grupo.\0\0",
    "Llamando miembro.\0Espera, por favor.\0\0",
};

char* partyOutMenuInfo[2] = {
    "Eliminar \0 de tu grupo.\0\0",
    "Quitando a todos los miembros.\0\0",
};

char* gateoutMenuInfo = "Volver al pueblo.\0\0\0";

char* logoutMenuInfo = "Desconectar y volver a\0Pantalla de Conexión.\0\0\0";

char* inBattleMenuWarn = "No disponible en la lucha.\0\0\0";

char* getItemMenuStr = "Ahora tienes ¡\0Tienes ya 99 \0Máximo: 40 objetos distintos.\0¿Cambiar por otro objeto?\0Abandonado: \0Descartado: \0¡Dirección de socio de \0#W se añade a la lista de palabras.\0Se añade a los #YObjetos Clave#W.\0y ahora tienes ¡\0¿Abandonar \0¿Descartar \0#W para \0";

char* getTrapMenuStr = "¡Trampa activada!\0¡Daños críticos por la #YExplosión#W!\0¡Soplo de #YGas Venenoso#W!\0¡Soplo de #YGas Maldito#W!\0Pero no ha pasado nada\0";

char* getSkillMenuStr = " Efectos recibidos: #Y";

char* timeIdolMenuHelp[4] = {
    "#YFuera del Ránking#W\0\0\0",
    "#YSituado en#W\0\0\0",
    "#WRegistro \0renovado: \0Recibido el rango de \0",
    "Tiempo actual: #R\0\0\0",
};

char* timeIdolMenuStr = "#YPrimer lugar\0#YSegundo lugar\0#YTercer lugar\0#YCuarto lugar\0#YQuinto lugar\0#YMaestro supremo#W.\0#YHiper halcón#W.\0#YHalcón sónico#W.\0#YLobo fugaz#W.\0#YTigre furioso#W.\0";

char* timeIdolRankDefStr[10] = {
    "Balmung",
    "00:02:12",
    "Orca",
    "00:02:26",
    "Sieg",
    "00:02:54",
    "Montañés",
    "00:03:38",
    "NOG",
    "00:04:45",
};

char* fountainMenuHelp[29] = {
    "Este manantial tiene algo extraño.\0Quizá debería arrojarle un\0arma o una pieza de armadura.\0",
    "No tienes nada para arrojar.\0\0\0",
    "¿Quieres lanzar #G\0\0\0",
    "Has lanzado #G\0\0\0",
    "¿Has perdido un Hacha Dorada?\0¿O era un Hacha Plateada?\0\0",
    "¿Un Hacha Dorada, dices?\0\0\0",
    "¿Un Hacha Plateada, dices?\0\0\0",
    "¡¿Cómo?!? ¿Ninguna de las dos?\0\0\0",
    "Hmmm...\0\0\0",
    "Veamos... ¿Entonces es esto?\0\0\0",
    "Entre nosotros...\0\0\0",
    "Con un arma de este nivel,\0no puedo hacer nada.\0\0",
    "Ve a un nivel mucho más difícil\0y pregunta al Abuelo.\0\0",
    "Como consolación, toma esto...\0\0\0",
    "Hasta la próxima.\0Adiós...\0\0",
    "¿Has arrojado un Hacha Dorada?\0¿O era un Hacha Plateada?\0\0",
    "¿Un Hacha Dorada, dices?\0\0\0",
    "¿Un Hacha Plateada, dices?\0\0\0",
    "¡¿Cómo?!? ¿Ninguna de las dos?\0\0\0",
    "Hmmm...\0\0\0",
    "Veamos... ¿Entonces es esto?\0\0\0",
    "Entre nosotros...\0\0\0",
    "Con un arma de este nivel,\0no puedo hacer nada.\0\0",
    "Tendrás que ir a un manantial\0de un servidor más fuerte.\0\0",
    "Como consolación, toma esto...\0\0\0",
    "Hasta luego...\0\0\0",
    "¡Bien! ¡Este objeto está mucho\0mejor que antes!\0",
    "Parece que se ha convertido\0en algo mejor.\0\0",
    "Hmm... ¿Se ha debilitado\0este objeto?\0\0",
};

char* fountainMenuStr = "Ninguno         Hacha Dorada    Hacha Plateada  ";

char* fountainNameStr = "Monsieur Nv. 1\0Monsieur Nv. 2\0Monsieur Nv. 3\0Monsieur Nv. 4\0Monsieur Nv. 5\0Abuelo Nv. 1\0Abuelo Nv. 2\0Abuelo Nv. 3\0Abuelo Nv. 4\0Abuelo Nv. 5\0";

char* breederMenuStr = "Sobre los grunties\0Sobre la comida \0Sobre la crianza\0Carr. banderas\0Ránkings        \0";

char* breedingMenuStr = "Tamaño          Olor corporal   Rebeldía        Brutalidad      Inteligencia    Pureza          ";

char* breedingMenuHelp[2] = {
    "No hay comida.\0\0",
    "Das unidades de \0\0",
};

char* tradeMenuStr = "%9%A%9%A%9%A%9%A        Acuerdo         ";

char* tradeMenuHelp[7] = {
    "Selecciona un objeto de la lista \0del intercambiador.\0\0",
    "Selecciona objetos para cambiar.\0Podrás cambiar si la palabra \0\"Acuerdo\" se ilumina.\0",
    "¿Aceptas estas condiciones?\0\0\0",
    "No hay objetos para cambiar.\0\0\0",
    "No puedes cambiar porque \0excederás el límite de 40 objetos.\0\0",
    "No puedes cambiar porque \0excederás el límite de 99 \0objetos del mismo tipo.\0",
    "Lo siento, no me quedan objetos.\0\0\0",
};

char* presentMenuHelp[6] = {
    "Escoge número para dar.\0\0\0",
    "Das \0 unidades de \0\0\0",
    "No tienes objetos que dar.\0\0",
    " recibe \0\0\0",
    " recibe \0\0\0",
    " usado\0\0",
};

char* shopStr = "Dinero          Posees          Almacenar       Retirar         En reserva      Dar             Descartar       ";

char* sellMenuHelp[2] = {
    "¿Cuántos vendes?\0\0\0",
    "Vendes \0 #Wpor \0PO.\0",
};

char* buyMenuHelp[5] = {
    "¿Cuántos compras?\0\0\0",
    "Compras \0 #Wpor \0PO.\0",
    "No tienes bastante.\0\0\0",
    "No puedes comprar porque \0excederás el límite de 40\0objetos.\0",
    "No puedes comprar porque \0excederás el límite de 99 \0objetos del mismo tipo.\0",
};

char* itemDepositMenuHelp[4] = {
    "¿Cuántos guardarás?\0\0\0",
    " Depositas \0 unidades de \0\0\0",
    "Solo puedes almacenar 99 tipos\0de objeto.\0\0",
    "Ya tienes 99 unidades de este\0objeto.\0\0",
};

char* itemDrawMenuHelp[4] = {
    "¿Cuántos vas a retirar?\0\0\0",
    "Retiras \0 unidades de \0\0\0",
    "No puedes comprar porque \0excederás el límite de 40\0objetos.\0",
    "No puedes comprar porque \0excederás el límite de 99 \0objetos del mismo tipo.\0",
};

char* recordMenuStr = "MEMORY CARD 1   MEMORY CARD 2   Sin usar        Datos           Ranura para     ";

char* clearFlagStr[4] = {
    "Ya tienes la marca de datos de\0.hack//INFECTION.\0¿Guardar?\0",
    "Ya tienes la marca de datos de\0.hack//MUTATION.\0¿Guardar?\0",
    "Ya tienes la marca de datos de\0.hack//OUTBREAK.\0¿Guardar?\0",
    "Ya tienes la marca de datos de\0.hack//QUARANTINE.\0¿Guardar?\0",
};

char* gateMenuHelp[5] = {
    "Combinar al azar para formar\0palabra clave.\0\0\0",
    "Introducir palabras a mano.\0\0\0",
    "Lista de palabras de sucesos.\0\0\0",
    "Registro de palabras introducidas\0a mano o al azar.\0\0",
    "Irse a otro pueblo (servidor).\0\0\0",
};

char* gtNewInfo[3] = {
    "Selecciona palabra para\0la Parte A.\0\0",
    "Selecciona palabra para\0la Parte B.\0\0",
    "Selecciona palabra para\0la Parte C.\0\0",
};

char* gtHackInfo = "#RPROTEGIDA#W\0No puedes ir a esta zona.\0\0";

char* gtMenuInfo = " Añades ";

char* gtNewStr0 = "Teletransporte  \0Cancelar        \0Nivel batalla:  \0Elemento:       \0Tierra          \0Agua            \0Fuego           \0Madera          \0Trueno          \0Oscuridad       \0";

char* gtNewStr1[12] = {
    "Tipo de campo",
    "Mazmorra",
    "Clima",
    "Nivel del suelo",
    "Estructuras",
    "Nivel de la zona",
    "Monstruos",
    "Objetos",
    "Port. mágicos",
    "Parte A",
    "Parte B",
    "Parte C",
};

char* gtTownMenuStr = "Servidor \x83\xA2\0Servidor \x83\xA6\0Servidor \x83\xA9\0Servidor \x83\xB0\0Servidor \x83\xB6\0";

char* gtTownMenuHelp[5] = {
    "Viaja al pueblo inicial del\0Servidor \x83\xA2, la Capital \0de Aqua Mac Anu.\0\0",
    "Viaja al pueblo inicial del\0Servidor \x83\xA6, la Ciudad de las\0Montañas Dun Loireag.\0\0",
    "Viaja al pueblo inicial del \0Servidor \x83\xA9, la Ciudad\0Cultural Carmina Gadelica.",
    "Viaja al pueblo inicial del\0Servidor \x83\xB0, la Ciudad\0Aérea Fort Ouph.\0\0",
    "Viaja al pueblo inicial\0del Servidor \x83\xB6, la Ciudad de las\0Reliquias Lia Fail.\0\0",
};

char* serverStr = "\x83\xA2\0\x83\xA6\0\x83\xA9\0\x83\xB0\0\x83\xB6\0";

char* gtHackStr = "Rotar           Añadir/Quitar   Ejecutar        Cancelar        ";

char* gtTownMenuWarn = "No se han registrado servidores.\0\0";

char* gtListMenuWarn = "No hay códigos de zona registrados.\0\0";

// Unused
char* addAreaCodeStr;

char* deadInfo = "Inhabilitado si estás muerto.\0\0";

char* showMapInfo = "Las hadas investigan el mapa.\0\0";

char* statusUpStr = "aumenta en \0disminuye en \0Ataque Físico \0Defensa Física \0Precisión Física \0Esquiva Física \0Ataque Mágico \0Defensa Mágica \0Precisión Mágica \0Esquiva Mágica \0Elemento Tierra \0Elemento Agua \0Elemento Fuego \0Elemento Madera \0Elemento Trueno \0Elemento Oscuridad \0PS \0PH \0";

char* trapDischargeStr = "Trampa desactivada.\0\0";

char* puccigusoCallWarnStr = "En este servidor no hay grunties\0a los que llamar.\0\0";

char* puccigusoCallHelpStr = "Escoge al grunty al que te\0gustaría llamar.\0\0";

char* installWarnStr = "#RERROR DE INSTALACIÓN#W\0Está prohibido sobrescribir datos\0de personajes.\0";

char* tpcTalkStr = "Intercambian \0 #Wcon \0\0";

char* helpStr[4] = {
    ": Hablar",
    ": Atacar",
    ": Investigar",
    ": Destruir",
};

char* cheatHpStr = "01*#4>67%:";

char* newMailStr = "Tienes un e-mail ";

char* kyviaStatusStr = "Tol. Física\0Tol. Mágica\0Tol. Tierra\0Tol. Agua\0Tol. Fuego\0Tol. Madera\0Tol. Trueno\0Tol. Osc.\0Def. Supr.\0";

char* pgRaceMenuHelp[8] = {
    "Cuesta 100PO participar.\0¿Proceder?\0\0",
    "Espero que devuelvas\0el desafío.\0\0",
    "Por desgracia no tienes bastante\0el dinero para participar. I\0espera que le desafíes de nuevo.\0",
    "Escoge grunty\0\0",
    "¿Correr con este grunty?\0\0\0",
    "Carrera detenida\0\0\0",
    "¿Quieres abandonar?\0\0\0",
    "Tu tiempo ha sido\0:\0:\0",
};

char* dialogPgRace = "Continuar       Abandonar       ";

char* pgRaceStatusStr[4] = {
    "Ránkings        1er puesto      2º puesto       3er puesto      ",
    ":",
    "Velocidad         Aceleración     Giro          ",
    "%8 %5 %6 %9%A        ",
};

char* itemCompleteMenuStr = "Armas           Protecciones    Objetos         Objetos clave   ";

char* itemCompleteMenuHelp[4] = {
    "No tienes objetos para\0registrar.\0\0",
    " de tus objetos han quedado\0registrados en la lista.\0\0",
    " objetos del Refugio del elfo\0han quedado registrados en la\0lista.\0\0",
    "Número de objetos registrados:\0#Y more items need to be registered\0to complete the list.\0",
};

char* itemCompleteMenuTag[4] = {
    "Doble hoja      \0Espadachín      \0Hoja pesada     \0Blandidor hacha \0Brazo largo     \0Amo de ondas    ",
    "Cabeza \0Cuerpo \0Mano \0Pierna \0\0\0",
    "Objetos \0Rollos \0Tesoro ",
    "Comida de grunty \0Núcleo de virus ",
};

char* gateWordListMsg[133] = {
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Muñeco\0\0\0",
    "Usa este teclado para ir directamente\0a los Suburbios de la Red.\0\0\0",
    "Zona desvelada por Orca.\0Para principiantes.\0\0",
    "Zona desvelada por BlackRose.\0Muy sospechoso...\0\0",
    "Zona escrita en un e-mail de\0ROY@BANDAI. ¡Resuelve el misterio\0de la Flota Aérea!\0",
    "Zona mencionada en el Foro;\0se vio la figura\0con forma de chica.\0",
    "Zona de un correo de Mia.\0Hay que ir solo.\0\0",
    "Área conocida como la \"Zona Protegida\"\0según un mensaje del Foro.\0\0",
    "Zona mencionada en el Foro;\0se vio la figura\0con forma de chica.\0",
    "Invitado a esta zona por Elk.\0\0\0",
    "Zona revelada por Mistral.\0Se dice que es peligrosa.\0\0",
    "Zona revelada por la investigación\0de BlackRose.\0\0",
    "Zona revelada por Bob.\0\0\0",
    "Zona revelada por Linda.\0\0\0",
    "Zona designada para reunirse con\0el amigo de Alf, desaparecido,\0y que ha hablado con BlackRose.\0",
    "Zona donde desapareció el amigo\0de Meg. La borraron del Foro,\0pero Helba te la mandó por correo.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Primera ronda.\0",
    "Zona para principiantes vista\0en el Foro.\0\0",
    "Zona en la que Piros te pide\0ser testigo cuando\0derrote al monstruo.\0",
    "Zona donde se oculta el objeto\0para curar a Piros.\0\0",
    "Según el Foro, aquí se\0encuentra la Espada Kotetsu.\0\0",
    "Palabra en el correo del Club\0de Fans de Gardenia.\0\0",
    "Invitado a la zona por Gardenia.\0\0\0",
    "Según el Foro, aquí se\0encuentra el Límite Espiral.\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Segunda ronda.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Tercera ronda.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Cuarta ronda.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Quinta ronda.\0",
    "Palabra en un mensaje anónimo.\0Quizá consigas información sobre \0los jugadores en coma...\0",
    "Zona mencionada en el Foro;\0se vio la figura\0con forma de chica.\0",
    "Nueva zona protegida\0vista en el Foro.\0\0",
    "Zona para investigar, como te pidió\0Lios. Está avanzando la\0polución de datos.\0",
    "Zona escrita en el mensaje de Aura.\0¿Es aquí donde está ella?\0\0",
    "Zona escrita en el mensaje de Linda.\0Balmung se dirigía aquí\0mientras seguía la pista de Orca.\0",
    "Según 01, el Hombre Sabio\0sabe que el Epitafio del\0Crepúsculo está en esta zona.\0",
    "Aquí se oculta la Espada Centelleante.\0Cámbiala con el Hombre Sabio por\0información del Epitafio del Crepúsculo.\0",
    "Zona mencionada en el Foro;\0se vio a una misteriosa figura.\0\0",
    "Zona revelada por la IA\0errante Plaird. Estos deben ser los\0Suburbios de la Red...\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Sexta ronda.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Séptima ronda.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Octava ronda.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Novena ronda.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Décima ronda.\0",
    "Zona vista en un hilo del Foro.\0Se verá el show de Nuke Usagimaru.\0\0",
    "Zona donde Marlo dijo que\0#0 viniera solo.\0\0",
    "Según el hilo del Foro,\0la Convención de Intercambio\0será en el piso S1 de la mazmorra.\0",
    "Zona escrita en el mensaje de Piros.\0Aquí está el gato que le\0hizo sufrir.\0",
    "Invitado a la zona por Gardenia.\0\0\0",
    "Invitado a la zona por Sanjuro.\0Hay buenas espadas aquí.\0\0",
    "Según el Foro, la Vid\0de Nivel 10 está aquí...\0Pero parece un engaño...\0",
    "Invitado a la zona por Moonstone.\0\0\0",
    "Zona escrita en un e-mail de\0RIKA@BANDAI. ¡Resuelve el misterio\0de la Ciudad Aérea!\0",
    "Muñeco\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Según el Foro, una zona en la\0que Orca estaba investigando.\0\0",
    "Zona designada por Helba.\0Para poder verla debes ir solo.\0\0",
    "Según la investigación de Helba, la\0capacidad de esta zona se expande.\0Quizá una de las 8 Fases.\0",
    "Zona en la que Lios te\0pidió investigar.\0La polución de datos avanza.\0",
    "Debes conseguir el Núcleo del\0virus sin absorber datos para que\0Lios te ayude.\0",
    "Conocida como la Zona Maldita,\0según un mensaje del Foro.\0\0",
    "Zona mencionada en el Foro;\0donde existe una rara habitación.\0\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda once.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda doce.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda trece.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda catorce.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda quince.\0",
    "Invitado a la zona por Nuke Usagimaru.\0\0\0",
    "Palabra sacada del Foro.\0Parece que aquí está el Ojo\0Necrótico que busca Marlo.\0",
    "Zona escrita en el mensaje de entrega\0de Rachel. El cliente espera\0en la mazmorra.\0",
    "Zona revelada por Piros.\0Encontrarás un raro objeto si lanzas\0un hechizo en la mazmorra...\0",
    "Invitado a la zona por Gardenia.\0\0\0",
    "Invitado a la zona por Sanjuro.\0Aquí está la mazmorra del concurso\0de la Espada Maestra.\0",
    "Invitado a la zona por Moonstone.\0Aquí se oculta el Cuchillo Lunar.\0\0",
    "Palabra vista en el Foro.\0Ryoko Terajima espera tu\0ayuda.\0",
    "Zona escrita en un e-mail de\0MIN@BANDAI. ¡Resuelve el misterio\0de la criatura flotante!\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Zona en la que Lios te\0pidió investigar.\0\0",
    "Zona revelada por Spiritas, que vive\0en los Suburbios de la Red.\0Hay una sala misteriosa.\0",
    "Según el plan del Hombre Sabio,\0zona designada para derrotar a la\0Ola usando el programa de vacuna.\0",
    "Zona revelada por Jinn, que vive\0en los Suburbios de la Red.\0\0",
    "Zona revelada por Skonk, que vive\0en los Suburbios de la Red.\0\0",
    "Zona revelada por Culhwch, que vive\0en los Suburbios de la Red.\0\0",
    "Zona revelada por Dorin, que vive\0en los Suburbios de la Red.\0\0",
    "Según Helba, se ha dado un\0repentino oleaje de datos en la zona.\0\0",
    "Zona revelada por Tartarga, que vive\0en los Suburbios de la Red. La IA\0errante Harald viene hacia aquí.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda dieciséis.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda diecisiete.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda dieciocho.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda diecinueve.\0",
    "Zona en la que el Goblin Dorado\0quiere jugar al pilla pilla.\0Ronda veinte.\0",
    "Invitado a la zona por Moonstone.\0\0\0",
    "Invitado a esta zona por Marlo.\0\0\0",
    "Zona con petición de trabajo del\0Servicio de rescate de Rachel.\0\0",
    "Invitado por Piros para derrotar\0a un jugador malvado.\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Quizá haya un objeto oculto.\0\0\0",
    "Palabra vista en el Foro.\0Bear y Mimiru se reúnen aquí.\0\0",
    "Palabra vista en el Foro.\0Se ha visto una varita roja aquí.\0\0",
    "Palabra vista en el Foro.\0Un jugador llama a Subaru.\0¿Aparecerá?\0",
    "Invitado a la zona por Ryoko Terajima.\0Hay un objeto interesante.\0\0",
    "Invitado a la zona por Ryoko Terajima.\0y BlackRose. Tengo un mal\0presentimiento...\0",
    "Palabra vista en el correo de Aura.\0Una nueva vida va a nacer en\0esta zona.\0",
    "Mensaje del muñeco\0\0\0",
    "Mensaje del muñeco\0\0\0",
    "Mensaje del muñeco\0\0\0",
    "Mensaje del muñeco\0\0\0",
    "Mensaje del muñeco\0\0\0",
    "Mensaje del muñeco\0\0\0",
    "Mensaje del muñeco\0\0\0",
};

char* epitaphStr0X[1] = {
    "Es ilegible.\0\0\0",
};
