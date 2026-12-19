#line 2 "include/italian/source/msgtbl_text.inc"
// Field, item and character messages (mode, speaker, three lines)

ccEvMsgData weaponMsg_01[3] = {
    { 0x100, 0, "Benvenuto al negozio d'armi." },
    { 0x1, 0, "Puoi usare le abilità speciali\0equipaggiando armi e difese." },
    { 0, 0, "Quando compri qualcosa, fai\0attenzione alle abilità e ai\0parametri." },
};

ccEvMsgData* weaponMsg[sMerchantServerCount] = {
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
};

ccEvMsgData fairyMsg_01[4] = {
    { 0x100, 0, "Benvenuto. Qui puoi depositare\0gli oggetti che non usi." },
    { 0x1, 0, "Puoi lasciare qui fino a 99 tipi\0diversi di oggetti." },
    { 0x1, 0, "Puoi lasciare fino a 99 oggetti." },
    { 0, 0, "Gli oggetti depositati si ritirano\0presso i Ritiri dell'Elfo." },
};

ccEvMsgData* fairyMsg[sMerchantServerCount] = {
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
};

ccEvMsgData itemMsg_01[3] = {
    { 0x100, 0, "Preparati! Abbiamo molti tipi di\0medicine per le tue esigenze!\0\0" },
    { 0x1, 0, "È questione di buon senso portare\0sempre molte medicine." },
    { 0, 0, "Se hai una medicina per recuperare\0PS, non devi più temere di usare\0troppo spesso le abilità!" },
};

ccEvMsgData* itemMsg[sMerchantServerCount] = {
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
};

ccEvMsgData magicMsg_01[3] = {
    { 0x100, 0, "Benvenuto! Ti posso mostrare\0qualche pergamena magica?" },
    { 0x1, 0, "Le pergamene si usano una volta\0sola, ma non consumano PS!" },
    { 0, 0, "È una buona idea comprare abilità\0elementali che non possiedi.\0\0" },
};

ccEvMsgData* magicMsg[sMerchantServerCount] = {
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
};

ccEvMsgData recordMsg_01[2] = {
    { 0x100, 0, "Benvenuto! Desideri per caso\0salvare la tua avventura?" },
    { 0, 0, "Io posso salvare i tuoi dati. Non\0dimenticare di tornare qui spesso\0nel corso della tua avventura." },
};

ccEvMsgData* recordMsg[sMerchantServerCount] = {
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
};

ccEvMsgData breedMsg_01[5] = {
    { 0x100, 0, "Benvenuto al ranch dei Grunty di\0Dun Loireag." },
    { 0x1, 0, "Qui potrai sfamare i piccoli dei\0leggendari Grunty." },
    { 0, 0, "Hanno sempre fame. Prendi il loro\0cibo nei territori e nei\0dungeon." },
    { 0x1, 0, "Il Flauto Grunty chiama solo un\0Grunty allevato nella stessa città\0del server in cui ti trovi." },
    { 0, 0, "In sostanza, se sei nel server \x83\xA6\0puoi chiamare solo un Grunty\0allevato nello stesso server." },
};

ccEvMsgData breedMsg_02[5] = {
    { 0x100, 0, "Benvenuto al ranch dei Grunty di\0Carmina Gadelica." },
    { 0x1, 0, "Qui potrai sfamare i piccoli dei\0leggendari Grunty." },
    { 0, 0, "Hanno sempre fame. Prendi il loro\0cibo nei territori e nei\0dungeon." },
    { 0x1, 0, "Il Flauto Grunty chiama solo un\0Grunty allevato nella stessa città\0del server in cui ti trovi." },
    { 0, 0, "In sostanza, se sei nel server \x83\xA9\0puoi chiamare solo un Grunty\0allevato nello stesso server." },
};

ccEvMsgData breedMsg_03[5] = {
    { 0x100, 0, "Benvenuto al ranch dei Grunty di\0Fort Ouph." },
    { 0x1, 0, "Qui potrai sfamare i piccoli dei\0leggendari Grunty." },
    { 0, 0, "Hanno sempre fame. Prendi il loro\0cibo nei territori e nei\0dungeon." },
    { 0x1, 0, "Il Flauto Grunty chiama solo un\0Grunty allevato nella stessa città\0del server in cui ti trovi." },
    { 0, 0, "In sostanza, se sei nel server \x83\xB0\0puoi chiamare solo un Grunty\0allevato nello stesso server." },
};

ccEvMsgData breedMsg_04[5] = {
    { 0x100, 0, "Benvenuto al ranch dei Grunty di\0Lia Fail." },
    { 0x1, 0, "Qui potrai sfamare i piccoli dei\0leggendari Grunty." },
    { 0, 0, "Hanno sempre fame. Prendi il loro\0cibo nei territori e nei\0dungeon." },
    { 0x1, 0, "Il Flauto Grunty chiama solo un\0Grunty allevato nella stessa città\0del server in cui ti trovi." },
    { 0, 0, "In sostanza, se sei nel server \x83\xB6\0puoi chiamare solo un Grunty\0allevato nello stesso server." },
};

ccEvMsgData* breedMsg[sMerchantServerCount] = {
    breedMsg_01,
    breedMsg_01,
    breedMsg_02,
    breedMsg_03,
    breedMsg_04,
};

ccEvMsgData breedTeachMsg0[6] = {
    { 0x1, 0, "Sono venerati come esseri divini e\0sono noti come \"Sedentari\" in\0questo mondo." },
    { 0x1, 0, "Il loro numero è in calo e sono\0considerati in pericolo." },
    { 0x1, 0, "In questi giorni è sempre più\0raro vederne uno giovane. Chi\0riesce ad allevarlo è fortunato.\0" },
    { 0x1, 0, "I Grunty che vagano in città sono\0selvatici e non accettano cibo." },
    { 0x1, 0, "La ragione è che sono adulti.\0\0\0" },
    { 0, 0, "Dai il cibo che hai raccolto a\0questo piccolo.\0\0" },
};

ccEvMsgData breedTeachMsg1[5] = {
    { 0x1, 0, "Sicuramente avrai notato che il\0cibo si trova in ogni area." },
    { 0x1, 0, "Raccogli cibo nei territori e nei\0dungeon, poi dallo da mangiare\0ai Grunty." },
    { 0x1, 0, "Se parli a un Grunty, ti dirà ciò\0che vuole. Per piacere, dagli\0quello che ti chiede." },
    { 0x1, 0, "Mangerà tutto ciò che gli darai,\0ma non c'è modo di sapere come\0maturerà." },
    { 0, 0, "Quindi, potrebbe essere una buona\0idea dargli diversi tipi di\0cibo." },
};

ccEvMsgData breedTeachMsg2[5] = {
    { 0x1, 0, "Un Grunty diventerà adulto se gli\0darai abbastanza cibo." },
    { 0x1, 0, "Mentre cresce, le sue dimensioni\0aumentano e inizia anche a\0parlare in modo diverso." },
    { 0x1, 0, "All'inizio le sue richieste\0saranno vaghe, ma maturando\0diventeranno più specifiche." },
    { 0x1, 0, "Comincia a dargli del cibo.\0" },
    { 0, 0, "Quando le richieste diventeranno\0più specifiche, ti converrà\0dargli ciò che vuole." },
};

ccEvMsgData breedTeachMsg3[4] = {
    { 0x1, 0, "I Grunty sono venerati come\0esseri divini e conosciuti come\0\"Sedentari\" in questo mondo." },
    { 0x1, 0, "Il loro numero è in calo e sono\0considerati una specie\0in pericolo." },
    { 0x1, 0, "In questi giorni è sempre più\0raro vederne uno giovane. Chi\0riesce ad allevarlo è fortunato.\0" },
    { 0, 0, "I Grunty che vagano in città sono\0selvatici e non accettano cibo." },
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
    { 0x1, 0, "Le regole della Corsa a bandiera\0sono semplici. Cavalca il tuo\0Grunty e prendi le 3 bandiere" },
    { 0x1, 0, "in città. I comandi fondamentali\0non cambiano. Per abbandonare la\0gara premi il tasto %5.\0" },
    { 0x1, 0, "Le bandiere possono essere prese\0nell'ordine che preferisci." },
    { 0x1, 0, "Scegli uno dei tre Grunty\0osservando le loro specifiche\0e decidendo qual è il più adatto." },
    { 0x1, 0, "Attento ai giocatori che\0passeggiano durante la gara." },
    { 0, 0, "Se li eviterai, sarai più veloce." },
};

ccEvMsgData raceEntryMsg[2] = {
    { 0x1, 0, "Grazie per esserti iscritto alla\0Corsa a bandiera." },
    { 0, 0, "Ogni corsa costa 100 MO." },
};

ccEvMsgData raceResultMsg0[2] = {
    { 0x1, 0, "Non sei entrato in classifica.\0Andrà meglio la prossima volta!\0\0" },
    { 0, 0, "Accetta questo premio di\0consolazione a nome nostro." },
};

ccEvMsgData raceResultMsg8[2] = {
    { 0x1, 0, "Congratulazioni! Hai appena\0battuto il record! Sei il più\0veloce corridore della città!" },
    { 0, 0, "Questi sono i dati di immagine\0speciali per chi diventa il\0numero uno per la prima volta." },
};

ccEvMsgData raceResultMsg1[2] = {
    { 0x1, 0, "Congratulazioni! Hai appena\0superato il tuo stesso record!" },
    { 0, 0, "Accetta il premio per il primo\0posto." },
};

ccEvMsgData raceResultMsg2[2] = {
    { 0x1, 0, "Oh! Per un pelo! Ti sei piazzato\0al secondo posto. Il tuo tempo\0è vicino al record." },
    { 0, 0, "Accetta il premio per il secondo\0posto." },
};

ccEvMsgData raceResultMsg3[2] = {
    { 0x1, 0, "Che velocità! Ti sei classificato\0al terzo posto." },
    { 0, 0, "Accetta il premio per il terzo\0posto." },
};

ccEvMsgData raceResultMsg4[2] = {
    { 0x1, 0, "Oh, ci sei andato vicino. Ancora\0un po' ed entravi in classifica.\0\0" },
    { 0, 0, "Accetta questo premio di\0consolazione." },
};

ccEvMsgData raceResultMsg5[2] = {
    { 0x1, 0, "Oh? Tutti i premi per questa\0posizione sono già aggiudicati." },
    { 0, 0, "Accetta quindi questo premio.\0\0\0" },
};

ccEvMsgData raceResultMsg6[1] = {
    { 0, 0, "Prendi anche questo premio per\0il terzo posto.\0\0" },
};

ccEvMsgData raceResultMsg7[2] = {
    { 0x1, 0, "Hai vinto il Grande Slam della\0Corsa a bandiera! Sei il più\0veloce in tutti i server!" },
    { 0, 0, "Per questo eccezionale risultato,\0ti vogliamo offrire questo\0premio." },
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
    { 0x1, 0, "Grazie di aver giocato a \"The\0World\"." },
    { 0x1, 0, "Quest'area al momento è instabile\0a causa di dati corrotti." },
    { 0, 0, "Torna immediatamente al\0territorio e rientra\0in città." },
};

ccEvMsgData pcMsg0_00[1] = {
    { 0x100, 0, "Oh, ah... Salve..." },
};

ccEvMsgData pcMsg0_10[1] = {
    { 0, 0, "Uhm... a me non piace parlare\0molto. Non c'è nulla da dire.\0\0" },
};

ccEvMsgData pcMsg0_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg0_01[1] = {
    { 0, 0, "Sal... salve... Ho poca pratica\0di queste cose..." },
};

ccEvMsgData pcMsg0_11[1] = {
    { 0, 0, "Per me è tutto nuovo." },
};

ccEvMsgData pcMsg0_21[1] = {
    { 0, 0, "La gente mi sfotte per la mia\0goffaggine." },
};

ccEvMsgData pcMsg0_02[2] = {
    { 0x1, 0, "Quando ho iniziato non sapevo\0come usare il Portale del caos." },
    { 0, 0, "Ma questo tizio di nome Orca me lo\0ha spiegato. Lo ringrazierò..." },
};

ccEvMsgData pcMsg0_12[2] = {
    { 0x1, 0, "Non sapevo come equipaggiarmi, ho\0chiesto a Cima e mi ha risposto di\0andarmene da \"The World\"." },
    { 0, 0, "Nei giochi online si trova gente\0in gamba, ma anche villani." },
};

ccEvMsgData pcMsg0_22[2] = {
    { 0x1, 0, "Non ti è mai capitato di dover\0restare a scuola quando non avevi\0finito il pranzo?" },
    { 0, 0, "Io odiavo le carote, così le\0infilavo nella cartella quando\0la maestra non guardava, eh eh." },
};

ccEvMsgData pcMsg0_03[1] = {
    { 0, 0, "L'avaria del server è stata una\0sorpresa. Non sapevo che potesse\0succedere." },
};

ccEvMsgData pcMsg0_13[1] = {
    { 0, 0, "Cima!?! Cosa? Non le direi nemmeno\0che ore sono! Ah ah ah." },
};

ccEvMsgData pcMsg0_23[1] = {
    { 0, 0, "Il server si è bloccato di colpo\0e così l'ho perso! Ma è stato\0bello, perché nessuno vede che ti" },
};

ccEvMsgData pcMsg0_04[1] = {
    { 0, 0, "spaventi. Pare che le cose stiano\0tornando alla norma. Ora posso\0tornare al server \x83\xA9." },
};

ccEvMsgData pcMsg0_14[2] = {
    { 1, 0, "Ora ho un incarico da svolgere.\0Cima mi ha detto di prendere delle\0Pozioni curative..." },
    { 0, 0, "Dice che sono affidabile! Tutti\0dobbiamo fare ciò che dobbiamo.\0Eh eh eh..." },
};

ccEvMsgData pcMsg0_24[1] = {
    { 0, 0, "Nel server \x83\xA9 è sempre notte, ma\0mia madre mi ha detto che non\0posso giocare di notte." },
};

ccEvMsgData pcMsg0_05[1] = {
    { 0, 0, "Ultimamente ci sono stati dei\0problemi al server. È sempre\0così?" },
};

ccEvMsgData pcMsg0_15[2] = {
    { 1, 0, "Cima mi chiede sempre di prenderle\0delle cose, ma non mi paga mai :-(" },
    { 0, 0, "Ma se è per Cima... non mi\0dispiacerebbe spendere per lei\0tutti i miei risparmi! Cima!!!" },
};

ccEvMsgData pcMsg0_25[1] = {
    { 0, 0, "Problemi con la gente nella vita\0reale e problemi con server qui!\0La mia vita è piena di problemi!\0" },
};

ccEvMsgData pcMsg0_06[1] = {
    { 0, 0, "Dicono che sono gli hacker...\0Chissà se è davvero colpa loro." },
};

ccEvMsgData pcMsg0_16[2] = {
    { 1, 0, "Cima è di buon umore in questi\0giorni, è un po' che non mi\0sgrida! :-)" },
    { 0, 0, "Ma mi manca... :-( Cima! Per\0piacere, sgridami ancora!!!" },
};

ccEvMsgData pcMsg0_26[1] = {
    { 0, 0, "Secondo me, gli hacker sono stati\0tormentati quando erano piccoli.\0Capisco i loro sentimenti." },
};

ccEvMsgData pcMsg0_07[1] = {
    { 0, 0, "Giocare a questo gioco mi ha fatto\0sentire benissimo." },
};

ccEvMsgData pcMsg0_17[2] = {
    { 1, 0, "\"The World\" è tornato alla\0normalità e anche Cima! È tornata\0a sgridarmi..." },
    { 0, 0, "Cima! Ti amo!!!\0" },
};

ccEvMsgData pcMsg0_27[2] = {
    { 1, 0, "Assumi calcio a sufficienza? Se\0non hai abbastanza calcio, diventi\0irritabile." },
    { 0, 0, "Molti bulletti soffrono di carenza\0di calcio." },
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
    { 0x100, 0, "Ciao! Di che livello sei?" },
};

ccEvMsgData pcMsg1_10[1] = {
    { 0, 0, "Cosa? Vuoi sapere delle mie\0sessioni di allenamento? Dopo, OK?\0\0" },
};

ccEvMsgData pcMsg1_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg1_01[1] = {
    { 0, 0, "È difficile salire di livello...\0oppure è solo colpa mia?" },
};

ccEvMsgData pcMsg1_11[2] = {
    { 0x1, 0, "Sto cercando di allenarmi di\0più per restare in forma." },
    { 0, 0, "Ora bevo proteine, ma sono così\0pesanti. Conosci un modo per\0buttarle giù meglio?" },
};

ccEvMsgData pcMsg1_21[1] = {
    { 0, 0, "Comunque, ascolta. Io do sempre i\0numeri nei momenti più delicati.\0Cos'ho che non va?" },
};

ccEvMsgData pcMsg1_02[1] = {
    { 0, 0, "Una volta, quel tipo chiamato Orca\0mi ha tirato fuori da un guaio..." },
};

ccEvMsgData pcMsg1_12[2] = {
    { 0x1, 0, "Sto cercando di allenarmi di\0più per restare in forma." },
    { 0, 0, "Una volta ho provato un vigoroso\0programma di allenamento, ma\0poi mi è toccato l'ospedale." },
};

ccEvMsgData pcMsg1_22[1] = {
    { 0, 0, "Ho cercato di aumentare la mia\0fiducia recitando, ma per il\0nervosismo dimenticavo le battute." },
};

ccEvMsgData pcMsg1_03[1] = {
    { 0, 0, "E il server si è bloccato e tutta\0la fatica spesa per salire di\0livello è svanita nel nulla..." },
};

ccEvMsgData pcMsg1_13[2] = {
    { 0x1, 0, "Sto cercando di allenarmi di\0più per restare in forma." },
    { 0, 0, "Mi stanno venendo fuori i muscoli,\0ma dicono che i muscoli fatti di\0proteine sono finti." },
};

ccEvMsgData pcMsg1_23[1] = {
    { 0, 0, "Se non posso salire di livello nel\0gioco, lo farò nella vita reale\0allenandomi..." },
};

ccEvMsgData pcMsg1_04[1] = {
    { 0, 0, "Il server \x83\xA9 si è riaperto, voglio\0guadagnare un mare di livelli." },
};

ccEvMsgData pcMsg1_14[2] = {
    { 1, 0, "Non importa, a qualcuno di una\0stazione televisiva piaceva il mio\0allenamento e avrò un mio show!" },
    { 0, 0, "E lo chiamerò \"Allenati 1, 2, 3!\0Muscoli! E tu sei in forma?\".\0\0" },
};

ccEvMsgData pcMsg1_24[2] = {
    { 1, 0, "Sto pensando di esibire i miei\0allenamenti per festeggiare la\0nuova apertura del server \x83\xA9!" },
    { 0, 0, "Allenarsi! Allenarsi! Muscoli,\0muscoli, muscoli! Forza!" },
};

ccEvMsgData pcMsg1_05[1] = {
    { 0, 0, "Con tutti quei problemi, non posso\0permettermi di salire di livello." },
};

ccEvMsgData pcMsg1_15[2] = {
    { 1, 0, "Ehi, hai visto il mio show,\0\"Allenati 1, 2, 3! Muscoli!\"?" },
    { 0, 0, "È stato annullato dopo due soli\0spettacoli. La gente non capisce\0la bellezza dei muscoli." },
};

ccEvMsgData pcMsg1_25[2] = {
    { 1, 0, "Credo che il server si blocchi\0ogni volta che mi esibisco.\0\0" },
    { 0, 0, "Cosa, il server non sopporta il\0mio allenamento? Non ha muscoli!\0\0" },
};

ccEvMsgData pcMsg1_06[1] = {
    { 0, 0, "Se non riesco a salire di livello\0dev'essere colpa degli hacker!" },
};

ccEvMsgData pcMsg1_16[1] = {
    { 0, 0, "È colpa degli hacker anche se io\0mi sto rammollendo?" },
};

ccEvMsgData pcMsg1_26[2] = {
    { 1, 0, "Mi sto davvero rammollendo in\0questi giorni. I ragazzi pensano\0che stia diventando arrogante." },
    { 0, 0, "Ma mi piace abbastanza...\0" },
};

ccEvMsgData pcMsg1_07[1] = {
    { 0, 0, "Da quando ho iniziato a creare\0gruppi con gli amici, non mi\0importa più nulla dei livelli. =)" },
};

ccEvMsgData pcMsg1_17[2] = {
    { 1, 0, "Il mio vero corpo è totalmente\0sceso di livello. Ora i miei\0muscoli sono completamente flosci." },
    { 0, 0, "Così, ho iniziato a fare sumo!\0\0" },
};

ccEvMsgData pcMsg1_27[2] = {
    { 1, 0, "Hai visto Grunty Solomon?\0\0\0" },
    { 0, 0, "Ho un nuovo paio di calzoni\0per lui..." },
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
    { 0x100, 0, "Ehi, ti trastulli?" },
};

ccEvMsgData pcMsg2_10[2] = {
    { 0x1, 0, "Ehi, puoi darmi un parere sul\0mio accento inglese?" },
    { 0, 0, "Kuesto è bello. Il suono è giusto?" },
};

ccEvMsgData pcMsg2_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg2_01[1] = {
    { 0, 0, "Sei qui da poco, vero? Si vede\0da come ti muovi." },
};

ccEvMsgData pcMsg2_11[2] = {
    { 0x1, 0, "Ehi, guardi molti film di\0animazione? Io solo di rado." },
    { 0, 0, "Hai visto \"Supernova\" questa\0settimana? È fantastico! La voce\0del capitano è di Kaneto Shiozame?" },
};

ccEvMsgData pcMsg2_21[1] = {
    { 0, 0, "Devo imparare meglio l'inglese\0perché dovrò parlare online con\0degli stranieri.\0" },
};

ccEvMsgData pcMsg2_02[1] = {
    { 0, 0, "Sei qui da poco, vero? Si vede\0da come ti muovi." },
};

ccEvMsgData pcMsg2_12[2] = {
    { 0x1, 0, "Ehi, guardi molti film di\0animazione? Io solo di rado." },
    { 0, 0, "Hai visto \"La Magica Miss Nova\"?\0Adoro il modo in cui dice \"Bibbidi\0bobbidi bu\" quando lancia magie." },
};

ccEvMsgData pcMsg2_22[2] = {
    { 0x1, 0, "Il mio inglese sta migliorando.\0Ascolta!" },
    { 0, 0, "Sono un fiore? Sì. Lo sono. Vedi?\0Perfetto." },
};

ccEvMsgData pcMsg2_03[1] = {
    { 0, 0, "Ricordi l'ultimo blocco al server?\0Non toccare il tasto RESET e\0mantieni la calma." },
};

ccEvMsgData pcMsg2_13[2] = {
    { 0x1, 0, "Ehi, guardi molti film di\0animazione? Io solo di rado." },
    { 0, 0, "Stavo guardando \"Novamon\" quando\0server si è bloccato, così ero\0OK.\0\0" },
};

ccEvMsgData pcMsg2_23[1] = {
    { 0, 0, "Credo che farò meglio a studiare\0all'estero." },
};

ccEvMsgData pcMsg2_04[1] = {
    { 0, 0, "Ehi, che faccia pallida... stavo\0scherzando, è il gioco. =)" },
};

ccEvMsgData pcMsg2_14[2] = {
    { 1, 0, "La partita di baseball è finita in\0ritardo e ho perso \"Astronave\0Supernova\".\0" },
    { 0, 0, "Va bene, Hachiro aveva fatto un\0Home Run, quindi è tutto OK.\0\0" },
};

ccEvMsgData pcMsg2_24[2] = {
    { 1, 0, "Sto cercando di imparare\0l'inglese e guardo le sit-com, ma\0non capisco cosa ci sia da ridere." },
    { 0, 0, "È una questione culturale?" },
};

ccEvMsgData pcMsg2_05[1] = {
    { 0, 0, "Ultimamente succedono cose strane.\0Forse anche tu dovresti andartene." },
};

ccEvMsgData pcMsg2_15[2] = {
    { 1, 0, "Non è mitico il film di animazione\0\"Novangeli di nuova generazione\"?" },
    { 0, 0, "Adoro i film animati giapponesi!" },
};

ccEvMsgData pcMsg2_25[2] = {
    { 1, 0, "Ora sto iniziando a capire le\0sit-com, ma...\0\0" },
    { 0, 0, "Ancora non capisco le\0lampade!\0\0" },
};

ccEvMsgData pcMsg2_06[1] = {
    { 0, 0, "Hai saputo? Sembra che gli ultimi\0problemi siano dovuti agli hacker.\0\0\0\0" },
};

ccEvMsgData pcMsg2_16[2] = {
    { 1, 0, "Hai sentito?\0" },
    { 0, 0, "Shiosame, che dava la voce al\0capitano di \"Astronave Supernova\",\0è morto!" },
};

ccEvMsgData pcMsg2_26[2] = {
    { 1, 0, "Ieri, per mettere alla prova il\0mio inglese, ho urlato \"Sono un\0hacker!\". Mi volevano espellere." },
    { 0, 0, "Ho usato quella parola solo perché\0ne parlano tutti. Ma che cosa\0vuol dire?" },
};

ccEvMsgData pcMsg2_07[2] = {
    { 0x1, 0, "Mmm? Mi sembri in forma. È\0successo qualcosa di bello?" },
    { 0, 0, "Sì, giusto... È il gioco... =)\0\0" },
};

ccEvMsgData pcMsg2_17[2] = {
    { 0x1, 0, "Stanno analizzando i dati vocali\0di Shiosame per \"Astronave\0Supernova\". " },
    { 0, 0, "Shiosame è l'unico che può dare la\0voce al capitano, dunque è\0un'ottima cosa." },
};

ccEvMsgData pcMsg2_27[2] = {
    { 0x1, 0, "Ho un amico negli Stati Uniti!\0Ora spero che il mio inglese\0migliorerà!" },
    { 0, 0, "Beh, parliamo solo di film di\0animazione. Siamo dei maniaci. ;-)" },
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
    { 0x100, 0, "Vorrei trovare oggetti buoni...\0\0" },
};

ccEvMsgData pcMsg3_10[1] = {
    { 0, 0, "Quando senti parlare di sfortunati\0incidenti, non ti sembra una\0fortuna essere qui?" },
};

ccEvMsgData pcMsg3_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg3_01[1] = {
    { 0, 0, "Io non ho mai fortuna... sembra\0che con le aree sia lo stesso..." },
};

ccEvMsgData pcMsg3_11[1] = {
    { 0, 0, "Oggi mi è successo qualcosa di\0strano. Mi sono apparsi davanti 50\0gatti neri che mi fissavano. Che" },
};

ccEvMsgData pcMsg3_21[2] = {
    { 0x1, 0, "cosa ne pensi? Ehi! Hai qualcosa\0sulla spalla!\0\0" },
    { 0, 0, "Cosa? No, non ho visto nessun\0potente guerriero fantasma!" },
};

ccEvMsgData pcMsg3_02[2] = {
    { 0x1, 0, "L'unico oggetto raro che ho...\0\0" },
    { 0, 0, "Me l'ha dato Orca... chissà come\0sta, ultimamente..." },
};

ccEvMsgData pcMsg3_12[2] = {
    { 0x1, 0, "Credo di essere una di quelle\0ragazze condannate in eterno o\0qualcosa del genere, sai?" },
    { 0, 0, "Sì, esatto. Chissà che cosa\0succederà dopo?" },
};

ccEvMsgData pcMsg3_22[2] = {
    { 0x1, 0, "\0" },
    { 0, 0, "C'è una ragazza con la faccia\0bianca dietro di te!\0\0" },
};

ccEvMsgData pcMsg3_03[1] = {
    { 0, 0, "Ho perso l'oggetto raro quando il\0server si è bloccato. Quanto\0può essere nera la mia sfortuna?\0" },
};

ccEvMsgData pcMsg3_13[1] = {
    { 0, 0, "Spero che il server non si blocchi\0a causa della mia sfortuna. Ehi,\0perché distogli lo sguardo?\0" },
};

ccEvMsgData pcMsg3_23[2] = {
    { 1, 0, "Detto fra noi...\0Io vedo... I fantasmi!" },
    { 0, 0, "Ecco, vedo una figura di pietra\0dietro di te. Ma cosa significa?" },
};

ccEvMsgData pcMsg3_04[1] = {
    { 0, 0, "Forse troverò qualcosa di nuovo\0nel server \x83\xA9. Uh, sì, certo...\0" },
};

ccEvMsgData pcMsg3_14[2] = {
    { 1, 0, "Tutti i piatti di casa mia sono\0di plastica." },
    { 0, 0, "Se fossero di vetro li romperei\0tutti. È solo uno di quei\0\"momenti\"... hai presente?" },
};

ccEvMsgData pcMsg3_24[2] = {
    { 1, 0, "Le luci urbane di Carmina Gadelica\0sono bellissime. Sono come\0gioielli nel cielo." },
    { 0, 0, "Sono troppo luminose per me." },
};

ccEvMsgData pcMsg3_05[1] = {
    { 0, 0, "Mi chiamano \"Signora sfortuna\". Ma\0ho avuto fortuna solo a procurarmi\0un avvelenamento da cibo..." },
};

ccEvMsgData pcMsg3_15[2] = {
    { 1, 0, "Nessuna delle mie scarpe ha le\0stringhe." },
    { 0, 0, "Per qualche strana ragione, le\0stringhe mi si rompono sempre." },
};

ccEvMsgData pcMsg3_25[2] = {
    { 1, 0, "Per la prima volta avevo\0incontrato qualcuno, così abbiamo\0giocato insieme fino al mattino." },
    { 0, 0, "Ma tutti mi dicono che quel giorno\0il server era bloccato e che non\0avrei potuto giocare." },
};

ccEvMsgData pcMsg3_06[1] = {
    { 0, 0, "I virus fanno paura..." },
};

ccEvMsgData pcMsg3_16[2] = {
    { 1, 0, "Ricevo circa 10 e-mail al giorno e\0almeno 4 hanno qualche allegato.\0Quindi, mi conviene stare" },
    { 0, 0, "bene in guardia.\0\0\0" },
};

ccEvMsgData pcMsg3_26[2] = {
    { 1, 0, "Resti fra noi, ma l'altro\0giorno, mentre stavo giocando,\0mi sono addormentata." },
    { 0, 0, "Dopo il risveglio ho chiesto scusa\0e il mio amico ha risposto: \"Cosa?\0Hai giocato benissimo!\" Pazzesco." },
};

