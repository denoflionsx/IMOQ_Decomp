#line 2 "include/italian/source/menumsg_text.inc"
// Menu labels, help and warnings; an embedded \0 splits lines

char* personalMenuHelp[10] = {
    "Scegli un'abilità che puoi usare.\0\0\0",
    "Scegli un oggetto che hai con te.\0\0\0",
    "Scegli un oggetto speciale che\0hai con te.\0\0",
    "Scarta un oggetto che hai con te.\0\0\0",
    "Controlla lo stato del\0personaggio.\0\0\0",
    "Cambia l'equipaggiamento.\0\0\0",
    "Crea un gruppo con gli amici di\0cui hai l'indirizzo utente.\0\0",
    "Torna alla città dal territorio.\0\0\0",
    "Esci e torna alla schermata di\0accesso a The World.\0\0",
    "Informazioni sull'area attuale.\0\0\0",
};

char* optionMenuHelp[8] = {
    "Cambia la configurazione del\0controller.\0\0\0",
    "Attiva o disattiva la funzione\0di vibrazione del controller.\0\0\0",
    "Regola la posizione dello schermo.\0\0\0",
    "Cambia le impostazioni dell'audio.\0\0\0",
    "Attiva o disattiva la sequenza\0della Fuga di dati.\0\0\0",
    "Cambia la lingua delle voci.\0\0\0",
    "Attiva o disattiva i dialoghi\0dei filmati.\0\0",
    "Esci dal gioco e torna alla\0schermata dei titoli.\0\0",
};

char* resetMenuInfo[2] = {
    "#YEsci#W e torna alla #Yschermata\0#Ydei titoli#W.\0\0\0",
    "#YI dati non salvati andranno persi.#W\0Vuoi procedere?\0\0",
};

char* vibrationMenuInfo[2] = {
    "La vibrazione è #YATTIVATA#W.\0\0\0",
    "La vibrazione è #YDISATTIVATA#W.\0\0\0",
};

char* datadrainDemoMenuInfo[2] = {
    "La sequenza della Fuga di dati\0viene visualizzata.\0\0\0",
    "La sequenza della Fuga di dati\0non viene visualizzata.\0\0",
};

// Second line of the controller help, shown under ctrlMenuHelp
char* ctrlMenuCameraHelp[4] = {
    "",
    "Rotazione della visuale contraria alla A-1.",
    "",
    "Rotazione della visuale contraria alla B-1.",
};

char* ctrlMenuHelp[4] = {
    "Configurazione attuale: #YA-1#W.",
    "Configurazione attuale: #YA-2#W.",
    "Configurazione attuale: #YB-1#W.",
    "Configurazione attuale: #YB-2#W.",
};

char* voiceMenuInfo[2] = {
    "Le voci sono in #Yinglese#W.\0\0\0",
    "Le voci sono in #Ygiapponese#W.\0\0\0",
};

char* strwinMenuInfo[2] = {
    "I dialoghi sono #Yattivati#W.\0\0\0",
    "I dialoghi sono #Ydisattivati#W.\0\0\0",
};

char* ctrlMenuStr = "A-1             A-2             B-1             B-2             ";

char* soundMenuStr = "Volume globale  Volume musica   Volume effetti  Formato         Mono            Stereo          ";

char* ctrlMenuStrBtn = "Menu personale  Menu di chat    Azione/esegui   Annulla         Opzioni         Modalità mappa       ";

char* ctrlMenuStrCam = "Zoom avanti     Zoom ind.       Ruota           Cambia visuale  Ripristina      ";

char* ctrlMenuStrMov = "Muovi giocatore Selezione menu     ";

char* dialogDefault = "OK              Annulla         ";

char* dialogOnOff = "Sì              No              ";

char* dialogVoice = "Inglese         Giapponese      ";

char* chatMenuStr = "Abilità!\0Pronto soccorso!\0Indebolire!\0Rafforzare!\0Niente abilità!\0Attacco!\0Magia!\0Ocarina spirit.!\0Attacco ravvicinato\0Attacco concentrato\0Seguire il capo\0Rigenerazione\0Scegli il bersaglio\0Scegli abilità\0Adunata\0Attesa\0Adunata!\0Disperdiamoci!\0Equipaggiam.\0";

char* chatMenuTag = "Uso di abilità  \0Strategia       \0Membri          \0";

char* chatMenuHelp[19] = {
    "Usa in questa battaglia le abilità\0di attacco fisico e magico\0(se mancano, usa gli oggetti).\0",
    "Usa le abilità di rigenerazione.\0(se mancano, usa gli oggetti).\0\0",
    "Usa le abilità capaci di\0indebolire i nemici\0(se mancano, usa gli oggetti).\0\0",
    "Usa le abilità capaci di\0rafforzare gli alleati\0(se mancano, usa gli oggetti).\0",
    "Inibisce l'uso delle abilità e\0degli oggetti.",
    "Usa in questa battaglia le abilità\0di attacco fisico.\0\0",
    "Usa in questa battaglia le abilità\0di attacco magico\0(se mancano, usa gli oggetti).\0",
    "Usa l'Ocarina spirit.\0\0\0",
    "Attacca il nemico più vicino\0senza usare né abilità né oggetti.\0\0",
    "Tutti attaccano lo stesso nemico\0senza usare né abilità né oggetti.\0\0",
    "Tutti si riuniscono in formazione\0e attaccano i nemici vicini senza\0usare né abilità né oggetti.\0",
    "Resti fermo e ti rigeneri.\0\0\0",
    "Sceglie il bersaglio da attaccare.\0\0",
    "Sceglie l'abilità da usare.\0\0\0",
    "Fa radunare tutti.\0\0\0",
    "Ogni alleato agisce per conto suo.\0\0\0",
    "Sceglie il membro da controllare.\0\0\0",
    "Cambia l'equipaggiamento del\0membro selezionato.\0\0",
    "Usa le abilità di rigenerazione\0(se mancano, usa gli oggetti).\0\0",
};

char* chatMenuWarn[3] = {
    "Non puoi usare alcuna abilità.\0\0\0",
    "Non puoi cambiare equipaggiamento\0mentre usi le abilità.\0\0",
    "Non puoi cambiare equipaggiamento.\0\0\0",
};

char* chatActionStr[1] = {
    ", \0attacca \0su di te!\0 su \0usa \0Per tutti: \0\0vieni qui!\0aspetta!\0Pronto soccorso!\0!\0",
};

char* skillMenuTag = "Attacco         \0Magia           \0Rigenerazione   \0Rafforzamento   \0Indebolimento   \0Fuga di dati    \0";

char* skillMenuHelp[4] = {
    "Non puoi usare abilità in città.\0\0\0",
    "PS insufficienti.\0\0\0",
    "L'ho promesso.\0Per me è impossibile da usare.\0\0",
    "Impossibile usare la Fuga di dati.\0\0\0",
};

char* itemMenuTag = "Oggetti         \0Pergamene       \0Libri           \0Tesori          \0Equipaggiamento \0Oggetti speciali\0";

char* impItemMenuTag = "Oggetto evento  \0Cibo per Grunty \0Nucleo di virus \0Libro dei 1000  \0";

char* itemMenuHelp[10] = {
    "Non puoi usare questo oggetto.\0\0\0",
    "Non puoi usare questo oggetto\0in città.\0\0\0",
    "Puoi usare questo oggetto solo\0nei territori.\0\0",
    "Puoi usare questo oggetto solo\0nei dungeon.\0\0",
    "Qui non puoi usare questo oggetto.\0\0\0",
    "Non si può usare in battaglia.\0\0\0",
    "Quanti oggetti vuoi scartare?\0\0\0",
    "Scarta  \0\0\0",
    "Puoi usare questo oggetto solo\0in città.\0\0",
    "Torna al territorio.\0\0\0",
};

char* targetMenuInfo = "Scegli il bersaglio che desideri.\0\0";

char* targetMenuWarn = "Non hai bersagli alla tua portata.\0\0\0";

char* targetMenuDrainWarn = "Non puoi usare la Fuga di dati!\0#YVIOLA LE DIFESE#W del nemico!\0\0";

char* dataDrainWarn = "L'#Yinfezione virale#W si diffonde!\0#YFuga di dati fuori controllo!#W\0Tutti hanno #Yrecuperato PF e PS#W!\0#YAttacco fisico#W indebolito!\0#YDifesa fisica#W indebolita!\0#YMira fisica#W peggiorata!\0#YAttacco magico#W indebolito!\0#YDifesa magica#W indebolita!\0#YMira magica#W peggiorata!\0#YDuk Lei#W lanciato!\0#YSuvi Lei#W lanciato!\0#YDek Do#W lanciato!\0#YMiu Lei#W lanciato!\0#YRanki Lei#W lanciato!\0#YMumyn Lei#W lanciato!\0#YMaj Lei#W lanciato!\0#YDuk Lei#W lanciato a tutti!\0#YSuvi Lei#W lanciato a tutti!\0#YDek Do#W lanciato a tutti!\0#YMiu Lei#W lanciato a tutti!\0#YRanki Lei#W lanciato a tutti!\0#YMumyn Lei#W lanciato a tutti!\0#YMaj Lei#W lanciato a tutti!\0#YPF assorbiti#W da tutti!\0#YPS assorbiti#W da tutti!\0#Y200 PE#W perduti!\0#Y400 PE#W perduti!\0#Y600 PE#W perduti!\0#Y800 PE#W perduti!\0#Y1000 PE#W perduti!\0Tutti hanno #Y1 PF e 1 PS#W!\0 scompare!\0#RERRORE DI SISTEMA#W\0Ma non succede nulla.\0";