ccEvMsgData pcMsg3_07[2] = {
    { 0x1, 0, "Guarda! Pur con la mia scalogna,\0ho trovato un oggetto raro!" },
    { 0, 0, "Non mi possono più chiamare\0\"Signora sfortuna\"!\0" },
};

ccEvMsgData pcMsg3_17[2] = {
    { 0x1, 0, "Oh, di solito ricevevo solo spam,\0poi ho iniziato a ricevere lettere\0di notifica di premi!" },
    { 0, 0, "Pensa, un PC nuovo a soli 200$!\0\0\0" },
};

ccEvMsgData pcMsg3_27[2] = {
    { 0x1, 0, "L'altro giorno ho trovato\0un'amica, la ragazza con la maglia\0rossa che mi guarda sempre." },
    { 0, 0, "Cosa? Un fantasma? Non esistono\0i fantasmi! Oh, aspetta. Io sono\0al terzo piano... eh?" },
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
    { 0x100, 0, "Ehi tu! Ti stai divertendo?" },
};

ccEvMsgData pcMsg4_10[1] = {
    { 0, 0, "Ehi! Tu non sei l'incantatrice!\0Il tuo rosso mi ha ingannato.\0Spiacente, ora devo andare via." },
};

ccEvMsgData pcMsg4_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg4_01[1] = {
    { 0, 0, "Questo gioco è coooosì bello!\0Cosa? No, non faccio parte dei\0programmatori. =)" },
};

ccEvMsgData pcMsg4_11[1] = {
    { 0, 0, "Questo gioco è uno sballo! La\0trama e l'ambiente sono una bomba!" },
};

ccEvMsgData pcMsg4_21[1] = {
    { 0, 0, "Saluta Piros da parte mia." },
};

ccEvMsgData pcMsg4_02[1] = {
    { 0, 0, "Il selettore casuale di aree è\0fantastico! Davvero emozionante!\0" },
};

ccEvMsgData pcMsg4_12[2] = {
    { 0x1, 0, "L'ultima volta ho fatto un viaggio\0con una ragazza e sembrava vero!" },
    { 0, 0, "Quell'incontro era scritto.\0\0" },
};

ccEvMsgData pcMsg4_22[2] = {
    { 0x1, 0, "La settimana scorsa mi è capitato\0questo. Sono andato dal dottore ed\0era il morso di un insetto." },
    { 0, 0, "Attento a dove vai." },
};

ccEvMsgData pcMsg4_03[1] = {
    { 0, 0, "Il server si è bloccato? A me non\0interessa. Va benissimo!" },
};

ccEvMsgData pcMsg4_13[1] = {
    { 0, 0, "È eccitante perché il server si\0blocca. Non riesci a capire,\0vero?" },
};

ccEvMsgData pcMsg4_23[1] = {
    { 0, 0, "Il gioco mi prende totalmente. I\0lavori da fare si accumulano ma\0preferisco giocare a \"The World\"." },
};

ccEvMsgData pcMsg4_04[1] = {
    { 0, 0, "Uuuuuh! Il server \x83\xA9 è aperto! Le\0cose si fanno interessanti!" },
};

ccEvMsgData pcMsg4_14[2] = {
    { 1, 0, "Pare che tu giochi molto con le\0ragazze, ma qui siamo online e\0potrebbero non essere ragazze." },
    { 0, 0, "Non voglio dire nulla, ma la\0ragazza con cui gioco, nella vita\0è una sacerdotessa!" },
};

ccEvMsgData pcMsg4_24[1] = {
    { 0, 0, "Mi viene l'ansia quando sono a\0Carmina Gadelica! Ehi, non ho\0secondi fini o altro." },
};

ccEvMsgData pcMsg4_05[1] = {
    { 0, 0, "Sì, sembra che le cose vadano\0male, ma fa parte del gioco!" },
};

ccEvMsgData pcMsg4_15[1] = {
    { 0, 0, "Anche se il mondo finirà, potrò\0sopravvivere finché ci sarà la\0sacerdotessa!\0" },
};

ccEvMsgData pcMsg4_25[2] = {
    { 1, 0, "Chissà perché hanno cancellato\0il mio account!\0\0" },
    { 0, 0, "Ho un account di riserva\0per casi come questo, ma\0non riesco a crederci!" },
};

ccEvMsgData pcMsg4_06[1] = {
    { 0, 0, "Virus? Hacker? Chi se ne importa!\0Rendono le cose più interessanti!" },
};

ccEvMsgData pcMsg4_16[1] = {
    { 0, 0, "Se l'hacker fosse una sacerdotessa\0io la perdonerei. Non sarebbe uno\0sballo? Una sacerdotessa hacker!" },
};

ccEvMsgData pcMsg4_26[1] = {
    { 0, 0, "Non è un errore! Sono solo dei\0bei motivi grafici!" },
};

ccEvMsgData pcMsg4_07[1] = {
    { 0, 0, "Più gente gioca, più divertente\0diventa il gioco." },
};

ccEvMsgData pcMsg4_17[2] = {
    { 1, 0, "Ho incontrato la ragazza che nella\0vita fa la sacerdotessa.\0\0" },
    { 0, 0, "Mi spiace, avevo torto!" },
};

ccEvMsgData pcMsg4_27[1] = {
    { 0, 0, "Non parlarmi in modo arcaico!\0Mi dà ai nervi!\0\0" },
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
    { 0x100, 0, "......\0\0" },
};

ccEvMsgData pcMsg5_10[1] = {
    { 0, 0, "Uh....sta....ini...zian...do a\0...ral...len... tare....ancora...\0Ci...sen...tiamo....do...po." },
};

ccEvMsgData pcMsg5_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg5_01[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "...Mi spiace... Connessione lenta.\0" },
};

ccEvMsgData pcMsg5_11[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Ehi, non doveva essere a banda\0larga?" },
};

ccEvMsgData pcMsg5_21[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Posso... aiutarti? Mi spiace...\0Sta per... bloccarsi... ancora..." },
};

ccEvMsgData pcMsg5_02[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "...La mia connessione...è così\0lenta... Non... mi parlare...\0troppo..." },
};

ccEvMsgData pcMsg5_12[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Uh... Aspetta... Puoi... vedermi?\0È... così... lenta..." },
};

ccEvMsgData pcMsg5_22[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Cosa... significa... PING... 3000?" },
};

ccEvMsgData pcMsg5_03[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "...il server si è bloccato? A me\0capita... tutti i giorni...\0...ahahahah... =(" },
};

ccEvMsgData pcMsg5_13[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Uh... spiacente... Si è bloccato.\0Ho dovuto... riavviare..." },
};

ccEvMsgData pcMsg5_23[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Secondo te... cammino...\0normalmente?... Mi sembra... di\0procedere... a scatti..." },
};

ccEvMsgData pcMsg5_04[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "...il server \x83\xA9... è aperto... Ci\0sono voluti... 20 minuti... per\0ricevere... quella e-mail..." },
};

ccEvMsgData pcMsg5_14[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "...Per qualche... ragione, \"The...\0World\"... mi finisce... la RAM...\0Devo... chiamare la... CC Corp...\0" },
};

ccEvMsgData pcMsg5_24[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Ci sono... più persone nei...\0nuovi server... Il sistema è...\0più carico... del solito..." },
};

ccEvMsgData pcMsg5_05[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "...che... strano..." },
};

ccEvMsgData pcMsg5_15[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "Il servizio... clienti della...\0CC Corp... ha detto che... non...\0sa perché......" },
};

ccEvMsgData pcMsg5_25[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "...Si blocca... ogni volta... che\0affronto... mostri... Così non...\0posso salire.. di livello..." },
};

ccEvMsgData pcMsg5_06[2] = {
    { 1, 0, "........." },
    { 0, 0, "...gli hacker... fanno paura...\0" },
};

ccEvMsgData pcMsg5_16[2] = {
    { 1, 0, "........." },
    { 0, 0, "Credo... che... la linea cadrà...\0prima che... finisca di...\0scaricare... il virus..." },
};

ccEvMsgData pcMsg5_26[2] = {
    { 1, 0, "........." },
    { 0, 0, "...Scommetto che... gli hacker...\0hanno... connessioni veloci..." },
};

ccEvMsgData pcMsg5_07[1] = {
    { 0, 0, "È un sollievo incredibile parlare\0a questa velocità! Finalmente\0è tutto normale!" },
};

ccEvMsgData pcMsg5_17[1] = {
    { 0, 0, "Forse sto finendo fuori forma\0perché continuo a giocare\0tutta la giornata..." },
};

ccEvMsgData pcMsg5_27[2] = {
    { 1, 0, "..........................." },
    { 0, 0, "...Oh, sistemato. A volte rallenta\0ma è molto, molto meglio\0di prima!" },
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
    { 0x100, 0, "Buongiorno! Come va?" },
};

ccEvMsgData pcMsg6_10[1] = {
    { 0, 0, "Ehi! Ho appena ricevuto un'e-mail\0da Ushiwaka. Devo andare." },
};

ccEvMsgData pcMsg6_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg6_01[1] = {
    { 0, 0, "Le Grandi asce sono così lente!\0Avrei dovuto essere un Due lame." },
};

ccEvMsgData pcMsg6_11[1] = {
    { 0, 0, "Ora che ci penso, Benkei usava una\0lancia, non un'ascia... Dovrò\0modificare il mio personaggio.\0" },
};

ccEvMsgData pcMsg6_21[1] = {
    { 0, 0, "Mi vuoi dare quell'oggetto?\0Sono Benkei; tu sai che colleziono\0armi, vero?\0" },
};

ccEvMsgData pcMsg6_02[1] = {
    { 0, 0, "Le Grandi asce sono così lente!\0Avrei dovuto essere un Due lame." },
};

ccEvMsgData pcMsg6_12[1] = {
    { 0, 0, "Ho un amico di nome Ushiwaka, che\0è veramente in gamba. Vorrei tanto\0essere come lui." },
};

ccEvMsgData pcMsg6_22[1] = {
    { 0, 0, "Molte persone mi danno oggetti, ma\0sono tutti inutili." },
};

ccEvMsgData pcMsg6_03[2] = {
    { 0x1, 0, "È inutile attaccare i fantasmi.\0" },
    { 0, 0, "Avrei dovuto avere delle magie...\0\0\0" },
};

ccEvMsgData pcMsg6_13[1] = {
    { 0, 0, "Parlando con Hayate, mi aveva\0detto che la Grande ascia è un\0personaggio potente. È vero, ma...\0" },
};

ccEvMsgData pcMsg6_23[1] = {
    { 0, 0, "Ne ho trovato uno stupendo in un\0tesoro, ma l'ho dovuto depositare\0perché non potevo trasportarlo." },
};

ccEvMsgData pcMsg6_04[2] = {
    { 0x1, 0, "Un'alta resistenza fisica non ti\0difende dal sonno e dalla malia..." },
    { 0, 0, "Vorrei solo che la mia resistenza\0spirituale aumentasse..." },
};

ccEvMsgData pcMsg6_14[2] = {
    { 0x1, 0, "Anche se sono un personaggio nel\0gioco, ho un punto debole come\0Benkei nella vita reale." },
    { 0, 0, "Credo di non aver superato gli\0esami intermedi.\0" },
};

ccEvMsgData pcMsg6_24[2] = {
    { 0x1, 0, "Raccolgo armi simili a quelle\0vere, ma la persona reale\0raccoglieva quelle dei nemici." },
    { 0, 0, "Ma non posso uccidere i giocatori\0in questa versione di \"The World\".\0\0" },
};

ccEvMsgData pcMsg6_05[2] = {
    { 0x1, 0, "Tutte le mie difese sono di Fuoco." },
    { 0, 0, "Eppure, sono state inutili contro\0il Dalaigon... Forse dovrei\0aumentare l'elemento \"Acqua\"..." },
};

ccEvMsgData pcMsg6_15[2] = {
    { 0x1, 0, "Ho superato gli esami intermedi!\0Ma solo per un soffio... :-)" },
    { 0, 0, "Se non li avessi passati, la mamma\0mi avrebbe portato via il gioco.\0Ora invece posso giocare!" },
};

ccEvMsgData pcMsg6_25[2] = {
    { 0x1, 0, "Ho proprio una bella collezione\0di armi. Chissà quanti soldi ci\0potrei fare..." },
    { 0, 0, "Oh! Non dovrei avere questi\0pensieri!" },
};

ccEvMsgData pcMsg6_06[2] = {
    { 0x1, 0, "Avevo molte abilità di attacco, ma\0nessuna di cura. Abbiamo perso." },
    { 0, 0, "È essenziale poter curare." },
};

ccEvMsgData pcMsg6_16[2] = {
    { 0x1, 0, "Ushiwaka è in ritardo... Sto\0aspettando che appaia, ma non\0si è fatto ancora vivo." },
    { 0, 0, "Sarà spaventato? Non sarà mai mio\0rivale se si spaventa per cose di\0questo genere!" },
};

ccEvMsgData pcMsg6_26[2] = {
    { 0x1, 0, "La gente mi dà buone armi da\0quando la città è piombata\0nel caos." },
    { 0, 0, "Circola anche una strana voce.\0Chissà se la gente se ne andrà?\0Oh, beh..." },
};

ccEvMsgData pcMsg6_07[1] = {
    { 0, 0, "Le Grandi asce sono lente, ma\0sono anche molto affidabili." },
};

ccEvMsgData pcMsg6_17[1] = {
    { 0, 0, "Benkei ha la forza e Ushiwaka ha\0le abilità! Siamo in gamba come\0voi Azzurri!" },
};

ccEvMsgData pcMsg6_27[1] = {
    { 0, 0, "Oh, io ho 100 armi, ma ora non ho\0più spazio per gli oggetti.\0Cosa dovrei fare?\0" },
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
    { 0x100, 0, "Buona sera. Come stai?" },
};

ccEvMsgData pcMsg7_10[1] = {
    { 0, 0, "Cosa? È un grido di aiuto? La\0stupenda Due lame Hayate entra\0subito in azione! Aspettami!" },
};

ccEvMsgData pcMsg7_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg7_01[1] = {
    { 0, 0, "Non sono deboli le Due lame? Avrei\0dovuto essere una Grande ascia." },
};

ccEvMsgData pcMsg7_11[2] = {
    { 0x1, 0, "Ruggente Due lame - Raggio Hayate!\0Ora dovrai vedertela con me, la\0principessa guerriera, Hayate!" },
    { 0, 0, "Oh! Da quanto tempo ti trovi\0qui?" },
};

ccEvMsgData pcMsg7_21[2] = {
    { 0x1, 0, "Ehi, aspetta un attimo! Non ho\0mai visto prima quell'arma!" },
    { 0, 0, "Oh... Aspetta. Ce l'ho... Non ti\0piacerebbe qualcosa di più\0potente?" },
};

ccEvMsgData pcMsg7_02[1] = {
    { 0, 0, "Non sono deboli le Due lame? Avrei\0dovuto essere una Grande ascia." },
};

ccEvMsgData pcMsg7_12[2] = {
    { 0x1, 0, "Quando faccio un'apparizione,\0voglio lasciare il segno..." },
    { 0, 0, "Ma devo salire di livello prima\0di fare qualche stupidata...\0Altrimenti sarà imbarazzante!" },
};

ccEvMsgData pcMsg7_22[2] = {
    { 0x1, 0, "Ehi, aspetta un attimo! Non ho\0mai visto prima quell'arma!" },
    { 0, 0, "Dove l'hai presa? Ne voglio una\0anche io. Ahahaha!" },
};

ccEvMsgData pcMsg7_03[2] = {
    { 0x1, 0, "Le abilità magiche non funzionano\0mai molto bene sui golem..." },
    { 0, 0, "Avrei dovuto prendere più\0abilità di attacco." },
};

ccEvMsgData pcMsg7_13[1] = {
    { 0, 0, "Quando parlavo con Benkei, ognuno\0era invidioso della classe\0dell'altro...\0" },
};

ccEvMsgData pcMsg7_23[2] = {
    { 0x1, 0, "Ehi! Hai trovato una nuova arma?\0\0" },
    { 0, 0, "Come hai trovato così tante armi\0in così poco tempo?" },
};

ccEvMsgData pcMsg7_04[2] = {
    { 0x1, 0, "Anche con una forte resistenza\0spirituale, sono impotente contro\0il veleno e la paralisi." },
    { 0, 0, "Argh! Cosa devo fare per aumentare\0la resistenza fisica?" },
};

ccEvMsgData pcMsg7_14[2] = {
    { 0x1, 0, "Se hai problemi, dimmelo e la\0Bellissima Guerriera Hayate te li\0risolverà!" },
    { 0, 0, "Oh, ma tu sembri più forte di me!\0Conterò su di te quando mi troverò\0nei guai." },
};

ccEvMsgData pcMsg7_24[1] = {
    { 0, 0, "Qual è l'arma per Due lame più\0potente nel server \x83\xA9? Stavolta\0la prenderò prima io!" },
};

ccEvMsgData pcMsg7_05[2] = {
    { 0x1, 0, "Accidenti!! Gli attacchi con le\0abilità delle difese dell'elemento\0Acqua sono stati inutili..." },
    { 0, 0, "...contro l'Idrosauro! Mi\0vendicherò affrontandolo di nuovo\0con l'elemento Fuoco." },
};

ccEvMsgData pcMsg7_15[2] = {
    { 0x1, 0, "L'altro giorno ho cercato di\0aiutare qualcuno, in modo eroico.\0\0" },
    { 0, 0, "Ma i mostri erano molto più\0potenti e mi hanno ucciso!\0Devo diventare più forte!" },
};

ccEvMsgData pcMsg7_25[1] = {
    { 0, 0, "Cosa? Dove hai trovato quell'arma?\0Io apro ogni singolo tesoro, ma\0non ho mai visto nulla di simile!\0" },
};

ccEvMsgData pcMsg7_06[2] = {
    { 0x1, 0, "Avevo molte abilità curative, ma\0ci hanno attaccati in massa e\0così ci hanno finito..." },
    { 0, 0, "Bisogna proprio dirlo, servono\0delle abilità di attacco capaci\0di infliggere seri danni." },
};

ccEvMsgData pcMsg7_16[1] = {
    { 0, 0, "Ruggente Due lame, Giusta Hayate!\0La Bellissima Guerriera Hayate!" },
};

ccEvMsgData pcMsg7_26[2] = {
    { 0x1, 0, "Aspetta un attimo! Non ho\0mai visto prima quell'arma!" },
    { 0, 0, "Hai tante armi diverse! È davvero\0stupefacente. Dammi tutto ciò che\0non ti serve! ;)" },
};

ccEvMsgData pcMsg7_07[1] = {
    { 0, 0, "Le Due lame sono deboli, ma sono\0veloci!" },
};

ccEvMsgData pcMsg7_17[2] = {
    { 1, 0, "Miglioro di continuo come eroe!\0La Bellissima Guerriera Hayate!\0" },
    { 0, 0, "Mmm... forse dovrei formare una\0squadra. Saranno Ranger Rossi!\0\0" },
};

ccEvMsgData pcMsg7_27[2] = {
    { 1, 0, "Ehi, quella non è una delle più\0potenti armi per Due lame?\0Sei davvero stupefacente!" },
    { 0, 0, "Oh, mi dispiace! Non dovrei\0parlarti in quel modo." },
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
    { 0x100, 0, "Come va?\0" },
};

ccEvMsgData pcMsg8_10[1] = {
    { 0, 0, "Ti piace il pettegolezzo? Allora\0preparati, perché fra poco avrò\0qualche ghiotta informazione." },
};

ccEvMsgData pcMsg8_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg8_01[2] = {
    { 0x1, 0, "Non è diverso con W3 a tutta\0potenza? Pensavo che neppure la\0patch potesse correggerlo." },
    { 0, 0, "La CC ha fatto un ottimo lavoro." },
};

ccEvMsgData pcMsg8_11[1] = {
    { 0, 0, "Fantastico! Per me è come una\0combo di 100 colpi." },
};

ccEvMsgData pcMsg8_21[1] = {
    { 0, 0, "Non saprei che dire. Sembra sapere\0qualcosa, ma dubito che saprà\0risolvere il problema al GDO." },
};

ccEvMsgData pcMsg8_02[2] = {
    { 0x1, 0, "Il tizio del \x83\xB0 che era contro\0quei due, Cielo e Mare Azzurro..." },
    { 0, 0, "Ho sentito che ha sistemato tutto.\0Beh, è solo una voce." },
};

ccEvMsgData pcMsg8_12[2] = {
    { 0x1, 0, "Leggi Game Weekly? Fa schifo!\0Ecco perché odio BQ Gen." },
    { 0, 0, "Ecco cosa succede quando si\0continua a sparare alla gente." },
};

ccEvMsgData pcMsg8_22[1] = {
    { 0, 0, "Il capo della Jyoto Elec. È stato\0ancora derubato. Beh, quale idiota\0porta un milione nel portafogli?" },
};

ccEvMsgData pcMsg8_03[1] = {
    { 0, 0, "Quella cosa di prima... Ho sentito\0che due tizi della manutenzione\0sono spariti." },
};

ccEvMsgData pcMsg8_13[1] = {
    { 0, 0, "Cos'altro succede? Stai\0cominciando a incassare?\0Sì, scommetto di sì." },
};

ccEvMsgData pcMsg8_23[1] = {
    { 0, 0, "Madame Cobalt non dimostra i suoi\095 anni. Direi che la chirurgia\0plastica è servita..." },
};

ccEvMsgData pcMsg8_04[2] = {
    { 0x1, 0, "Se \x83\xA9 è aperto, devono aver\0stretto i tempi per il NEL.\0Uscirà sul mercato fra 2 mesi." },
    { 0, 0, "Non importa se conosci bene la PA,\0loro non inizierebbero in anticipo\0con una semplice J, vero?\0" },
};

ccEvMsgData pcMsg8_14[2] = {
    { 0x1, 0, "Ieri sono andato da Comiket. C'è\0una fila enorme per \"Studio Rana\0Rossa\", tutto esaurito!" },
    { 0, 0, "Voglio dire, hanno venduto 10K\0copie in un'ora. Io ne ho una, è\0fantastica!" },
};

ccEvMsgData pcMsg8_24[2] = {
    { 0x1, 0, "Uscirà sul numero di \"Flesh!\" di\0questo mese, ma Kaki e Sawa se\0ne andranno!" },
    { 0, 0, "Che depressione! Non credo di\0poterlo sopportare!\0\0" },
};

ccEvMsgData pcMsg8_05[2] = {
    { 0x1, 0, "Dietro la CC Corp. si nascondono\0degli strani personaggi, ma tanto\0almeno la metà sono con W, no?" },
    { 0, 0, "Non vanno molto d'accordo con gli\0\"stemmi bianchi\". Credo che 2 o 3\0siano già stati estromessi..." },
};

ccEvMsgData pcMsg8_15[2] = {
    { 0x1, 0, "La rivista che ho preso ieri è\0stupenda! Nelle aste online vale\0già 550$!" },
    { 0, 0, "Credo che tutti la adorino. Dico\0sul serio." },
};

ccEvMsgData pcMsg8_25[2] = {
    { 0x1, 0, "Il romanzo \"Legami di sangue\" ha\0venduto oltre 5 milioni di copie\0e George Stevens farà il film!" },
    { 0, 0, "L'autore è uno sconosciuto. È\0davvero il sogno americano.\0" },
};

ccEvMsgData pcMsg8_06[2] = {
    { 0x1, 0, "La sicurezza sarà in lacrime,\0visto quello che PD e Ice hanno\0spazzato via..." },
    { 0, 0, "Scommetto che pensano all'epoca\0dei firewall...\0" },
};

ccEvMsgData pcMsg8_16[1] = {
    { 0, 0, "Per far entrare Shira in \"Diario\0brillante\", bisogna ballare il\0samba a scuola alle 17!" },
};

ccEvMsgData pcMsg8_26[1] = {
    { 0, 0, "Appelly ha rimosso chirurgicamente\0un neo! Sono totalmente d'accordo!" },
};

ccEvMsgData pcMsg8_07[1] = {
    { 0, 0, "Un fusore frattale? Credevo di sì." },
};

ccEvMsgData pcMsg8_17[2] = {
    { 1, 0, "Hai letto il gioco 2? Hijiki in\0\"Diario brillante 2\" mi piace.\0\0" },
    { 0, 0, "Il cuscino di Shira è stato\0quotato 2.000$ all'asta online!\0" },
};

ccEvMsgData pcMsg8_27[1] = {
    { 0, 0, "La testa di cipolla di Tetsuko\0diventa sempre più grande! Chissà\0perché lo fa." },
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
    { 0x100, 0, "Come va?\0" },
};

ccEvMsgData pcMsg9_10[1] = {
    { 0, 0, "Smetto un attimo di chattare e mi\0ritrovo la casella piena. Aspetta,\0lasciami sistemare tutto." },
};

ccEvMsgData pcMsg9_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg9_01[1] = {
    { 0, 0, "Ho iniziato da poco a giocare qui\0e ci sto facendo la mano." },
};

ccEvMsgData pcMsg9_11[1] = {
    { 0, 0, "Spero di farmi cento amici.\0\0" },
};

ccEvMsgData pcMsg9_21[1] = {
    { 0, 0, "Nel mio gruppo ci sono tanti\0scontri. Vorrei che andassimo\0tutti d'accordo." },
};

ccEvMsgData pcMsg9_02[2] = {
    { 0x1, 0, "L'altro giorno non stavi parlando\0con Orca?" },
    { 0, 0, "È strano conoscere una simile\0celebrità." },
};

ccEvMsgData pcMsg9_12[2] = {
    { 0x1, 0, "Uhm... Se conosci Orca, penso che\0conoscerai anche Balmung?" },
    { 0, 0, "Uhm... pensi di potermeli\0presentare, allora?" },
};

ccEvMsgData pcMsg9_22[2] = {
    { 0x1, 0, "Credo che mio cugino mi odi. È\0molto triste, vero?" },
    { 0, 0, "Ma supererò questa cosa.\0Non intendo arrendermi." },
};

ccEvMsgData pcMsg9_03[1] = {
    { 0, 0, "Tu stavi bene quando il gioco\0si è bloccato?" },
};

ccEvMsgData pcMsg9_13[1] = {
    { 0, 0, "Il mio obiettivo è farmi 100\0amici! Sono a 38, ne restano 62!" },
};

ccEvMsgData pcMsg9_23[2] = {
    { 0x1, 0, "Ho scoperto soltanto dopo che il\0server si è bloccato. Ero al\0telefono e questo mi ha salvato." },
    { 0, 0, "Devo un favore al mio amico!" },
};

ccEvMsgData pcMsg9_04[1] = {
    { 0, 0, "Non è fantastico che il server \x83\xA9\0sia di nuovo online?" },
};

ccEvMsgData pcMsg9_14[2] = {
    { 1, 0, "L'altro giorno ho visto Lord\0Balmung in città! *sigh* È davvero\0trrrrropppo bello!" },
    { 0, 0, "Se mai riuscissi a formare un\0gruppo con lui, penso che sverrei." },
};

ccEvMsgData pcMsg9_24[2] = {
    { 1, 0, "Le persone sono così cattive fra\0loro, si feriscono a vicenda.\0\0" },
    { 0, 0, "Vorrei che tutti pensassero di più\0al loro prossimo. Essere in pace\0è la cosa migliore." },
};

ccEvMsgData pcMsg9_05[1] = {
    { 0, 0, "Avevo deciso di entrare nel gioco,\0ma il server è in avaria e non\0credo che raggiungerò nessun'area." },
};

ccEvMsgData pcMsg9_15[1] = {
    { 0, 0, "Obiettivo 100 amici! Ora sono\0a quota 54, ho superato la metà!\0\0" },
};

ccEvMsgData pcMsg9_25[2] = {
    { 1, 0, "L'altro giorno io e il mio amico\0siamo andati fuori in auto. Era\0stupendo, in cabriolet col sole!" },
    { 0, 0, "Purtroppo, al ritorno ha\0cominciato a piovere. :)" },
};

ccEvMsgData pcMsg9_06[1] = {
    { 0, 0, "Non capisco questi hacker...\0Lavorare per diffondere virus..." },
};

ccEvMsgData pcMsg9_16[2] = {
    { 1, 0, "Obiettivo 100 amici! Ora sono\0a 70, me ne mancano solo 30!\0" },
    { 0, 0, "In questi giorni ci sono molti\0meno giocatori, non so se riuscirò\0a farcela." },
};

ccEvMsgData pcMsg9_26[2] = {
    { 1, 0, "Il PC di mia cugina è stato\0infettato da un virus. Pensavo di\0non piacerle, ma..." },
    { 0, 0, "Gioco a \"The World\" solo sul mio\0PC e non lo so. Cosa dovrei fare?" },
};

ccEvMsgData pcMsg9_07[1] = {
    { 0, 0, "Mi piace sapere che i server\0stanno funzionando molto bene." },
};

ccEvMsgData pcMsg9_17[2] = {
    { 1, 0, "Obiettivo 100 amici! Ho finalmente\0raggiunto quota 100! Evviva!\0" },
    { 0, 0, "Ma ogni giorno ricevo tante e-mail\0e perdo un intero pomeriggio solo\0a rispondere." },
};

ccEvMsgData pcMsg9_27[2] = {
    { 1, 0, "Ho chiesto al mio amico di\0spiegarmi come funzionano i PC e\0ho sistemato quello di mia cugina!" },
    { 0, 0, "Forse ero la sola a pensare di\0non piacerle.\0Questo mi solleva molto." },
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
    { 0x100, 0, "Buongiorno!" },
};

ccEvMsgData pcMsg10_10[1] = {
    { 0, 0, "Spero che la polizia non ascolti\0la nostra conversazione. Beh,\0me ne vado. A dopo." },
};

ccEvMsgData pcMsg10_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg10_01[1] = {
    { 0, 0, "Il tuo personaggio è uno sballo!\0\0" },
};

ccEvMsgData pcMsg10_11[1] = {
    { 0, 0, "Anche se è solo un gioco, è\0davvero stupendo. Adoro ogni\0minuto che passa." },
};

ccEvMsgData pcMsg10_21[1] = {
    { 0, 0, "Quelli belli sono uno spettacolo." },
};

ccEvMsgData pcMsg10_02[2] = {
    { 0x1, 0, "Ho visto due giocatori davvero\0belli. Credo che si chiamassero\0\"Discendenti di Fianna\"..." },
    { 0, 0, "Mi piacerebbe rivederli." },
};