char* dataDrainEvolutionStr[11][4] = {
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Il braccialetto genera\0il #GLibro Ryu I#W.\0\0", "Il #GLibro Ryu I#W entra\0nell'elenco #YOggetti speciali#W.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Il braccialetto genera\0il #GLibro Ryu II#W.\0\0", "Il #GLibro Ryu II#W entra\0nell'elenco #YOggetti speciali#W.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Il braccialetto genera\0il #GLibro Ryu III#W.\0\0", "Il #GLibro Ryu III#W entra\0nell'elenco #YOggetti speciali#W.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Il braccialetto genera\0il #GLibro Ryu IV#W.\0\0", "Il #GLibro Ryu IV#W entra\0nell'elenco #YOggetti speciali#W.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Il braccialetto genera\0il #GLibro Ryu V#W.\0\0", "Il #GLibro Ryu V#W entra\0nell'elenco #YOggetti speciali#W.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Il braccialetto genera\0il #GLibro Ryu VI#W.\0\0", "Il #GLibro Ryu VI#W entra\0nell'elenco #YOggetti speciali#W.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Il braccialetto genera\0il #GLibro Ryu VII#W.\0\0", "Il #GLibro Ryu VII#W entra\0nell'elenco #YOggetti speciali#W.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Il braccialetto genera\0il #GLibro Ryu VIII#W.\0\0", "Il #GLibro Ryu VIII#W entra\0nell'elenco #YOggetti speciali#W.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Braccialetto potenziato dal\0Libro dei 1000!\0\0\0", "Ora puoi usare la #YFuga dati\0#Ymultipla#W.\0\0\0", "Per usarla, selezionala sotto\0#YFuga di dati#W nel menu Abilità.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Nuovo miglioramento consentito\0dal Libro dei 1000!\0\0\0", "Ora puoi usare la #YFuga di\0#Ydati 2128#W.\0\0\0", "Per usarla, selezionala sotto\0#YFuga di dati#W nel menu Abilità.\0\0" },
    { "!!!!!\0Il braccialetto brilla!...\0\0", "Miglioramento finale consentito\0dal Libro dei 1000!\0\0\0", "Ora puoi usare la #YFuga di\0#Ydati extra#W.\0\0\0", "Per usarla, selezionala sotto\0#YFuga di dati#W nel menu Abilità.\0\0" },
};

char* statusBeffStr[5] = {
    "Effetto aggiunto in battaglia\0Possibilità di assorbire i PF\0del nemico.\0Assorbi vita\0",
    "Effetto aggiunto in battaglia\0Possibilità di assorbire i PS\0del nemico.\0Assorbi abilità\0",
    "Effetto aggiunto in battaglia\0Possibilità di infliggere\0danni doppi.\0Colpo critico\0",
    "Effetto aggiunto in battaglia\0Possibilità di ridurre il nemico\0in fin di vita.\0Morte\0",
    "Effetto aggiunto in battaglia\0Possibilità di non subire danni\0dagli attacchi nemici.\0Nessun danno\0",
};

char* statusMenuStr[6] = {
    "Livello         PE              Soldi           Classe          ",
    "Fisico:         Magia:          Attacco         Difesa          Mira            Schivata        Altre:         ",
    "Abilità:        ",
    "FX aggiunti:    ",
    "Equipaggiamento:",
    "Oggetti         ",
};

char* statusClassStr = "Due lame\0Spadista\0Grande lama\0Grande ascia\0Arma lunga\0Spirituale\0";

char* statusMenuHelp[5][15] = {
    { "Arma equipaggiata\0Tasto %6: visualizza lo stato.\0", "Difesa per la testa equipaggiata\0Tasto %6: visualizza lo stato.\0", "Difesa per il torso equipaggiata\0Tasto %6: visualizza lo stato.\0", "Difesa per le mani equipaggiata\0Tasto %6: visualizza lo stato.\0", "Difesa per le gambe equipaggiata\0Tasto %6: visualizza lo stato.\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Potenza di attacco fisico.\0\0", "Difesa contro gli attacchi\0fisici nemici.\0", "Precisione di attacco fisico.\0\0", "Capacità di sfuggire agli\0attacchi fisici nemici.\0\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Potenza magica.\0\0", "Difesa contro gli attacchi\0magici nemici.\0", "Precisione di uso della magia.\0\0", "Capacità di sfuggire agli\0attacchi magici nemici.\0\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Influenza l'attacco e la difesa\0usando l'elemento Terra.\0", "Influenza l'attacco e la difesa\0usando l'elemento Acqua.\0", "Influenza l'attacco e la difesa\0usando l'elemento Fuoco.\0", "Influenza l'attacco e la difesa\0usando l'elemento Legno.\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Influenza l'attacco e la difesa\0usando l'elemento Tuono.\0", "Influenza l'attacco e la difesa\0usando l'elemento Buio.\0", "Previene maledizioni, sonno,\0confusione e cali della magia.\0", "Previene lentezza, paralisi,\0veleno, cali fisici ed elementali.\0" },
    { "Tasto %6: visualizza lo stato.\0\0", "Tasto \x81\x7E: cambia equipaggiamento.\0Tasto %6: visualizza lo stato.\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Potenza di attacco fisico.\0\0", "Difesa contro gli attacchi\0fisici nemici.\0", "Precisione di attacco fisico.\0\0", "Capacità di sfuggire agli\0attacchi fisici nemici.\0\0" },
};

char* equipChangeStr[5] = {
    "Arma equipaggiata:              Arma disponibile:               ",
    "Difesa testa equip.:            Difesa testa disponibile:       ",
    "Difesa torso equip.:            Difesa torso disponibile:       ",
    "Difesa mani equip.:             Difesa mani disponibile:        ",
    "Difesa gambe equip.:            Difesa gambe disponibile:       ",
};

// Unused
char* equipMenuHelp[5];

char* equipMenuWarn[2] = {
    "Non può contenere più di 40\0oggetti diversi.\0Non puoi cambiare equipaggiamento.\0",
    "Non può contenere più di 99\0oggetti di questo tipo.\0Non puoi cambiare equipaggiamento.\0",
};

char* partyMenuHelp[3] = {
    "Aggiunge al tuo gruppo degli amici\0di cui hai l'indirizzo utente.\0\0",
    "Rimuove dei membri dal gruppo.\0\0\0",
    "Scioglie il gruppo e congeda\0tutti i membri.\0\0",
};

char* partyMenuWarn[5] = {
    "Puoi formare un gruppo solo\0in città.\0\0",
    "Non puoi usare questo comando\0se non hai un gruppo.\0\0",
    "Massimo 3 membri nel gruppo.\0Rimuovi il membro attuale con le\0opzioni \"Rimuovi\" o \"Sciogli gruppo\".\0",
    "Non ci sono membri che possano\0entrare nel tuo gruppo.\0\0",
    "Il tuo messaggio rapido non ha\0ricevuto alcuna risposta.\0Il giocatore non è in The World.\0",
};

char* partyInMenuInfo[2] = {
    "Aggiunge \0 al tuo gruppo.\0\0",
    "Convocazione in corso.\0Attendi...\0\0",
};

char* partyOutMenuInfo[2] = {
    "Rimuove \0 dal tuo gruppo.\0\0",
    "Scioglimento del gruppo.\0\0",
};

char* gateoutMenuInfo = "Ti riporta in città.\0\0\0";

char* logoutMenuInfo = "Abbandona il gioco e ti riporta\0alla schermata di accesso.\0\0\0";

char* inBattleMenuWarn = "Non si può usare in battaglia.\0\0\0";

char* getItemMenuStr = "Ora hai: \0Hai già 99 esemplari di \0Massimo 40 oggetti diversi.\0Fai cambio con un oggetto attuale?\0Hai ceduto: \0Hai scartato: \0 (indirizzo utente)! \0#W entra nell'Elenco parole.\0Entra negli #YOggetti speciali#W.\0e ora hai: \0Cedi: \0Scarta:  \0#W per: \0";

char* getTrapMenuStr = "La trappola scatta!\0Danni critici per #Yesplosione#W!\0Nube di #Ygas velenoso#W!\0Nube di #Ygas maledetto#W!\0Ma non succede nulla.\0";

char* getSkillMenuStr = "Effetti ricevuti: #Y";

char* timeIdolMenuHelp[4] = {
    "#YFuori classifica#W\0\0\0",
    "#YClassificato al#W\0\0\0",
    "Record rinnovato: \0 #W.\0Ricevuta la valutazione di \0",
    "Tempo attuale: #R\0\0\0",
};

char* timeIdolMenuStr = "#YPrimo posto\0#YSecondo posto\0#YTerzo posto\0#YQuarto posto\0#YQuinto posto\0#YMaestro supremo#W.\0#YIper falco#W.\0#YFalco sonico#W.\0#YLupo astuto#W.\0#YTigre furiosa#W.\0";

char* timeIdolRankDefStr[10] = {
    "Balmung",
    "00:02:12",
    "Orca",
    "00:02:26",
    "Sieg",
    "00:02:54",
    "Highlander",
    "00:03:38",
    "NOG",
    "00:04:45",
};