ccEvMsgData pcMsg10_12[1] = {
    { 0, 0, "È un'ottima cosa che ora ci sia la\0funzione di riconoscimento vocale.\0Odiavo usare la tastiera.\0" },
};

ccEvMsgData pcMsg10_22[1] = {
    { 0, 0, "Noi impariamo uccidendo. Questa è\0la condotta di questo mondo.\0\0" },
};

ccEvMsgData pcMsg10_03[1] = {
    { 0, 0, "Dev'essere successo qualcosa.\0\0\0" },
};

ccEvMsgData pcMsg10_13[1] = {
    { 0, 0, "Chissà se posso far soldi in\0qualche altro modo..." },
};

ccEvMsgData pcMsg10_23[1] = {
    { 0, 0, "Cos'altro c'è in \"The World\"?\0\0\0" },
};

ccEvMsgData pcMsg10_04[1] = {
    { 0, 0, "Mi hanno appena ucciso. Il\0server \x83\xA9 è troppo difficile\0per me..." },
};

ccEvMsgData pcMsg10_14[1] = {
    { 0, 0, "Maledetti mostri \x83\xA9... Se questo\0fosse il mondo reale, non mi\0farei liquidare da loro!" },
};

ccEvMsgData pcMsg10_24[2] = {
    { 1, 0, "Ho lasciato la casa dei genitori,\0la mia famiglia era in sfacelo.\0Sarà difficile vivere." },
    { 0, 0, "E cercare di vivere legalmente...\0sarà proprio difficile." },
};

ccEvMsgData pcMsg10_05[1] = {
    { 0, 0, "Tutti quei problemi mi sanno di\0tradimento... A me questo gioco\0piaceva molto." },
};

ccEvMsgData pcMsg10_15[1] = {
    { 0, 0, "Ma la CC Corp. sa come si lavora?\0Forse dovrei chiederglielo." },
};

ccEvMsgData pcMsg10_25[2] = {
    { 1, 0, "L'altro giorno ho incontrato uno\0dei ragazzi. Ora è pulito ed è\0padre di due figli.\0" },
    { 0, 0, "È difficile restare puliti quando\0si entra in questo mondo. Lui mi\0riempie di orgoglio." },
};

ccEvMsgData pcMsg10_06[1] = {
    { 0, 0, "Non hanno la minima idea di quando\0\x83\xB6 tornerà operativo. Non ci posso\0credere..." },
};

ccEvMsgData pcMsg10_16[1] = {
    { 0, 0, "Ma è proprio vero che è tutta\0colpa di un virus?" },
};

ccEvMsgData pcMsg10_26[1] = {
    { 0, 0, "Dannati hacker! Il capo deve solo\0dare l'ordine e io gli impartirò\0una bella lezione!\0" },
};

ccEvMsgData pcMsg10_07[1] = {
    { 0, 0, "Il tuo personaggio è uno sballo!\0Oh, deja vu!\0" },
};

ccEvMsgData pcMsg10_17[2] = {
    { 1, 0, "Nel mondo reale, la polizia mi\0sta aspettando.\0\0" },
    { 0, 0, "Chissà come si presenterà\0\"The World\" fra sette\0anni." },
};

ccEvMsgData pcMsg10_27[1] = {
    { 0, 0, "Quando esco la prossima volta,\0incontriamoci!" },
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
    { 0x100, 0, "Sai una cosa?\0\0\0" },
};

ccEvMsgData pcMsg11_10[1] = {
    { 0, 0, "Cosa? Che vuoi? Piantala di\0seguirmi. Ho da fare." },
};

ccEvMsgData pcMsg11_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg11_01[1] = {
    { 0, 0, "Gli oggetti di questa città\0valgono davvero poco." },
};

ccEvMsgData pcMsg11_11[1] = {
    { 0, 0, "Là fuori ci sono delle persone\0davvero fastidiose. Cos'ha\0Yuckey? È una rompiscatole." },
};

ccEvMsgData pcMsg11_21[1] = {
    { 0, 0, "C'è questo insegnante che tutti\0noi odiamo. Chissà come si sentirà\0quando gli tireranno qualcosa." },
};

ccEvMsgData pcMsg11_02[1] = {
    { 0, 0, "Gli oggetti di questa città\0valgono davvero poco." },
};

ccEvMsgData pcMsg11_12[1] = {
    { 0, 0, "C'è quest'altro tizio che parla\0come uno della yakuza. Scommetto\0che fa il fattorino o simili." },
};

ccEvMsgData pcMsg11_22[1] = {
    { 0, 0, "Questa ragazza mi ha chiesto di\0uscire, ma è così brutta... Spero\0di non incontrarla." },
};

ccEvMsgData pcMsg11_03[1] = {
    { 0, 0, "I server di \"The World\" si\0bloccano sempre." },
};

ccEvMsgData pcMsg11_13[1] = {
    { 0, 0, "Ehi, scommetto che il server si è\0bloccato per colpa sua. È strano." },
};

ccEvMsgData pcMsg11_23[1] = {
    { 0, 0, "Cosa succederà stasera?" },
};

ccEvMsgData pcMsg11_04[1] = {
    { 0, 0, "Dovrebbero aprire tutti i server,\0non solo \x83\xA9..." },
};

ccEvMsgData pcMsg11_14[2] = {
    { 1, 0, "Ma Grid non ti infastidisce?\0Borbotta sempre fra sé!" },
    { 0, 0, "Se non è divertente, non devi\0nemmeno collegarti! Idiota!" },
};

ccEvMsgData pcMsg11_24[2] = {
    { 1, 0, "Ho chiesto a TASK come si legge \x83\xA9\0e non ne aveva la minima idea!\0Dovrebbe stare più attento!" },
    { 0, 0, "Cosa? Se io so come si legge? Ma\0certo, lo sai bene anche tu!\0\0" },
};

ccEvMsgData pcMsg11_05[1] = {
    { 0, 0, "Voglio dire, si può pensare che ci\0vogliano attirare con il servizio\0gratuito... Davvero..." },
};

ccEvMsgData pcMsg11_15[2] = {
    { 1, 0, "C'e questa nuova giocatrice di\0nome Hayate, che si spaccia per\0eroica ma ruba mostri! Vigliacca!" },
    { 0, 0, "Su, andiamo, che eroina crede di\0essere? Ha letto troppi fumetti!" },
};

ccEvMsgData pcMsg11_25[2] = {
    { 1, 0, "Ho già abbastanza problemi nella\0vita, nel gioco non li voglio.\0" },
    { 0, 0, "Devo chiamare Kenji. Ha messo il\0broncio. Odio i tipi gelosi." },
};

ccEvMsgData pcMsg11_06[1] = {
    { 0, 0, "Dovevano controllare la sicurezza\0prima che uscisse il virus." },
};

ccEvMsgData pcMsg11_16[1] = {
    { 0, 0, "Ma Yuji è proprio fuori di zucca?\0È un vero psicopatico! Scommetto\0che programma virus e altro.\0" },
};

ccEvMsgData pcMsg11_26[1] = {
    { 0, 0, "Ma quante doppie punte! Ho fatto\0la contropermanente e me ne\0ne vengono un sacco." },
};

ccEvMsgData pcMsg11_07[1] = {
    { 0, 0, "Anche se mi lamento sempre,\0questo gioco mi piace ancora." },
};

ccEvMsgData pcMsg11_17[1] = {
    { 0, 0, "Sai, sono tutte persone a posto.\0Chi è che mette in giro \0queste brutte voci?" },
};

ccEvMsgData pcMsg11_27[2] = {
    { 1, 0, "Il ragazzo che mi ha chiesto di\0uscire l'altro giorno non era\0male, ma non è bellissimo." },
    { 0, 0, "Cosa? Non dovrei giudicare\0dall'aspetto? Che sciocchezza!" },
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
    { 0x100, 0, "Mi annoio molto.\0\0\0" },
};

ccEvMsgData pcMsg12_10[1] = {
    { 0, 0, "Fiuu... Che stanchezza! Me ne\0vado. Saluti.\0\0" },
};

ccEvMsgData pcMsg12_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg12_01[1] = {
    { 0, 0, "...e stanchezza...devo dormire...\0" },
};

ccEvMsgData pcMsg12_11[2] = {
    { 0x1, 0, "La trasmissione radio è stasera!" },
    { 0, 0, "Conosci la trasmissione \"Parla!\"?\0È spassosissima. Parla!\0Subito!" },
};

ccEvMsgData pcMsg12_21[2] = {
    { 0x1, 0, "Lallallallà. Cos'è questa canzone?\0Fa così: \"lallallallà...\"" },
    { 0, 0, "Continuo a sentirla nella mia\0testa, ma non riesco a ricordare\0come si chiami." },
};

ccEvMsgData pcMsg12_02[1] = {
    { 0, 0, "...e stanchezza...devo dormire...\0" },
};

ccEvMsgData pcMsg12_12[2] = {
    { 0x1, 0, "A proposito di radio, hanno letto\0in diretta la posta dei miei fan\0la scorsa settimana!" },
    { 0, 0, "Parla! Ma certo!\0\0" },
};

ccEvMsgData pcMsg12_22[2] = {
    { 0x1, 0, "Lallallallà. Conosci la canzone?\0Sai di cosa sto parlando?" },
    { 0, 0, "È l'unica parte che riesco a\0ricordarmi." },
};

ccEvMsgData pcMsg12_03[1] = {
    { 0, 0, "Mi sta venendo una certa fame.\0Credo che uscirò..." },
};

ccEvMsgData pcMsg12_13[2] = {
    { 0x1, 0, "Oh, no! Sta quasi per cominciare!\0Me ne vado. Ci vediamo." },
    { 0, 0, "Continua a parlare, su!\0" },
};

ccEvMsgData pcMsg12_23[2] = {
    { 0x1, 0, "Lallallallà." },
    { 0, 0, "Oh! Ora ricordo! Sai, è la sigla\0di quello spettacolo...\0Come si chiamava?" },
};

ccEvMsgData pcMsg12_04[1] = {
    { 0, 0, "Accidenti... Credo che sia ora\0di scollegarmi..." },
};

ccEvMsgData pcMsg12_14[2] = {
    { 1, 0, "Oh, sì. Credo di avere ancora\0delle cartoline da inviare alla\0stazione radio." },
    { 0, 0, "Le e-mail sono la norma, ma mi\0piacciono le lettere su carta." },
};

ccEvMsgData pcMsg12_24[1] = {
    { 0, 0, "Sai, io gioco perché non ho molto\0da fare, ma non c'è molto da\0fare neanche qui." },
};

ccEvMsgData pcMsg12_05[1] = {
    { 0, 0, "I server sono instabili... Sto\0pensando di andarmene..." },
};

ccEvMsgData pcMsg12_15[2] = {
    { 1, 0, "Nella nostra zona non riceviamo\0\"Sumi Sumi notte\"." },
    { 0, 0, "Ma forse se sposto l'antenna\0riesco a sentirla. Non è male." },
};

ccEvMsgData pcMsg12_25[2] = {
    { 1, 0, "I server sono instabili, ma lo\0sono anch'io in questi giorni.\0" },
    { 0, 0, "Sembra che non abbia grandi idee\0in testa, ma sto pensando... al\0pranzo di domani e altre cose.\0" },
};

ccEvMsgData pcMsg12_06[1] = {
    { 0, 0, "Meno male che hanno scoperto il\0problema... OK, ora mi scollego\0da qui..." },
};

ccEvMsgData pcMsg12_16[2] = {
    { 1, 0, "Ehi, dovrei scrivere subito delle\0cartoline. Ne invio circa 50 al\0mese." },
    { 0, 0, "Naturalmente, non ricevo alcuna\0risposta." },
};

ccEvMsgData pcMsg12_26[2] = {
    { 1, 0, "Devo trovare in fretta un lavoro.\0Non mi restano molti soldi.\0\0" },
    { 0, 0, "Sono stufo dei piatti pronti\0e devo pagare ogni mese conti\0e bollette.\0" },
};

ccEvMsgData pcMsg12_07[1] = {
    { 0, 0, "Credo che sia il momento di andare\0ma non riesco a smettere...\0\0" },
};

ccEvMsgData pcMsg12_17[2] = {
    { 1, 0, "Devo capire perché sono così\0annoiato e affrontare il problema.\0Vediamo..." },
    { 0, 0, "Niente lavoro, niente soldi, la\0ragazza mi ha lasciato, non ho\0amici. OK, sono depresso." },
};

ccEvMsgData pcMsg12_27[2] = {
    { 1, 0, "Ho fame. Non ho un lavoro, quindi\0non ho entrate. Non ho neppure i\0soldi per mangiare." },
    { 0, 0, "A volte vorrei che le MO che ho\0in \"The World\" fossero soldi veri." },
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
    { 0x100, 0, "Questa cosa mi infastidisce...\0\0" },
};

ccEvMsgData pcMsg13_10[1] = {
    { 0, 0, "Quante domande nella vita...\0Perché, perché, perché? Ecco la\0domanda infinita." },
};

ccEvMsgData pcMsg13_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg13_01[1] = {
    { 0, 0, "Qui c'è sempre qualcuno. Che cosa\0fanno tutti per vivere?\0" },
};

ccEvMsgData pcMsg13_11[1] = {
    { 0, 0, "Perché non salgo di livello? Ho\0combattuto moltissimi nemici." },
};

ccEvMsgData pcMsg13_21[1] = {
    { 0, 0, "Molte navi passavano su questo\0fiume, ma ora non ce n'è nessuna.\0Cos'è successo?" },
};

ccEvMsgData pcMsg13_02[1] = {
    { 0, 0, "Orca del Mare Azzurro... non lo\0vedo da un po'... Chissà perché?" },
};

ccEvMsgData pcMsg13_12[1] = {
    { 0, 0, "Ho iniziato alle 8 e quando ho\0guardato ancora l'orologio erano\0sempre le 8. Terribile." },
};

ccEvMsgData pcMsg13_22[1] = {
    { 0, 0, "Ehi, pensi che le maniche di\0Balmung siano ispirate a Elvis?" },
};

ccEvMsgData pcMsg13_03[1] = {
    { 0, 0, "Non è  passato molto tempo dal\0blocco del server... ma c'è ancora\0molta gente..." },
};

ccEvMsgData pcMsg13_13[1] = {
    { 0, 0, "La mia relazione è crollata il\0giorno del blocco del server." },
};

ccEvMsgData pcMsg13_23[1] = {
    { 0, 0, "Ehi, i Grunty mangiano crude le\0loro verdure? Mah!" },
};

ccEvMsgData pcMsg13_04[1] = {
    { 0, 0, "Hanno aperto il server \x83\xA9, quando\0apriranno anche il \x83\xB0 e il \x83\xB6?\0\0" },
};

ccEvMsgData pcMsg13_14[1] = {
    { 0, 0, "Carmina Gadelica è piena di\0edifici, ma non possiamo\0entrare in alcuno di essi.\0" },
};

ccEvMsgData pcMsg13_24[1] = {
    { 0, 0, "Chissà cosa sostiene quei\0veicoli di Carmina Gadelica?" },
};

ccEvMsgData pcMsg13_05[1] = {
    { 0, 0, "Perché i server continuano ad\0avere problemi?" },
};

ccEvMsgData pcMsg13_15[1] = {
    { 0, 0, "Perché ci sono problemi ai server\0proprio quando posso giocare?\0Maledetta legge di Murphy :(" },
};

ccEvMsgData pcMsg13_25[1] = {
    { 0, 0, "Perché le cose che voglio vengono\0vendute quando non ho soldi?\0\0" },
};

ccEvMsgData pcMsg13_06[1] = {
    { 0, 0, "Il virus è ancora in giro, perché\0c'è tutta questa gente, qui?\0\0" },
};

ccEvMsgData pcMsg13_16[1] = {
    { 0, 0, "Mi stupisce sapere che i server\0sono ancora operativi." },
};

ccEvMsgData pcMsg13_26[1] = {
    { 0, 0, "Lo sfondo è tutto pasticciato, ma\0non i personaggi. Mi domando\0perché." },
};

ccEvMsgData pcMsg13_07[1] = {
    { 0, 0, "Sembra che ci sia qualcosa di\0diverso... Chissà cosa sta\0succedendo in \"The World\"?" },
};

ccEvMsgData pcMsg13_17[1] = {
    { 0, 0, "Sembra che qualcosa sia stato\0sollevato. Ma perché?" },
};

ccEvMsgData pcMsg13_27[1] = {
    { 0, 0, "Allora, perché quelle persone\0sono finite in coma?" },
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
    { 0x100, 0, "I gatti sono tanto carini!" },
};

ccEvMsgData pcMsg14_10[1] = {
    { 0, 0, "Miao! Oh aspetta, i miei gatti mi\0stanno chiamando. Devo andare." },
};

ccEvMsgData pcMsg14_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg14_01[1] = {
    { 0, 0, "Adoro le loro zampette..." },
};

ccEvMsgData pcMsg14_11[2] = {
    { 0x1, 0, "Ma-ao! Ecco il mio nuovo saluto.\0\0" },
    { 0, 0, "Cosa ne pensi? Metà uomo e metà\0gatto. Bellissimo, vero?" },
};

ccEvMsgData pcMsg14_21[1] = {
    { 0, 0, "Ecco i miei gatti. Maine è un\0gatto-procione del Maine, Blu è un\0Blu di Russia. Nomi creativi, eh?" },
};

ccEvMsgData pcMsg14_02[1] = {
    { 0, 0, "I gatti sdraiati al sole hanno\0un'aria così soddisfatta." },
};

ccEvMsgData pcMsg14_12[2] = {
    { 0x1, 0, "Forse tutti gli amanti dei gatti\0lo useranno. Si diffonderà a\0macchia d'olio." },
    { 0, 0, "Pensi che diventerà popolare?\0\0\0" },
};

ccEvMsgData pcMsg14_22[1] = {
    { 0, 0, "I gatti sembrano dei bambini\0quando miagolano di notte. Fanno\0un po' paura, ma sono teneri." },
};

ccEvMsgData pcMsg14_03[1] = {
    { 0, 0, "Il mio gatto resta alzato con me\0quando bevo. So che lo fa per il\0cibo, ma è bello lo stesso." },
};

ccEvMsgData pcMsg14_13[1] = {
    { 0, 0, "Ho comprato i migliori giocattoli\0per gatti, fatti di puro pelo di\0gatto! Adoro i gatti." },
};

ccEvMsgData pcMsg14_23[1] = {
    { 0, 0, "Mi piacerebbe somigliargli di più.\0Gli uomini possono indossare delle\0orecchie feline? L'hai visto fare?" },
};

ccEvMsgData pcMsg14_04[1] = {
    { 0, 0, "Il mio gatto mi morde sempre. =)" },
};

ccEvMsgData pcMsg14_14[1] = {
    { 0, 0, "Tendo a ingobbirmi e mia madre\0mi riprende sempre." },
};

ccEvMsgData pcMsg14_24[1] = {
    { 0, 0, "Quando raggiungo un posto strano,\0devo trascorrere un po' di tempo\0insieme ai gatti." },
};

ccEvMsgData pcMsg14_05[1] = {
    { 0, 0, "Non si dovrebbero dare cipolle o\0porri ai gatti." },
};

ccEvMsgData pcMsg14_28[2] = {
    { 0x1, 0, "Sono piuttosto agile perché amo\0i gatti!\0\0" },
    { 0, 0, "Sto praticando l'arte marziale\0cinese Pugno del gatto! Ma non è\0poi molto potente." },
};

ccEvMsgData pcMsg14_29[1] = {
    { 0, 0, "Il mio gatto si è addormentato\0nell'auto di mio padre e l'ho\0fatto anch'io. Mi hanno sgridato." },
};

ccEvMsgData pcMsg14_15[1] = {
    { 0, 0, "Non si dovrebbero dare cipolle o\0porri ai gatti." },
};

ccEvMsgData pcMsg14_30[1] = {
    { 0, 0, "Come i miei gatti, non posso\0mangiare cibo caldo. Prima devo\0lasciare che si raffreddi." },
};

ccEvMsgData pcMsg14_31[1] = {
    { 0, 0, "Ieri uscendo ho indossato orecchie\0da gatto ed è stato piacevole." },
};

ccEvMsgData pcMsg14_07[1] = {
    { 0, 0, "Credo di poter capire che cosa si\0stanno dicendo i gatti..." },
};

ccEvMsgData pcMsg14_17[2] = {
    { 1, 0, "In effetti c'è questa ragazza per\0cui ho preso una specie di cotta." },
    { 0, 0, "Lei e io facciamo stupende\0conversazioni sui gatti! Ma non ti\0voglio dire com'è." },
};

ccEvMsgData pcMsg14_27[2] = {
    { 1, 0, "zzzxsssssssssssssssssssssssssssss\0sssssssssssssssssssssssssssssssss\0ssoookiiiiiiiiiiiiiii" },
    { 0, 0, "......\0Oh accidenti, il gatto continua a\0camminare sulla tastiera! Miao!" },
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
    { 0x100, 0, "Ehilà! Vuoi scambiare?" },
};

ccEvMsgData pcMsg15_10[2] = {
    { 0x1, 0, "...Cosa? Niente? Credevo di aver\0scritto io il copione! Devo aver\0sognato!\0" },
    { 0, 0, "Proprio non va bene. Dovrei\0iniziare immediatamente.\0Ci vediamo dopo." },
};

ccEvMsgData pcMsg15_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg15_01[2] = {
    { 0x1, 0, "Quando lavoravo in ufficio, la\0cena era un problema. Ora che\0lavoro a casa..." },
    { 0, 0, "...anche il pranzo è un problema." },
};

ccEvMsgData pcMsg15_11[2] = {
    { 0x1, 0, "Non dovrei davvero farlo. Ho una\0scadenza da rispettare." },
    { 0, 0, "Ma non posso resistere... È\0troppo coinvolgente..." },
};

ccEvMsgData pcMsg15_21[2] = {
    { 0x1, 0, "Ehi, cosa mangi per cena?\0Vediamo, io ho mangiato riso\0fritto ieri e curry oggi..." },
    { 0, 0, "Ehi, aspetta! Che ne dici di riso\0fritto al curry? D'ora in poi,\0chiamami Chef Gyokuro.\0" },
};

ccEvMsgData pcMsg15_02[2] = {
    { 0x1, 0, "Lavoro a casa, ma hanno iniziato a\0costruire e così durante il giorno\0non riesco a concludere nulla..." },
    { 0, 0, "Per questo lavoro di notte.\0Ma quando dovrei dormire?" },
};

ccEvMsgData pcMsg15_12[2] = {
    { 0x1, 0, "Ho sentito che delle persone danno\0soldi veri in cambio di oggetti\0rari. La CC lo vieta, ma... non" },
    { 0, 0, "ne ho poi molto bisogno... riesco\0a malapena a pagare l'affitto...\0spero di pagare le bollette questo" },
};

ccEvMsgData pcMsg15_22[2] = {
    { 0x1, 0, "mese... Se solo avessi una ragazza\0non dovrei preoccuparmi di\0mangiare fuori da solo..." },
    { 0, 0, "E poi potremmo anche imboccarci a\0vicenda... È così triste dover\0mangiare da soli..." },
};

ccEvMsgData pcMsg15_03[1] = {
    { 0, 0, "Ho un dannato raffreddore." },
};

ccEvMsgData pcMsg15_13[2] = {
    { 0x1, 0, "Beh, meglio che torni al lavoro.\0..." },
    { 0, 0, "OK, solo un altro livello..." },
};

ccEvMsgData pcMsg15_23[2] = {
    { 0x1, 0, "Oh sì, ho versato del curry sul\0riso ed era buonissimo. Sarà una\0rivoluzione nei menu." },
    { 0, 0, "Avrei dovuto studiare cucina. Dici\0che è tardi per diventare chef?" },
};

ccEvMsgData pcMsg15_04[1] = {
    { 0, 0, "Sai dove fanno un buon ramen?\0\0\0" },
};

ccEvMsgData pcMsg15_14[2] = {
    { 1, 0, "È diverso passare tutta la notte a\0lavorare oppure a giocare a un\0gioco.\0" },
    { 0, 0, "Chissà se la pensano così anche\0quelli che debuggano i giochi.\0\0" },
};

ccEvMsgData pcMsg15_24[2] = {
    { 1, 0, "Questo discorso della terapia mi\0interessa molto, ma non so dire\0se funzioni davvero.\0" },
    { 0, 0, "Naturalmente, la terapia migliore\0sarebbe una ragazza, eh eh." },
};

ccEvMsgData pcMsg15_05[1] = {
    { 0, 0, "Avevo un lungo pelo sul naso,\0poi l'ho perso... Cosa dovrei\0fare?" },
};

ccEvMsgData pcMsg15_15[1] = {
    { 0, 0, "La persona che fa le illustrazioni\0per la mia colonna è cambiata. I\0grafici sono gente strana. Sai" },
};

ccEvMsgData pcMsg15_25[2] = {
    { 1, 0, "usare la tastiera senza guardare?\0Io ci riesco bene a causa del mio\0lavoro, ma posso migliorare." },
    { 0, 0, "Ogni tanto devo guardare per\0assicurarmi che le dita siano sui\0tasti giusti." },
};

ccEvMsgData pcMsg15_06[1] = {
    { 0, 0, "Vero che detesti quando il naso\0inizia a pruderti mentre sei\0fuori?" },
};

ccEvMsgData pcMsg15_16[1] = {
    { 0, 0, "Sarebbe bello se il mio lavoro\0fosse giocare a \"The World\"." },
};

ccEvMsgData pcMsg15_26[1] = {
    { 0, 0, "Il cibo normale mi annoia, così\0sto creando nuovi menu. Il ramen\0di anguilla è piuttosto buono!\0" },
};

ccEvMsgData pcMsg15_07[1] = {
    { 0, 0, "Eh eh eh, ho la ragazza. L'ho\0incontrata qui." },
};

ccEvMsgData pcMsg15_17[2] = {
    { 1, 0, "Eh? Dovrei essere al lavoro? Oh,\0il lavoro..." },
    { 0, 0, "Sono contento di non dover fare\0il testing di questo gioco..." },
};

ccEvMsgData pcMsg15_27[2] = {
    { 1, 0, "Adoro avere una ragazza! Non devo\0più preoccuparmi della cena e di\0cose del genere." },
    { 0, 0, "Non l'ho ancora incontrata dal\0vivo, ma sono sicuro che è\0fantastica... spero.\0" },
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
    { 0x100, 0, "Buongiorno! O devo dire buon\0pomeriggio?" },
};

ccEvMsgData pcMsg16_10[1] = {
    { 0, 0, "Non dovrei parlarne... è davvero\0imbarazzante.\0E non farà altro che peggiorare.\0" },
};

ccEvMsgData pcMsg16_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg16_01[2] = {
    { 0x1, 0, "In estate, ho nostalgia del freddo\0pungente dell'inverno." },
    { 0, 0, "E in inverno, mi manca il calore\0abbagliante del sole. È egoismo?" },
};

ccEvMsgData pcMsg16_11[2] = {
    { 0x1, 0, "Giuro che era pieno di soldi, ma\0ora nel mio portafoglio non c'è\0più quasi nulla..." },
    { 0, 0, "Non sogni mai episodi del\0genere?" },
};

ccEvMsgData pcMsg16_21[1] = {
    { 0, 0, "A volte, schiaccio un pisolino e\0passo a dormire l'intera giornata." },
};

ccEvMsgData pcMsg16_02[2] = {
    { 0x1, 0, "In inverno mangio gelato accanto\0al termosifone..." },
    { 0, 0, "E in estate mangio stufato vicino\0al condizionatore. È sbagliato?" },
};

ccEvMsgData pcMsg16_12[1] = {
    { 0, 0, "Sì, come quando stai cercando\0qualcosa e poi scopri che ce\0l'avevi in mano." },
};

ccEvMsgData pcMsg16_22[1] = {
    { 0, 0, "Ieri sono uscito per fare la spesa\0ma indossavo le scarpe nei piedi\0sbagliati." },
};

ccEvMsgData pcMsg16_03[1] = {
    { 0, 0, "Sono uscito a mangiare e non\0riuscivo a decidere cosa ordinare,\0poi l'ho dimenticato..." },
};

ccEvMsgData pcMsg16_13[1] = {
    { 0, 0, "A volte dimentico la colazione,\0penso di compensare con il pranzo\0e finisco per non mangiare nulla." },
};

ccEvMsgData pcMsg16_23[2] = {
    { 0x1, 0, "Ascolta: io sono un gran\0romantico... Guardo il cielo\0d'estate pieno di..." },
    { 0, 0, "...fuochi artificiali e mi fermo\0per toccare i fiocchi di neve che\0turbinano nel cielo invernale...\0" },
};

ccEvMsgData pcMsg16_04[1] = {
    { 0, 0, "Hai mai perso il sonno cercando di\0ricordare qualcosa e poi hai\0dormito tutto il giorno?" },
};

ccEvMsgData pcMsg16_14[1] = {
    { 0, 0, "Certi uomini usano personaggi del\0sesso opposto, le donne lo fanno?" },
};

ccEvMsgData pcMsg16_24[1] = {
    { 0, 0, "Hai mai comprato la versione\0anamorfica di un DVD quando in\0realtà volevi la 16:9?" },
};

ccEvMsgData pcMsg16_05[1] = {
    { 0, 0, "Hai mai pensato di aver perso una\0lente a contatto e poi hai\0scoperto di averne 2 in un occhio?\0" },
};

ccEvMsgData pcMsg16_15[1] = {
    { 0, 0, "Appena sono uscito di casa ha\0iniziato a diluviare. Odio vivere." },
};

ccEvMsgData pcMsg16_25[1] = {
    { 0, 0, "Perché il pesce abbocca quando sto\0per rinunciare? È soltanto un\0mio problema?" },
};

ccEvMsgData pcMsg16_06[1] = {
    { 0, 0, "L'altro giorno ho ricevuto una\0bella lattina di succo d'arancia\0dal distributore automatico...\0" },
};

ccEvMsgData pcMsg16_16[1] = {
    { 0, 0, "L'ultima volta che sono andato in\0drogheria, ho messo per errore\0il gelato nel frigo." },
};

ccEvMsgData pcMsg16_26[1] = {
    { 0, 0, "Il naso ha iniziato a sanguinarmi\0quando mi stavo lavando i denti.\0Avresti dovuto vedere il bagno!" },
};