char* fountainMenuHelp[29] = {
    "Questa sorgente è insolita.\0Forse ci dovrei immergere\0un'arma o una difesa.\0",
    "Non hai nulla da immergere.\0\0\0",
    "Immergi: #G\0\0\0",
    " #Wimmerso/a.\0\0\0",
    "Hai perso un'ascia d'oro?\0O era un'ascia d'argento?\0\0",
    "Un'ascia d'oro, hai detto?\0\0\0",
    "Un'ascia d'argento, hai detto?\0\0\0",
    "Cosa? Nessuna delle due?\0\0\0",
    "Mmm...\0\0\0",
    "Allora... è forse questa?\0\0\0",
    "Detto fra noi...\0\0\0",
    "Con un'arma di questo livello,\0non posso fare nulla.\0\0",
    "Visita un livello molto più\0difficile e chiedi al Nonno.\0\0",
    "Per consolarti, prendi...\0\0\0",
    "Alla prossima.\0Arrivederci...\0\0",
    "Hai scartato un'ascia d'oro?\0O era un'ascia d'argento?\0\0",
    "Un'ascia d'oro, hai detto?\0\0\0",
    "Un'ascia d'argento, hai detto?\0\0\0",
    "Cosa? Nessuna delle due?\0\0\0",
    "Mmm...\0\0\0",
    "Allora... è forse questa?\0\0\0",
    "Detto fra noi...\0\0\0",
    "Con un'arma di questo livello,\0non posso fare nulla.\0\0",
    "Dovrai raggiungere una sorgente\0di un server più difficile.\0\0",
    "Per consolarti, prendi...\0\0\0",
    "Ci vediamo, alligatore...\0\0\0",
    "Ottimo! Questo oggetto è molto\0migliore di prima.\0",
    "Sembra che abbia subito\0un miglioramento.\0\0",
    "Mmm... ma questo oggetto si\0è indebolito?\0\0",
};

char* fountainMenuStr = "Nessuna         Ascia d'oro     Ascia d'argento ";

char* fountainNameStr = "Monsieur lv. 1\0Monsieur lv. 2\0Monsieur lv. 3\0Monsieur lv. 4\0Monsieur lv. 5\0Nonno lv. 1\0Nonno lv. 2\0Nonno lv. 3\0Nonno lv. 4\0Nonno lv. 5\0";

char* breederMenuStr = "I Grunty        \0Il cibo         \0La riproduzione \0Corsa bandiera  \0Classifiche     \0";

char* breedingMenuStr = "Taglia          Odore           Ribelle         Brutalità       Intelligenza    Purezza         ";

char* breedingMenuHelp[2] = {
    "Non c'è cibo.\0\0",
    "Dai:  esemplari di \0\0",
};

char* tradeMenuStr = "%9%A%9%A%9%A%9%A        Approva         ";

char* tradeMenuHelp[7] = {
    "Scegli un oggetto dall'elenco che\0il mercante ti presenta.\0\0",
    "Scegli con cosa vuoi scambiare.\0Puoi concludere lo scambio se\0appare la parola \"Approva\".\0",
    "Vuoi accettare questo scambio?\0\0\0",
    "Non ci sono oggetti da scambiare.\0\0\0",
    "Questo scambio è impossibile,\0perché supereresti il limite di\0" "40 tipi di oggetti.\0\0",
    "Questo scambio è impossibile,\0perché supereresti il limite di\099 oggetti dello stesso tipo.\0",
    "Mi spiace, non ho più nulla.\0" "40 tipi di oggetti.\0\0\0",
};

char* presentMenuHelp[6] = {
    "Scegli quanti oggetti vuoi dare.\0\0\0",
    "Dai: \0 esemplari di \0\0\0",
    "Non hai oggetti da dare.\0\0",
    " ha ricevuto \0\0\0",
    " ha equipaggiato \0\0\0",
    " ha usato \0\0",
};

char* shopStr = "Soldi           In possesso     Negozio         Ritira          In deposito     Dai             Scarta          ";

char* sellMenuHelp[2] = {
    "Quanti oggetti vuoi vendere?\0\0\0",
    "Vendita: \0 #Wper \0MO.\0",
};

char* buyMenuHelp[5] = {
    "Quanti oggetti vuoi comprare?\0\0\0",
    "Acquisto: \0 #Wper \0MO.\0",
    "Soldi insufficienti.\0\0\0",
    "Non puoi concludere l'acquisto,\0perché supereresti il limite di\0" "40 tipi di oggetti.\0",
    "Non puoi concludere l'acquisto,\0perché supereresti il limite di\099 oggetti dello stesso tipo.\0",
};

char* itemDepositMenuHelp[4] = {
    "Quanti oggetti vuoi depositare?\0\0\0",
    "In deposito: \0 esamplari di \0\0\0",
    "Puoi depositare solo fino a\099 diversi tipi di oggetti.\0\0",
    "Hai già depositato 99 oggetti\0di questo tipo.\0\0",
};

char* itemDrawMenuHelp[4] = {
    "Quanti oggetti vuoi ritirare?\0\0\0",
    "Ritiro: \0 esamplari \0\0\0",
    "Non puoi effettuare il ritiro,\0perché supereresti il limite di\0" "40 tipi di oggetti.\0",
    "Non puoi effettuare il ritiro,\0perché supereresti il limite di\099 oggetti dello stesso tipo.\0",
};

char* recordMenuStr = "CARD 1          CARD 2          Non usato       Dati            Ingresso MEMORY ";

char* clearFlagStr[4] = {
    "Ora hai il marcatore dei dati di\0.hack//INFECTION.\0Vuoi salvare?\0",
    "Ora hai il marcatore dei dati di\0.hack//MUTATION.\0Vuoi salvare?\0",
    "Ora hai il marcatore dei dati di\0.hack//OUTBREAK.\0Vuoi salvare?\0",
    "Ora hai il marcatore dei dati di\0.hack//QUARANTINE.\0Vuoi salvare?\0",
};

char* gateMenuHelp[5] = {
    "Genera combinazioni casuali per\0creare parole chiave.\0\0\0",
    "Inserisci manualmente la parola\0chiave.\0\0\0",
    "Elenco di parole ricavate dagli\0eventi.\0\0\0",
    "Elenco storico delle parole chiave\0generate a caso o inserite a mano.\0\0",
    "Passa a un'altra città (server).\0\0\0",
};

char* gtNewInfo[3] = {
    "Scegli la parola per la Parte A.\0\0",
    "Scegli la parola per la Parte B.\0\0",
    "Scegli la parola per la Parte C.\0\0",
};

char* gtHackInfo = "#RPROTETTA#W\0Non puoi entrare in questa zona.\0\0";

char* gtMenuInfo = " Raggiungi";

char* gtNewStr0 = "Vai             \0Annulla         \0Liv. battaglie: \0Elemento:       \0Terra           \0Acqua           \0Fuoco           \0Legno           \0Tuono           \0Buio            \0";

char* gtNewStr1[12] = {
    "Tipo di terr.",
    "Dungeon",
    "Tempo",
    "Liv. del suolo",
    "Strutture",
    "Liv. dell'area",
    "Mostri",
    "Oggetti",
    "Portali magici",
    "Parte A",
    "Parte B",
    "Parte C",
};

char* gtTownMenuStr = " Server \x83\xA2\0 Server \x83\xA6\0 Server \x83\xA9\0 Server \x83\xB0\0 Server \x83\xB6\0";

char* gtTownMenuHelp[5] = {
    "Ti porta alla città base del\0server \x83\xA2, la capitale sull'acqua\0di Mac Anu.\0\0",
    "Ti porta alla città base del\0server \x83\xA6, la città sulle alture\0di Dun Loireag.\0\0",
    "Ti porta alla città base del\0server \x83\xA9, la città culturale\0di Carmina Gadelica.\0\0",
    "Ti porta alla città base del\0server \x83\xB0, la città aerea\0di Fort Ouph.\0\0",
    "Ti porta alla città base del\0server \x83\xB6, la città di rovine\0di Lia Fail.\0\0",
};

char* serverStr = "\x83\xA2\0\x83\xA6\0\x83\xA9\0\x83\xB0\0\x83\xB6\0";

char* gtHackStr = "Ruota           Metti/Togli     Esegui          Annulla         ";

char* gtTownMenuWarn = "Non ci sono server registrati.\0\0";

char* gtListMenuWarn = "Non ci sono codici registrati.\0\0";

// Unused
char* addAreaCodeStr;

char* deadInfo = "Non si può usare da morti.\0\0";

char* showMapInfo = "Le fate esplorano la mappa.\0\0";

char* statusUpStr = "aumenta di \0diminuisce di \0L'attacco fisico \0La difesa fisica \0La mira fisica \0La schivata fisica \0L'attacco magico \0La difesa magica \0La mira magica \0La schivata magica \0L'elemento Terra \0L'elemento Acqua \0L'elemento Fuoco \0L'elemento Legno \0L'elemento Tuono \0L'elemento Buio \0Il totale di PF \0Il totale di PS \0";

char* trapDischargeStr = "Trappola disattivata.\0\0";

char* puccigusoCallWarnStr = "In questo server non ci sono\0Grunty che puoi chiamare.\0\0";

char* puccigusoCallHelpStr = "Seleziona il Grunty che vuoi\0chiamare.\0\0";

char* installWarnStr = "#RERRORE DI INSTALLAZIONE#W\0La sovrascrittura dei dati dei\0personaggi è proibita.\0";

char* tpcTalkStr = "Scambiamo: \0 #Wcon: \0\0";

char* helpStr[4] = {
    ": Parla",
    ": Attacca",
    ": Controlla",
    ": Distruggi",
};

char* cheatHpStr = "01*#4>67%:";

char* newMailStr = "Hai nuova posta. ";

char* kyviaStatusStr = "Toll. fisica\0Toll. magica\0Toll. Terra\0Toll. Acqua\0Toll. Fuoco\0Toll. Legno\0Toll. Tuono\0Toll. Buio\0Difesa suprema\0";