ccEvMsgData pcMsg16_07[1] = {
    { 0, 0, "Ti è successo di mangiare curry\0quando avevi cucinato la carne?\0...o sono io l'unico?" },
};

ccEvMsgData pcMsg16_17[1] = {
    { 0, 0, "Ho fatto un cenno a un taxi e un\0tizio dall'altra parte della\0strada mi ha risposto." },
};

ccEvMsgData pcMsg16_27[2] = {
    { 1, 0, "Come sono i tuoi capelli al\0mattino? Io devo sempre fare una\0doccia, altrimenti restano ritti!" },
    { 0, 0, "Quando mi sento come se avessi\0perso i capelli dietro la testa, è\0solo immaginazione, vero?" },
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
    { 0x100, 0, "Ciao! Hai preso un po' di\0confidenza con il gioco?" },
};

ccEvMsgData pcMsg17_10[1] = {
    { 0, 0, "Uhm... devo andare in bagno.\0Ci sentiamo dopo.\0\0" },
};

ccEvMsgData pcMsg17_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg17_01[2] = {
    { 0x1, 0, "Le parole chiave casuali sono\0utili, ma se non fai attenzione\0puoi finire in aree pericolose." },
    { 0, 0, "All'inizio è meglio usare le\0parole che controllano il livello.\0" },
};

ccEvMsgData pcMsg17_11[2] = {
    { 0x1, 0, "Hai degli animali domestici? Io ho\0un gatto ed è adorabile!" },
    { 0, 0, "...Oh no! Ho dimenticato di dargli\0da mangiare! Ciao!!" },
};

ccEvMsgData pcMsg17_21[1] = {
    { 0, 0, "Ho passato intere notti a giocare\0a questo gioco. Ormai, solo\0l'adrenalina mi tiene su." },
};

ccEvMsgData pcMsg17_02[2] = {
    { 0x1, 0, "Le parole chiave casuali sono\0utili, ma se non fai attenzione\0puoi finire in aree pericolose." },
    { 0, 0, "All'inizio è meglio usare le\0parole che controllano il livello.\0" },
};

ccEvMsgData pcMsg17_12[2] = {
    { 0x1, 0, "Hai degli animali? Io ho un gatto." },
    { 0, 0, "L'altro giorno stavo parlando con\0Meowman di gatti. Se hai una\0cattiva idea di me, parla con lui!" },
};

ccEvMsgData pcMsg17_22[1] = {
    { 0, 0, "Sto cercando di battere il record.\0" "48 ore ininterrotte. Non so però\0quanto riuscirò ancora a reggere." },
};

ccEvMsgData pcMsg17_03[1] = {
    { 0, 0, "A volte vedo qualcosa di strano\0nel cielo... Hai idea di cosa sia?" },
};

ccEvMsgData pcMsg17_13[1] = {
    { 0, 0, "Pazienza per il blocco del server,\0ma ho dovuto riavviare tutto e\0ricominciare da capo... Vabbeh..." },
};

ccEvMsgData pcMsg17_23[1] = {
    { 0, 0, "Per me era pesante giocare\0tutta la notte... ma \"The\0World\" è troppo divertente!" },
};

ccEvMsgData pcMsg17_04[1] = {
    { 0, 0, "Se vuoi usare delle armi potenti,\0hai bisogno di guadagnare dei\0livelli." },
};

ccEvMsgData pcMsg17_14[1] = {
    { 0, 0, "La gatta del mio vicino sembra\0trovare attraente il mio! Se\0avranno gattini, te ne darò uno." },
};

ccEvMsgData pcMsg17_24[1] = {
    { 0, 0, "Vorrei che in \"The World\" ci\0fossero dei gatti. I Grunty sono\0carini ma non amo i loro rutti. :)" },
};

ccEvMsgData pcMsg17_05[1] = {
    { 0, 0, "Salvare è una buona idea se il\0gatto preme il tasto RESET..." },
};

ccEvMsgData pcMsg17_28[1] = {
    { 0, 0, "I gatti sono così simpatici e\0caldi! Io dormo sempre con loro.\0Beh, non in estate." },
};

ccEvMsgData pcMsg17_29[1] = {
    { 0, 0, "La mia connessione sembra lenta.\0Credo che sia ora di prendere una\0connessione razzo o una lineare." },
};

ccEvMsgData pcMsg17_15[1] = {
    { 0, 0, "Salvare è una buona idea se il\0gatto preme il tasto RESET..." },
};

ccEvMsgData pcMsg17_30[2] = {
    { 0x1, 0, "Ti ho detto il nome del mio gatto?\0È Bon Soir François! Non è un nome\0elegante?\0" },
    { 0, 0, "Naturalmente lui è nato in\0Giappone, ma..." },
};

ccEvMsgData pcMsg17_31[1] = {
    { 0, 0, "Sono passato a una connessione\0razzo. Velocissima! 1 GB/secondo!" },
};

ccEvMsgData pcMsg17_07[1] = {
    { 0, 0, "Giocherò solo un'ora al giorno!\0...a partire da domani =)!" },
};

ccEvMsgData pcMsg17_17[2] = {
    { 1, 0, "Nekoski e io abbiamo parlato di\0gatti! È così buffo e divertente!" },
    { 0, 0, "Dice: \" Se ti piacciono i gatti,\0ti piaccio anche io?\" Non è buffo?" },
};

ccEvMsgData pcMsg17_27[2] = {
    { 1, 0, "Oh, ho comprato un gabinetto per\0gatti! Mi sembrava utile, ma...\0" },
    { 0, 0, "I gatti odiano l'acqua, così non\0lo usano! :-(\0\0\0\0\0\0\0\0\0\0" },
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
    { 0x100, 0, "Ehi, come va?\0\0\0" },
};

ccEvMsgData pcMsg18_10[1] = {
    { 0, 0, "Ho dei problemi a scrivere la mia\0nuova canzone. Non trovo le rime\0giuste. Ci penserò su un po'." },
};

ccEvMsgData pcMsg18_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg18_01[1] = {
    { 0, 0, "All'inizio è meglio fare scorta di\0pergamene, perché non hai molte\0abilità." },
};

ccEvMsgData pcMsg18_11[1] = {
    { 0, 0, "Ho iniziato a cantare rap. È un\0ottimo modo per rilassarsi. Prova!" },
};

ccEvMsgData pcMsg18_21[1] = {
    { 0, 0, "Ho vissuto in Russia per un anno.\0So parlare un po' di russo, un\0giorno te lo insegno." },
};

ccEvMsgData pcMsg18_02[1] = {
    { 0, 0, "Salvare spesso al Registro dati è\0un'idea sensata. Oh ca22o! Ho del\0lavoro a casa!" },
};

ccEvMsgData pcMsg18_12[2] = {
    { 0x1, 0, "Ma sono un principiante, così non\0mi lasciano fare scratch o usare\0i giradischi." },
    { 0, 0, "Cosa? Rapper e DJ sono due cose\0diverse?!" },
};

ccEvMsgData pcMsg18_22[2] = {
    { 0x1, 0, "Ecco la parola russa del giorno.\0Vodka. Come ti sembra?" },
    { 0, 0, "È difficile trovare qualcosa di\0più russo." },
};

ccEvMsgData pcMsg18_03[2] = {
    { 0x1, 0, "Ieri ho fatto amicizia con questo\0Kikurin e ho scoperto che era\0DAVVERO un mio amico!\0\0\0" },
    { 0, 0, "Non è buffo?" },
};

ccEvMsgData pcMsg18_13[1] = {
    { 0, 0, "Stavo cantando rap perché il\0server era chiuso. Mi chiamo\0Borscht, scrivimi due righe.\0" },
};

ccEvMsgData pcMsg18_23[2] = {
    { 0x1, 0, "Ecco la parola russa del giorno.\0Gorbaciov. Che te ne pare?" },
    { 0, 0, "Sembra totalmente russa." },
};

ccEvMsgData pcMsg18_04[1] = {
    { 0, 0, "Il mio gruppo preferito si sta\0sciogliendo. Lasciami in pace...\0" },
};

ccEvMsgData pcMsg18_28[1] = {
    { 0, 0, "TOSHIKI, grazie per i sogni!" },
};

ccEvMsgData pcMsg18_29[1] = {
    { 0, 0, "Mi spiace che gli HEX si sciolgano\0ma va bene. Grazie per i ricordi." },
};

ccEvMsgData pcMsg18_14[1] = {
    { 0, 0, "Il mio gruppo preferito si sta\0sciogliendo. Lasciami in pace...\0" },
};

ccEvMsgData pcMsg18_30[1] = {
    { 0, 0, "Amo tutte le loro canzoni, ma la\0migliore è \"Pioggia silenziosa\".\0È un capolavoro." },
};

ccEvMsgData pcMsg18_31[1] = {
    { 0, 0, "Per la depressione, non ho toccato\0cibo per tre giorni! Ma ora mi\0sento bene." },
};

ccEvMsgData pcMsg18_06[1] = {
    { 0, 0, "Il mio amico si trasferisce...\0Avevamo appena iniziato..." },
};

ccEvMsgData pcMsg18_16[2] = {
    { 1, 0, "I miei amici mi hanno chiesto di\0venire a vederli allenare, così\0ho accettato, ma sedevano nel buio" },
    { 0, 0, "e basta. Appena dentro, ho sentito\0un suono senza corpo! Che paura." },
};

ccEvMsgData pcMsg18_26[2] = {
    { 1, 0, "Voglio un cappello come Tetsuya\0degli Oregon Ash, ma non ho soldi.\0" },
    { 0, 0, "Voglio dire, non posso indossarne\0uno dell'anno scorso!" },
};

ccEvMsgData pcMsg18_07[1] = {
    { 0, 0, "La rete è fantastica! Posso\0incontrare qui il mio amico, anche\0se vive lontanissimo!" },
};

ccEvMsgData pcMsg18_17[2] = {
    { 1, 0, "Mi ha chiamato Tetsuya perché mi\0vuole negli Oregon Ash!" },
    { 0, 0, "È stupendo! Diventerò grande, te\0lo dico io!" },
};

ccEvMsgData pcMsg18_27[2] = {
    { 1, 0, "Ho iniziato ad allevare una\0capretta, ma i miei amici ridono!" },
    { 0, 0, "Non riescono a cogliere la\0bellezza di questa cosa!\0\0\0" },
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
    { 0x100, 0, "Eh eh eh." },
};

ccEvMsgData pcMsg19_10[2] = {
    { 0x1, 0, "Eh eh eh. Ora, come li potrò\0sfruttare, la prossima volta?" },
    { 0, 0, "Ehi! Non origliare! Ci sto\0ancora lavorando su!\0\0" },
};

ccEvMsgData pcMsg19_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg19_01[1] = {
    { 0, 0, "Ho sentito che vagando da queste\0parti aumenta la capacità\0difensiva, eh eh eh.\0" },
};

ccEvMsgData pcMsg19_11[1] = {
    { 0, 0, "Il ponte di Mac Anu è piuttosto\0vecchio, quindi c'è il rischio di\0cadere. Attenzione quando passi..." },
};

ccEvMsgData pcMsg19_21[2] = {
    { 0x1, 0, "Ehi, ma quello non è Balmung?\0\0\0" },
    { 0, 0, "Hai guardato! Ah ah, che idiota!\0\0" },
};

ccEvMsgData pcMsg19_02[1] = {
    { 0, 0, "Ho sentito che vagando da queste\0parti aumenta la capacità\0di attacco, eh eh eh." },
};

ccEvMsgData pcMsg19_12[2] = {
    { 0x1, 0, "Tantissime persone ti mentiranno.\0I novizi subiscono molti scherzi.\0" },
    { 0, 0, "Ehi, anche tu dovresti fare\0attenzione, sai?" },
};

ccEvMsgData pcMsg19_22[1] = {
    { 0, 0, "Ehi, ho visto 10.000 MO a terra in\0un vicolo. Davvero, vai a dare\0un'occhiata!" },
};

ccEvMsgData pcMsg19_03[1] = {
    { 0, 0, "Ho sentito che vagando da queste\0parti aumenta il numero massimo\0di PE, eh eh eh." },
};

ccEvMsgData pcMsg19_13[1] = {
    { 0, 0, "Ehi, sapevi che se il tuo gruppo\0muore nel territorio, devi portare\0la sua terra a casa?" },
};

ccEvMsgData pcMsg19_23[1] = {
    { 0, 0, "Ehi, sono solo voci, ma\0\"The World\" verrà chiuso\0verso la fine del mese.\0" },
};

ccEvMsgData pcMsg19_04[1] = {
    { 0, 0, "Ho sentito che vagando da queste\0parti, si può trovare una porta\0segreta, eh eh eh.\0" },
};

ccEvMsgData pcMsg19_25[2] = {
    { 0x1, 0, "Sai dov'è l'ingresso del dungeon\0dei territori con i funghi?" },
    { 0, 0, "Quella cosa in effetti è viva e\0a volte ti può mangiare!\0Eh eh eh." },
};

ccEvMsgData pcMsg19_26[2] = {
    { 0x1, 0, "Detto fra noi, non sono un essere\0umano. Sto facendo ricerche sui\0terrestri attraverso questo gioco." },
    { 0, 0, "È vero! Voialtri siete così\0diffidenti... Eh eh eh." },
};

ccEvMsgData pcMsg19_14[1] = {
    { 0, 0, "Ho sentito che vagando da queste\0parti, si riceve altro denaro.\0Eh eh eh." },
};

ccEvMsgData pcMsg19_27[2] = {
    { 0x1, 0, "Hai presente il territorio con il\0gigante sommerso? Quello con le\0dita che si muovono." },
    { 0, 0, "Se ti avvicini troppo, a volte\0afferra il tuo Grunty e lo mangia!" },
};

ccEvMsgData pcMsg19_28[2] = {
    { 0x1, 0, "Prendi tutte le tue amiche e\0portale a \x83\xA6 Imbarazzante Precluso\0Vergine!" },
    { 0, 0, "Laggiù, i loro abiti diventeranno\0trasparenti! Eh eh eh." },
};

ccEvMsgData pcMsg19_24[1] = {
    { 0, 0, "Ho sentito che vagando da queste\0parti, sprechi il tuo tempo,\0eh eh eh." },
};

ccEvMsgData pcMsg19_29[1] = {
    { 0, 0, "Sposta il puntatore sul menu delle\0abilità e premi Giù, Su, Destra,\0Sinistra per usare Sabbath! Eh eh." },
};

ccEvMsgData pcMsg19_30[1] = {
    { 0, 0, "Il virus ha corrotto i dati e non\0si può più salvare! Torno di nuovo\0al livello 1!" },
};

ccEvMsgData pcMsg19_05[1] = {
    { 0, 0, "Ho sentito che vagando da queste\0parti aumenta la capacità\0difensiva, eh eh eh.\0" },
};

ccEvMsgData pcMsg19_31[2] = {
    { 0x1, 0, "La \"Chiave del Tramonto\" è in\0\x83\xB6 Flaccido Deludente Paradiso!" },
    { 0, 0, "Non dirlo a nessuno! Eh eh eh!\0\0" },
};

ccEvMsgData pcMsg19_32[2] = {
    { 0x1, 0, "\"The World\" è un mondo online\0finto, dove tutti tranne te sono\0dei PNG." },
    { 0, 0, "Per esempio, io ripeto sempre le\0stesse cose, giusto?\0Eh eh eh.\0" },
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
    { 0x100, 0, "Ehi, ehi, ehi, come va?" },
};

ccEvMsgData pcMsg20_10[1] = {
    { 0, 0, "Ehi, ehi, ehi, mi dai fastidio.\0Devi proprio parlarmi adesso?" },
};

ccEvMsgData pcMsg20_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg20_01[1] = {
    { 0, 0, "Ehi, ehi, ehi, cosa preferisci,\0curry o ramen?\0\0" },
};

ccEvMsgData pcMsg20_11[1] = {
    { 0, 0, "Ehi, ehi, ehi, preferisci il pane\0o il riso?" },
};

ccEvMsgData pcMsg20_21[2] = {
    { 0x1, 0, "Ehiehiehiehiehiehiehiehiehi\0Ehiehiehiehiehiehiehiehiehi\0Ehiehiehiehiehiehiehiehiehi" },
    { 0, 0, "Allora, quante volte ho detto\0\"ehi\"?" },
};

ccEvMsgData pcMsg20_02[1] = {
    { 0, 0, "Ehi, ehi, ehi, hai visto uno\0strano oggetto nel cielo?" },
};

ccEvMsgData pcMsg20_12[1] = {
    { 0, 0, "Ehi, ehi, ehi, ehi! Non c'è un\0tipo fastidioso che continua a\0farti domande?" },
};

ccEvMsgData pcMsg20_22[1] = {
    { 0, 0, "Ehi, ehi, ehi, ehi! Ti piaccio o\0mi detesti?\0\0" },
};

ccEvMsgData pcMsg20_03[1] = {
    { 0, 0, "Ehi, ehi, ehi, ho sentito un\0suono strano. Sai che cosa può\0essere?" },
};

ccEvMsgData pcMsg20_13[1] = {
    { 0, 0, "Ehi, ehi, ehi, ehi! Ti sto\0dando fastidio?" },
};

ccEvMsgData pcMsg20_23[1] = {
    { 0, 0, "Ehi, ehi, ehi, ehi! Oppure tu, tu\0tu, tu! Quale preferisci?" },
};

ccEvMsgData pcMsg20_04[1] = {
    { 0, 0, "Ehi, ehi, ehi, sono secoli che non\0tocco questo gioco e poi mi\0rimproverano perché gioco troppo." },
};

ccEvMsgData pcMsg20_14[2] = {
    { 1, 0, "Ehi, ehi, ehi..." },
    { 0, 0, "...aspetta, cosa volevo chiedere?" },
};

ccEvMsgData pcMsg20_24[1] = {
    { 0, 0, "Ehi, ehi, ehi, è vero che i\0giapponesi mangiano solo sushi e\0gli americani solo bistecche?" },
};

ccEvMsgData pcMsg20_05[1] = {
    { 0, 0, "Ehi, ehi, ehi, ti sei mai fatto\0sovrascrivere i dati da qualcuno?" },
};

ccEvMsgData pcMsg20_15[1] = {
    { 0, 0, "Ehi, ehi, ehi, hai mai fatto\0mangiare i tuoi avanzi a qualche\0membro della tua famiglia?" },
};

ccEvMsgData pcMsg20_25[1] = {
    { 0, 0, "Ehi, ehi, ehi, è vero che l'occhio\0del ciclone ha 10/10 di visus?" },
};

ccEvMsgData pcMsg20_06[1] = {
    { 0, 0, "Ehi, ehi, ehi, hai saputo del\0blocco del server?" },
};

ccEvMsgData pcMsg20_16[2] = {
    { 1, 0, "Ehi, ehi, ehi, dammelo! Dammelo!" },
    { 0, 0, "Aspetta. Ho dimenticato cos'era." },
};

ccEvMsgData pcMsg20_26[1] = {
    { 0, 0, "Ehi, ehi, ehi, lascia perdere. Non\0sembri troppo affidabile." },
};

ccEvMsgData pcMsg20_07[1] = {
    { 0, 0, "Ehi, ehi, ehi, sui cibi fritti tu\0metti salsa di soia o piccante?" },
};