char* pgRaceMenuHelp[8] = {
    "Partecipare costa 100 MO.\0Vuoi procedere?\0\0",
    "Ti aspetto per la sfida di\0ritorno.\0\0",
    "Purtroppo, non hai denaro a\0sufficienza per partecipare.\0Aspetterò la tua prossima sfida.\0",
    "Scegli il Grunty\0\0",
    "Vuoi iniziare con questo Grunty?\0\0\0",
    "Gara in pausa",
    "Vuoi uscire?",
    "Il tuo tempo è\0:\0:\0",
};

char* dialogPgRace = "ContinuaEsci";

char* pgRaceStatusStr[4] = {
    "Classifiche     1° posto        2° posto        3° posto        ",
    ":",
    "Velocità         Accelerazione   Curva          ",
    "%8 %5 %6 %9%A        ",
};

char* itemCompleteMenuStr = "Armi            Difese          Oggetti         Oggetti speciali";

char* itemCompleteMenuHelp[4] = {
    "Non possiedi alcun oggetto\0da registrare.\0\0",
    " items were registered to the\0list from your possession.\0\0",
    " items were registered to the\0list from Elf's Haven.\0\0",
    "Number of items registered:\0#Y more items need to be registered\0to complete the list.\0",
};

char* itemCompleteMenuTag[4] = {
    "Due lame        \0Spadista        \0Grande lama     \0Grande ascia    \0Arma lunga      \0Spirituale      ",
    "Testa           \0Torso           \0Mani            \0Gambe           \0                \0                ",
    "Oggetti         \0Pergamene       \0Tesori          \0                \0                \0                ",
    "Cibo per Grunty \0Nucleo di virus \0                \0                \0                \0                ",
};

char* gateWordListMsg[133] = {
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Dummy\0\0\0",
    "Usa questa parola chiave per\0raggiungere il Ghetto di rete.\0\0\0",
    "Area svelata da Orca.\0Per principianti.\0\0",
    "Area svelata da BlackRose.\0Molto sospetta...\0\0",
    "Area segnalata per posta da\0ROY@BANDAI. Scoprire il mistero\0della flotta aerea!\0",
    "Area citata nel Forum. Vi è stata\0avvistata la misteriosa figura\0femminile.\0",
    "Area citata nella posta di Mia.\0Ti ha chiesto di venire da solo.\0\0",
    "Secondo un messaggio nel Forum,\0questa è un' \"Area protetta\".\0\0",
    "Area citata nel Forum. Vi è stata\0avvistata la misteriosa figura\0femminile.\0",
    "Area in cui ti ha invitato Elk.\0\0\0",
    "Area svelata da Mistral.\0Pare che sia pericolosa.\0\0",
    "Area scoperta dopo le ricerche\0di BlackRose.\0\0",
    "Area svelata da Bob.\0\0\0",
    "Area svelata da Linda.\0\0\0",
    "Area dove incontrare l'amico di\0Alf, scomparso e contattato da\0BlackRose.\0",
    "Area dove è sparita l'amica di\0Meg. Messaggio cancellata dal\0Forum e inviato a te da Helba.\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Primo round\0",
    "Area per principianti citata\0nel Forum.\0\0",
    "Area dove devi assistere come\0testimone al combattimento di\0Piros contro il mostro.\0",
    "Area dove è nascosto l'oggetto\0necessario a curare Piros.\0\0",
    "Secondo il Forum, qui si trova\0la spada Kotetsu.\0\0",
    "Parola chiave trovata in un\0messaggio del Club delle fan\0di Gardenia.\0\0",
    "Area dove ti ha invitato Gardenia.\0\0\0",
    "Secondo il Forum, qui si trova\0Spirale tagliente.\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Secondo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Terzo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Quarto round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Quinto round\0",
    "Parola chiave in un messaggio\0anonimo. Forse si può scoprire\0qualcosa sui giocatori in coma.\0",
    "Area citata nel Forum. Vi è stata\0avvistata la misteriosa figura\0femminile.\0",
    "Nuova area protetta citata\0nel Forum.\0\0",
    "Area da controllare su richiesta\0di Lios. L'inquinamento dei dati\0sta aumentando.\0",
    "Area citata nel messaggio di Aura.\0È qui che si trova lei?\0\0",
    "Area citata in un messaggio di\0Linda. Balmung si era diretto qui\0seguendo le tracce di Orca.\0",
    "Secondo 01 qui si trova il Saggio,\0che possiede informazioni\0sull'Epitaffio del Tramonto.\0",
    "La spada scintillante è nascosta\0qui. Il Saggio ti darà in cambio\0notizie sull'Epitaffio.\0",
    "Area citata nel Forum. Vi è stata\0avvistata una figura misteriosa.\0\0",
    "Area svelata dall'IA errante\0Plaird.\0Forse ospita il Ghetto di rete.\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Sesto round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Settimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Ottavo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Nono round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Decimo round\0",
    "Area citata nel filone del Forum.\0Ci sarà lo spettacolo di Nuke\0Usagimaru.\0\0",
    "Area dove Marlo ha chiesto a\0#0 di venire senza\0portare nessuno.\0\0",
    "Secondo il filone nel Forum, al\0piano S1 del dungeon si tiene il\0Convegno Commerciale.\0",
    "Area citata nel messaggio di\0Piros. Qui si trova la gatta che\0gli ha dato fastidio.\0",
    "Area dove ti ha invitato Gardenia.\0\0\0",
    "Area dove ti ha invitato Sanjuro.\0Qui si trovano buone spade.\0\0",
    "Secondo il Forum, qui si trova\0la Vite livello 10.\0Però sembra una bufala...\0",
    "Area in cui ti ha invitato\0Moonstone.\0\0\0",
    "Area segnalata per posta da\0RIKA@BANDAI. Scoprire il mistero\0della città aerea!\0",
    "Dummy\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Secondo il Forum, Orca stava\0svolgendo delle ricerche in\0quest'area.\0\0",
    "Area citata da Helba. Ti ha\0chiesto di venire da solo.\0\0",
    "Secondo Helba, la capienza di\0questa zona è in aumento. Forse\0è una delle 8 Fasi.\0",
    "Area da controllare su richiesta\0di Lios. L'inquinamento dei dati\0sta aumentando.\0",
    "Devi procurarti il nucleo di virus\0senza usare la Fuga di dati per\0ricevere aiuto da Lios.\0",
    "Citata come Area maledetta in un\0messaggio nel Forum.\0\0",
    "Area citata nel Forum. Vi è stata\0notata una stanza misteriosa.\0\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Undicesimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Dodicesimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Tredicesimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Quattordicesimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Quindicesimo round\0",
    "Area in cui ti ha invitato\0Nuke Usagimaru.\0\0\0",
    "Parola chiave trovata nel Forum.\0Forse qui si trova l'Occhio\0necrotico che Marlo cerca.\0",
    "Area nel messaggio di consegna\0oggetti di Rachel. Il cliente\0attende nel dungeon.\0",
    "Area svelata da Piros.\0Lanciando una magia nel dungeon\0si trova un oggetto raro...\0",
    "Area dove ti ha invitato Gardenia.\0\0\0",
    "Area dove ti ha invitato Sanjuro.\0Qui si trova il dungeon del\0concorso della Spada Maestra.\0",
    "Area in cui ti ha invitato\0Moonstone. Qui si trova il\0coltello della luna.\0\0",
    "Parola chiave trovata nel Forum.\0Qui Terajima Ryoko è in attesa di\0ricevere aiuto.\0",
    "Area segnalata per posta da\0MIN@BANDAI. Scopri il mistero\0della creatura fluttuante!\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Area da controllare su richiesta\0di Lios.\0\0",
    "Area svelata da Spiritas,\0abitante del Ghetto di rete.\0C'è una stanza misteriosa.\0",
    "Secondo il piano del Saggio è\0un'area pensata per sconfiggere\0l'Ondata col programma vaccino.\0",
    "Area svelata da Jinn,\0abitante del Ghetto di rete.\0\0",
    "Area svelata da Sconk,\0abitante del Ghetto di rete.\0\0",
    "Area svelata da Culhwch,\0abitante del Ghetto di rete.\0\0",
    "Area svelata da Dorin,\0abitante del Ghetto di rete.\0\0",
    "Secondo Helba, in quest'area è\0stata segnalato un rigurgito di\0dati.\0\0",
    "Area svelata da Tartarga,\0abitante del Ghetto di rete. L'IA\0errante Harald è diretta qui.\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Sedicesimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Diciassettesimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Diciottesimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Diciannovesimo round\0",
    "Area in cui il Folletto d'oro\0ti ha sfidato.\0Ventesimo round\0",
    "Area in cui ti ha invitato\0Moonstone.\0\0\0",
    "Area in cui ti ha invitato Marlo.\0\0\0",
    "Area con richiesta di lavoro dal\0Servizio Salvataggi Rachel.\0\0",
    "Area in cui ti ha invitato Piros\0per sconfiggere un giocatore\0malvagio.\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Forse c'è un oggetto nascosto.\0\0\0",
    "Parola chiave apparsa nel Forum.\0Qui si incontrano Bear e Mimiru.\0\0",
    "Parola chiave apparsa nel Forum.\0Qui è stata vista una bacchetta\0rossa.\0\0",
    "Parola chiave apparsa nel Forum.\0Un giocatore sta chiamando Subaru.\0Apparirà?\0",
    "Area in cui ti ha invitato\0Terajima Ryoko. C'è un oggetto\0interessante.\0\0",
    "Area in cui ti hanno invitato\0Terajima Ryoko e BlackRose.\0Ho un cattivo presentimento...\0",
    "Parola chiave apparsa nella posta\0di Aura. In quest'area sta per\0nascere una nuova vita.\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
};

char* epitaphStr0X[1] = {
    "È illeggibile.\0\0\0",
};