ccEvMsgData pcMsg20_17[1] = {
    { 0, 0, "Ehi, ehi, ehi, che cosa vuoi?\0\0\0\0\0\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg20_27[2] = {
    { 1, 0, "Trova Waldo!" },
    { 0, 0, "Ehi, ehi, ehi, ehi, ehi, ehi, ehi,\0ehi, ehi, ehi, ehi, ehi, ehi, ehi,\0ehi, ehi, ehi, ehi, ehi, ehi, ehi." },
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
    { 0x100, 0, "Uhm... ci siamo già incontrati?\0" },
};

ccEvMsgData pcMsg21_10[1] = {
    { 0, 0, "Uhm... Ma tu chi sei? Ho il tuo\0nome sulla punta della lingua. Va\0beh, mi verrà in mente." },
};

ccEvMsgData pcMsg21_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg21_01[1] = {
    { 0, 0, "Uccidere nemici deboli non serve a\0molto per guadagnare PE." },
};

ccEvMsgData pcMsg21_11[2] = {
    { 0x1, 0, "Mi spiace, tendo a ricordare poco.\0Mi ricorderò, abbi pazienza.\0\0" },
    { 0, 0, "Ah, ci siamo incontrati dal vivo?\0" },
};

ccEvMsgData pcMsg21_21[2] = {
    { 0x1, 0, "Dopo aver giocato troppo, il collo\0ha iniziato a farmi male. Mia\0madre mi dice di smettere." },
    { 0, 0, "Ma non succederà mai." },
};

ccEvMsgData pcMsg21_02[1] = {
    { 0, 0, "Controlla spesso il Forum." },
};

ccEvMsgData pcMsg21_12[2] = {
    { 0x1, 0, "Ehi, tu sei Yoshida, vero? Sono\0sempre così, non prenderla come un\0fatto personale, va bene?\0" },
    { 0, 0, "Mi spiace per averti piantato in\0asso prima. ...di' qualcosa." },
};

ccEvMsgData pcMsg21_22[2] = {
    { 0x1, 0, "Un momento! Oh no, la mia schiena!\0Mi fa di nuovo male la schiena!" },
    { 0, 0, "Bah, che schifo..." },
};

ccEvMsgData pcMsg21_03[1] = {
    { 0, 0, "Dovresti essere cordiale con i\0giocatori a cui ti vuoi unire." },
};

ccEvMsgData pcMsg21_13[2] = {
    { 1, 0, "Mmm... Potrebbe non essere una\0buona idea avere troppi amici...\0Non ricordo più chi sono..." },
    { 0, 0, "Oh spiacente. Ma sembra che tu non\0abbia molti amici, sai?" },
};

ccEvMsgData pcMsg21_23[2] = {
    { 0x1, 0, "In questi giorni, la schiena mi\0sta facendo soffrire. Spero che\0non sia qualche malattia..." },
    { 0, 0, "Mi conviene fare attenzione e non\0sforzarmi...\0\0" },
};

ccEvMsgData pcMsg21_04[1] = {
    { 0, 0, "Ho sentito che apriranno i server\0oltre al \x83\xA9.\0\0" },
};

ccEvMsgData pcMsg21_28[2] = {
    { 0x1, 0, "Ehi, che tempismo! Non mi hai reso\0le 3.000 MO che ti avevo prestato\0l'altro giorno!" },
    { 0, 0, "Cosa? Non sei tu? Mmm... non le\0dovevo prestare a un maschio. Non\0ricordo mai i nomi maschili." },
};

ccEvMsgData pcMsg21_29[2] = {
    { 0x1, 0, "L'altro giorno ho comprato una\0nuova auto! È europea! Wow!" },
    { 0, 0, "Ma il volante si trova a destra.\0Quindi si dovrebbe guidare tenendo\0la sinistra, vero?" },
};

ccEvMsgData pcMsg21_14[1] = {
    { 0, 0, "Ho sentito che apriranno i server\0oltre al \x83\xA9.\0\0" },
};

ccEvMsgData pcMsg21_30[2] = {
    { 0x1, 0, "Gli unici personaggi maschili che\0ricordo sono Balmung e Orca.\0\0" },
    { 0, 0, "Cosa? Non è il suo nome? Chi se ne\0importa. Non conta." },
};

ccEvMsgData pcMsg21_31[2] = {
    { 0x1, 0, "L'altro giorno giravo in auto al\0porto con questa ragazza che ho\0appena conosciuto." },
    { 0, 0, "Andava tutto benissimo, finché\0siamo rimasti a secco. Lei non\0era affatto entusiasta." },
};

ccEvMsgData pcMsg21_06[1] = {
    { 0, 0, "Conosco il gioco. È pericoloso.\0" },
};

ccEvMsgData pcMsg21_16[2] = {
    { 1, 0, "Ma sì! Tu sei Nishikawa, vero?\0Continui sempre a comprare quelle\0stupide carte di scambio?" },
    { 0, 0, "Cosa? Non sei Nishikawa? Oh, anche\0l'altro giorno ti avevo preso per\0qualcun altro! Mi spiace!" },
};

ccEvMsgData pcMsg21_26[2] = {
    { 1, 0, "Mi spiace, ho una pessima memoria\0per le facce delle persone.\0All'ultima riunione..." },
    { 0, 0, "...il mio insegnante è venuto da\0me e mi ha detto: \"Ma tu chi sei?\"\0Poverino, aveva una faccia triste." },
};

ccEvMsgData pcMsg21_07[1] = {
    { 0, 0, "Ho sentito che il gioco continua\0anche quando l'hai finito." },
};

ccEvMsgData pcMsg21_17[2] = {
    { 1, 0, "In questi giorni dimentico proprio\0tutto. Perfino come mi chiamo." },
    { 0, 0, "No, sul serio. Chi sono io?" },
};

ccEvMsgData pcMsg21_27[2] = {
    { 1, 0, "Ricordo i nomi delle ragazze. Meg,\0Yuki, Shoko, Kana, Sayaka... li\0ricordo tutti bene!" },
    { 0, 0, "Ehi! Tu sei l'altro personaggio di\0Kaori, vero? Hai la stessa voce.\0Cosa? No? Mmmmm..." },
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
    { 0x100, 0, "Ehilà, vuoi sapere una cosa?" },
};

ccEvMsgData pcMsg22_10[1] = {
    { 0, 0, "Ti piace la prospettiva Hirami?\0La prossima volta che ci vediamo\0avrò qualcos'altro. Ti va?" },
};

ccEvMsgData pcMsg22_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg22_01[1] = {
    { 0, 0, "Il numero di oggetti che puoi\0trasportare è limitato, è meglio\0depositarli al Rifugio dell'Elfo." },
};

ccEvMsgData pcMsg22_11[1] = {
    { 0, 0, "Se vuoi risparmiare, devi vendere\0i tuoi oggetti." },
};

ccEvMsgData pcMsg22_21[1] = {
    { 0, 0, "Hirami dice di stare attenti ai\0giocatori strani nel territorio.\0Attenzione a ciò che ti circonda." },
};

ccEvMsgData pcMsg22_02[2] = {
    { 0x1, 0, "Se cambi equipaggiamento, cambiano\0anche le tue abilità." },
    { 0, 0, "Ti conviene tenere d'occhio le\0abilità, non i parametri, quando\0scegli nuovo equipaggiamento." },
};

ccEvMsgData pcMsg22_12[1] = {
    { 0, 0, "Ho sentito parlare di un oggetto\0raro, lo \"Hyakkidouran\". Che\0lingua è? Mi piace molto!" },
};

ccEvMsgData pcMsg22_22[2] = {
    { 0x1, 0, "Hirami crede che il giocatore di\0nome Wing sia molto strano. Il\0suo consiglio? Stare alla larga." },
    { 0, 0, "Stavo anche parlando a Cima... È\0successo in trance. Siamo davvero\0due tipi strambi!\0" },
};

ccEvMsgData pcMsg22_03[1] = {
    { 0, 0, "Ho sentito che esiste una magia\0per evocare un Folletto gigante.\0" },
};

ccEvMsgData pcMsg22_13[2] = {
    { 0x1, 0, "La versione giapponese di \"The\0World\" è ancora la 2.75." },
    { 0, 0, "Immagino che le patch per altri\0paesi escano un po' più tardi.\0\0" },
};

ccEvMsgData pcMsg22_23[2] = {
    { 0x1, 0, "Secondo l'indagine di Hirami, sono\0state estratte onde velenose da\0Henako!" },
    { 0, 0, "Pensa un po'!\0\0\0" },
};

ccEvMsgData pcMsg22_04[1] = {
    { 0, 0, "Esistono degli oggetti chiamati\0\"Libri\", che possono migliorare\0permanentemente il tuo stato." },
};

ccEvMsgData pcMsg22_28[2] = {
    { 0x1, 0, "Da qualche parte, esiste un'arma\0chiamata \"Anime gemelle\"." },
    { 0, 0, "Suppongo che sia per Due lame, per\0via del \"gemelle\".\0\0" },
};

ccEvMsgData pcMsg22_29[2] = {
    { 0x1, 0, "Non voglio che TASK mi batta come\0informatore!\0\0" },
    { 0, 0, "Le sue informazioni sono tutte\0fasulle! Io voglio dire la verità!" },
};

ccEvMsgData pcMsg22_30[1] = {
    { 0, 0, "Certi Grunty adulti hanno oggetti\0pessimi, ma altri hanno quelli\0rari." },
};

ccEvMsgData pcMsg22_31[2] = {
    { 0x1, 0, "Ho sentito che il leggendario\0\"Grunty d'oro\" esiste davvero!" },
    { 0, 0, "Volevo tenere il segreto, ma come\0informatore devo dire queste\0cose alla gente.\0" },
};

ccEvMsgData pcMsg22_32[1] = {
    { 0, 0, "Bell è strana. Ho l'impressione\0che sia un'attrice o comunque un\0personaggio famoso." },
};

// Unused
ccEvMsgData pcMsg22_05[1];
ccEvMsgData pcMsg22_15[1];
ccEvMsgData pcMsg22_25[1];

ccEvMsgData pcMsg22_06[1] = {
    { 0, 0, "Ho sentito che esiste un oggetto\0chiamato \"Dame assassine\"." },
};

ccEvMsgData pcMsg22_16[1] = {
    { 0, 0, "Ho sentito che se raccogli un\0gruppo di oggetti, puoi evocare\0qualcosa! Ed è pure carino!" },
};

ccEvMsgData pcMsg22_26[2] = {
    { 1, 0, "Dal mio punto di vista, M-78 è\0uno schifoso bugiardo." },
    { 0, 0, "Ho quasi creduto che venisse\0davvero da un altro pianeta." },
};

ccEvMsgData pcMsg22_07[1] = {
    { 0, 0, "Il creatori del gioco sono davvero\0contenti che tu abbia giocato\0tanto a lungo.\0" },
};

ccEvMsgData pcMsg22_17[1] = {
    { 0, 0, "Ho sentito che stanno sviluppando\0nuove classi!\0" },
};

ccEvMsgData pcMsg22_27[2] = {
    { 1, 0, "Ho sentito che qualcuno ha un'arma\0che evoca un \"Guerriero ferito\"." },
    { 0, 0, "Pare che ci sia stata una grossa\0esplosione. Terribile, vero?\0" },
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
    { 0x100, 0, "Oh, sì! Avanti! Forza!" },
};

ccEvMsgData pcMsg23_10[1] = {
    { 0, 0, "Henako è stanca... Henako non ha\0più energia. Ora di dormire per\0Henako. Buonanotte, dice Henako." },
};

ccEvMsgData pcMsg23_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg23_01[1] = {
    { 0, 0, "Sei un vero gentiluomo. I tuoi\0ormoni sono carichi? Mi stai\0riscaldando!" },
};

ccEvMsgData pcMsg23_11[1] = {
    { 0, 0, "Sono Henako, la dea dell'amore!\0" },
};

ccEvMsgData pcMsg23_21[1] = {
    { 0, 0, "Lallallallallà lallallallallà\0lallallallallà" },
};

ccEvMsgData pcMsg23_02[1] = {
    { 0, 0, "Io sto, come dire, captando una\0forte aura da te." },
};

ccEvMsgData pcMsg23_12[2] = {
    { 0x1, 0, "Lascia che tocchi con il raggio\0dell'amore di Henako coloro che\0percorrono quel sentiero." },
    { 0, 0, "Vedi? Senti l'amore, ora?" },
};

ccEvMsgData pcMsg23_22[1] = {
    { 0, 0, "Tu! Identificati in 16 caratteri\0o meno!" },
};

ccEvMsgData pcMsg23_03[1] = {
    { 0, 0, "Come dire, io sto attenta a queste\0insolite vibrazioni, ma tu... Tu\0hai qualcos'altro." },
};

ccEvMsgData pcMsg23_13[2] = {
    { 0x1, 0, "Toccami e rimarrai bruciato. Io\0sono calda, rovente! Io SONO la\0bomba Henako 2002!" },
    { 0, 0, "Eeeehi! Stai bene? Chi farebbe mai\0una cosa simile?\0\0" },
};

ccEvMsgData pcMsg23_23[2] = {
    { 0x1, 0, "Sono così felice! Ecco il padre di\0Henako! \"Così, tu sei il suo\0ragazzo\"." },
    { 0, 0, "Papà, va bene se ci sposiamo\0stasera? \"OK\". Figataaaa!!!\0Grazie, papà!" },
};

ccEvMsgData pcMsg23_04[1] = {
    { 0, 0, "Ehi, sai cosa vuol dire \x83\xA9? Credo\0che abbia qualcosa a che vedere\0con il cosmo!\0" },
};

ccEvMsgData pcMsg23_28[2] = {
    { 0x1, 0, "Tu sei il paziente? I tuoi sintomi\0sono brutti, quindi credo che ti\0dovremo portare in chirurgia." },
    { 0, 0, "Apritegli il torace! Il tuo cuore\0è carino! Iniettategli Henamina C!\0Se ti piace Henako, va tutto bene!" },
};

ccEvMsgData pcMsg23_29[2] = {
    { 0x1, 0, "Un deux trois? Oh no! I miei piedi\0stanno cedendo! Reggimi!" },
    { 0, 0, "Tu! Mi hai messo qualcosa nelle\0scarpe! Ora posso ballare! Sì!\0\0" },
};

ccEvMsgData pcMsg23_30[1] = {
    { 0, 0, "L'ultimo blocco del server è stato\0causato dalle mie vibrazioni\0amplificate! Hai capito?" },
};

ccEvMsgData pcMsg23_31[2] = {
    { 0x1, 0, "Eccoti servito! Una Henako fresca!\0Condita con essenza d'amore!\0" },
    { 0, 0, "Gli ingredienti sono fantastici!\0Puoi mangiarla così com'è!" },
};

ccEvMsgData pcMsg23_32[2] = {
    { 0x1, 0, "Tuu tuu! Parte il treno di Henako!\0Ultima fermata, il tuo cuore!" },
    { 0, 0, "Non prenderlo, e diverse persone\0moriranno! Naturalmente è un treno\0e quindi morirai anche tu." },
};

// Unused
ccEvMsgData pcMsg23_05[1];
ccEvMsgData pcMsg23_15[1];
ccEvMsgData pcMsg23_25[1];

ccEvMsgData pcMsg23_06[1] = {
    { 0, 0, "Hacker e rockettari. Oh, sono vivi\0e tutt'altro che schivi!" },
};

ccEvMsgData pcMsg23_16[2] = {
    { 1, 0, "Festival di Henako! Ehi, tu! Vieni\0e balla!" },
    { 0, 0, "Canzone di Henako! Hena~ Hena~\0(bip!) Canzone Hena~ e Hena!" },
};

ccEvMsgData pcMsg23_26[2] = {
    { 1, 0, "Benvenuto al primo Gran Premio di\0Henako! Guarda quel pazzesco\0tornante! Una maledizione di Hena?" },
    { 0, 0, "Oh no! Svegliati! Svegliati con un\0bacio di Henako!" },
};

ccEvMsgData pcMsg23_07[2] = {
    { 0x1, 0, "La vibrazione sembra sparita. Ora\0sono una ragazza normale.%9%A\0" },
    { 0, 0, "Ma senza questa vibrazione,\0l'aura del cosmo è indebolita e ci\0sono io che ti voglio! Bacio!" },
};

ccEvMsgData pcMsg23_17[2] = {
    { 0x1, 0, "Ehi, tu! Vieni a farti leggere il\0futuro da Henako!" },
    { 0, 0, "Lo vedi? Io lo vedo! Vedo te e\0Henako innamorati!" },
};

ccEvMsgData pcMsg23_27[2] = {
    { 0x1, 0, "Preso Henamon! Henapi (b. lv. 5)\0Attacchi: Vibra Hena, Presa Hena." },
    { 0, 0, "Ti attaccherò con la Vibra Hena e\0ti prenderò con la Presa Hena!" },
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
    { 0x100, 0, "..........\0...5PIACENTE....\0St4v0 p3n5and0 a una c054.." },
};

ccEvMsgData pcMsg24_10[1] = {
    { 0, 0, "MMM... S4i? R135c1 a la5c1arm1\0" "1n pac3 per un p0'? N0n r135c0 a\0c0nc3ntr4rm1 s3 c'è g3nt3." },
};

ccEvMsgData pcMsg24_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg24_01[1] = {
    { 0, 0, "Da quanto tempo giochi a questo\0gioco?" },
};

ccEvMsgData pcMsg24_11[1] = {
    { 0, 0, "Cosa? Che cosa vuoi?" },
};

ccEvMsgData pcMsg24_21[2] = {
    { 0x1, 0, "Uh... Aspetta un momento... Uhm...\0ho dimenticato quello che volevo\0dire!" },
    { 0, 0, "Aspetta, non parlarmi ora. Quello\0che volevo dire mi verrà in mente.\0Dammi solo un momento." },
};

ccEvMsgData pcMsg24_02[1] = {
    { 0, 0, "Una volta ho sentito una voce\0molto brutta sul gioco... Spero\0che sia solo una voce...\0" },
};

ccEvMsgData pcMsg24_12[1] = {
    { 0, 0, "Vuoi sapere come trovare oggetti?\0Non è difficile. Usa la testa." },
};

ccEvMsgData pcMsg24_22[2] = {
    { 0x1, 0, "Uh... aspetta un momento... uhm...\0Ho dimenticato cosa volevo dire!" },
    { 0, 0, "Oh sì, ora ricordo! Riguarda\0l'oggetto. Uh... credo...\0\0" },
};

ccEvMsgData pcMsg24_03[1] = {
    { 0, 0, "Quel rumore... È..." },
};

ccEvMsgData pcMsg24_13[1] = {
    { 0, 0, "OK, ora ci sono. Cavoli, questo\0gioco è davvero instabile." },
};

ccEvMsgData pcMsg24_23[2] = {
    { 0x1, 0, "Oh, OK! Ci sono..." },
    { 0, 0, "Ma aspetta... No, non può essere!\0\0" },
};

ccEvMsgData pcMsg24_04[1] = {
    { 0, 0, "Il server chiuso si è riaperto...\0Spero di essere soltanto io..." },
};

ccEvMsgData pcMsg24_14[2] = {
    { 1, 0, "Il server \x83\xA9 riapre senza nessuna\0vera spiegazione sui problemi." },
    { 0, 0, "Ho idea che stiano nascondendo\0qualcosa agli utenti da quando il\0server si è bloccato." },
};

ccEvMsgData pcMsg24_24[2] = {
    { 1, 0, "Ho pubblicato sul mio sito la mia\0opinione sui problemi attuali.\0Vai a leggerla.\0" },
    { 0, 0, "L'URL è http://www.big_a ...\0Eh? Oh, spiacente, è stato solo un\0momento, te lo dirò dopo." },
};

ccEvMsgData pcMsg24_05[1] = {
    { 0, 0, "La rete è piena di voci...\0Ma mi preoccupa lo stesso..." },
};

ccEvMsgData pcMsg24_15[2] = {
    { 1, 0, "Mmm... Mi domando..." },
    { 0, 0, "Mi sembra che stiano aprendo\0nuovi server per nascondere i\0problemi." },
};

ccEvMsgData pcMsg24_25[2] = {
    { 1, 0, "Il sito Web di cui ti parlavo\0l'altro giorno è sparito." },
    { 0, 0, "Usavo un sito di hosting gratuito,\0ma è andato offline. Credo che le\0cose non vadano mai come vuoi." },
};

ccEvMsgData pcMsg24_06[1] = {
    { 0, 0, "L'4nnunc10 d3774 CC... H4 53n50 m4\0m1 s3m8r4 un p0' tr0pp0 c0m0d0\0p3r l0r0." },
};

ccEvMsgData pcMsg24_16[2] = {
    { 1, 0, "cc c0Rp., h4Ck3R, viRu5, 4\0\"7h3 W0R1d\". C'3' qu47c054\0d1 57r4n0 5u qu3570 g10c0!" },
    { 0, 0, "M4 n0n h0 1d34 d1 ch3 c054 s14!\0" },
};

ccEvMsgData pcMsg24_26[2] = {
    { 1, 0, "Eh? C05' 3r4? Acc1d3n71, l'h0\0d1m3n71c470! Av4n71, c05'3r4?" },
    { 0, 0, "Oh s1'! D0m4n1 u5c1r4nn0 l3 nu0v3\0f0t0 di yuk4!!!" },
};

ccEvMsgData pcMsg24_07[1] = {
    { 0, 0, "5t0 p3n54nd0 d1 5cr1v3r3 un\0r0m4nz0 r34l1574 5u c10' ch3 3'\0" "5ucc3550 in \"7h3 W0r1d\"." },
};

ccEvMsgData pcMsg24_17[2] = {
    { 1, 0, "H0 r4gg1un70 un4 c0nc7u510n3 5u1\0c0m4 3 5ugl1 3rr0r1." },
    { 0, 0, "N0n c4p15c0 1 d3774gl1 d1 7u77a\0qu3574 570r14!!!!111" },
};

ccEvMsgData pcMsg24_27[2] = {
    { 1, 0, "Eh? C05' 3r4? Acc1d3n71, l'h0\0d1m3n71c470! Av4n71, c05'3r4?" },
    { 0, 0, "UHM... Oh, 5ì! 0gg1 m14 m0gl13\0c0mp13 gl1 4nn1! 53 l0 d1m3n71c0\0m1 ucc1d3!!!11!!" },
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
    { 0x100, 0, "Oh, salve!" },
};

ccEvMsgData pcMsg25_10[2] = {
    { 0x1, 0, "Ehi, riesci a non guardarmi con\0quegli occhi da cucciolo?" },
    { 0, 0, "Per quello che vale, credo che i\0geni siano un po'\0matti... ah ah ah." },
};

ccEvMsgData pcMsg25_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg25_01[1] = {
    { 0, 0, "Ho giocato a questo gioco per\0molto tempo, ma è come altri GDR.\0È un vero GDR?" },
};

ccEvMsgData pcMsg25_11[2] = {
    { 0x1, 0, "Tutti apprezzano la stabilità. I\0GDR, la società, tutto è sempre\0rimasto uguale." },
    { 0, 0, "Ecco perché piace alla gente.\0\0\0" },
};

ccEvMsgData pcMsg25_21[1] = {
    { 0, 0, "C'è troppa pace. Dobbiamo soltanto\0accettarlo e vivere così? Oppure\0vogliamo seguire regole nostre?" },
};

ccEvMsgData pcMsg25_02[1] = {
    { 0, 0, "Se non succede niente altro nel\0gioco, credo che ne starò fuori\0per un po'. Peccato..." },
};

ccEvMsgData pcMsg25_12[1] = {
    { 0, 0, "Non serve una rivoluzione, ma se\0si ha paura di cambiare, come si\0può evolvere e progredire?" },
};

ccEvMsgData pcMsg25_22[1] = {
    { 0, 0, "In cosa credi? Io dico: segui\0il tuo istinto." },
};

ccEvMsgData pcMsg25_03[1] = {
    { 0, 0, "Non sapevo che ci fosse un evento\0nascosto come quello! Il gioco\0sembra più profondo del previsto." },
};

ccEvMsgData pcMsg25_13[1] = {
    { 0, 0, "Penso che succederà qualcosa.\0Scorrerà del sangue. Fidati di me.\0Niente dolore, niente guadagno." },
};

ccEvMsgData pcMsg25_23[1] = {
    { 0, 0, "Non so se è soltanto un evento\0isolato, oppure l'inizio di\0qualcosa di più grande, chissà?" },
};

ccEvMsgData pcMsg25_04[1] = {
    { 0, 0, "Non sapevo che avessero aggiunto\0degli effetti in caso di blocco\0del server. Rivaluterò il gioco." },
};

ccEvMsgData pcMsg25_14[2] = {
    { 1, 0, "Sto pensando che l'apertura del\0nuovo server sia dovuta alla\0nostra vittoria. Ho torto?" },
    { 0, 0, "Ma, in questo caso, qual è stata\0la vera ragione del blocco del\0server?" },
};

ccEvMsgData pcMsg25_24[2] = {
    { 1, 0, "Quegli stupidi amanti della pace\0stanno strillando come aquile per\0gli ultimi eventi." },
    { 0, 0, "Ma questa è la vera forma di un\0gioco online! Il mito di ALTIMIT è\0ormai distrutto!\0" },
};

ccEvMsgData pcMsg25_05[1] = {
    { 0, 0, "Va tutto bene. Così dovrebbe\0essere un GDR!" },
};

ccEvMsgData pcMsg25_15[2] = {
    { 1, 0, "I ripetuti blocchi dei server\0sono un brutto presagio per\0\"The World\"." },
    { 0, 0, "Il mondo saturato sta cancellando\0tutto per riportarlo a zero! Ah ah\0ah! Interessante!" },
};

ccEvMsgData pcMsg25_25[2] = {
    { 1, 0, "Il preludio alla distruzione è\0iniziato! Suonate la serenata\0della distruzione!\0" },
    { 0, 0, "Distruggere! Distruggere tutto!\0La distruzione è l'inizio della\0creazione!" },
};

ccEvMsgData pcMsg25_06[1] = {
    { 0, 0, "Questo caos è proprio ciò che\0aspettavo. Prenderò io\0l'iniziativa!" },
};

ccEvMsgData pcMsg25_16[1] = {
    { 0, 0, "Ah ah ah ah! Questo caos è il\0preludio della rivoluzione!\0Impugnate le armi! Ascoltatemi!" },
};

ccEvMsgData pcMsg25_26[2] = {
    { 1, 0, "L'uomo è un peccatore! Gli dei\0stanno riportando tutto a zero\0per creare una nuova utopia!" },
    { 0, 0, "Non è male!" },
};

ccEvMsgData pcMsg25_07[1] = {
    { 0, 0, "Sogni spezzati... Speranze e\0ambizioni perdute... No... Io\0ricreerò il caos!!!" },
};

ccEvMsgData pcMsg25_17[2] = {
    { 1, 0, "La gente mi chiama ribelle, cosa\0che potrebbe essere vera per chi\0è nelle tiepide acque della pace." },
    { 0, 0, "Invece no, qualunque cosa io dica,\0quel termine sembrerà soltanto un\0gemito dei perdenti. Ora vado." },
};

ccEvMsgData pcMsg25_27[1] = {
    { 0, 0, "Questo mondo è un effimero sogno.\0Comunque, il tempo passerà e la\0storia si ripeterà!" },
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
    { 0x100, 0, "Ti manca un bel po' prima di\0potermi parlare!" },
};

ccEvMsgData pcMsg26_10[2] = {
    { 0x1, 0, "Sei ancora qui?! Qual è il tuo\0problema? Non capisci?" },
    { 0, 0, "Se capisci, levati dai piedi.\0\0\0" },
};

ccEvMsgData pcMsg26_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg26_01[1] = {
    { 0, 0, "Ultimamente ci sono solo perdenti.\0Ma non capiscono che questo gioco\0è troppo difficile per loro?" },
};

ccEvMsgData pcMsg26_11[1] = {
    { 0, 0, "Tutti pensano a Balmung e Orca.\0\"The World\" non ruota attorno\0a LORO." },
};

ccEvMsgData pcMsg26_21[1] = {
    { 0, 0, "Con chi pensi di parlare?\0Sicuramente hai sentito parlare\0di me, vero?" },
};

ccEvMsgData pcMsg26_02[1] = {
    { 0, 0, "Mmm, sono il più forte, ora?\0Di recente non ho visto quel\0noioso Orca..." },
};

ccEvMsgData pcMsg26_12[1] = {
    { 0, 0, "Ahahaha! Siamo tutti piuttosto\0simili." },
};

ccEvMsgData pcMsg26_22[2] = {
    { 0x1, 0, "Io gioco fin da quando Balmung era\0solo un ragazzino." },
    { 0, 0, "Ho capito! I personaggi del gioco\0non \"crescono\" sullo schermo.\0Dovresti saperlo, ormai.\0" },
};

ccEvMsgData pcMsg26_03[1] = {
    { 0, 0, "Ultimamente le cose si sono fatte\0interessanti. I soliti utenti\0stavano cominciando ad annoiarmi." },
};

ccEvMsgData pcMsg26_13[1] = {
    { 0, 0, "Di che si tratta?" },
};

ccEvMsgData pcMsg26_23[1] = {
    { 0, 0, "Wing non è bravo, ma è molto\0carino. Fa scattare molti istinti\0materni attorno a lui." },
};

ccEvMsgData pcMsg26_04[1] = {
    { 0, 0, "Il server \x83\xA9 non mi sembra\0normale. Beh, dimostra quanto\0sono forte." },
};

ccEvMsgData pcMsg26_14[2] = {
    { 1, 0, "In questi giorni ho usato Wing per\0comprare oggetti. Non è malvagio." },
    { 0, 0, "Mi basta dirgli qualcosa di carino\0e lui è contento. È come un cane." },
};

ccEvMsgData pcMsg26_24[2] = {
    { 1, 0, "Balmung ora fa il grand'uomo, ma\0il suo è un personaggio speciale\0che ha vinto in un evento." },
    { 0, 0, "Il suo vecchio corpo era patetico!\0Se lo vedessi ora, rideresti." },
};

ccEvMsgData pcMsg26_05[1] = {
    { 0, 0, "Il mostro che ho incontrato\0l'altro giorno era una cosa da non\0crederci! Da dove è sbucato?" },
};

ccEvMsgData pcMsg26_15[2] = {
    { 1, 0, "Wing è un vero idiota! Impiega\0ben 15 minuti solo per portarmi\0una Pozione Curativa." },
    { 0, 0, "Per causa sua ci ho quasi lasciato\0le penne! È arrivato all'ultimo\0momento e l'ho usato come esca." },
};

ccEvMsgData pcMsg26_25[2] = {
    { 1, 0, "Ho paura per tutti quegli strani\0mostri e i server che si bloccano." },
    { 0, 0, "Ma, cambiando prospettiva, le cose\0si fanno più interessanti!\0\0" },
};

ccEvMsgData pcMsg26_06[1] = {
    { 0, 0, "Morte e distruzione! Rimarrò in\0vita soltanto io! Sì! Soltanto io!\0Ahahahah..." },
};

ccEvMsgData pcMsg26_16[2] = {
    { 1, 0, "Tu, cane! Inchinati a me!" },
    { 0, 0, "Caos e distruzione mi circondano!\0È un'estasi incredibile!" },
};

ccEvMsgData pcMsg26_26[1] = {
    { 0, 0, "Mi spiace, ma non ho tempo di\0parlare con un cane! Sparisci\0dalla mia vista!" },
};

ccEvMsgData pcMsg26_07[1] = {
    { 0, 0, "Non è più divertente... È tornato\0com'era prima...\0\0" },
};

ccEvMsgData pcMsg26_17[1] = {
    { 0, 0, "Che noia! Tutto è tornato al\0solito tran tran quotidiano!\0Dovrei stuzzicare un po' Wing." },
};

ccEvMsgData pcMsg26_27[2] = {
    { 1, 0, "Cosa? Vuoi qualcosa da me? Ora mi\0sto annoiando, quindi ti\0ascolterò." },
    { 0, 0, "Ma se è una cosa noiosa ti costerà\0" "50K. Se è interessante, 3K!\0\0" },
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
    { 0x100, 0, "Va tutto bene, grazie." },
};

ccEvMsgData pcMsg27_10[1] = {
    { 0, 0, "Cosa? Sì, posso aiutarti?" },
};

ccEvMsgData pcMsg27_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg27_01[1] = {
    { 0, 0, "Ho appena iniziato a giocare ma mi\0piace già, grazie." },
};

ccEvMsgData pcMsg27_11[1] = {
    { 0, 0, "Esatto. Ci sono dei nemici\0terribili." },
};

ccEvMsgData pcMsg27_21[1] = {
    { 0, 0, "Spesso mi scambiano per un\0poliziotto cosacco.\0\0" },
};

ccEvMsgData pcMsg27_02[1] = {
    { 0, 0, "Credo di aver finalmente capito\0come funziona il gioco, grazie!\0" },
};

ccEvMsgData pcMsg27_12[1] = {
    { 0, 0, "Giusto. A quanto pare, non riesco\0a trovare delle buone armi." },
};

ccEvMsgData pcMsg27_22[1] = {
    { 0, 0, "Esatto, non mi so orientare, ma è\0anche questo che rende tutto più\0eccitante." },
};

ccEvMsgData pcMsg27_03[1] = {
    { 0, 0, "Il server si è bloccato ma non ho\0avuto nessun problema, grazie." },
};

ccEvMsgData pcMsg27_13[2] = {
    { 0x1, 0, "Passi per il blocco del server, ma\0i fulmini hanno provocato un\0blackout nel nostro quartiere." },
    { 0, 0, "Giusto. Ho perso l'equivalente di\0" "6 ore di gioco..." },
};

ccEvMsgData pcMsg27_23[1] = {
    { 0, 0, "Presto mi dovrò staccare. Oggi mi\0alzo presto.\0\0" },
};

ccEvMsgData pcMsg27_04[1] = {
    { 0, 0, "Ora che \x83\xA9 è aperto, c'è più\0avventura, grazie.\0" },
};

ccEvMsgData pcMsg27_14[1] = {
    { 0, 0, "La CC Corp. è sempre stata una\0ditta che mette gli utenti al\0primo posto e io la adoro!" },
};

ccEvMsgData pcMsg27_24[1] = {
    { 0, 0, "Credo che dovrei smetterla di\0usare certe parole. Sembro idiota." },
};

ccEvMsgData pcMsg27_05[1] = {
    { 0, 0, "I server hanno molti problemi, ma\0so che verranno corretti,\0grazie." },
};

ccEvMsgData pcMsg27_15[1] = {
    { 0, 0, "Mi piaceva molto quel gioco della\0CC Corp. in cui catturi dei gatti." },
};

ccEvMsgData pcMsg27_25[2] = {
    { 1, 0, "È difficile cambiare abitudini.\0" },
    { 0, 0, "Ecco, lo sto rifacendo! Accidenti!" },
};

ccEvMsgData pcMsg27_06[1] = {
    { 0, 0, "Hacker? Mi preoccupano... grazie." },
};

ccEvMsgData pcMsg27_16[1] = {
    { 0, 0, "Come fanno gli hacker a essere\0così bravi? Non credo che glielo\0abbiano insegnato a scuola." },
};

ccEvMsgData pcMsg27_26[1] = {
    { 0, 0, "Il mio cognome non è né Watanabe,\0né Okada, né Jokura." },
};

ccEvMsgData pcMsg27_07[1] = {
    { 0, 0, "Tutto è tornato normale, ma sento\0che qualcosa è cambiato. Grazie." },
};

ccEvMsgData pcMsg27_17[2] = {
    { 1, 0, "Una corsetta al mattino è un\0bel modo per iniziare la giornata!\0" },
    { 0, 0, "L'altro giorno ho incontrato la\0ragazza per cui ho una cotta!" },
};

ccEvMsgData pcMsg27_27[1] = {
    { 0, 0, "Ho appena preso una nuova scheda\0video! La grafica è stupenda!\0\0" },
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
    { 0x100, 0, "E/S/L? ...Oh, ciao, #0." },
};

ccEvMsgData pcMsg28_10[2] = {
    { 0x1, 0, "Dopo aver parlato con te, ho\0voglia di fare qualche ricerca...\0\0" },
    { 0, 0, "È tutto ciò che ho in mente, per\0ora. Ci risentiamo più\0tardi." },
};

ccEvMsgData pcMsg28_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg28_01[1] = {
    { 0, 0, "Questa è la mia prima partita\0online, non mi so ancora muovere.\0" },
};

ccEvMsgData pcMsg28_11[1] = {
    { 0, 0, "Sono un biologo, dunque in pratica\0non capisco nulla di informatica." },
};

ccEvMsgData pcMsg28_21[1] = {
    { 0, 0, "Ho in mente questa idea da un bel\0po'. Perché ci sono soltanto i\0voti dallo 0 al 10?" },
};

ccEvMsgData pcMsg28_02[1] = {
    { 0, 0, "Ho iniziato a usare le parole\0chiave solo di recente." },
};

ccEvMsgData pcMsg28_12[2] = {
    { 0x1, 0, "La struttura evolutiva degli\0organismi di questo mondo mi\0stupisce molto.\0" },
    { 0, 0, "Come si riproducono i mostri? Mi\0piacerebbe scrivere una tesi.\0\0" },
};

ccEvMsgData pcMsg28_22[2] = {
    { 0x1, 0, "Non ho mai parlato con qualcuno\0del sesso opposto, perché ho\0sempre studiato per tutta la vita.\0" },
    { 0, 0, "È imbarazzante, ma spero che\0possa portare a qualcosa nel\0futuro." },
};

ccEvMsgData pcMsg28_03[1] = {
    { 0, 0, "Per me, il blocco del server è\0stato un vero shock." },
};

ccEvMsgData pcMsg28_13[2] = {
    { 0x1, 0, "Come fa a bloccarsi un server? C'è\0forse qualcosa dentro che si\0ferma? Cosa succede?" },
    { 0, 0, "Cosa? Non è così? È davvero\0imbarazzante! Davvero non so\0niente!" },
};

ccEvMsgData pcMsg28_23[2] = {
    { 0x1, 0, "Mi ha fatto infuriare la ragazza\0con cui ho parlato ieri: in\0effetti era un ragazzo!" },
    { 0, 0, "È troppo intenso! Ma dove sta\0andando il mondo? In fondo è per\0questo che si fa ricerca." },
};

ccEvMsgData pcMsg28_28[1] = {
    { 0, 0, "Non ho ancora visitato le arene\0\x83\xA9. Sembra che lì dentro i\0nemici siano più forti." },
};

ccEvMsgData pcMsg28_29[2] = {
    { 0x1, 0, "Scommetto che ora molta gente sta\0giocando sul server \x83\xA9." },
    { 0, 0, "È davvero buffo. Ho appena avuto\0la visione di una migrazione di\0massa, tipo Dieci Comandamenti." },
};

ccEvMsgData pcMsg28_30[1] = {
    { 0, 0, "Ho sentito che i voti scolastici\0peggiorano quando si gioca, ma è\0una bugia assoluta!" },
};

ccEvMsgData pcMsg28_31[1] = {
    { 0, 0, "Non ho ancora visitato le arene\0\x83\xA9. Sembra che lì dentro i\0nemici siano più forti." },
};

ccEvMsgData pcMsg28_32[2] = {
    { 0x1, 0, "L'altro giorno ho incontrato un\0mostro nuovo, ma mi ha ucciso\0prima che potessi studiarlo." },
    { 0, 0, "È molto aggressivo, ma sicuramente\0se mi avvicino con amore mi\0aprirà il suo cuore." },
};

ccEvMsgData pcMsg28_33[2] = {
    { 0x1, 0, "Le creature piccole non mostrano\0mai le loro debolezze, perché\0significherebbe la morte." },
    { 0, 0, "C'è rumore e il server si blocca.\0\"The World\" è molto onesto.\0Spero che lo sistemino in fretta.\0" },
};

ccEvMsgData pcMsg28_06[1] = {
    { 0, 0, "Il virus di un hacker può avere\0un effetto simile sul gioco?" },
};

ccEvMsgData pcMsg28_16[1] = {
    { 0, 0, "Sono un biologo, quindi se fosse\0un virus vero saprei fare\0qualcosa, ma purtroppo è digitale." },
};

ccEvMsgData pcMsg28_26[1] = {
    { 0, 0, "Ho saputo da Henako che gli hacker\0che stanno distribuendo il virus\0giocano anche a calcio." },
};

ccEvMsgData pcMsg28_07[1] = {
    { 0, 0, "Chissà... cosa stava succedendo..." },
};

ccEvMsgData pcMsg28_17[2] = {
    { 1, 0, "Hai sentito dei travestiti di\0Internet? L'altro giorno ne ho\0incontrato uno." },
    { 0, 0, "Mi domando se la vera causa siano\0le frustrazioni della vita reale.\0Sarebbe una ricerca interessante." },
};

ccEvMsgData pcMsg28_27[2] = {
    { 1, 0, "Henako mi ha letto il futuro e mi\0ha detto che mi sposerò!" },
    { 0, 0, "Non credo in cose non scientifiche\0come la lettura del futuro, ma\0spero che si avveri." },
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
    { 0x100, 0, "Ehilà.\0\0" },
};

ccEvMsgData pcMsg29_10[2] = {
    { 0x1, 0, "....................." },
    { 0, 0, "Spiacente! Il server... è... an...\0cora... bloccato... Ci... sen...ti\0amo... do... po." },
};

ccEvMsgData pcMsg29_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg29_01[1] = {
    { 0, 0, "Mi sembra di tornare sempre\0nello stesso posto...\0\0" },
};

ccEvMsgData pcMsg29_11[1] = {
    { 0, 0, "Quando ho detto a Yuckey che mi\0piace il curry, lei ha detto solo\0\"Oh\". Cosa vuol dire?" },
};

ccEvMsgData pcMsg29_21[1] = {
    { 0, 0, "Quando ho detto a Yuckey che mi\0piace il pane, lei ha detto solo\0\"Oh\". Cosa vuol dire?" },
};

ccEvMsgData pcMsg29_02[1] = {
    { 0, 0, "Sai qualcosa sulla statua Zeit\0citata nel Forum? In questi giorni\0me ne sto interessando molto.\0" },
};

ccEvMsgData pcMsg29_12[1] = {
    { 0, 0, "Ho un oggetto stupendo! Che bello!" },
};

ccEvMsgData pcMsg29_22[1] = {
    { 0, 0, "Ho visto Balmung qualche tempo fa.\0Quanto vorrei avere quelle ali..." },
};

ccEvMsgData pcMsg29_03[1] = {
    { 0, 0, "Allora, è un problema del server.\0Credevo fosse il mio computer..." },
};

ccEvMsgData pcMsg29_13[1] = {
    { 0, 0, "I problemi del server sono un\0guaio, ma il mio computer fa cose\0strane. Spero che non si blocchi!" },
};

ccEvMsgData pcMsg29_23[2] = {
    { 0x1, 0, "Ho sentito che con quelle ali\0Balmung può volare. È vero?" },
    { 0, 0, "Se è vero, lo invidio proprio..." },
};

ccEvMsgData pcMsg29_04[1] = {
    { 0, 0, "Hanno riaperto il server \x83\xA9,\0forse arriveranno altri giocatori.\0" },
};

ccEvMsgData pcMsg29_14[2] = {
    { 1, 0, "Nella città del server \x83\xA9 è sempre\0notte. Odio il buio." },
    { 0, 0, "Quando mi trovo in un territorio\0di notte, torno subito indietro." },
};

ccEvMsgData pcMsg29_24[1] = {
    { 0, 0, "Ho avuto un incidente d'auto e la\0mia assicurazione è appena\0scaduta. Cosa devo fare?" },
};

ccEvMsgData pcMsg29_05[1] = {
    { 0, 0, "Col blocco del server ho perso\0l'oggetto raro che avevo trovato." },
};

ccEvMsgData pcMsg29_15[1] = {
    { 0, 0, "Questi continui blocchi del server\0sono un cattivo segno?" },
};

ccEvMsgData pcMsg29_25[1] = {
    { 0, 0, "Sono riuscito a raggiungere un\0compromesso per l'incidente\0dell'altro giorno. Che sollievo." },
};

ccEvMsgData pcMsg29_06[1] = {
    { 0, 0, "Forse non è una buona idea\0giocare proprio ora..." },
};

ccEvMsgData pcMsg29_16[1] = {
    { 0, 0, "Questo mondo è davvero malconcio,\0proprio come il mio sistema.\0Il disco fa dei rumori strani." },
};

ccEvMsgData pcMsg29_26[1] = {
    { 0, 0, "Stavo buttando via gli oggetti\0inutili e per errore ho buttato\084 Pozioni Curative." },
};

ccEvMsgData pcMsg29_07[1] = {
    { 0, 0, "Va bene! Ritirerò tutto ciò che ho\0depositato finora e mi\0divertirò!" },
};

ccEvMsgData pcMsg29_17[2] = {
    { 1, 0, "Il mio disco fa dei rumori strani,\0sembra quasi che canti." },
    { 0, 0, "Credi che ci sia dentro qualcosa?\0Ho troppa paura ad aprirlo." },
};

ccEvMsgData pcMsg29_27[2] = {
    { 1, 0, "Per errore ho buttato nella\0Sorgente un oggetto di un amico." },
    { 0, 0, "È stato trasformato in un oggetto\0da due soldi. Non so cosa dirgli." },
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
    { 0x100, 0, "Come va?\0" },
};

ccEvMsgData pcMsg30_10[1] = {
    { 0, 0, "Posso consigliarti di acquistare\0un libro sulle orecchie dei gatti\0scritto da me? Ti piacerà." },
};

ccEvMsgData pcMsg30_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg30_01[1] = {
    { 0, 0, "Dicono che c'è una parola chiave\0che controlla la difficoltà\0dell'area... Questo lo sapevo." },
};

ccEvMsgData pcMsg30_11[1] = {
    { 0, 0, "Ehi, quando si tratta di gatti, io\0so tutto. Spero che ce ne siano\0tantissimi in \"The World\"." },
};

ccEvMsgData pcMsg30_21[1] = {
    { 0, 0, "Rivista di gruppo! Ottimo! Così\0si possono incontrare tante\0persone interessanti." },
};

ccEvMsgData pcMsg30_02[1] = {
    { 0, 0, "Parlano di una sorgente capace di\0potenziare gli oggetti. Lo sapevo." },
};

ccEvMsgData pcMsg30_12[1] = {
    { 0, 0, "Ma non è un giocatore gatto? Anche\0io voglio essere così! Come si fa?" },
};

ccEvMsgData pcMsg30_22[2] = {
    { 0x1, 0, "Lavoro per la stessa rivista, ma\0ora parla di argomenti osé, lo\0sai?\0" },
    { 0, 0, "Beh, in effetti non dovrei essere\0io a dirlo... Ahahaha." },
};

ccEvMsgData pcMsg30_03[1] = {
    { 0, 0, "Gli oggetti migliori si trovano\0vicino alla statua.... Lo so già." },
};

ccEvMsgData pcMsg30_13[1] = {
    { 0, 0, "Sono un super gatto! Giusto, Beni?" },
};

ccEvMsgData pcMsg30_23[2] = {
    { 0x1, 0, "La scadenza della rivista si\0avvicina. Gli conviene sbrigarsi\0con la sua sceneggiatura..." },
    { 0, 0, "Beh, anch'io devo finire la mia\0sceneggiatura, quindi meglio che\0taccia e mi metta al lavoro." },
};

ccEvMsgData pcMsg30_04[1] = {
    { 0, 0, "Dicono che nei server chiusi ci\0siano oggetti migliori...\0Lo sapevo già." },
};

ccEvMsgData pcMsg30_14[1] = {
    { 0, 0, "Teria e Alicia sono così carine!\0Tutte e due sono il mio tipo!\0\0" },
};

ccEvMsgData pcMsg30_24[2] = {
    { 1, 0, "Sto scrivendo una storia, ma non\0mi viene in mente una buona trama." },
    { 0, 0, "La scadenza è vicina. Hai qualche\0idea interessante?" },
};

ccEvMsgData pcMsg30_05[1] = {
    { 0, 0, "Dicono che certi oggetti si\0possono ricevere solo per scambio.\0Lo sapevo già." },
};

ccEvMsgData pcMsg30_15[1] = {
    { 0, 0, "Oboro è strano ultimamente. Chissà\0se c'è qualcuno che gli\0interessa?" },
};

ccEvMsgData pcMsg30_25[2] = {
    { 1, 0, "Dannazione, tempo scaduto. Ma\0neanche Oboro ha mandato nulla." },
    { 0, 0, "Lo aspetterò, ma va sempre così\0quando cerco di scrivere una\0storia.\0" },
};

ccEvMsgData pcMsg30_06[1] = {
    { 0, 0, "Dicono che esistano abilità date\0solo dagli oggetti degli eventi.\0Lo sapevo già." },
};

ccEvMsgData pcMsg30_16[2] = {
    { 1, 0, "In questi giorni c'è un tizio che\0ronza attorno alla mia Alicia." },
    { 0, 0, "Devo averlo già visto in giro...\0\0" },
};

ccEvMsgData pcMsg30_26[2] = {
    { 1, 0, "Dannazione. Ho perso il mio\0spazio. E ora dove lo metto?" },
    { 0, 0, "Va bene, allora andrò a\0metterlo... (messaggio cancellato)" },
};

ccEvMsgData pcMsg30_07[1] = {
    { 0, 0, "...Sai... \"The World\" è bello, ma\0mi piace anche il gioco di\0inseguimento dei gatti..." },
};

ccEvMsgData pcMsg30_17[2] = {
    { 1, 0, "Il tizio che ronzava attorno ad\0Alicia era Oboro. Gli serve lavoro\0se ha tempo per andare a caccia!" },
    { 0, 0, "Spero che nessuno importuni Teria.\0Forse andrò a controllare. Ehi, io\0non sono un predatore!" },
};

ccEvMsgData pcMsg30_27[2] = {
    { 1, 0, "Oboro non ha inviato nulla, così\0ci ho pensato io. Deve smetterla\0di seguire Alicia." },
    { 0, 0, "Bene, nemmeno io ho finito, ma\0pazienza. Un momento, di chi è\0questo sito?" },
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
    { 0x100, 0, "Il mio obiettivo! Conquistare 10\0aree in un giorno!" },
};

ccEvMsgData pcMsg31_10[2] = {
    { 0x1, 0, "Ora devo chiedere scusa, perché\0sto scrivendo una lettera d'amore\0alla mia adorata Alicia." },
    { 0, 0, "Rinuncia a comunicarle i miei\0veri sentimenti nei suoi riguardi.\0È imbarazzante!" },
};

ccEvMsgData pcMsg31_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg31_01[1] = {
    { 0, 0, "Ho visitato un'area di livello\0leggermente superiore e mi hanno\0fatto a pezzi. Ne ho da imparare." },
};

ccEvMsgData pcMsg31_11[1] = {
    { 0, 0, "Oooh, è così eccitante visitare\0pagine Web sui gatti..." },
};

ccEvMsgData pcMsg31_21[2] = {
    { 0x1, 0, "Mi hanno dato un lavoro per la\0rivista, ma è diventata osé.\0Spero che sia OK...\0" },
    { 0, 0, "Ma se mando questo, Mutsuki si\0infurierà. Userò le mie abilità di\0ninja per sfumare i toni." },
};

ccEvMsgData pcMsg31_02[1] = {
    { 0, 0, "Ho sentito di un famoso giocatore\0chiamato Orca. Mi piacerebbe poter\0giocare con lui." },
};

ccEvMsgData pcMsg31_12[2] = {
    { 0x1, 0, "Oh, a volte quando incontro Alicia\0e Stare mi sento in\0subbuglio." },
    { 0, 0, "È amore, credo.\0" },
};

ccEvMsgData pcMsg31_22[1] = {
    { 0, 0, "Mmm... Il mio fumetto sulle\0orecchie dei gatti. Vorrei farlo\0leggere al famoso Orca...\0" },
};

ccEvMsgData pcMsg31_03[1] = {
    { 0, 0, "Ho perso i miei dati quando il\0server si è bloccato." },
};

ccEvMsgData pcMsg31_13[2] = {
    { 0x1, 0, "Mmm, come potrei usare le mie\0abilità di ninja per...\0" },
    { 0, 0, "Oh! Non devi ascoltare!\0" },
};

ccEvMsgData pcMsg31_23[2] = {
    { 0x1, 0, "Sì! Giustificherò il ritardo con\0il blocco del server!\0" },
    { 0, 0, "Soltanto così Mutsuki non si\0lamenterà." },
};

ccEvMsgData pcMsg31_04[1] = {
    { 0, 0, "Il server \x83\xA9 si è aperto per cui\0giocherò come un invasato." },
};

ccEvMsgData pcMsg31_14[1] = {
    { 0, 0, "Lady Alicia...\0\0" },
};

ccEvMsgData pcMsg31_24[2] = {
    { 1, 0, "Ho dimenticato in pieno la storia\0che Mutsuki mi ha chiesto!" },
    { 0, 0, "Va bene, non è la prima volta!\0Bisogna pensare positivamente." },
};

ccEvMsgData pcMsg31_05[1] = {
    { 0, 0, "Sembra che ultimamente i server\0abbiano molti problemi..." },
};

ccEvMsgData pcMsg31_15[2] = {
    { 1, 0, "Non ho il coraggio di chiederle di\0uscire, così mi limito a guardarla\0da lontano!" },
    { 0, 0, "Se uso quella mossa da ninja, lei\0non lo saprà ma... Oh, basta!\0" },
};

ccEvMsgData pcMsg31_25[2] = {
    { 1, 0, "La scadenza della storia per\0Mutsuki è passata senza speranza.\0Non va bene." },
    { 0, 0, "Dovrei scrivere qualcosa...\0ma cosa dovrei scrivere?" },
};

ccEvMsgData pcMsg31_06[1] = {
    { 0, 0, "Quegli hacker sono una vera\0seccatura..." },
};

ccEvMsgData pcMsg31_16[1] = {
    { 0, 0, "Osservare Alicia nell'ombra è la\0mia attività quotidiana. I miei\0poteri di ninja mi nascondono!\0" },
};

ccEvMsgData pcMsg31_26[2] = {
    { 1, 0, "Mi hanno chiesto di scrivere una\0storia per Mutsuki ma è personale!" },
    { 0, 0, "È un romanzo d'amore fra me e Lady\0Alicia, ma credo che sia troppo\0azzardato raccontarlo agli altri." },
};

ccEvMsgData pcMsg31_07[1] = {
    { 0, 0, "Ho intenzione di giocare con\0l'animo rigenerato!" },
};

ccEvMsgData pcMsg31_17[2] = {
    { 1, 0, "Mutsuki ha scoperto che osservavo\0Alicia e gliel'ha detto." },
    { 0, 0, "Ma Alicia ha riso e mi ha\0perdonato. Lei è la mia stella!" },
};

ccEvMsgData pcMsg31_27[1] = {
    { 0, 0, "Bene, ora vado a cena. A scrivere\0penserò dopo.\0" },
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
    { 0x100, 0, "Buon pomeriggio! Sono Bell, una\0Due lame!" },
};

ccEvMsgData pcMsg32_10[1] = {
    { 0, 0, "Tu... non sai chi sono, vero?\0Cosa? Uh... oh... uhm, niente.\0Credo che ora starò zitta." },
};

ccEvMsgData pcMsg32_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg32_01[1] = {
    { 0, 0, "Hai appena iniziato? Anch'io!\0\0\0" },
};

ccEvMsgData pcMsg32_11[1] = {
    { 0, 0, "Guardi molta TV? Cosa ne pensi\0dei reality show?" },
};

ccEvMsgData pcMsg32_21[1] = {
    { 0, 0, "Ho molto da fare e non ho tempo\0per salire di livello. Uffa!" },
};

ccEvMsgData pcMsg32_02[1] = {
    { 0, 0, "Hai sentito parlare di Orca? È un\0giocatore veramente famoso!" },
};

ccEvMsgData pcMsg32_12[2] = {
    { 0x1, 0, "Hai visto quello che hanno fatto\0in Australia? Caspita, era forte!" },
    { 0, 0, "Devo ammettere che ho un po' il\0vizio di quegli spettacoli." },
};

ccEvMsgData pcMsg32_22[2] = {
    { 0x1, 0, "Quando non ho tempo di giocare,\0qualcuno usa il mio personaggio e\0me lo fa salire di livello." },
    { 0, 0, "È disoccupato, così ha tutto il\0tempo che vuole." },
};

ccEvMsgData pcMsg32_03[1] = {
    { 0, 0, "Ci sono stati molti problemi\0quando il server si è bloccato." },
};

ccEvMsgData pcMsg32_13[1] = {
    { 0, 0, "La sessione di razzi è stata uno\0sballo! Tu c'eri?\0" },
};

ccEvMsgData pcMsg32_23[1] = {
    { 0, 0, "Ho sentito che hanno delle carte\0di scambio per quei reality\0show... Ma chi le compra?" },
};

ccEvMsgData pcMsg32_04[1] = {
    { 0, 0, "Il server \x83\xA9 è finalmente aperto!\0Anche se non ci vado, è eccitante!" },
};

ccEvMsgData pcMsg32_14[2] = {
    { 1, 0, "Sai cos'è una statuetta? È\0come un pupazzo, ma è molto più\0dettagliato!" },
    { 0, 0, "Soprattutto quelle femminili.\0È quasi una molestia sessuale." },
};

ccEvMsgData pcMsg32_24[2] = {
    { 1, 0, "Carmina Gadelica mi ricorda il set\0de \"I cancelli del cielo\", che\0stanno dando ora in TV." },
    { 0, 0, "Quando il protagonista appare per\0la prima volta in... Cosa? Non\0l'hai visto?" },
};

ccEvMsgData pcMsg32_05[1] = {
    { 0, 0, "Dopo tanta fatica per salire di\0livello, i problemi del server mi\0fanno perdere tutto! Che rabbia!" },
};

ccEvMsgData pcMsg32_15[2] = {
    { 1, 0, "Ho appena finito di lavorare, ora\0posso giocare un po'." },
    { 0, 0, "Non so quando si bloccherà, dunque\0devo salvare spesso.\0" },
};

ccEvMsgData pcMsg32_25[2] = {
    { 1, 0, "Le celebrità ricevono molta posta,\0ma certe lettere fanno paura." },
    { 0, 0, "L'altro giorno c'era una lunga\0ciocca di capelli! Terribile!" },
};

ccEvMsgData pcMsg32_06[1] = {
    { 0, 0, "Quegli hacker dovrebbero smettere\0di creare problemi e giocare!\0" },
};

ccEvMsgData pcMsg32_16[2] = {
    { 1, 0, "Conosci il gruppo di Yuka?" },
    { 0, 0, "Ho sentito che il loro direttore\0apprezza le ragazze giovanissime!\0Oh, è un segreto, acqua in bocca!" },
};

ccEvMsgData pcMsg32_26[2] = {
    { 1, 0, "Sono stato tutto il giorno in sala\0di registrazione... Sì, a guardare\0un gruppo che registrava, sì!" },
    { 0, 0, "Comunque, tu vuoi comprare l'album\0da solista di Yuka, vero?" },
};

ccEvMsgData pcMsg32_07[1] = {
    { 0, 0, "Eccoci! È l'ora!\0\0" },
};

ccEvMsgData pcMsg32_17[2] = {
    { 1, 0, "Hanno aggiunto una nuova ragazza\0al gruppo! Yuka è più carina!\0\0" },
    { 0, 0, "Vero?\0\0\0" },
};

ccEvMsgData pcMsg32_27[2] = {
    { 1, 0, "Ehi, non l'ho detto a nessuno, ma\0tu lo sai, vero Yuka?" },
    { 0, 0, "Io... uh... non importa. Una\0ragazza ha sempre dei segreti. :)\0\0" },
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
    { 0x100, 0, "Oggi la pattuglia si sente bene!" },
};

ccEvMsgData pcMsg33_10[1] = {
    { 0, 0, "Sissignore! Niente da segnalare!" },
};

ccEvMsgData pcMsg33_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg33_01[1] = {
    { 0, 0, "Mi sono impegnato a pattugliare\0per rendere sicuro il gioco." },
};

ccEvMsgData pcMsg33_11[1] = {
    { 0, 0, "Oi, voglio diventare forte come\0i Cavalieri Cremisi!" },
};

ccEvMsgData pcMsg33_21[1] = {
    { 0, 0, "Oi, adoro danzare. Sai, come\0la danza dei Cosacchi." },
};

ccEvMsgData pcMsg33_02[1] = {
    { 0, 0, "Ha! Il mio obiettivo è diventare\0un giocatore come Orca!" },
};

ccEvMsgData pcMsg33_12[2] = {
    { 0x1, 0, "Oi, dove mi trovo c'è uno strano\0giocatore. Non vorrei mai essere\0come lui.\0" },
    { 0, 0, "Dovrebbe veramente imparare\0qualcosa da Orca...\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg33_22[2] = {
    { 0x1, 0, "Oi! Ma cosa...?\0\0" },
    { 0, 0, "C'è un sasso nel mio hamburger!\0\0\0" },
};

ccEvMsgData pcMsg33_03[1] = {
    { 0, 0, "Ha! Neppure il blocco del server\0può impedirmi di pattugliare..." },
};

ccEvMsgData pcMsg33_13[1] = {
    { 0, 0, "Oi, il server non si è bloccato in\0sala conferenze. Si è bloccato in\0\"The World\"." },
};

ccEvMsgData pcMsg33_23[2] = {
    { 0x1, 0, "Oi! I modem via cavo superano il\0limite legale di velocità. Tutti\0gli utenti saranno arrestati!\0" },
    { 0, 0, "Io ho ancora il modem analogico..." },
};

ccEvMsgData pcMsg33_04[1] = {
    { 0, 0, "Ha! Ora che il server \x83\xA9 è aperto,\0ho ampliato il pattugliamento." },
};

ccEvMsgData pcMsg33_28[2] = {
    { 0x1, 0, "Ha! Carmina Gadelica è una città\0buia, dovrò fare attenzione!" },
    { 0, 0, "I bambini non devono giocare di\0notte! Niente alcol agli adulti!\0\0" },
};

ccEvMsgData pcMsg33_29[2] = {
    { 0x1, 0, "Ha! Sto cercando una persona per\0un caso di molestie sessuali.\0\0" },
    { 0, 0, "Questa persona parla sempre di\0sacerdotesse! Se la trovi,\0dimmelo!" },
};

ccEvMsgData pcMsg33_14[1] = {
    { 0, 0, "Ha! Forse i problemi dei server\0sono un avvertimento?" },
};

ccEvMsgData pcMsg33_30[2] = {
    { 0x1, 0, "Ha! Mi piacerebbe arrestare il\0responsabile dei problemi dei\0server, ma...\0" },
    { 0, 0, "Dopo tre giorni di interrogatori,\0non ho scoperto nulla. È molto\0deludente." },
};

ccEvMsgData pcMsg33_31[2] = {
    { 0x1, 0, "Ha! Ho catturato il responsabile\0delle molestie e ho\0cancellato il suo account!\0" },
    { 0, 0, "Le molestie sessuali sono un\0crimine grave! Fate attenzione!\0" },
};

ccEvMsgData pcMsg33_24[1] = {
    { 0, 0, "Ha! Non posso credere che sia\0colpa degli hacker!\0\0" },
};

ccEvMsgData pcMsg33_32[1] = {
    { 0, 0, "All'epoca... Ha! Stavo soltanto\0ripensando ai bei vecchi tempi\0in cui ero di pattuglia!" },
};

ccEvMsgData pcMsg33_33[1] = {
    { 0, 0, "Ha! Yasu deve finire la sua opera!\0Ha una famiglia!" },
};

ccEvMsgData pcMsg33_07[1] = {
    { 0, 0, "Ha! Strano! La stessa vecchia\0città sembra diversa per qualche\0motivo." },
};

ccEvMsgData pcMsg33_17[2] = {
    { 1, 0, "Ha! Che ne dici? Ho delle cinture\0di karate, judo e kenpo." },
    { 0, 0, "Sono un guerriero!\0\0" },
};

ccEvMsgData pcMsg33_27[2] = {
    { 1, 0, "Ha! È piuttosto noioso quando\0non succede nulla." },
    { 0, 0, "Tu, fai qualcosa. Poi ti potrò\0arrestare." },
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
    { 0x100, 0, "Ehilà! Come stai?" },
};

ccEvMsgData pcMsg34_10[2] = {
    { 0x1, 0, "Ehi, se continuo a parlarti, i\0miei fan si arrabbieranno. La\0regola è: 3 minuti a persona." },
    { 0, 0, "Sicuramente avrò del tempo libero\0in futuro. Fissa un incontro\0con la mia segretaria." },
};

ccEvMsgData pcMsg34_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg34_01[1] = {
    { 0, 0, "Ehilà, se hai delle domande,\0chiedi pure." },
};

ccEvMsgData pcMsg34_11[1] = {
    { 0, 0, "Forse non sembra, ma io sono un\0idolo di \"The World\", capito?" },
};

ccEvMsgData pcMsg34_21[1] = {
    { 0, 0, "Aggiungi 'capito' in fondo alle\0tue frasi e potrai parlare come\0me, capito?" },
};

ccEvMsgData pcMsg34_02[1] = {
    { 0, 0, "Ehilà, Orca è famoso, ma non\0quanto me." },
};

ccEvMsgData pcMsg34_12[1] = {
    { 0, 0, "Balmung è geloso perché ora attiro\0tutte le attenzioni, capito?\0" },
};

ccEvMsgData pcMsg34_22[1] = {
    { 0, 0, "Questa notizia si diffonderà a\0macchia d'olio, capito? Prenderò\0la guida dello stato, capito?" },
};

ccEvMsgData pcMsg34_03[1] = {
    { 0, 0, "Ehilà, i problemi al server sono\0comuni nei giochi online... Non\0c'è da preoccuparsi!" },
};

ccEvMsgData pcMsg34_13[1] = {
    { 0, 0, "La settimana scorsa c'era un\0evento chiamato \"Circonda Alue\".\0Sono molto popolare, capito?" },
};

ccEvMsgData pcMsg34_23[1] = {
    { 0, 0, "Puoi dire che conosci le persone\0che hanno iniziato tutto, capito?" },
};

ccEvMsgData pcMsg34_04[1] = {
    { 0, 0, "Ehilà, il server \x83\xA9 è aperto! Vado\0a esplorare per tutta la giornata!" },
};

ccEvMsgData pcMsg34_14[2] = {
    { 1, 0, "Alue è famoso, perciò non deve\0fare più nulla. I suoi fan gli\0daranno soldi e oggetti." },
    { 0, 0, "Ma io parlo e basta, infatti il\0mio livello è ancora molto basso.\0" },
};

ccEvMsgData pcMsg34_24[2] = {
    { 1, 0, "Sono certo che alcuni fan stanno\0cercando di ascoltare il discorso.\0" },
    { 0, 0, "Di' qualcosa di sbagliato e ti\0daranno la caccia nella vita\0reale, quindi bada a come parli." },
};

ccEvMsgData pcMsg34_05[1] = {
    { 0, 0, "Ehilà, ci sono troppi problemi ai\0server. Credo che terrò un basso\0profilo..." },
};

ccEvMsgData pcMsg34_15[1] = {
    { 0, 0, "Tutti vogliono venire con me, non\0c'è più gusto ad andare in giro." },
};

ccEvMsgData pcMsg34_25[1] = {
    { 0, 0, "In giro troverai qualche mia\0storia. Sono buone, tranne quelle\0con gli assassini. Non le amo." },
};

ccEvMsgData pcMsg34_06[1] = {
    { 0, 0, "Ehilà, io odio gli hacker!" },
};

ccEvMsgData pcMsg34_16[1] = {
    { 0, 0, "Gli hacker sono invidiosi di me,\0ecco perché fanno così!" },
};

ccEvMsgData pcMsg34_26[2] = {
    { 1, 0, "Una rivista mi ha chiesto di\0scrivere una colonna. Direi che\0essere popolari è una buona cosa." },
    { 0, 0, "Ma è Alue a essere popolare,\0non io nella vita reale. Non è\0deprimente?" },
};

ccEvMsgData pcMsg34_07[1] = {
    { 0, 0, "Ehilà, è stato emozionante entrare\0in \"The World\"!" },
};

ccEvMsgData pcMsg34_17[2] = {
    { 1, 0, "L'altro giorno ho tenuto un\0concerto a Carmina Gadelica." },
    { 0, 0, "Da allora, i miei fan hanno smesso\0di riunirsi. Chissà perché?\0\0" },
};

ccEvMsgData pcMsg34_27[2] = {
    { 1, 0, "Sto iniziando a comportarmi come\0Alue nella vita reale." },
    { 0, 0, "È davvero imbarazzante. Non credo\0che potrò tornare in quel negozio." },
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
    { 0x100, 0, "Bonjour! Sono Alpha Ichigoro!\0\0\0" },
};

ccEvMsgData pcMsg35_10[2] = {
    { 0x1, 0, "Ah... Non capisco cosa tu dici.\0Ora studio cosa tu dici." },
    { 0, 0, "Noi parliamo dopo. Io ora vado\0studiare. Saluti." },
};

ccEvMsgData pcMsg35_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg35_01[1] = {
    { 0, 0, "Come stai? Io a meraviglia!" },
};

ccEvMsgData pcMsg35_11[1] = {
    { 0, 0, "In Italia mangiamo pasta tutti i\0giorni! Colazione, pranzo e cena.\0Pasta, pasta, sempre pasta. La mia" },
};

ccEvMsgData pcMsg35_21[2] = {
    { 0x1, 0, "città è Roma, ma vivo a Tokyo.\0Conosci la Sushi Co.?" },
    { 0, 0, "Adoro soprattutto le tagliatelle." },
};

ccEvMsgData pcMsg35_02[1] = {
    { 0, 0, "Oh! Bravo! Tu eri l'unico che era\0con Orca, sì?\0" },
};

ccEvMsgData pcMsg35_12[1] = {
    { 0, 0, "Prossima volta, tu e Orca mangiate\0spaghetti preparati da me, sì?" },
};

ccEvMsgData pcMsg35_22[1] = {
    { 0, 0, "Sushi, mangia mangia." },
};

ccEvMsgData pcMsg35_03[1] = {
    { 0, 0, "È orribile! Il server si è\0bloccato! Non resterò a lungo." },
};

ccEvMsgData pcMsg35_13[2] = {
    { 0x1, 0, "Ho un po' di nostalgia... Come si\0dice... Ah... OK. Io sono OK.\0\0" },
    { 0, 0, "Spero che lo siano anche i miei..." },
};

ccEvMsgData pcMsg35_23[1] = {
    { 0, 0, "Io sono OK, il server no. Io\0ora mangio sushi per sentirmi\0bene. Burro di arachidi e sushi!" },
};

ccEvMsgData pcMsg35_04[1] = {
    { 0, 0, "Bravo! Bravissimo! Il server \x83\xA9 è\0aperto! La mia passione arde con\0rinnovato fulgore!" },
};

ccEvMsgData pcMsg35_14[2] = {
    { 1, 0, "Oh sì! Com'è la mia lambada? Oh...\0è un gioco, non puoi vederla." },
    { 0, 0, "Amigo, muovo le chiappe perché\0\x83\xA9 è aperto! Tres bien!" },
};

ccEvMsgData pcMsg35_24[2] = {
    { 1, 0, "Ho avuto una rivelazione! Il\0sushi richiede gusti multipli come\0il gelato, no?" },
    { 0, 0, "Avocado e anguilla sopra il tonno!\0Ottimo!" },
};

ccEvMsgData pcMsg35_05[1] = {
    { 0, 0, "Ultimamente mi sono chiesto se\0potremo mai tornare ai cari vecchi\0tempi di \"The World\"..." },
};

ccEvMsgData pcMsg35_28[2] = {
    { 0x1, 0, "Ballavo la lambada e il capo dei\0Cosacchi mi ha fermato. Triste." },
    { 0, 0, "Mi ha anche chiesto se avevo la\0carta Visa! Ma serve in un gioco?" },
};

ccEvMsgData pcMsg35_29[2] = {
    { 0x1, 0, "Mamma mia! Ho messo il sushi nella\0pasta! Era tres bien, amigo!\0" },
    { 0, 0, "Diversità culturale! Dovresti\0provarla, amico!\0\0" },
};

ccEvMsgData pcMsg35_15[1] = {
    { 0, 0, "Ultimamente mi sono chiesto se\0potremo mai tornare ai cari vecchi\0tempi di \"The World\"..." },
};

ccEvMsgData pcMsg35_30[2] = {
    { 0x1, 0, "Io, sai, sto imparando bene lo\0slang. Ascolta, ascolta!\0" },
    { 0, 0, "Ma dici a me? Seeh, tu. Ma dici\0a me?\0" },
};

ccEvMsgData pcMsg35_31[2] = {
    { 0x1, 0, "Ai giapponesi piace tonno! Mangia\0tonno con un cuore di koi!" },
    { 0, 0, "Cosa vuoi mangiare, tonno o koi?\0Giapponesi, molto pesce!" },
};

ccEvMsgData pcMsg35_07[1] = {
    { 0, 0, "Grazie a te!\0Grazie a TUTTI voi!" },
};

ccEvMsgData pcMsg35_17[2] = {
    { 1, 0, "Persona chiamata Alue cantava\0a Carmina Gadelica." },
    { 0, 0, "Era scarso, molto scarso." },
};

ccEvMsgData pcMsg35_27[2] = {
    { 1, 0, "Mio paese, Italia è grande! Mangia\0pomodori, lancia pomodori, danza\0con pomodori!" },
    { 0, 0, "Sì certo! Allora, com'era?\0\0\0" },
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
    { 0x100, 0, "Vuoi scambiare?\0" },
};

ccEvMsgData* tpcMsg0[1] = { tpcMsg0_01 };

ccEvMsgData tpcMsg1_01[1] = {
    { 0x100, 0, "Vuoi scambiare?\0" },
};

ccEvMsgData* tpcMsg1[1] = { tpcMsg1_01 };

ccEvMsgData tpcMsg2_01[1] = {
    { 0x100, 0, "Vuoi scambiare?\0" },
};

ccEvMsgData* tpcMsg2[1] = { tpcMsg2_01 };

ccEvMsgData tpcMsg3_01[1] = {
    { 0x100, 0, "Vuoi scambiare?\0" },
};

ccEvMsgData* tpcMsg3[1] = { tpcMsg3_01 };

ccEvMsgData tpcMsg4_01[1] = {
    { 0x100, 0, "Vuoi scambiare?\0" },
};

ccEvMsgData* tpcMsg4[1] = { tpcMsg4_01 };

ccEvMsgData tpcMsg5_01[1] = {
    { 0x100, 0, "Vuoi scambiare?\0" },
};

ccEvMsgData* tpcMsg5[1] = { tpcMsg5_01 };

ccEvMsgData tpcMsg6_01[1] = {
    { 0x100, 0, "Vuoi scambiare?\0" },
};

ccEvMsgData* tpcMsg6[1] = { tpcMsg6_01 };

ccEvMsgData tpcMsg7_01[1] = {
    { 0x100, 0, "Vuoi scambiare?\0" },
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
    { 0x100, 0, "Con te non ci si annoia\0mai." },
    { 0, 0, "Oggi non vedo l'ora di ammirare\0il potere del braccialetto." },
};

ccEvMsgData spcMsg1_02[2] = {
    { 0x100, 0, "Co n ten no nce se anno iam ai.\0" },
    { 0, 0, "Ogi gnon veo lora de mirare\0el patere de bra cia lesso." },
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
    { 0x100, 0, "Ehilà! Hai imparato a giocare?\0\0\0" },
    { 0, 0, "Non preoccuparti. Ti proteggo io!\0\0\0" },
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
    { 0x100, 0, "Cosa, hai un problema?" },
    { 0, 0, "Non ti spingere troppo lontano.\0Sei debole, lo sai." },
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
    { 0x100, 0, "Ehi, cosa c'è che non va?" },
    { 0, 0, "Se hai delle spade, dalle a me,\0capito?\0\0" },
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
    { 0x100, 0, "Ehi laggiù! Vuoi il mio autografo?" },
    { 0, 0, "Non odiarmi per la mia bellezza." },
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
    { 0x100, 0, "Come ti va?" },
    { 0, 0, "Rimani all'erta anche contro i\0nemici deboli.\0\0" },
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
    { 0x100, 0, "...oh." },
    { 0, 0, "Devo diventare... più forte." },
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
    { 0x100, 0, "Oh, sguardo aperto! Vuoi che ti\0presti il mio coraggio?" },
    { 0, 0, "Dammi i tuoi oggetti rari e la mia\0gratitudine sarà il tuo compenso!" },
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
    { 0x100, 0, "E ora, cosa posso fare per te?\0\0" },
    { 0, 0, "Se vuoi possiamo fare uno scambio." },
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
    { 0x100, 0, "Sì, di che si tratta?" },
    { 0, 0, "Erba aromatica... ne hai\0trovata?" },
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
    { 0x100, 0, "Sì! Ti posso aiutare?" },
    { 0, 0, "Spero che diventeremo più forti!" },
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
    { 0x100, 0, "Sì, qualcosa non va?" },
    { 0, 0, "Dato che siamo qui, accetterò\0un regalo." },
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
    { 0x100, 0, "Cosa?\0\0\0" },
    { 0, 0, "Non ho niente da dire." },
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
    { 0x100, 0, "Sì, come posso aiutarti?" },
    { 0, 0, "Grazie a te, io non mi perdo\0più.\0\0\0\0\0\0\0" },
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
    { 0x100, 0, "Sì? Come va?" },
    { 0, 0, "Eh, vuoi scambiare qualcosa?\0Vedi di non darmi schifezze!" },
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
    { 0x100, 0, "Ah ah ah :-) È così eccitante ;D" },
    { 0, 0, "E ora? Vuoi scambiare?" },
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
    { 0x100, 0, "Posso aiutarti?\0" },
    { 0, 0, "È un bel cambiamento di ritmo.\0\0" },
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
    { 0x100, 0, "Cosa vuoi?" },
    { 0, 0, "Non c'è niente di cui parlare..." },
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
    { 0x100, 0, "Cos'è?\0\0" },
    { 0, 0, "C'è un sentiero nella direzione\0che tu vuoi, ne ho la certezza.\0" },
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
    { 0x100, 0, "d4 m3 r1c4v3r41 83n3f1c1." },
    { 0, 0, "4nd14m0 47 dun930n~" },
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

ccEvMsgData spcMsgPartyIn10_1 = { 0x100, 0, "Giusto, andiamo." };

ccEvMsgData spcMsgPartyIn10_2 = { 0x100, 0, "OK!" };

ccEvMsgData spcMsgPartyIn10_3 = { 0x100, 0, "Oh, va bene... Tieni i pantaloni!" };

ccEvMsgData spcMsgPartyIn10_4 = { 0x100, 0, "Oh, sei tu. Aspetta un attimo.\0\0" };

ccEvMsgData spcMsgPartyIn10_5 = { 0x100, 0, "Vuoi giocare con me, eh?\0Ottimo! Arrivo subito!\0" };

ccEvMsgData spcMsgPartyIn10_6 = { 0x100, 0, "Ci penso io!\0\0\0" };

ccEvMsgData spcMsgPartyIn10_7 = { 0x100, 0, "...Sto arrivando.\0\0" };

ccEvMsgData spcMsgPartyIn10_8 = { 0x100, 0, "Ascolta, sguardo aperto!\0Affrontiamo insieme un'avventura!" };

ccEvMsgData spcMsgPartyIn10_9 = { 0x100, 0, "Ehilà, dammi solo un istante.\0Arrivo subito." };

ccEvMsgData spcMsgPartyIn10_10 = { 0x100, 0, "Uhm... OK." };

ccEvMsgData spcMsgPartyIn10_11 = { 0x100, 0, "Grazie per la tua scelta! Farò del\0mio meglio!\0\0" };

ccEvMsgData spcMsgPartyIn10_12 = { 0x100, 0, "Grazie per il tuo invito!\0Oggi farò una fortuna!" };

ccEvMsgData spcMsgPartyIn10_13 = { 0x100, 0, "Sei tu... Arrivo!" };

ccEvMsgData spcMsgPartyIn10_14 = { 0x100, 0, "Grazie mille per il tuo\0invito.\0" };

ccEvMsgData spcMsgPartyIn10_15 = { 0x100, 0, "OK, eccomi, arrivo!" };

ccEvMsgData spcMsgPartyIn10_16 = { 0x100, 0, "Benissimo, sto arrivando!" };

ccEvMsgData spcMsgPartyIn10_17 = { 0x100, 0, "Divertiamoci un po'." };

ccEvMsgData spcMsgPartyIn10_18 = { 0x100, 0, "...Sì, oggi posso venire...\0credo..." };

ccEvMsgData spcMsgPartyIn10_19 = { 0x100, 0, "Vediamo... c'è qualcosa che\0posso fare per te?\0\0" };

ccEvMsgData spcMsgPartyIn10_20 = { 0x100, 0, "3h1! 4rr1v0 su8170!\0G10ch14m0!\0\0" };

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

ccEvMsgData spcMsgPartyIn11_1 = { 0x100, 0, "Bue ne, an tia mo." };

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

ccEvMsgData spcMsgPartyIn20_1 = { 0x100, 0, "Oh?\0Hai cambiato idea?" };

ccEvMsgData spcMsgPartyIn20_2 = { 0x100, 0, "Lo sapevo, lo sapevo!\0Senza di me sei perduto, eh?" };

ccEvMsgData spcMsgPartyIn20_3 = { 0x100, 0, "Ehi, vedi di deciderti, una\0buona volta!" };

ccEvMsgData spcMsgPartyIn20_4 = { 0x100, 0, "Cosa?\0Hai bisogno di me, dopotutto?" };

ccEvMsgData spcMsgPartyIn20_5 = { 0x100, 0, "Sì, sì!\0Posso giocare quando vuoi!\0\0" };

ccEvMsgData spcMsgPartyIn20_6 = { 0x100, 0, "Hai cambiato idea?\0Beh... Non farò obiezioni.\0\0" };

ccEvMsgData spcMsgPartyIn20_7 = { 0x100, 0, "...Ancora?" };

ccEvMsgData spcMsgPartyIn20_8 = { 0x100, 0, "Allora in fondo hai bisogno di me!\0Sì, naturalmente!" };

ccEvMsgData spcMsgPartyIn20_9 = { 0x100, 0, "Un cambiamento di piani?\0Devi essere sicuro quando decidi.\0\0" };

ccEvMsgData spcMsgPartyIn20_10 = { 0x100, 0, "Oh? Andiamo ancora?\0Beh, a me non dispiace..." };

ccEvMsgData spcMsgPartyIn20_11 = { 0x100, 0, "Sì! Capisco!\0Facciamo del nostro meglio!" };

ccEvMsgData spcMsgPartyIn20_12 = { 0x100, 0, "Eh? Andiamo ancora?\0Per me va bene." };

ccEvMsgData spcMsgPartyIn20_13 = { 0x100, 0, "Ci andiamo di nuovo?\0...Perfetto." };

ccEvMsgData spcMsgPartyIn20_14 = { 0x100, 0, "Ancora una volta?\0Per me sarà un piacere." };

ccEvMsgData spcMsgPartyIn20_15 = { 0x100, 0, "Cosa?\0Hai paura senza di me, vero?" };

ccEvMsgData spcMsgPartyIn20_16 = { 0x100, 0, "Mmm? Un'altra avventura? Oh, bene!\0Avevo voglia di giocare ancora!" };

ccEvMsgData spcMsgPartyIn20_17 = { 0x100, 0, "Oh?\0Hai ancora bisogno di me?\0\0" };

ccEvMsgData spcMsgPartyIn20_18 = { 0x100, 0, "Che rompiscatole sei.\0\0" };

ccEvMsgData spcMsgPartyIn20_19 = { 0x100, 0, "E così andiamo? Capisco." };

ccEvMsgData spcMsgPartyIn20_20 = { 0x100, 0, "n0n v1vr41 4 lun90 53 n0n\0" "1mp4r3r41 4 d3c1d3r71." };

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

ccEvMsgData spcMsgPartyIn21_1 = { 0x100, 0, "O?\0He i cham pia toi dea?" };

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

ccEvMsgData spcMsgPartyOut10_1 = { 0x100, 0, "Oggi è stato divertente.\0Alla prossima... forse." };

ccEvMsgData spcMsgPartyOut10_2 = { 0x100, 0, "Dopo! Non fare tardi a scuola!\0\0" };

ccEvMsgData spcMsgPartyOut10_3 = { 0x100, 0, "Dopo! Forse andremo insieme\0un'altra volta." };

ccEvMsgData spcMsgPartyOut10_4 = { 0x100, 0, "Grazie di tutto. A presto!" };

ccEvMsgData spcMsgPartyOut10_5 = { 0x100, 0, "Ti saluto! Facciamolo ancora!\0\0\0" };

ccEvMsgData spcMsgPartyOut10_6 = { 0x100, 0, "Chiamami ancora se ti serve aiuto.\0Arrivederci!\0" };

ccEvMsgData spcMsgPartyOut10_7 = { 0x100, 0, "...Arrivederci.\0" };

ccEvMsgData spcMsgPartyOut10_8 = { 0x100, 0, "Una splendida avventura!\0Arrivederci, sguardo aperto!" };

ccEvMsgData spcMsgPartyOut10_9 = { 0x100, 0, "Un'avventura assai interessante.\0Invitami ancora." };

ccEvMsgData spcMsgPartyOut10_10 = { 0x100, 0, "Grazie per oggi. Saluti..." };

ccEvMsgData spcMsgPartyOut10_11 = { 0x100, 0, "Grazie mille! E per piacere\0invitami ancora!" };

ccEvMsgData spcMsgPartyOut10_12 = { 0x100, 0, "Mmm, non ho guadagnato molto... La\0prossima volta pensiamo ai soldi!" };

ccEvMsgData spcMsgPartyOut10_13 = { 0x100, 0, "Auff! Bene così! Arrivederci!\0\0\0" };

ccEvMsgData spcMsgPartyOut10_14 = { 0x100, 0, "Grazie per oggi. Abbi cura di te.\0" };

ccEvMsgData spcMsgPartyOut10_15 = { 0x100, 0, "Arrivederci. Chiamami al più\0presto quando vuoi andare ancora!\0\0" };

ccEvMsgData spcMsgPartyOut10_16 = { 0x100, 0, "Ciao! Oggi è stato divertente. :)" };

ccEvMsgData spcMsgPartyOut10_17 = { 0x100, 0, "Bene, ci vediamo presto.\0\0\0\0\0" };

ccEvMsgData spcMsgPartyOut10_18 = { 0x100, 0, "Ora posso andare?\0\0\0" };

ccEvMsgData spcMsgPartyOut10_19 = { 0x100, 0, "È stato un viaggio molto\0soddisfacente. Vediamoci ancora." };

ccEvMsgData spcMsgPartyOut10_20 = { 0x100, 0, "45p3770 l4 pr0551m4 ch14m474, OK?\08Y3-8Y3!" };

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

ccEvMsgData spcMsgPartyOut11_1 = { 0x100, 0, "hog giè sta to dever ten te.\0Al lapro xima... forse." };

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
    { 0x100, 0, "Mmm... Allora, che cos'è?\0" },
    { 0x100, 0, "Grazie! Accetto con piacere." },
    { 0x100, 0, "Grazie! Sei una splendida persona." },
    { 0x100, 0, "È come se tu sapessi esattamente\0ciò che mi serve." },
    { 0x100, 0, "Grazie... è quasi imbarazzante\0per me ringraziarti così.\0" },
};

ccEvMsgData spcMsgPresent10_2[5] = {
    { 0x100, 0, "Beh... certo, accetto." },
    { 0x100, 0, "Grazie amico! Accetto!" },
    { 0x100, 0, "Molto generoso da parte tua. È un\0oggetto davvero bello. Grazie!" },
    { 0x100, 0, "Wow, che fortuna! Proprio ciò\0che mi serviva!" },
    { 0x100, 0, "Sicuro che sia per me?\0Caspita! Grazie davvero!\0" },
};

ccEvMsgData spcMsgPresent10_3[5] = {
    { 0x100, 0, "Va bene, ma cosa dovrei\0farci, eh?" },
    { 0x100, 0, "Se proprio te ne vuoi sbarazzare,\0posso farti questo favore." },
    { 0x100, 0, "Sei una persona davvero in gamba." },
    { 0x100, 0, "Accidenti a te! Non potrò mai\0sdebitarmi per questo!" },
    { 0x100, 0, "Dannazione... Credo che dovrò\0dirlo... Gr... Grazie..." },
};

ccEvMsgData spcMsgPresent10_4[5] = {
    { 0x100, 0, "Credo che accetterò, anche se è\0praticamente una schifezza...\0\0" },
    { 0x100, 0, "Ehi, grazie!" },
    { 0x100, 0, "Grazie. Ne farò buon uso." },
    { 0x100, 0, "Ecco qualcosa di buono. Grazie!\0" },
    { 0x100, 0, "Mi piacerebbe poter esprimere\0meglio la mia gratitudine. Grazie.\0\0" },
};

ccEvMsgData spcMsgPresent10_5[5] = {
    { 0x100, 0, "Ehi, un momento! Cosa ne\0dovrei fare?\0\0\0" },
    { 0x100, 0, "OK, accetto!" },
    { 0x100, 0, "Ehi, grazie. Ne farò buon\0uso.\0\0" },
    { 0x100, 0, "Fantastico! Non è un oggetto da\0due soldi! Grazie mille!" },
    { 0x100, 0, "Oooooh! Che splendore!\0Io... ricambierò più avanti!" },
};

ccEvMsgData spcMsgPresent10_6[5] = {
    { 0x100, 0, "...Va bene. Accetto.\0\0\0\0" },
    { 0x100, 0, "Hmm, grazie.\0\0" },
    { 0x100, 0, "Grazie, accetto.\0\0" },
    { 0x100, 0, "Grazie per questo oggetto raro.\0Lo userò con grande cura.\0\0" },
    { 0x100, 0, "Un oggetto costoso come questo?\0Grazie. Lo accetto come simbolo\0della nostra amicizia." },
};

ccEvMsgData spcMsgPresent10_7[5] = {
    { 0x100, 0, "Hmm...\0\0" },
    { 0x100, 0, "Grazie.\0" },
    { 0x100, 0, "I miei ringraziamenti." },
    { 0x100, 0, "Molte grazie. Te ne sono grato.\0\0\0" },
    { 0x100, 0, "Grazie... non dimenticherò mai\0questo giorno." },
};

ccEvMsgData spcMsgPresent10_8[5] = {
    { 0x100, 0, "Un giorno troverò il modo di\0usare questo oggetto." },
    { 0x100, 0, "Oh, grazie, sguardo aperto!\0" },
    { 0x100, 0, "Mille grazie, sguardo aperto! La\0tua gentilezza mi colpisce!" },
    { 0x100, 0, "Che splendore! Ti ringrazio molto!\0Sei il mio migliore amico!" },
    { 0x100, 0, "Wow, che oggetto meraviglioso!\0Sei un vero amico!" },
};

ccEvMsgData spcMsgPresent10_9[5] = {
    { 0x100, 0, "Va bene. Per ora, accetto." },
    { 0x100, 0, "Grazie. Sono sicuro che un giorno\0mi tornerà utile." },
    { 0x100, 0, "Non è un brutto oggetto. Ne farò\0un uso adeguato.\0\0" },
    { 0x100, 0, "Un oggetto degno di nota! Posso\0solo ammirare la tua generosità!" },
    { 0x100, 0, "Quest'oggetto è incredibile!\0Grazie! Non avere dubbi, ti\0ripagherò!" },
};

ccEvMsgData spcMsgPresent10_10[5] = {
    { 0x100, 0, "Io... uhm... uh... Grazie." },
    { 0x100, 0, "Uh... vuoi dire che è per me?\0Grazie." },
    { 0x100, 0, "Posso avere gratis questo oggetto?\0Grazie mille davvero!" },
    { 0x100, 0, "Wow! Che oggetto fantastico... Ti\0ringrazio infinitamente." },
    { 0x100, 0, "Grazie... Sono felice. Io... di\0solito non ricevo molti regali\0dalla gente." },
};

ccEvMsgData spcMsgPresent10_11[5] = {
    { 0x100, 0, "Oh, grazie infinite." },
    { 0x100, 0, "Grazie mille davvero! Me ne\0servirò al meglio!\0\0" },
    { 0x100, 0, "Che pensiero carino! Grazie\0mille davvero!" },
    { 0x100, 0, "Un oggetto tanto prezioso... posso\0averlo davvero? Grazie mille,\0davvero." },
    { 0x100, 0, "Che oggetto fantastico! Grazie!\0Ne avrò cura in eterno!" },
};

ccEvMsgData spcMsgPresent10_12[5] = {
    { 0x100, 0, "Mmm? Se vuoi farmi questa offerta,\0la accetto.\0\0" },
    { 0x100, 0, "Oh, grazie! Accetto." },
    { 0x100, 0, "Che tempismo! È proprio ciò che\0stavo cercando.\0" },
    { 0x100, 0, "Ehi, grazie! Sei sicuro che posso\0accettare un oggetto così bello?" },
    { 0x100, 0, "Oh, wow! Che oggetto fantastico!\0Un milione di grazie!\0\0" },
};

ccEvMsgData spcMsgPresent10_13[5] = {
    { 0x100, 0, "Bah. Accetto.\0\0\0" },
    { 0x100, 0, "Va bene, ne farò buon uso!" },
    { 0x100, 0, "Un ottimo oggetto. Mi tornerà\0utile." },
    { 0x100, 0, "Un oggetto costoso. Grazie.\0\0\0" },
    { 0x100, 0, "Che oggetto meraviglioso! Ammiro\0la tua generosità." },
};

ccEvMsgData spcMsgPresent10_14[5] = {
    { 0x100, 0, "Grazie mille davvero!" },
    { 0x100, 0, "Grazie mille! Per me sarà sempre\0un tesoro.\0" },
    { 0x100, 0, "Grazie infinite. Sono così felice!" },
    { 0x100, 0, "Un dono fantastico! Grazie mille!\0Ne avrò sempre cura!" },
    { 0x100, 0, "Che dono stupendo! Grazie, grazie\0davvero. Sono molto felice!" },
};

ccEvMsgData spcMsgPresent10_15[5] = {
    { 0x100, 0, "Eh? Che oggetto sarebbe?" },
    { 0x100, 0, "Sì, accetto. Grazie." },
    { 0x100, 0, "Ehi, mi leggi nel pensiero. È\0proprio ciò che volevo." },
    { 0x100, 0, "Wow, è carino da parte tua.\0Penso proprio che accetterò." },
    { 0x100, 0, "Ma sei davvero convinto?\0Io... uh... uhm... Grazie!" },
};

ccEvMsgData spcMsgPresent10_16[5] = {
    { 0x100, 0, "Mmmm.... :/ Non so bene che roba\0sia, ma credo che accetterò." },
    { 0x100, 0, "Grazie, accetto! :)" },
    { 0x100, 0, "Oh, wow! Grazie! Eh eh eh, che\0fortuna ;)" },
    { 0x100, 0, "Caspita! Esattamente ciò che\0volevo! Grazie mille! :D" },
    { 0x100, 0, "Ma no! Mi fai un regalo simile?\0Evvivaaa! :* Un altro pezzo per la\0mia collezione!" },
};

ccEvMsgData spcMsgPresent10_17[5] = {
    { 0x100, 0, "Quando scegli un regalo, ti\0conviene pensarci bene prima.\0\0" },
    { 0x100, 0, "Che regalo carino." },
    { 0x100, 0, "Grazie, accetto il regalo." },
    { 0x100, 0, "Ehi! Che oggetto prezioso.\0Grazie, grazie a te!\0" },
    { 0x100, 0, "Ti aspetti qualcosa in cambio di\0un oggetto così prezioso?\0È quello che mi domando...\0\0\0" },
};

ccEvMsgData spcMsgPresent10_18[5] = {
    { 0x100, 0, "Non accetto." },
    { 0x100, 0, "Non importa...\0\0\0\0" },
    { 0x100, 0, "Mmm... grazie.\0\0" },
    { 0x100, 0, "Davvero posso...?" },
    { 0x100, 0, "Uh... ti devo ringraziare." },
};

ccEvMsgData spcMsgPresent10_19[5] = {
    { 0x100, 0, "Non preoccuparti per me." },
    { 0x100, 0, "Capisco. Ne farò buon uso." },
    { 0x100, 0, "Grazie mille. Lo serberò\0come un tesoro." },
    { 0x100, 0, "Un oggetto davvero magnifico...\0Non dimenticherò questo giorno.\0" },
    { 0x100, 0, "Mi spiace... Non so come esprimere\0i miei sentimenti di gratitudine." },
};

ccEvMsgData spcMsgPresent10_20[5] = {
    { 0x100, 0, "v4l3 p0c0.\0\0" },
    { 0x100, 0, "OK, n3 f4r0' u50." },
    { 0x100, 0, "N0n è n13n73 m4l3." },
    { 0x100, 0, "N0n 73 l0 v1370." },
    { 0x100, 0, "Wow! 531 d4vv3r0 93n3r050!" },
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
    { 0x100, 0, "Uuu mmm... Ec cozè kue stac osa?" },
    { 0x100, 0, "Graz! Ass etto uolen tie ri." },
    { 0x100, 0, "Gra! Sciei nab rav aper sciona.\0" },
    { 0x100, 0, "Parke tu scia ico sami ser fe.\0\0" },
    { 0x100, 0, "Gra ze... Mis sem to ibara za toa\0riga siar ti cu sì." },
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
    { 0x100, 0, "Sono Johnny, il Grunty vagante.\0" },
    { 0x1, 0, "Se mi fermo, muoio." },
    { 0, 0, "Smettila di parlarmi!" },
    { 0x1, 0, "Non ti ho mai visto in giro\0prima." },
    { 0, 0, "Chi... sei tu?\0\0" },
    { 0x1, 0, "Mai sentito parlare del\0Grunty rock?" },
    { 0x1, 0, "Era il più veloce della tribù.\0\0" },
    { 0, 0, "Se lo incontri, digli 'ciao'\0da parte mia." },
};

ccEvMsgData inuMsg1[7] = {
    { 0x100, 0, "Io sciono Sal, Grunty vagante,\0lo sciai?" },
    { 0x1, 0, "E tu allevi dei jovani in\0wella sctalla?" },
    { 0, 0, "Welli sciono figli miei, capito?\0Vedi di tirarli sciu bene." },
    { 0x1, 0, "L'aria di wescta città è pura\0e pulita." },
    { 0, 0, "Non ti scembra?\0" },
    { 0x1, 0, "Conosi Grunty de ferro, nevvero?" },
    { 0, 0, "Vabbene, non è problema sce non\0lo conosi. Lasa sctare.\0" },
};

ccEvMsgData inuMsg2[7] = {
    { 0x100, 0, "Il mio nome, diciamo, è Lottel,\0il Grunty vagante?" },
    { 0x1, 0, "Io, diciamo, amo vagabondare qui?" },
    { 0, 0, "E, diciamo, lasciami stare, OK?\0\0\0" },
    { 0x1, 0, "Ma qui, diciamo, la gente non\0riesce a rilassarsi?" },
    { 0, 0, "Dovrebbero tutti, diciamo,\0camminare più lentamente, sì?\0" },
    { 0x1, 0, "Senti, diciamo, hai mai sentito\0nominare Grunty ossuto?" },
    { 0, 0, "Vero? Allora, diciamo, fa nulla." },
};

ccEvMsgData inuMsg3[7] = {
    { 0x100, 0, "Mi chiamo Suzie, Grunty vagante." },
    { 0x1, 0, "Adoro questa città, perché?" },
    { 0, 0, "Eh eh eh... Non sono affari\0tuoi." },
    { 0x1, 0, "Ti spiace? Ma che cosa stai\0fissando?" },
    { 0, 0, "Fissa quanto ti pare, ma io\0non scambierò con te." },
    { 0x1, 0, "Conosci Grunty acquatico?" },
    { 0, 0, "No, dici? Va bene, non importa.\0" },
};

ccEvMsgData chibiMsg[35] = {
    { 0x100, 0, "Papà! Ho fame, oink!" },
    { 0, 0, "Ho fame, mangerei qualunque cosa!" },
    { 0, 0, "Ho fame, oink! Dammi qualcosa da\0mangiare, oink!\0" },
    { 0x1, 0, "Voglio cose alla menta, oink!\0\0\0" },
    { 0, 0, "Si trovano vicino a una faccia\0squadrata caldissima, oink!" },
    { 0x1, 0, "Voglio delle cose crude e\0piccanti, oink!" },
    { 0, 0, "Crescono vicino a una\0vecchia strana arma, oink!" },
    { 0x1, 0, "Voglio qualcosa di succoso, oink!" },
    { 0, 0, "Cresce vicino a delle costole\0che erano un oceano, oink!" },
    { 0x1, 0, "Voglio delle cose molto dolci e\0rotonde, oink!\0\0" },
    { 0, 0, "Crescono vicino ai cirripedi,\0oink!\0\0" },
    { 0x1, 0, "Voglio delle cose fredde e\0piccanti, oink!" },
    { 0, 0, "Crescono vicino a una grossa\0statua del Budda, oink!" },
    { 0x1, 0, "Voglio qualcosa di freddo e\0molto dolce, oink!\0\0" },
    { 0, 0, "Crescono vicino a un pilastro\0molto freddo, oink!" },
    { 0x1, 0, "Voglio delle cose bianche e\0gustose, oink!" },
    { 0, 0, "Crescono vicino a un muro in\0fondo a un labirinto, oink!\0" },
    { 0x1, 0, "Voglio qualcosa di molto\0dolce, oink!" },
    { 0, 0, "Crescono vicino a grossi\0bozzoli, oink!" },
    { 0x1, 0, "Voglio qualcosa che mi faccia\0diventare grande, oink!\0\0" },
    { 0, 0, "Crescono all'ombra dei funghi\0sui macigni, oink!\0" },
    { 0x1, 0, "Voglio qualcosa di rumoroso, oink!" },
    { 0, 0, "Crescono vicino a una torre\0puntuta, oink!" },
    { 0x1, 0, "Voglio qualcosa di croccante e\0dolce, oink!" },
    { 0, 0, "Crescono nel cuore della foresta\0verde, oink!" },
    { 0x1, 0, "Voglio qualcosa di veramente\0amaro, oink!" },
    { 0, 0, "Si trovano nel cuore di un\0labirinto molto buio, oink!" },
    { 0x1, 0, "Voglio qualcosa di veramente\0aspro, oink!" },
    { 0, 0, "Si trovano nel cuore di una\0galleria molto bizzarra, oink!\0" },
    { 0x1, 0, "Voglio qualcosa di veramente\0salato, oink!" },
    { 0, 0, "Si trovano in una caverna molto\0profonda, oink!\0" },
    { 0x1, 0, "Voglio qualcosa che abbia il\0gusto del sangue, oink!" },
    { 0, 0, "Si trovano nello stomaco di un\0mostro davvero terribile, oink!\0\0" },
    { 0x1, 0, "Voglio qualcosa di veramente\0costoso, oink!" },
    { 0, 0, "Se ne trovano poche dentro\0una storia importante, oink!" },
};

ccEvMsgData chibiMsgB[35] = {
    { 0x100, 0, "Papà! Ho fame, oink!" },
    { 0, 0, "Ho fame, mangerò qualunque cosa!" },
    { 0, 0, "Ho fame, oink! Voglio qualcosa da\0mangiare, oink!" },
    { 0x1, 0, "Voglio delle mentine per Grunty." },
    { 0, 0, "Si trovano vicino a una faccia\0squadrata caldissima, oink!" },
    { 0x1, 0, "Voglio Cipolle del tramonto, oink!" },
    { 0, 0, "Crescono vicino a una\0vecchia strana arma, oink!" },
    { 0x1, 0, "Dammi un Cactus serpente, oink!\0" },
    { 0, 0, "Cresce vicino a delle costole\0che erano un oceano, oink!" },
    { 0x1, 0, "Voglio dei Meloni Oh no!, oink!\0\0" },
    { 0, 0, "Crescono vicino ai cirripedi,\0oink!\0\0" },
    { 0x1, 0, "Voglio Funghi Cordyceps, oink!\0\0" },
    { 0, 0, "Crescono vicino a una grossa\0statua del Budda, oink!" },
    { 0x1, 0, "Voglio Ciliege albine, oink!" },
    { 0, 0, "Crescono vicino a un pilastro\0molto freddo, oink!" },
    { 0x1, 0, "Voglio Radici vegetali, oink!\0\0\0" },
    { 0, 0, "Crescono vicino a un muro in\0fondo a un labirinto, oink!\0" },
    { 0x1, 0, "Voglio delle Zucche, oink!\0\0" },
    { 0, 0, "Crescono vicino a grossi\0bozzoli, oink!" },
    { 0x1, 0, "Voglio dei Funghi, oink!" },
    { 0, 0, "Crescono all'ombra dei funghi\0sui macigni, oink!\0" },
    { 0x1, 0, "Voglio delle Mandragole, oink!\0\0" },
    { 0, 0, "Crescono vicino a una torre\0puntuta, oink!" },
    { 0x1, 0, "Voglio delle Mele sporche, oink!\0" },
    { 0, 0, "Crescono nel cuore della foresta\0verde, oink!" },
    { 0x1, 0, "Voglio Uova non mature, oink!\0\0\0" },
    { 0, 0, "Si trovano nel cuore di un\0labirinto molto buio, oink!" },
    { 0x1, 0, "Voglio Uova di orso-gatto, oink!" },
    { 0, 0, "Si trovano nel cuore di una\0galleria molto bizzarra, oink!\0" },
    { 0x1, 0, "Voglio Uova invisibili, oink!\0\0\0" },
    { 0, 0, "Si trovano in una caverna molto\0profonda, oink!\0" },
    { 0x1, 0, "Voglio Uova insanguinate, oink!\0\0" },
    { 0, 0, "Si trovano nello stomaco di un\0mostro davvero terribile, oink!\0\0" },
    { 0x1, 0, "Voglio delle Uova d'oro, oink!\0\0" },
    { 0, 0, "Se ne trovano poche dentro\0una storia importante, oink!" },
};

ccEvMsgData pgEvoMsg[2] = {
    { 0x100, 0, "Uh? Sta succedendo qualcosa!" },
    { 0x100, 0, "Questo corpo sta cambiando.\0Sta diventando il corpo di\0un adulto!" },
};

ccEvMsgData kusoKizokuMsg[16] = {
    { 0x100, 0, "Oh, mon ami? Hai bisogno di me?\0" },
    { 0x1, 0, "Oh, mon ami! Grazie! Per merito\0tuo sono diventato un gentiluomo!" },
    { 0x1, 0, "Per ringraziarti di tutte le tue\0amorevoli cure, voglio farti\0avere questo, mon ami!" },
    { 0x1, 0, "Usalo nel territorio per\0chiamarmi, mon ami!" },
    { 0, 0, "Mi sdebiterò con te,\0mon ami!" },
    { 0x1, 0, "Anche se ora sono un gentiluomo,\0in questa città non servono due\0Grunty nobili.\0" },
    { 0, 0, "Adieu! Grazie, mon ami!" },
    { 0x1, 0, "Oh, mon ami! Vuoi fare scambio\0per avere il mio tesoro?" },
    { 0, 0, "Se mi adori, naturalmente mi\0darai qualcosa di bello, oui?\0" },
    { 0, 0, "Mon ami! Mon ami! Ahahaha!!!" },
    { 0x1, 0, "Scusami...\0\0\0" },
    { 0, 0, "...stavo pensando a Felzen...\0Ma poi, tu chi sei?" },
    { 0x1, 0, "Rispetto a Maria Antonietta, non\0sei nulla. La dovrai servire per\0tutta l'eternità." },
    { 0, 0, "E anche me! AHAHAHAHAHAHA!" },
    { 0x1, 0, "Oh, mon ami! Grazie! Per merito\0tuo sono diventato un gentiluomo!" },
    { 0, 0, "Mi sdebiterò con te,\0mon ami!" },
};

ccEvMsgData kusoIronMsg[13] = {
    { 0x100, 0, "Padrone, cosa devo fare? Clang!\0" },
    { 0x1, 0, "Oh padrone! Grazie infinite!\0Grazie a te, ho terminato il\0mio sviluppo, clang!" },
    { 0x1, 0, "Per ripagarti delle tue amorevoli\0cure, accetta questo, clang!\0\0" },
    { 0x1, 0, "Usalo nel territorio per\0chiamarmi, clang!" },
    { 0, 0, "Ripagherò il mio debito, clang!\0" },
    { 0x1, 0, "Anche se sono ormai adulto, in\0questa città non servono due\0Grunty di ferro, clang!" },
    { 0, 0, "Grazie, clang! Arrivederci, clang!" },
    { 0, 0, "Padrone, mi sei mancato, clang!\0Vogliamo fare uno scambio, clang?" },
    { 0, 0, "Un giorno correrò ancora con te\0sul territorio, clang!\0" },
    { 0, 0, "Padrone mio... Il mio dorso non\0è quello di uno scarabeo, clang!" },
    { 0, 0, "Padrone... La corazza che indosso\0è del mio vecchio padrone, clang!" },
    { 0x1, 0, "Oh padrone! Grazie infinite!\0Grazie a te, ho terminato il\0mio sviluppo, clang!" },
    { 0, 0, "Ripagherò il mio debito, clang!\0" },
};

ccEvMsgData poisonGusoMsg[15] = {
    { 0x100, 0, "Padrone? Che c'è, cra cra?" },
    { 0x1, 0, "Oh, padrone! Grazie, cra cra!\0Grazie a te, ho terminato il\0mio sviluppo, cra cra!" },
    { 0x1, 0, "Per ringraziarti di avermi\0allevato, prendi questo, cra cra!" },
    { 0x1, 0, "Voglio che lo usi nel territorio\0per chiamarmi, cra cra!" },
    { 0, 0, "Devo ripagare il mio debito verso\0di te, cra cra!" },
    { 0, 0, "Anche se sono ormai adulto, in\0questa città non servono due\0Grunty velenosi, cra cra!" },
    { 0, 0, "Saluti, cra cra! Grazie, cra cra!" },
    { 0, 0, "Padrone, sei molto rosso oggi,\0cra cra! Facciamo scambio, cra?\0\0" },
    { 0x1, 0, "Mi sento solo, cra cra... Nessuno\0vuole essermi amico, cra cra.\0" },
    { 0, 0, "Perché sono diverso da tutti gli\0altri, cra cra?\0\0" },
    { 0x1, 0, "Nonostante questo, posso vedere\0moltissime cose, cra cra!" },
    { 0, 0, "Io, padrone, ti seguo sempre con\0lo sguardo, cra cra!" },
    { 0, 0, "Voglio che mi parli di più, cra\0cra... Padrone, non ti piaccio,\0cra cra?" },
    { 0x1, 0, "Oh, padrone! Grazie, cra cra!\0Grazie a te, ho terminato il\0mio sviluppo, cra cra!" },
    { 0, 0, "Devo ripagare il mio debito verso\0di te, cra cra!" },
};

ccEvMsgData kusoBoneMsg[17] = {
    { 0x100, 0, "Padrone? Che c'è, clac?" },
    { 0x1, 0, "Padrone! Grazie, clac! Grazie a\0te sono adulto, clac!" },
    { 0x1, 0, "Grazie per avermi allevato, ti\0darò questo, clac!" },
    { 0x1, 0, "Usalo nel territorio per\0chiamarmi, clac!" },
    { 0, 0, "Devo ripagare il mio debito verso\0di te, clac!\0\0" },
    { 0x1, 0, "Anche se sono ormai adulto, in\0questa città non servono due\0Grunty ossuti, clac!" },
    { 0, 0, "Saluti, clac! Grazie, clac!" },
    { 0, 0, "Ti darò un oggetto ricco e liscio\0per uno spesso e gustoso, clac!" },
    { 0, 0, "Il mio corpo è pieno di sogni,\0clac!" },
    { 0, 0, "Anche se mi restano solo le ossa,\0i sogni si avvereranno, clac!\0" },
    { 0, 0, "Qualunque cosa succeda, avrò\0sempre le mie ossa, clac!" },
    { 0, 0, "Padrone! Grazie, clac! Grazie a\0te sono adulto, clac!" },
    { 0, 0, "Devo ripagare il mio debito verso\0di te, clac!\0\0" },
    { 0, 0, "Facciamo uno scambio, clac?" },
    { 0, 0, "Ti va bene, clac? OK, clac!" },
    { 0, 0, "Vuoi scambiare ancora, clac?" },
    { 0, 0, "Facciamo altri scambi, clac!" },
};

ccEvMsgData suneGusoMsg[18] = {
    { 0x100, 0, "Capo? Come va, sssss?" },
    { 0x1, 0, "Capo! Grazie, sssss! Grazie a te\0sono adulto, sssss!\0\0" },
    { 1, 0, "Grazie per avermi allevato, ti\0voglio dare questo, sssss!" },
    { 0, 0, "Usalo nel territorio per\0chiamarmi, sssss!" },
    { 0, 0, "Ti servirò al meglio, sssss!" },
    { 0x1, 0, "Anche se sono ormai adulto, in\0questa città non servono due\0Grunty serpente, sssss!" },
    { 0, 0, "Grazie, sssss! Arrivederci, sssss!" },
    { 0, 0, "Scambierò le mie belle cose con\0le tue belle cose, capo, sssss!\0" },
    { 0, 0, "Io sono... un diavoletto, sssss!\0\0" },
    { 0, 0, "Dove? Dovremmo andare insieme,\0sssss!\0" },
    { 0x1, 0, "Sssss..." },
    { 0, 0, "Troppo rumoroso, sssss? Posso\0parlare solo così, sssss!" },
    { 0x1, 0, "Capo! Grazie, sssss! Grazie a te\0sono adulto, sssss!\0\0" },
    { 0, 0, "Ti servirò al meglio, sssss!" },
    { 0, 0, "Vuoi scambiare qualcosa, sssss?\0" },
    { 0, 0, "Ti va bene, sssss? OK, sssss!\0\0\0" },
    { 0, 0, "Vuoi scambiare ancora, sssss?\0\0\0" },
    { 0, 0, "Ci vediamo, sssss!" },
};

ccEvMsgData kusoAquaMsg[19] = {
    { 0, 0, "Re rosso? Ti serve qualcosa,\0glubglub?" },
    { 0x1, 0, "Re rosso, grazie, glubglub!\0Grazie a te sono maturato,\0glubglub!" },
    { 0x1, 0, "Per ringraziarti di avermi\0allevato prendi questo, glubglub!\0" },
    { 0x1, 0, "Usalo nel territorio per\0chiamarmi, glubglub!" },
    { 0, 0, "Devo ripagare il mio debito verso\0di te, glubglub!" },
    { 0x1, 0, "Anche se sono ormai adulto, in\0questa città non servono due\0Grunty acquatici, glubglub!" },
    { 0, 0, "Saluti, glubglub! Grazie,\0glubglub!" },
    { 0, 0, "Scambio gli oggetti del Re rosso\0con quelli che galleggiano nel\0mare, glubglub!\0" },
    { 0, 0, "Il mio cuore è così puro, come il\0mio corpo, glubglub...\0\0" },
    { 0, 0, "La mia vita non sarà come schiuma\0che svanisce, vivrò intensamente,\0glubglub!" },
    { 0x1, 0, "Onde... Spingo e poi tiro...\0tiro e poi spingo... glubglub..." },
    { 0x1, 0, "...non è ciò che faccio." },
    { 0, 0, "Andrò quando andrò, glubglub!\0\0\0" },
    { 0x1, 0, "Re rosso, grazie, glubglub!\0Grazie a te sono maturato,\0glubglub!" },
    { 0, 0, "Devo ripagare il mio debito verso\0glubglub!" },
    { 0, 0, "Cosa vuoi scambiare, glubglub?\0\0" },
    { 0, 0, "Va bene, glubglub? OK, glubglub!" },
    { 0, 0, "Vuoi scambiare ancora, glubglub?\0\0\0" },
    { 0, 0, "Facciamolo ancora, glubglub!\0\0" },
};

ccEvMsgData kusoMilkMsg[17] = {
    { 0x100, 0, "Oh, come va, tesoro%9%A?\0" },
    { 0x1, 0, "Oh, tesoro! Grazie%9%A! Grazie a\0te, ho raggiunto la maturità%9%A!" },
    { 0x1, 0, "Oh, ora posso amare il mio\0tesoro%9%A! Prendi questo%9%A!" },
    { 0x1, 0, "Oh, usalo nel territorio per\0chiamarmi%9%A!" },
    { 0, 0, "Oh, ripagherò il mio debito e\0anche di più%9%A!\0" },
    { 0x1, 0, "Pur avendo raggiunto l'età\0adulta, in questa città non\0servono due Grunty dolci, %9%A!" },
    { 0, 0, "Grazie%9%A! Non è un addio%9%A.\0" },
    { 0, 0, "Oh, vuoi fare uno scambio,\0tesoro%9%A?" },
    { 0, 0, "Tesoro, ti amo! Eh eh eh\0eh...%9%A" },
    { 0, 0, "Tesoro, se mi inganni, ti colpirò\0con il super-ultra-mega schiaffo\0atomico! Capito%9%A?" },
    { 0, 0, "Tesoro, portami fuori, vuoi%9%A?\0Oh, andrei da qualsiasi parte\0quando sono con te, tesoro%9%A!" },
    { 0x1, 0, "Oh, tesoro! Grazie%9%A! Grazie a\0te, ho raggiunto la maturità%9%A!" },
    { 0, 0, "Oh, ripagherò il mio debito e\0anche di più%9%A!\0" },
    { 0, 0, "Oh, facciamo uno scambio%9%A?\0\0\0" },
    { 0, 0, "Va bene%9%A? OK%9%A!" },
    { 0, 0, "Oh, vuoi scambiare ancora%9%A?\0\0" },
    { 0, 0, "Oh, sarà per un'altra volta%9%A!" },
};

ccEvMsgData kusoRockerMsg[17] = {
    { 0, 0, "Piccolo! Cosa ti serve?" },
    { 0x1, 0, "Grazie, piccolo! Grazie a te ora\0sono grande grande, piccolo!" },
    { 0x1, 0, "Vengo dai bassifondi... ma tu\0sei stato buono con me, piccolo!\0Prendi questo, piccolo!" },
    { 0x1, 0, "Usalo nel territorio per\0chiamarmi quando vuoi, piccolo!" },
    { 0, 0, "Il sabato sera, quando mi scateno\0non mi fermo più, piccolo!\0" },
    { 0x1, 0, "Anche se ora sono grande...\0piccolo, non c'è bisogno di due\0Grunty rock, piccolo!" },
    { 0, 0, "Saluti, piccolo! Tesoro mio!\0\0" },
    { 0, 0, "Vuoi scambiare la mia anima\0ardente con i tuoi averi, piccolo?\0\0" },
    { 0, 0, "Fantastico, piccolo..." },
    { 0, 0, "Mi sento bruciare, piccolo...\0\0\0" },
    { 0, 0, "Sto prendendo fuoco, piccolo...\0" },
    { 0x1, 0, "Grazie, piccolo! Grazie a te ora\0sono grande grande, piccolo!" },
    { 0, 0, "Il sabato sera, quando mi scateno\0non mi fermo più, piccolo!\0" },
    { 0, 0, "Cosa vuoi scambiare, piccolo?\0\0\0" },
    { 0, 0, "Ti va bene, piccolo? OK, piccolo!\0\0\0" },
    { 0, 0, "Vuoi scambiare ancora, piccolo?\0" },
    { 0, 0, "Alla prossima, piccolo!" },
};

ccEvMsgData kusoWoodMsg[22] = {
    { 0x100, 0, "Eh eh! Come posso aiutarti?" },
    { 0x1, 0, "Eh eh! Grazie mille! Mi sento\0un uomo nuovo!\0\0" },
    { 0x1, 0, "Come premio delle tue amorevoli\0cure, vuoi accettare questo?" },
    { 0x1, 0, "Usalo nel territorio per\0chiamarmi." },
    { 0, 0, "Non ti preoccupare... Lascia che\0un vecchio si sdebiti...\0" },
    { 0x1, 0, "Purtroppo... In questa città serve\0un solo Grunty legnoso... lo sai?" },
    { 0, 0, "Saluti! Hai la mia gratitudine..." },
    { 0, 0, "Perfino uno strambo come me ha un\0\"oggetto raro\" o due... Beh,\0vuoi fare uno scambio?" },
    { 0x1, 0, "Lo so..." },
    { 0, 0, "So fin troppo bene quante\0avventure hai superato." },
    { 0x1, 0, "Tu...\0\0\0" },
    { 0x1, 0, "Sei la copia sputata di mio\0figlio!\0\0\0" },
    { 0x1, 0, "Eh eh eh...\0\0" },
    { 0, 0, "Ho mentito. Perdonami." },
    { 0x1, 0, "È quasi come se... questo vecchio\0fosse stato creato da te..." },
    { 0, 0, "Come potrei dunque rifiutare la\0tua richiesta?\0\0" },
    { 0x1, 0, "Eh eh! Grazie mille! Mi sento\0un uomo nuovo!\0\0" },
    { 0, 0, "Non ti preoccupare... Lascia che\0un vecchio si sdebiti...\0" },
    { 0, 0, "Ora... quale vuoi scambiare?" },
    { 0, 0, "Hai scelto? Bene, procediamo!\0\0\0" },
    { 0, 0, "Vuoi scambiare ancora?" },
    { 0, 0, "Alla prossima, allora!\0\0" },
};

ccEvMsgData kiteSelfTalk[2] = {
    { 0x100, "#0", "(Stare qui non ha senso...)" },
    { 0x100, "#0", "(Ho un brutto presentimento...\0Per ora non facciamolo.)" },
};

ccEvMsgData bearMsg_00[1] = {
    { 0x100, 0, "Mmm? Vuoi qualcosa da questo\0vecchio?" },
};

ccEvMsgData bearMsg_01[1] = {
    { 0, 0, "Oh, mi spiace. Sono soltanto i\0vaneggiamenti di un vecchio.\0Ignorali. Va bene, più tardi." },
};

ccEvMsgData bearMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData bearMsg_03[2] = {
    { 0x1, 0, "Ora che non possiamo uccidere i\0giocatori, c'è molta più pace..." },
    { 0, 0, "Prima si potevano uccidere i\0giocatori... Era brutto quando i\0Cavalieri Cremisi si sono divisi.\0" },
};

ccEvMsgData bearMsg_04[2] = {
    { 0x1, 0, "Se sei bloccato, ti aiuterò.\0No... mi sa che è questo vecchio\0a essere bloccato..." },
    { 0, 0, "Mi spiace, si tratta del mondo\0reale. La scadenza è vicina..." },
};

ccEvMsgData bearMsg_05[2] = {
    { 0x1, 0, "Chissà cosa sta facendo Tsukasa?" },
    { 0, 0, "Oh... è un giocatore che conosco.\0Sono successe parecchie\0cose..." },
};

ccEvMsgData bearMsg_06[2] = {
    { 0x1, 0, "Dato che sei qui, perché non\0scambi con me?\0" },
    { 0, 0, "Sono qui da un po' di tempo, ho\0degli oggetti interessanti." },
};

ccEvMsgData bearMsg_07[2] = {
    { 0x1, 0, "Qui non sono un patetico uomo\0d'affari... sono uno spadista.\0" },
    { 0, 0, "Beh, potrebbe essere solo una\0fuga dalla realtà, ma è proprio\0ciò che mi piace di questo mondo.\0" },
};

ccEvMsgData bearMsg_08[2] = {
    { 0x1, 0, "Pensando a ciò che è successo...\0Potremmo essere stati inghiottiti\0da qualche onda enorme." },
    { 0, 0, "Oh, è solo il vecchio che parla\0fra sé. Non badare a me." },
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
    { 0x100, 0, "Ciao! Sono Mimiru!" },
};

ccEvMsgData mimiruMsg_01[2] = {
    { 0x1, 0, "Oh, spiacente. Ho ricevuto posta,\0ci sentiamo dopo!" },
    { 0, 0, "Cosa? Il luogo della riunione\0cambia ancora?\0\0" },
};

ccEvMsgData mimiruMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData mimiruMsg_03[1] = {
    { 0, 0, "I tuoi amici mi somigliano. Forse\0avrei dovuto scegliere colori\0vivaci per questo personaggio..." },
};

ccEvMsgData mimiruMsg_04[2] = {
    { 0x1, 0, "Sì. A-20 continua con il suo\0folle piano. Perché non pensa\0a me?" },
    { 0, 0, "Non sei d'accordo?" },
};

ccEvMsgData mimiruMsg_05[2] = {
    { 0x1, 0, "Credo che non sia tutto a posto,\0la città è nel caos totale...\0Oh, ma tutto questo..." },
    { 0, 0, "...è stato causato da...? Scusa.\0Non badare a me." },
};

ccEvMsgData mimiruMsg_06[1] = {
    { 0, 0, "Mi è giunta voce di un mostro a\0forma di bilanciere...\0Non può essere... dico bene?" },
};

ccEvMsgData mimiruMsg_07[1] = {
    { 0, 0, "Ormai gioco da un po'. So che non\0ho quell'aspetto. Stavo solo\0aspettando..." },
};

ccEvMsgData mimiruMsg_08[1] = {
    { 0, 0, "Se continui a giocare, potresti\0non riuscire più a staccarti!" },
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
    { 0x100, 0, "Come va? Sono Crim, il Tuono\0rosso. Volevi qualcosa?" },
};

ccEvMsgData crimMsg_01[1] = {
    { 0, 0, "OK! Bene, siamo a posto? Ho molto\0da fare in questi giorni..." },
};

ccEvMsgData crimMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData crimMsg_03[1] = {
    { 0, 0, "Odio quelle che voi chiamate\0mode. Hai un animo ardente?\0\0" },
};

ccEvMsgData crimMsg_04[2] = {
    { 0x1, 0, "La gente ha molti problemi di\0ansia... ma sai che la risposta\0si trova nel cuore?" },
    { 0, 0, "Ascolta te stesso... ascolta il\0tuo cuore e la tua anima, lì\0troverai le risposte!" },
};

ccEvMsgData crimMsg_05[2] = {
    { 0x1, 0, "\"Nashan. Se vuoi sapere la\0verità, devi anche sapere che ti\0serve il coraggio di accettarla\"." },
    { 0, 0, "...È una specie di magia privata.\0Posso vedere qualcosa di grande\0nei tuoi occhi!" },
};

ccEvMsgData crimMsg_06[1] = {
    { 0, 0, "Conosci Grunty rock? Ha un animo\0come il mio!" },
};

ccEvMsgData crimMsg_07[2] = {
    { 0x1, 0, "Voi dovreste essere quelli che\0abbiamo inviato a..." },
    { 0, 0, "Credo che sia tutto finito. Ora\0potremo goderci il gioco vero!\0\0" },
};

ccEvMsgData crimMsg_08[1] = {
    { 0, 0, "\"The World\" è un gioco! E se è\0un gioco, devi divertirti!" },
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
    { 0x100, 0, "Eh eh..." },
};

ccEvMsgData a20Msg_01[1] = {
    { 0, 0, "Beh, devo incontrare qualcuno e\0me ne vado. Stavolta spero di\0non morire..." },
};

ccEvMsgData a20Msg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData a20Msg_03[2] = {
    { 0x1, 0, "Continuo a fuggire, quindi il\0mio livello non aumenta..." },
    { 0, 0, "Ma ho già visto tutti i posti di\0livello inferiore e mi annoio.\0" },
};

ccEvMsgData a20Msg_04[1] = {
    { 0, 0, "Sto cercando qualcuno che venga\0con me, ma quando scoprono dove\0voglio andare, rifiutano." },
};

ccEvMsgData a20Msg_05[1] = {
    { 0, 0, "A-3 sta ancora cercando il\0Grunty d'oro. Forse non gli va\0che io ne abbia trovato uno..." },
};

ccEvMsgData a20Msg_06[1] = {
    { 0, 0, "La mia statura dovrebbe essere\0aumentata, ma sarà solo fantasia." },
};

ccEvMsgData a20Msg_07[1] = {
    { 0, 0, "Vuoi scambiare con me? Oh, ma io\0non scambio il Grunty d'oro!" },
};

ccEvMsgData a20Msg_08[1] = {
    { 0, 0, "I compagni di classe hanno\0iniziato a giocare con me, ma il\0mio livello non è salito >_<" },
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
    { 0x100, 0, "Oh, sei l'amico di mia sorella...\0uhm... uh... Ciao." },
};

ccEvMsgData kazMsg_01[1] = {
    { 0, 0, "Oh, non riferire a mia sorella\0ciò che ho detto! Quando si\0arrabbia è intrattabile! :)" },
};

ccEvMsgData kazMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData kazMsg_03[2] = {
    { 0x1, 0, "Mia sorella ha preso il terminale\0e così ora sto giocando da un\0Internet café..." },
    { 0, 0, "Si infuria e dice: \"Guarda cos'è\0successo la volta scorsa!\"...\0Ma a lei sta bene giocare..." },
};

ccEvMsgData kazMsg_04[2] = {
    { 0x1, 0, "In questi giorni mia sorella\0parla solo di te, di come voi due\0parlate bla bla e altre cose..." },
    { 0, 0, "............\0............\0Cura mia sorella per me... :)" },
};

ccEvMsgData kazMsg_05[2] = {
    { 0x1, 0, "Ma come fai a sopportarla?" },
    { 0, 0, "Se non fosse mia sorella, non la\0degnerei di un saluto... :)" },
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
    { 0x100, 0, "Oh, sei tu. Grazie mille!" },
};

ccEvMsgData siegMsg_01[1] = {
    { 0, 0, "Di sicuro, Balmung ora starà\0salendo di livello. Posso andare?\0\0" },
};

ccEvMsgData siegMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData siegMsg_03[2] = {
    { 0x1, 0, "Balmung è diventato più forte\0mentre stavo dormendo..." },
    { 0, 0, "Ma di sicuro lo raggiungerò!\0Che brutto quando la spada è\0più in gamba di te!" },
};

ccEvMsgData siegMsg_04[2] = {
    { 0x1, 0, "Credo che dovrei scusarmi con\0Mai. Aveva una gara di violino e\0non ha potuto esercitarsi." },
    { 0, 0, "Ma sicuramente andrà bene! Quando\0avrà finito, potremo giocare\0insieme!" },
};

ccEvMsgData siegMsg_05[2] = {
    { 0x1, 0, "Ho promesso di presentare la mia\0ragazza a Edajima. La prossima\0volta che entro con Mai lo faccio." },
    { 0, 0, "Lui mi ha aiutato più volte prima\0che le chiedessi di uscire...\0" },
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
    { 0x100, 0, "Vuoi partecipare alla sfida\0Completamento oggetti?" },
    { 0x1, 0, "Qui puoi iscriverti alla sfida\0Completamento oggetti.\0\0" },
    { 0x1, 0, "Quando aprirai l'elenco Oggetti,\0tutti gli oggetti che hai saranno\0inseriti automaticamente." },
    { 0, 0, "Puoi iscriverti in qualsiasi\0città." },
};

ccEvMsgData* registMsg[5] = {
    registMsg_00,
    registMsg_00,
    registMsg_00,
    registMsg_00,
    registMsg_00,
};

ccEvMsgData registCompleteMsg[3] = {
    { 0x1, 0, "Congratulazioni! Hai completato la\0sfida Completamento oggetti!\0" },
    { 0x1, 0, "È stata un'avventura difficile.\0Grazie per l'impegno. Hai passato\0troppo tempo in questo gioco.\0" },
    { 0, 0, "La CC Corp. vorrebbe darti questi\0oggetti speciali come pegno di\0gratitudine." },
};
