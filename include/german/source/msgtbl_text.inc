#line 2 "include/german/source/msgtbl_text.inc"
// Field, item and character messages (mode, speaker, three lines)

ccEvMsgData weaponMsg_01[3] = {
    { 0x100, 0, "Willkommen im Waffenladen." },
    { 0x1, 0, "Besondere Skills gibt es\0durch Waffen und Rüstungen." },
    { 0, 0, "Wenn du dir Ausrüstung kaufst,\0achte auf die Skills und auf die\0Parameter." },
};

ccEvMsgData* weaponMsg[sMerchantServerCount] = {
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
};

ccEvMsgData fairyMsg_01[4] = {
    { 0x100, 0, "Willkommen. Du kannst hier\0Gegenstände lagern.\0\0" },
    { 0x1, 0, "Bis zu 99 Gegenstandsarten\0können hier gelagert werden." },
    { 0x1, 0, "Jeweils bis zu 99 Stück." },
    { 0, 0, "An die gelagerten Gegenstände\0kommst du in jedem Elfenhafen." },
};

ccEvMsgData* fairyMsg[sMerchantServerCount] = {
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
};

ccEvMsgData itemMsg_01[3] = {
    { 0x100, 0, "Sei vorbereitet! Wir haben\0Medizin für alle Lagen!" },
    { 0x1, 0, "Es ist sehr wichtig, viel\0Heilmedizin mitzunehmen." },
    { 0, 0, "Wenn du SP-Erholungsmedizin hast,\0hast du keine Sorgen,\0Skills zu oft zu nutzen!" },
};

ccEvMsgData* itemMsg[sMerchantServerCount] = {
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
};

ccEvMsgData magicMsg_01[3] = {
    { 0x100, 0, "Willkommen! Wie wär´s mit\0ein paar magischen Schriftrollen?" },
    { 0x1, 0, "Schriftrollen helfen nur einmal,\0kosten aber keine SP!" },
    { 0, 0, "Und fehlende Element-Skills\0solltest du auch kaufen." },
};

ccEvMsgData* magicMsg[sMerchantServerCount] = {
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
};

ccEvMsgData recordMsg_01[2] = {
    { 0x100, 0, "Willkommen! Was hältst du davon,\0dein Abenteuer zu speichern?" },
    { 0, 0, "Ich kann Daten für dich speichern.\0Vergiss nicht, während deines\0Abenteuers oft vorbeizukommen.\0" },
};

ccEvMsgData* recordMsg[sMerchantServerCount] = {
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
};

ccEvMsgData breedMsg_01[5] = {
    { 0x100, 0, "Wilkomen auf der Dun Loireag\0Grunty-Ranch." },
    { 0x1, 0, "Hier kannst du das Junge des\0legendären Grunties füttern." },
    { 0, 0, "Es hat immer Hunger.\0Bitte hole dir das Futter\0von den Feldern und Dungeons." },
    { 0x1, 0, "Die Gruntyflöte ruft nur Grunties,\0die in der Stadt großgezogen\0wurden, wo dein Server ist." },
    { 0, 0, "Wenn du also im \x83\xA6-Server bist,\0kannst du nur ein Grunty rufen,\0das im \x83\xA6-Server aufgewachsen ist." },
};

ccEvMsgData breedMsg_02[5] = {
    { 0x100, 0, "Willkommen in der Carmina Gadelica\0Grunty-Ranch." },
    { 0x1, 0, "Hier kannst du das Junge des\0legendären Grunties füttern." },
    { 0, 0, "Es hat immer Hunger.\0Bitte hole dir das Futter\0von den Feldern und Dungeons." },
    { 0x1, 0, "Die Gruntyflöte ruft nur Grunties,\0die in der Stadt großgezogen\0wurden, wo dein Server ist." },
    { 0, 0, "Wenn du also im \x83\xA9-Server bist,\0kannst du nur ein Grunty rufen,\0das im \x83\xA9-Server aufgewachsen ist." },
};

ccEvMsgData breedMsg_03[5] = {
    { 0x100, 0, "Willkommen auf der Fort Ouph\0Grunty-Ranch." },
    { 0x1, 0, "Hier kannst du das Junge des\0legendären Grunties füttern." },
    { 0, 0, "Es hat immer Hunger.\0Bitte hole dir das Futter\0von den Feldern und Dungeons." },
    { 0x1, 0, "Die Gruntyflöte ruft nur Grunties,\0die in der Stadt großgezogen\0wurden, wo dein Server ist." },
    { 0, 0, "Wenn du also im \x83\xB0-Server bist,\0kannst du nur ein Grunty rufen,\0das im \x83\xB0-Server aufgewachsen ist." },
};

ccEvMsgData breedMsg_04[5] = {
    { 0x100, 0, "Willkommen in der Lia Fail\0Grunty-Ranch." },
    { 0x1, 0, "Hier kannst du das Junge des\0legendären Grunties füttern." },
    { 0, 0, "Es hat immer Hunger.\0Bitte hole dir das Futter\0von den Feldern und Dungeons." },
    { 0x1, 0, "Die Gruntyflöte ruft nur Grunties,\0die in der Stadt großgezogen\0wurden, wo dein Server ist." },
    { 0, 0, "Wenn du also im \x83\xB6-Server bist,\0kannst du nur ein Grunty rufen,\0das im \x83\xB6-Server aufgewachsen ist." },
};

ccEvMsgData* breedMsg[sMerchantServerCount] = {
    breedMsg_01,
    breedMsg_01,
    breedMsg_02,
    breedMsg_03,
    breedMsg_04,
};

ccEvMsgData breedTeachMsg0[6] = {
    { 0x1, 0, "Sie sind als göttliche Wesen\0bekannt, man kennt sie in dieser\0Welt als \"Sitter\"." },
    { 0x1, 0, "Ihre Zahl schrumpft, es heißt,\0sie seien bedroht." },
    { 0x1, 0, "Heutzutage ein Junges zu sehen ist\0eine Seltenheit. Eines aufzuziehen\0ist ein Geschenk. Die Grunties\0" },
    { 0x1, 0, "in den Städten sind wild\0und nehmen kein Fressen an." },
    { 0x1, 0, "Weil sie erwachsen sind." },
    { 0, 0, "Gib das Futter, das du\0gesammelt hast, dem Kind." },
};

ccEvMsgData breedTeachMsg1[5] = {
    { 0x1, 0, "Du hast es bestimmt schon bemerkt,\0Futter wächst in jedem Gebiet." },
    { 0x1, 0, "Sammle Futter in den Feldern und\0Dungeons und füttere damit das\0Grunty." },
    { 0x1, 0, "Wenn du mit einem Grunty redest,\0sagt es, was es will, also gib ihm\0bitte, was es haben möchte.\0" },
    { 0x1, 0, "Es frisst zwar alles, aber dann\0weiß man nicht, ob es auch\0ordentlich wächst." },
    { 0, 0, "Und es wäre auch gut, ihnen\0verschiedene Futterarten\0zu geben." },
};

ccEvMsgData breedTeachMsg2[5] = {
    { 0x1, 0, "Ein Grunty wird erwachsen, wenn du\0ihm genug zu fressen gibst.\0\0" },
    { 0x1, 0, "Beim erwachsen werden nimmt\0die Körpergröße zu und es\0spricht auch anders." },
    { 0x1, 0, "Erst sind seine Wünsche vage,\0aber wenn es größer wird, weiß es\0genauer, was es will. Am Anfang\0" },
    { 0x1, 0, "kannst du es mit allem füttern.\0" },
    { 0, 0, "Wenn die Wünsche konkreter werden,\0gibst du ihm am besten das, was es\0von dir verlangt." },
};

ccEvMsgData breedTeachMsg3[4] = {
    { 0x1, 0, "Grunties sind als göttliche Wesen\0bekannt, man kennt sie in dieser\0Welt als \"Sitters\"." },
    { 0x1, 0, "Ihre Zahl schrumpft ständig, es\0heißt,sie seien vom Aussterben\0bedroht." },
    { 0x1, 0, "Heutzutage ein Junges zu sehen ist\0eine Seltenheit. Eines aufzuziehen\0ist ein Geschenk. Die Grunties\0" },
    { 0, 0, "in den Städten sind wild\0und nehmen kein Fressen an." },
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
    { 0x1, 0, "Die Regeln im Flaggenrennen sind\0leicht. Reite den Grunty und hole\0dir die 3 Flaggen in der Stadt." },
    { 0x1, 0, "Die normale Steuerung des Grunties\0bleibt. Das Rennen verlassen\0kannst du mit der %5-Taste.\0" },
    { 0x1, 0, "Du kannst die Flaggen in jeder\0Reihenfolge einsammeln." },
    { 0x1, 0, "Suche dir deinen Grunty aus, indem\0du dir ihre Merkmale anschaust und\0das nimmst, das am besten passt." },
    { 0x1, 0, "Pass während des Rennens\0auf Spaziergänger auf.\0" },
    { 0, 0, "Sie zu vermeiden geht schneller." },
};

ccEvMsgData raceEntryMsg[2] = {
    { 0x1, 0, "Schön, dass du am Flaggenrennen\0teilnimmst." },
    { 0, 0, "Jedes Rennen kostet 100GM." },
};

ccEvMsgData raceResultMsg0[2] = {
    { 0x1, 0, "Du bist nicht in der Rangliste.\0Viel Glück beim nächsten Mal!" },
    { 0, 0, "Dies ist unser Trostpreis\0für dich." },
};

ccEvMsgData raceResultMsg8[2] = {
    { 0x1, 0, "Herzlichen Glückwunsch! Du hast\0den Rekord gebrochen! Du bist der\0schnellste Flagger der Stadt!\0" },
    { 0, 0, "Dies sind spezielle Bilddaten\0für Spieler, die zum ersten Mal\0Nummer Eins werden." },
};

ccEvMsgData raceResultMsg1[2] = {
    { 0x1, 0, "Herzlichen Glückwunsch! Du hast\0deinen eigenen Rekord gebrochen!" },
    { 0, 0, "Dies ist der Preis für\0den ersten Platz." },
};

ccEvMsgData raceResultMsg2[2] = {
    { 0x1, 0, "Oh! Das war knapp! Du bist\0Zweiter geworden. Du warst\0ziemlich schnell." },
    { 0, 0, "Dies ist der Preis für\0den zweiten Platz." },
};

ccEvMsgData raceResultMsg3[2] = {
    { 0x1, 0, "Wow! Gutes Tempo. Du bist\0Dritter geworden." },
    { 0, 0, "Dies ist der Preis für\0den dritten Platz." },
};

ccEvMsgData raceResultMsg4[2] = {
    { 0x1, 0, "Oh! Das war knapp! Du bist\0fast in die Rangliste gekommen.\0\0" },
    { 0, 0, "Dies ist der Trostpreis\0für dich." },
};

ccEvMsgData raceResultMsg5[2] = {
    { 0x1, 0, "Oh. Alle Preise für diesen Platz\0sind schon weg." },
    { 0, 0, "Nimm stattdessen diesen Preis.\0\0" },
};

ccEvMsgData raceResultMsg6[1] = {
    { 0, 0, "Dieser Preis ist ebenfalls für\0den ersten Platz.\0" },
};

ccEvMsgData raceResultMsg7[2] = {
    { 0x1, 0, "Du hast den Grand Slam des\0Flaggenrennens geschafft! Du bist\0in allen Servern der Schnellste!" },
    { 0, 0, "Für diese herausragende Leistung\0möchten wir dir gerne diesen Preis\0überreichen." },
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
    { 0x1, 0, "Auf Wiedersehen in \"The World\".\0" },
    { 0x1, 0, "Dieses Gebiet ist auf Grund\0korrupter Daten zur Zeit instabil.\0\0" },
    { 0, 0, "Bitte begeben Sie sich ins\0Feld zurück und kehren Sie\0mit Gate Out in die Stadt zurück." },
};

ccEvMsgData pcMsg0_00[1] = {
    { 0x100, 0, "Oh, ah... Hallo..." },
};

ccEvMsgData pcMsg0_10[1] = {
    { 0, 0, "Äh...ich hab nicht Lust zu reden.\0Es gibt auch nichts zu sagen.\0\0" },
};

ccEvMsgData pcMsg0_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg0_01[1] = {
    { 0, 0, "Ha...hallo...ich...kenn das hier\0alles noch nicht..." },
};

ccEvMsgData pcMsg0_11[1] = {
    { 0, 0, "Das ist alles neu für mich." },
};

ccEvMsgData pcMsg0_21[1] = {
    { 0, 0, "Die andern lästern über mich,\0weil ich so ungeschickt bin." },
};

ccEvMsgData pcMsg0_02[2] = {
    { 0x1, 0, "Als ich neu war, wusste ich nicht,\0wie man das Chaos-Tor benutzt." },
    { 0, 0, "Aber Orca hat´s mir gezeigt...\0Werde mich bedanken..." },
};

ccEvMsgData pcMsg0_12[2] = {
    { 0x1, 0, "Ich wusste nichts über Ausrüstung,\0und hab Cima gefragt. Sie meinte,\0ich soll meine Sachen packen und" },
    { 0, 0, "verschwinden. In Online-Spielen\0gibt´s coole und doofe Leute." },
};

ccEvMsgData pcMsg0_22[2] = {
    { 0x1, 0, "Musstest du nie in der Schule\0nachsitzen, wenn du nicht\0aufgegessen hast? Ich konnte" },
    { 0, 0, "Möhren nicht leiden, also hab ich\0sie in meinen Rucksack getan, wenn\0der Lehrer wegschaute. Hihi." },
};

ccEvMsgData pcMsg0_03[1] = {
    { 0, 0, "Ich war überrascht, als der Server\0gecrasht ist. Wusste nicht,\0dass sowas passieren kann." },
};

ccEvMsgData pcMsg0_13[1] = {
    { 0, 0, "Cima?! Der würd ich nicht mal die\0Uhrzeit sagen! Haha." },
};

ccEvMsgData pcMsg0_23[1] = {
    { 0, 0, "Der Server ist plötzlich gecrasht\0und ich bin ausgerastet.\0zum Glück hat das keiner gesehen" },
};

ccEvMsgData pcMsg0_04[1] = {
    { 0, 0, "Na ja, bald ist alles wieder\0normal und ich kann zu meinem\0\x83\xA9-Server zurück." },
};

ccEvMsgData pcMsg0_14[2] = {
    { 1, 0, "Ich mache gerade eine Besorgung.\0Cima hat mir gesagt, dass ich ihr\0Heiltrank besorgen soll..." },
    { 0, 0, "Sie sagt, ich wäre zuverlässig.\0Jeder muss tun, was er tun muss.\0Heh heh heh...\0" },
};

ccEvMsgData pcMsg0_24[1] = {
    { 0, 0, "Im \x83\xA9-Server ist immer Nacht, aber\0meine Mama hat gesagt, dass ich\0nachts nicht spielen darf." },
};

ccEvMsgData pcMsg0_05[1] = {
    { 0, 0, "In letzter Zeit gab´s ziemlich\0viele Serverprobleme. Ist das\0immer so?" },
};

ccEvMsgData pcMsg0_15[2] = {
    { 1, 0, "Cima will immer Sachen von mir,\0aber sie bezahlt nie. :-(" },
    { 0, 0, "Aber für Cima würde ich\0mein ganzes Erspartes ausgeben!\0Cima!!!\0" },
};

ccEvMsgData pcMsg0_25[1] = {
    { 0, 0, "Probleme im echten Leben\0und Serverprobleme! Mein Leben\0ist voller Probleme!\0" },
};

ccEvMsgData pcMsg0_06[1] = {
    { 0, 0, "Es sollen Hacker sein...ob das\0wirklich stimmt?\0" },
};

ccEvMsgData pcMsg0_16[2] = {
    { 1, 0, "Cima ist zur Zeit guter Laune,\0sie hat mich schon lange nicht\0mehr angeraunzt! :-)" },
    { 0, 0, "Aber fühl mich allein... :-( Cima!\0Bitte fauch mich wieder an!!!" },
};

ccEvMsgData pcMsg0_26[2] = {
    { 0x1, 0, "Ich glaube, auf Hackern wurde in\0ihrer Kindheit rumgehackt. Ich\0kann verstehen, dass sie sich" },
    { 0, 0, "rächen wollen. In letzter \0Zeit macht mir das Spiel \0einfach Spaß!" },
};

ccEvMsgData pcMsg0_07[1] = {
    { 0, 0, "rächen wollen. In letzter Zeit\0macht mir das Spiel einfach Spaß!" },
};

ccEvMsgData pcMsg0_17[2] = {
    { 1, 0, "\"The World\" ist wieder normal\0und Cima ist auch wieder normal!\0Sie schreit mich wieder an..." },
    { 0, 0, "Cima! Ich liebe dich!!!" },
};

ccEvMsgData pcMsg0_27[2] = {
    { 1, 0, "Nimmst du auch genug Kalzium?\0Man wird launisch, wenn man nicht\0genug Kalzium hat." },
    { 0, 0, "Vielleicht haben Rowdies ja zu\0wenig Kalzium...\0" },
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
    { 0x100, 0, "Hi! Was für ein Level bist du?\0\0" },
};

ccEvMsgData pcMsg1_10[1] = {
    { 0, 0, "Was? Du willst was über mein\0Training hören? Später, okay?" },
};

ccEvMsgData pcMsg1_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg1_01[1] = {
    { 0, 0, "Leveln ist echt schwer...oder\0liegt das an mir?\0" },
};

ccEvMsgData pcMsg1_11[2] = {
    { 0x1, 0, "Ich versuche, mehr zu trainieren\0und gesund zu bleiben." },
    { 0, 0, "Ich trinke Proteine, aber das\0ist so fettig. Weißt du,\0wie man die besser runterkriegt?" },
};

ccEvMsgData pcMsg1_21[1] = {
    { 0, 0, "Na ja, jedenfalls kneife ich immer\0in den entscheidenden Momenten.\0Was ist nur los mit mir?" },
};

ccEvMsgData pcMsg1_02[1] = {
    { 0, 0, "Dieser Orca hat mich letztens aus\0einer üblen Situation befreit..." },
};

ccEvMsgData pcMsg1_12[2] = {
    { 0x1, 0, "Ich versuche, mehr zu trainieren\0und gesund zu bleiben." },
    { 0, 0, "Ich hab mal eine strenge\0Traininingskur mitgemacht und\0musste danach ins Krankenhaus." },
};

ccEvMsgData pcMsg1_22[1] = {
    { 0, 0, "Ich wollte mein Selbstvertrauen\0im Spiel stärken, aber ich war\0so nervös, hab alles vergessen." },
};

ccEvMsgData pcMsg1_03[1] = {
    { 0, 0, "Der Server ist gecrashed und\0meine ganzen Level-Stunden waren\0auch futsch..." },
};

ccEvMsgData pcMsg1_13[2] = {
    { 0x1, 0, "Ich versuche, mehr zu trainieren\0und gesund zu bleiben." },
    { 0, 0, "Ich werde richtig muskulös,\0aber ich hab gehört, dass Muskeln\0aus Proteinen nicht echt sind." },
};

ccEvMsgData pcMsg1_23[1] = {
    { 0, 0, "Wenn ich im Spiel schon nicht\0upleveln kann, will ich wenigstens\0im richtigen Leben was schaffen..." },
};

ccEvMsgData pcMsg1_04[1] = {
    { 0, 0, "Der \x83\xA9 ist wieder geöffnet, ich\0werd erstmal wie verrückt leveln." },
};

ccEvMsgData pcMsg1_14[2] = {
    { 1, 0, "Ein Typ vom Fernsehen fand\0mein Training gut, ich krieg jetzt\0meine eigene Show!" },
    { 0, 0, "Der Titel ist: \"Muskelaufbau-\0Training 1,2,3! Mach mit!\"" },
};

ccEvMsgData pcMsg1_24[2] = {
    { 1, 0, "Ich überlege, ob ich mein Training\0in einer Extrashow zeige, um den\0\x83\xA9-Server zu feiern." },
    { 0, 0, "Muskelaufbau! Aufbau! Aufbau!\0Muskeln, Muskeln, Muskeln!" },
};

ccEvMsgData pcMsg1_05[1] = {
    { 0, 0, "Bei den ganzen Problemen komm ich\0gar nicht dazu, upzuleveln...\0" },
};

ccEvMsgData pcMsg1_15[2] = {
    { 1, 0, "Hey, hast du meine Show gesehen?\0\"Muskelaufbau-Training 1,2,3\"?\0" },
    { 0, 0, "Wurde nach zwei Shows abgesetzt,\0die Leute interessieren sichnicht\0für die Schönheit von Muskeln!" },
};

ccEvMsgData pcMsg1_25[2] = {
    { 1, 0, "Ich glaube, der Server crasht,\0wenn ich mein Training zeige.\0\0" },
    { 0, 0, "Der Server verträgt mein Training\0nicht? Der braucht mehr Muskeln!\0\0" },
};

ccEvMsgData pcMsg1_06[1] = {
    { 0, 0, "Da sind bestimmt Hacker am Werk,\0dass mein Level nicht steigt!!!" },
};

ccEvMsgData pcMsg1_16[1] = {
    { 0, 0, "Sind die Hacker auch schuld,\0dass ich so schlapp bin?!" },
};

ccEvMsgData pcMsg1_26[2] = {
    { 1, 0, "Ich bin echt schlapp.\0Die Jungs meinen, ich\0bekomme ne Wampe." },
    { 0, 0, "Fühlt sich nicht schlecht an...\0" },
};

ccEvMsgData pcMsg1_07[1] = {
    { 0, 0, "Seit ich mit meinen Freunden\0Gruppen bilde, ist das leveln\0doch total egal. =)" },
};

ccEvMsgData pcMsg1_17[2] = {
    { 1, 0, "Mein echter Körper ist total\0down. Meine Muskeln sind\0total schlapp...Deshalb hab" },
    { 0, 0, "ich mit Sumoringen angefangen!\0\0" },
};

ccEvMsgData pcMsg1_27[2] = {
    { 1, 0, "Hast du Solomongrunty gesehen?\0\0\0" },
    { 0, 0, "Ich habe eine neue Hose\0für ihn..." },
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
    { 0x100, 0, "Hey, noch auf Empfang?" },
};

ccEvMsgData pcMsg2_10[2] = {
    { 0x1, 0, "Hey, was sagst du zu meinem\0Akzent?" },
    { 0, 0, "Dis is a pain. Wie klingt das?\0\0" },
};

ccEvMsgData pcMsg2_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg2_01[1] = {
    { 0, 0, "Du bist neu hier, oder? Sieht man\0daran, wie du dich bewegst." },
};

ccEvMsgData pcMsg2_11[2] = {
    { 0x1, 0, "Hey, kuckst du viel Zeichentrick?\0Ich nur manchmal." },
    { 0, 0, "Hast du diese Woche \"Supernova\"\0gesehen? Das ist echt gut!\0Die Stimme vom Kapitän, ist das" },
};

ccEvMsgData pcMsg2_21[1] = {
    { 0, 0, "Kaneto Shiozame? Ich muss mehr\0Englisch lernen, wo ich es doch\0online ständig brauche." },
};

ccEvMsgData pcMsg2_02[1] = {
    { 0, 0, "Du bist neu hier, oder? Sieht man\0daran, wie du dich bewegst." },
};

ccEvMsgData pcMsg2_12[2] = {
    { 0x1, 0, "Hey, kuckst du viel Zeichentrick?\0Ich nur manchmal." },
    { 0, 0, "Hast du \"Magische Miss Nova\"\0gesehen? Find ich total gut, wie\0sie \"Bippity bop\" sagt, wenn sie" },
};

ccEvMsgData pcMsg2_22[2] = {
    { 0x1, 0, "einen Zauber wirkt. Mein Englisch\0wird echt langsam besser. Hier!" },
    { 0, 0, "Am I a flower? Yes. I am.\0Perfekt, oder nicht?\0\0" },
};

ccEvMsgData pcMsg2_03[1] = {
    { 0, 0, "Kannst du dich noch an den letzten\0Servercrash erinnern? Entspannen\0und nicht auf Reset drücken." },
};

ccEvMsgData pcMsg2_13[2] = {
    { 0x1, 0, "Hey, kuckst du viel Zeichentrick?\0Ich nur manchmal." },
    { 0, 0, "Ich habe \"Novamon\" gesehen, als\0der Servercrash war, kein Problem\0\0" },
};

ccEvMsgData pcMsg2_23[1] = {
    { 0, 0, "Wär vielleicht besser,\0im Ausland zu studieren.\0" },
};

ccEvMsgData pcMsg2_04[1] = {
    { 0, 0, "Hey, du siehst blass aus...\0War nur Spaß, liegt am Spiel. 0)" },
};

ccEvMsgData pcMsg2_14[2] = {
    { 1, 0, "Extra-Inning beim Baseballspiel.\0darum hab ich \"Raumschiff\0Super Nova\" verpasst.\0" },
    { 0, 0, "Hachiro hatte einen Home Run,\0insofern war´s schon okay.\0\0" },
};

ccEvMsgData pcMsg2_24[2] = {
    { 1, 0, "Ich versuche, Englisch zu lernen,\0deshalb schaue ich Sitcomst.\0Was soll den daran witzig sein?" },
    { 0, 0, "Ist das kulturell bedingt?" },
};

ccEvMsgData pcMsg2_05[1] = {
    { 0, 0, "Es wird immer verrückter.\0Zeit, aufzuhören, vielleicht." },
};

ccEvMsgData pcMsg2_15[2] = {
    { 1, 0, "Hey, ist \"New Generation\0Novangelion\" nicht super?!" },
    { 0, 0, "Ich liebe japanische Trickfilme!" },
};

ccEvMsgData pcMsg2_25[2] = {
    { 1, 0, "So langsam raff ich das mit\0den Sitcoms, aber...\0\0" },
    { 0, 0, "Aber das mit den Glühbirnen kapier\0ich immer noch nicht!" },
};

ccEvMsgData pcMsg2_06[1] = {
    { 0, 0, "Hast du das gehört? Hacker sollen\0an den Problemen Schuld sein.\0" },
};

ccEvMsgData pcMsg2_16[2] = {
    { 1, 0, "Hast du das gehört?\0" },
    { 0, 0, "Shiosame, die Stimme des Kapitäns\0in \"Raumschiff Super Nova\", ist\0gestorben." },
};

ccEvMsgData pcMsg2_26[2] = {
    { 1, 0, "Ich hab mal \"I am a Hacker!\"\0gebrüllt, mein Englisch testen.\0Hätte fast den Account gekostet." },
    { 0, 0, "Ich hab´s nur gesagt, weil die\0Leute drüber reden. Aber was\0 bedeutet das eigentlich?" },
};

ccEvMsgData pcMsg2_07[2] = {
    { 0x1, 0, "Hmm. Du siehst echt knackig aus.\0Ist irgendwas passiert?" },
    { 0, 0, "Ja...das liegt am Spiel... =)\0\0\0" },
};

ccEvMsgData pcMsg2_17[2] = {
    { 0x1, 0, "Die analysieren die Stimmdaten\0von Mr. Shiosame für \"Raumschiff\0Super Nova\"." },
    { 0, 0, "Mr. Shiosame ist der einzige, der\0für die Stimme des Kapitäns,\0das ist echt cool." },
};

ccEvMsgData pcMsg2_27[2] = {
    { 0x1, 0, "Ich habe einen Freund in den USA!\0Hoffentlich wird mein Englisch\0jetzt endlich besser!" },
    { 0, 0, "Wir reden uns nur über Anime.\0Wir sind einfach Otakus. ;-)" },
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
    { 0x100, 0, "Ich finde keine guten Gegenstände.\0\0" },
};

ccEvMsgData pcMsg3_10[1] = {
    { 0, 0, "Wenn du über tragische Unfälle\0hörst, bist du da nicht froh,\0dass du hier bist?\0" },
};

ccEvMsgData pcMsg3_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg3_01[1] = {
    { 0, 0, "Ich habe nie Glück... bei den\0Gebieten ist es das Gleiche..." },
};

ccEvMsgData pcMsg3_11[1] = {
    { 0, 0, "Mir ist was Unheimliches passiert.\0" "50 Katzen sind gekommen und haben\0mich angestarrt. Wie findst´n das?" },
};

ccEvMsgData pcMsg3_21[2] = {
    { 0x1, 0, "...? Hey! Du hast da was auf der\0Schulter!" },
    { 0, 0, "Was? Nein, ich habe keine\0mächtigen Geisterkrieger gesehen!" },
};

ccEvMsgData pcMsg3_02[2] = {
    { 0x1, 0, "Mein einziger seltene Gegenstand." },
    { 0, 0, "Den habe ich von Orca...\0was er wohl zur Zeit treibt..." },
};

ccEvMsgData pcMsg3_12[2] = {
    { 0x1, 0, "Ich glaube, ich gehöre zu den\0Mädels, auf denen ein ewiger\0Fluch lastet, weißt du...?" },
    { 0, 0, "Tja, sieht so aus. Was wohl\0als Nächstes passiert." },
};

ccEvMsgData pcMsg3_22[2] = {
    { 0x1, 0, "Weißt du was? Nur unter uns...\0Ich...ich sehe...Gespenster..." },
    { 0, 0, "Hinter dir steht ein Mädchen\0mit einem weißen Gesicht!!!\0\0" },
};

ccEvMsgData pcMsg3_03[1] = {
    { 0, 0, "Ich habe den seltenen Gegenstand\0im Servercrash verloren.\0So ein Pech..." },
};

ccEvMsgData pcMsg3_13[1] = {
    { 0, 0, "Hoffentlich ist der Server nicht\0wegen mir gecrasht?! Hey, wo\0kuckst du hin!?" },
};

ccEvMsgData pcMsg3_23[2] = {
    { 1, 0, "Nur unter uns...ich...\0Ich sehe Gespenster..." },
    { 0, 0, "Zum Beispiel da die Steinfigur\0hinter dir, was bedeutet das?" },
};

ccEvMsgData pcMsg3_04[1] = {
    { 0, 0, "Vielleicht finde ich was Neues im\0\x83\xA9-Server... Oh, ja...hey...\0\0" },
};

ccEvMsgData pcMsg3_14[2] = {
    { 1, 0, "In meinem Haus sind alle\0Teller aus Plastik." },
    { 0, 0, "Ich würde sie kaputt machen, wenn\0sie aus Glas wären. Nur so ein\0\"Gefühl\"... Verstehst du?" },
};

ccEvMsgData pcMsg3_24[2] = {
    { 1, 0, "Die Lichter in Carmina Gadelica\0sind so schön. Wie Diamanten\0im Himmel." },
    { 0, 0, "Mir sind sie zu hell." },
};

ccEvMsgData pcMsg3_05[1] = {
    { 0, 0, "Man nennt mich \"Lady Glücklos\".\0Ich habe nur Glück dabei,\0Speisegift zu bekommen..." },
};

ccEvMsgData pcMsg3_15[2] = {
    { 1, 0, "Ich habe keine Schnürsenkel\0an meinen Schuhen.\0\0" },
    { 0, 0, "Aus irgendeinem Grund reiß\0ich die immer kaputt." },
};

ccEvMsgData pcMsg3_25[2] = {
    { 1, 0, "Ich hab mal jemanden kennen\0gelernt, mit dem ich bis morgens\0gespielt habe. Aber alle sagen," },
    { 0, 0, "der Server war an dem Tag defekt,\0das heißt, ich hätte gar\0nicht spielen können." },
};

ccEvMsgData pcMsg3_06[1] = {
    { 0, 0, "Viren sind schon unheimlich...\0\0" },
};

ccEvMsgData pcMsg3_16[2] = {
    { 1, 0, "Ich kriege pro Tag etwa 10 Mails,\0und mindestens vier davon haben\0irgendwelche Dateianhänge." },
    { 0, 0, "Ich muss echt aufpassen.\0\0\0" },
};

ccEvMsgData pcMsg3_26[2] = {
    { 1, 0, "Unter uns, aber ich bin letztens\0beim Spielen eingeschlafen.\0Als ich aufgewacht bin, habe" },
    { 0, 0, "ich mich entschuldigt, aber meine\0Freunde meinten nur so: \"Was?\0Du hast gut gespielt!\" Gruselig." },
};

ccEvMsgData pcMsg3_07[2] = {
    { 0x1, 0, "Kuck dir das an!! Ich habe einen\0seltenen Gegenstand gekriegt!\0\0" },
    { 0, 0, "Jetzt kann mich keiner mehr\0\"Lady Glücklos\" nennen!!" },
};

ccEvMsgData pcMsg3_17[2] = {
    { 0x1, 0, "Meistens habe ich Spam-Mails\0gekriegt, aber jetzt sind auch\0Gewinnspiele dabei! Ich habe" },
    { 0, 0, "einen PC für $ 200 gekriegt!\0\0\0" },
};

ccEvMsgData pcMsg3_27[2] = {
    { 0x1, 0, "Ich hab mich letztens mit jemandem\0angefreundet. Das Mädchen mit\0dem roten Rock, die mich immer\0" },
    { 0, 0, "angesehen hat... Ein Gespenst?\0Gespenster gibt es nicht! Warte!\0Ich bin im dritten Stock...Häh?\0" },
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
    { 0x100, 0, "Yo yo! Alles cool bei dir?" },
};

ccEvMsgData pcMsg4_10[1] = {
    { 0, 0, "Du bist nicht die Hexe! Du hast\0mich mit der roten Farbe\0getäuscht. Sorry, ich muss los." },
};

ccEvMsgData pcMsg4_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg4_01[1] = {
    { 0, 0, "Dieses Spiel ist suuuper!!\0Was? Nein, ich bin keiner von den\0Programmierern. =)\0" },
};

ccEvMsgData pcMsg4_11[1] = {
    { 0, 0, "Dieses Spiel rockt! Die Story und\0das Design sind fett!" },
};

ccEvMsgData pcMsg4_21[1] = {
    { 0, 0, "Sag Piros einen schönen Gruß.\0\0\0" },
};

ccEvMsgData pcMsg4_02[1] = {
    { 0, 0, "Die zufällige Gebietswahl ist echt\0fantastisch! Echter Nervenkitzel!" },
};

ccEvMsgData pcMsg4_12[2] = {
    { 0x1, 0, "Ich bin mit einem Mädchen gereist\0und es hat sich so echt angefühlt." },
    { 0, 0, "Als wär unsere Begegnug Schicksal.\0\0" },
};

ccEvMsgData pcMsg4_22[2] = {
    { 0x1, 0, "Letzte Woche hatte ich fiesen\0Ausschlag. Ich war beim Arzt\0und es war ein Insektenstich." },
    { 0, 0, "Pass auf dich auf, Mann." },
};

ccEvMsgData pcMsg4_03[1] = {
    { 0, 0, "Der Server ist zusammengebrochen?\0Mir doch egal. Ich find´s okay!!" },
};

ccEvMsgData pcMsg4_13[1] = {
    { 0, 0, "Die Sache wird doch genau dadurch\0aufregend. Durch den Servercrash.\0Raffst du das nicht?" },
};

ccEvMsgData pcMsg4_23[1] = {
    { 0, 0, "Ich bin erledigt. Meine Hausarbeit\0stapelt sich, aber ich spiele\0lieber \"The World\"..." },
};

ccEvMsgData pcMsg4_04[1] = {
    { 0, 0, "Juhuuu! Der \x83\xA9-Server ist offen!\0Jetzt wird´s interessant!" },
};

ccEvMsgData pcMsg4_14[2] = {
    { 1, 0, "Du scheinst viel mit Mädchen\0zu spielen, aber das hier ist\0Online, also sind´s vielleicht" },
    { 0, 0, "gar keine...Das Mädchen, mit dem\0ich spiele, ist im richtigen Leben\0Nonne!" },
};

ccEvMsgData pcMsg4_24[1] = {
    { 0, 0, "Ich kriege immer solche Angst,\0wenn ich in Carmina Gadelica bin!\0Ich hab aber keine Hintergedanken." },
};

ccEvMsgData pcMsg4_05[1] = {
    { 0, 0, "Ja, klingt echt schlecht.\0Aber das gehört zum Spaß dazu!" },
};

ccEvMsgData pcMsg4_15[1] = {
    { 0, 0, "Auch wenn die Welt aufhört,\0kann ich noch weiterleben, solange\0die Nonne da ist!\0" },
};

ccEvMsgData pcMsg4_25[2] = {
    { 1, 0, "Sie haben aus irgendeinem Grund\0meinen Zugang gesperrt!" },
    { 0, 0, "Der Zugang war nur eine Finte,\0um genau sowas zu verhindern,\0aber ich glaub´s einfach nicht!" },
};

ccEvMsgData pcMsg4_06[1] = {
    { 0, 0, "Viren? Hacker? Ist doch schnurz!\0Das macht die Sache interessanter!" },
};

ccEvMsgData pcMsg4_16[1] = {
    { 0, 0, "Wenn der Hacker eine Nonne\0wäre - ich würde ihr verzeihen!\0Wär das nicht ne coole Sache?" },
};

ccEvMsgData pcMsg4_26[1] = {
    { 0, 0, "Das ist kein Bug, das sind nur\0hübsche Muster!\0\0" },
};

ccEvMsgData pcMsg4_07[1] = {
    { 0, 0, "Je mehr Leute mitspielen,\0umso mehr Spaß macht das Spiel." },
};

ccEvMsgData pcMsg4_17[2] = {
    { 1, 0, "Ich habe ein Mädel getroffen, die\0im echten Leben eine Nonne ist.\0\0" },
    { 0, 0, "Tut mir Leid, ich hatte Unrecht!" },
};

ccEvMsgData pcMsg4_27[1] = {
    { 0, 0, "Red nicht so altertümelnd mit mir!\0Das nervt tierisch!\0\0" },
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
    { 0, 0, "Oh...es.........wird...wie...der\0...lang......sa......mer....\0W...ir...re...den.....spä....ter.\0" },
};

ccEvMsgData pcMsg5_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg5_01[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "...Sorry...langsame Verbindung...\0" },
};

ccEvMsgData pcMsg5_11[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Hey, ich dachte, das wär\0Breitband..." },
};

ccEvMsgData pcMsg5_21[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Kann...ich dir...helfen? Sorry..es\0bricht...wieder...zu..sammen...." },
};

ccEvMsgData pcMsg5_02[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Meine Verbindung...ist so langsam\0...Rede....nicht zu viel....mit...\0mir...." },
};

ccEvMsgData pcMsg5_12[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Warte...kannst...du mich...sehen?\0Ist das....lang....sam...." },
};

ccEvMsgData pcMsg5_22[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Was...bedeutet...PING.....3000?\0" },
};

ccEvMsgData pcMsg5_03[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "...ein Servercrash? Passiert mir\0jeden...Tag....\0...hahahahaha... =(" },
};

ccEvMsgData pcMsg5_13[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Oh...sorry...die Leitung...ich...\0musste...neu....laden...." },
};

ccEvMsgData pcMsg5_23[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Gehe...ich....eigentlich....\0normal....? Sieht aus....\0als...würd ich....schlurfen..." },
};

ccEvMsgData pcMsg5_04[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Der \x83\xA9-Server... ist offen... hat\0" "20 Minuten....gedauert,... die...\0Mail ...zu kriegen...." },
};

ccEvMsgData pcMsg5_14[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Irgendwie....frisst \"The...\0World\"...meinen.....Speicher....\0Ich...ruf mal....CC....Corp....an\0" },
};

ccEvMsgData pcMsg5_24[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "In neuen.... Servern sind mehr...\0Spieler....deswegen ist...es....\0da...schlechter...als ...sonst.." },
};

ccEvMsgData pcMsg5_05[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "...ziemlich....komisch.." },
};

ccEvMsgData pcMsg5_15[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "Kunden....dienst...von CC Corp...\0sagt ..sie... wüssten´s...nicht...\0..........\0" },
};

ccEvMsgData pcMsg5_25[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "...das bleibt...ständig ...hängen.\0Ich kämpf....und kämpf... mein...\0Level...geht gar...nicht ...rauf.." },
};

ccEvMsgData pcMsg5_06[2] = {
    { 1, 0, "........." },
    { 0, 0, "...Hacker....sind  ..unheimlich..." },
};

ccEvMsgData pcMsg5_16[2] = {
    { 1, 0, "........." },
    { 0, 0, "Ich glaub... ich trenn.....die...\0Verbindung ...bevor ich....noch\0...den Virus........ ..krieg...." },
};

ccEvMsgData pcMsg5_26[2] = {
    { 1, 0, "........." },
    { 0, 0, "....Ich wette.....Hacker haben....\0super.... Verbindungen.....\0\0" },
};

ccEvMsgData pcMsg5_07[1] = {
    { 0, 0, "Hey, das ist ja geil, in diesem\0Tempo zu reden! Ich bin endlich\0wieder frei!!" },
};

ccEvMsgData pcMsg5_17[1] = {
    { 0, 0, "Boah, ich geh total auseinander,\0wie´n Pfannekuchen, weil ich nur\0noch den ganzen Tag spiele...\0" },
};

ccEvMsgData pcMsg5_27[2] = {
    { 1, 0, "..........................." },
    { 0, 0, "...oh, es ist repariert. Wird zwar\0manchmal noch langsamer, aber\0es ist besser als vorher!" },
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
    { 0x100, 0, "Morgen! Was geht?" },
};

ccEvMsgData pcMsg6_10[1] = {
    { 0, 0, "Hey, ich hab eine Mail von\0Ushiwaka gekriegt. Muss gehen." },
};

ccEvMsgData pcMsg6_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg6_01[1] = {
    { 0, 0, "Heavy Axeman sind so langsam!\0Ich sollte Twin Blade sein." },
};

ccEvMsgData pcMsg6_11[1] = {
    { 0, 0, "Allerdings hat Benkei einen Speer\0benutzt, keine Axt... Ich werde\0einen neuen Charakter machen.\0" },
};

ccEvMsgData pcMsg6_21[1] = {
    { 0, 0, "Gibst du mir den Gegenstand?\0Ich bin Benkei; Du weißt, dass\0ich Waffen sammele, oder?\0" },
};

ccEvMsgData pcMsg6_02[1] = {
    { 0, 0, "Heavy Axeman sind so langsam!\0Ich sollte Twin Blade sein." },
};

ccEvMsgData pcMsg6_12[1] = {
    { 0, 0, "Ich habe einen Freund, Ushiwaka,\0der ist TOTAL cool. Ich würde\0gern sein wie er." },
};

ccEvMsgData pcMsg6_22[1] = {
    { 0, 0, "Ich kriege viele Gegenstände,\0aber die sind alle nutzlos." },
};

ccEvMsgData pcMsg6_03[2] = {
    { 0x1, 0, "Angriffe schaden Geistern nicht." },
    { 0, 0, "Ich brauche Magie...\0\0\0" },
};

ccEvMsgData pcMsg6_13[1] = {
    { 0, 0, "Ich hab mit Hayate gesprochen,\0sie findet den Heavy Axeman cool.\0Ja, er ist ziemlich stark, ...\0" },
};

ccEvMsgData pcMsg6_23[1] = {
    { 0, 0, "Ich hab einen tollen gefunden,\0aber ich musste ihn lagern,\0ich kann ihn nicht tragen." },
};

ccEvMsgData pcMsg6_04[2] = {
    { 0x1, 0, "Hohe \"Körper\"-Toleranz hilft\0nicht gegen Schlaf und Charme." },
    { 0, 0, "Würde meine \"Geist\"-Toleranz\0doch nur steigen..." },
};

ccEvMsgData pcMsg6_14[2] = {
    { 0x1, 0, "Obwohl ich nur ein Spielcharakter\0bin, habe ich doch eine Schwäche\0wie der echte Benkei." },
    { 0, 0, "Könnte sein, dass ich in meinen\0Klausuren durchgerasselt bin." },
};

ccEvMsgData pcMsg6_24[2] = {
    { 0x1, 0, "Ich sammle Waffen wie echte\0Waffen, aber der echte Typ hat die\0Waffen seines Feindes gesammelt.\0" },
    { 0, 0, "Aber Pk ist in dieser Version von\0\"The World\" nicht erlaubt... naja.\0\0" },
};

ccEvMsgData pcMsg6_05[2] = {
    { 0x1, 0, "Ich habe alle \"Feuer\"-Rüstungen." },
    { 0, 0, "...aber gegen den Dalaigon war das\0nutzlos... diesmal erhöhe ich das\0\"Wasser\"-Element..." },
};

ccEvMsgData pcMsg6_15[2] = {
    { 0x1, 0, "Ich hab die Prüfungen bestanden!\0Aber knapp war´s. :-)" },
    { 0, 0, "Wenn ich durchgefallen wär, hätte\0meine Mama das Spiel gesperrt,\0aber jetzt kann ich spielen!" },
};

ccEvMsgData pcMsg6_25[2] = {
    { 0x1, 0, "Ich habe jetzt eine ziemlich gute\0Waffensammlung. Damit könnte\0ich gut Geld machen..." },
    { 0, 0, "Oh! Ich sollte nicht solche\0Gedanken haben." },
};

ccEvMsgData pcMsg6_06[2] = {
    { 0x1, 0, "Ich habe Angriffs-Skills, aber\0keine Heilung, das klappt nicht.\0" },
    { 0, 0, "Heilen können ist total wichtig." },
};

ccEvMsgData pcMsg6_16[2] = {
    { 0x1, 0, "Ushiwaka ist spät dran...ich warte\0auf ihn, aber er kommt und kommt\0einfach nicht." },
    { 0, 0, "Hat er Angst? So wird er nie\0mein Rivale, wenn er sich von\0sowas einschüchtern lässt!" },
};

ccEvMsgData pcMsg6_26[2] = {
    { 0x1, 0, "Seit es in der Stadt drunter\0und drüber geht, geben mir\0die Leute ständig gute Waffen." },
    { 0, 0, "Und ein seltsames Gerücht geht um.\0Ob die Leute wohl aufhören?\0Na ja." },
};

ccEvMsgData pcMsg6_07[1] = {
    { 0, 0, "Heavy Axemen sind langsam, aber\0sie sind zuverlässig." },
};

ccEvMsgData pcMsg6_17[1] = {
    { 0, 0, "Benkei hat die Stärke und\0Ushiwaka die Skills! Wir sind\0genauso gut wie ihr Azurtypen!" },
};

ccEvMsgData pcMsg6_27[1] = {
    { 0, 0, "Oh, und ich habe 100 Waffen, aber\0meine Gegenstände sind alle voll\0Was soll ich machen?" },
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
    { 0x100, 0, "Guten Abend. Wie geht´s dir?" },
};

ccEvMsgData pcMsg7_10[1] = {
    { 0, 0, "Was? Höre ich da einen Hilferuf?!\0Die schöne Twin Blade Hayate ist\0auf dem Weg. Warte!" },
};

ccEvMsgData pcMsg7_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg7_01[1] = {
    { 0, 0, "Sind Twin Blades nicht schwach?\0Heavy Blade müsste man sein." },
};

ccEvMsgData pcMsg7_11[2] = {
    { 0x1, 0, "Wildes Twin Blade...Hayate Strahl!\0Jetzt hast du´s mit mir zu tun,\0der Kriegerprinzessin Hayate!" },
    { 0, 0, "Oh! Wie lange stehst du\0schon da?!" },
};

ccEvMsgData pcMsg7_21[2] = {
    { 0x1, 0, "Hey, wart mal! Die Waffe hab\0ich noch nie gesehen!" },
    { 0, 0, "Oh...warte...ich hab´s...du willst\0sicher etwas, was mehr Stärke\0hat." },
};

ccEvMsgData pcMsg7_02[1] = {
    { 0, 0, "Sind Twin Blades nicht schwach?\0Heavy Blade müsste man sein." },
};

ccEvMsgData pcMsg7_12[2] = {
    { 0x1, 0, "Ich will was hermachen,\0wenn ich auftrete..." },
    { 0, 0, "Aber ich muss erst leveln,\0bevor ich irgendwas probiere...\0Sonst wird´s peinlich." },
};

ccEvMsgData pcMsg7_22[2] = {
    { 0x1, 0, "Hey, wart mal! Die Waffe hab\0ich noch nie gesehen!" },
    { 0, 0, "Wo hast du das her?\0Ich will auch sowas. Hahaha." },
};

ccEvMsgData pcMsg7_03[2] = {
    { 0x1, 0, "Bei Golems funktionieren magische\0Skills nicht so besonders...\0\0" },
    { 0, 0, "Ich hätte meine Angriffs-Skills\0mal aufmotzen sollen." },
};

ccEvMsgData pcMsg7_13[1] = {
    { 0, 0, "Als ich mit Benkei geredet habe,\0waren wir gegeneinander neidisch\0auf unsere Jobklassen...\0" },
};

ccEvMsgData pcMsg7_23[2] = {
    { 0x1, 0, "Hey! Hast du eine neue Waffe?\0\0\0" },
    { 0, 0, "Wie hast du nur so viele Waffen\0in so kurzer Zeit gesammelt?" },
};

ccEvMsgData pcMsg7_04[2] = {
    { 0x1, 0, "Auch mit hoher Geist-Toleranz\0bin ich immer noch ungeschützt\0gegen Gift und Lähmung." },
    { 0, 0, "Argh! Was muss ich machen, um die\0Körper-Toleranz zu erhöhen?" },
};

ccEvMsgData pcMsg7_14[2] = {
    { 0x1, 0, "Wenn du Probleme hast, sag´s mir\0einfach und die Schöne Kriegerin\0Hayate kümmert sich darum." },
    { 0, 0, "Du sieht aber stärker aus als ich.\0Ich zähl auf dich, wenn ich mal\0Schwierigkeiten habe." },
};

ccEvMsgData pcMsg7_24[1] = {
    { 0, 0, "Was ist die stärkste Twin Blade-\0Waffe im \x83\xA9-Server? Die hol\0ich mir als Erstes." },
};

ccEvMsgData pcMsg7_05[2] = {
    { 0x1, 0, "Mist! Der Angriff mit Skills von\0\"Wasser\"-Element-Rüstungen\0hat nichts gebracht..." },
    { 0, 0, "...gegen den Hydrosaurus!\0Ich gehe mit dem \"Feuer\"Element\0wieder hin und räche mich." },
};

ccEvMsgData pcMsg7_15[2] = {
    { 0x1, 0, "Ich habe letztens versucht, Leuten\0zu helfen. Wie ein echter Held." },
    { 0, 0, "Aber die Monster war viel stärker,\0als ich dachte. Ich bin gestorben!\0Ich muss stärker werden!" },
};

ccEvMsgData pcMsg7_25[1] = {
    { 0, 0, "Was? Woher hast du diese Waffe?\0Ich schaue in jede Kiste, aber\0die hab ich noch nie gesehen!\0" },
};

ccEvMsgData pcMsg7_06[2] = {
    { 0x1, 0, "Ich hatte viele Heilungs-Skills,\0aber sie haben sich verschworen\0und dann war GAME OVER..." },
    { 0, 0, "Du brauchst halt Angriffs-Skills,\0mit denen du den Leuten richtig\0in den Hintern treten kannst.\0" },
};

ccEvMsgData pcMsg7_16[1] = {
    { 0, 0, "Hayate Gerechtigkeit!\0Schöne Kriegerin Hayate!\0\0" },
};

ccEvMsgData pcMsg7_26[2] = {
    { 0x1, 0, "Warte mal! Diese Waffe habe\0ich noch nie gesehen!" },
    { 0, 0, "Du hast echt viele verschiedene\0Waffen! Bin begeistert. Kriege ich\0eine, die du nicht brauchst? ;)" },
};

ccEvMsgData pcMsg7_07[1] = {
    { 0, 0, "Twin Blades sind schwach, aber\0sie machen gut Tempo!" },
};

ccEvMsgData pcMsg7_17[2] = {
    { 1, 0, "Ich mach mich langsam als Held!\0Schöne Kriegerin Hayate!" },
    { 0, 0, "Hm, vielleicht sollte ich ein Team\0gründen. Ich bin der Rote Ranger!\0\0" },
};

ccEvMsgData pcMsg7_27[2] = {
    { 1, 0, "Hey, ist das nicht eine der\0stärksten Twin Blade-Waffen?\0Du bist echt erstaunlich!" },
    { 0, 0, "Oh, tut mir Leid! Ich sollte\0nicht so mit dir reden." },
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
    { 0x100, 0, "Was geht?\0" },
};

ccEvMsgData pcMsg8_10[1] = {
    { 0, 0, "Du stehssoch auf Tratsch, wa?\0Pass auf, ich hab da wat\0für dich." },
};

ccEvMsgData pcMsg8_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg8_01[2] = {
    { 0x1, 0, "Issat nicht geil mit W3 und fett\0Druck? Ich dachte, da hilft nichma\0´n Schönheitspflästerchen." },
    { 0, 0, "CC macht aber nen guten Job." },
};

ccEvMsgData pcMsg8_11[1] = {
    { 0, 0, "Wow, das ist gut! Das ist für mich\0wie eine 100 HIT-Combo!" },
};

ccEvMsgData pcMsg8_21[1] = {
    { 0, 0, "Ich weiß nicht, der nächste Prez.\0Er kennt sich aus, aber das\0GDO-Problem wird er nicht lösen." },
};

ccEvMsgData pcMsg8_02[2] = {
    { 0x1, 0, "Der \x83\xB0-Typ war gegen die zwei,\0 Azurhimmel und Meer..." },
    { 0, 0, "Hab gehört, er wär überarbeitet.\0Ist wohl nur ein Gerücht." },
};

ccEvMsgData pcMsg8_12[2] = {
    { 0x1, 0, "Hast du Game Weekly gelesen?\0Bullshit! Ich hasse die BQ-Gen." },
    { 0, 0, "Sowas passiert, wenn du ständig\0Strahlen auf die Leute abschießt." },
};

ccEvMsgData pcMsg8_22[1] = {
    { 0, 0, "Der Chef von Jyoto Elec.wurde\0wieder überfallen. Nur ein Trottel\0trägt eine Million mit sich rum!" },
};

ccEvMsgData pcMsg8_03[1] = {
    { 0, 0, "Die Sache letztens, ich habe\0gehört, dass ein paar Typen von\0der Wartung verhaftet wurden." },
};

ccEvMsgData pcMsg8_13[1] = {
    { 0, 0, "Und sonst? Fängst du langsam an,\0Kohle zu scheffeln?!\0Bestimmt.\0" },
};

ccEvMsgData pcMsg8_23[1] = {
    { 0, 0, "Madame Cobalt sieht nicht wie\095 aus. Die Schönheitsoperationen\0haben sich echt gelohnt...!" },
};

ccEvMsgData pcMsg8_04[2] = {
    { 0x1, 0, "Wenn \x83\xA9 offen ist, müssen sie ganz\0schön am NEL gearbeitet haben.\0In zwei Monaten ist das in Läden." },
    { 0, 0, "Egal wie gut du PA kennst,\0die würden doch nicht nur mit\0einem J rauskommen, oder?" },
};

ccEvMsgData pcMsg8_14[2] = {
    { 0x1, 0, "Ich war letztens bei Comiket.\0\"Studio Red Frog\" hatte\0einen Riesenstand mit Ausverkauf!" },
    { 0, 0, "Die haben 10k-Kopien in einer\0Stunde verkauft! Ich hab auch\0eine, ist echt geil!" },
};

ccEvMsgData pcMsg8_24[2] = {
    { 0x1, 0, "Das läuft diesen Monat in\0\"Flesh!\", aber Kaki\0und Sawa hauen ab!" },
    { 0, 0, "Ich bin deprimiert! Ich glaub,\0da komm ich nicht drüber weg!\0\0" },
};

ccEvMsgData pcMsg8_05[2] = {
    { 0x1, 0, "Da stecken schon grauslige Typen\0hinter CC Corp., aber meisten\0gehören sowieso zu W, oder?" },
    { 0, 0, "Die mischen keine guten mit\0'weißen Ansteckern.' Ich wette,\0zwei oder drei sind geflogen..." },
};

ccEvMsgData pcMsg8_15[2] = {
    { 0x1, 0, "Die Zeitschrift von letztens ist\0spitze! Die liegt schon bei\0$ 500 in der Internetauktion!" },
    { 0, 0, "Die sind alle voll drauf aus,\0wie´s scheint. Echt jetzt." },
};

ccEvMsgData pcMsg8_25[2] = {
    { 0x1, 0, "Der Roman \"Blutsbande\" hat sich\0" "5 Millionen mal verkauft und\0George Stevens dreht einen Film!" },
    { 0, 0, "Der Typ war ein unbekannter Autor.\0Der amerikanische Traum!\0" },
};

ccEvMsgData pcMsg8_06[2] = {
    { 0x1, 0, "Die Sicherheitsleute müssen\0sich die Augen ausheulen, \0von wegen PD und Ice..." },
    { 0, 0, "Die sehnen sich bestimmt nach den\0Zeiten der Firewalls zurück..." },
};

ccEvMsgData pcMsg8_16[1] = {
    { 0, 0, "Shira kriegst du ins\0\"Glitzertagebuch\", wenn du um 5 in\0der Schule Samba tanzt!\0" },
};

ccEvMsgData pcMsg8_26[1] = {
    { 0, 0, "Appelly hat sich nen Fleck am Mund\0hinoperieren lassen! Niedlich!" },
};

ccEvMsgData pcMsg8_07[1] = {
    { 0, 0, "Eine Fracto-Fusion? Na klar...\0\0" },
};

ccEvMsgData pcMsg8_17[2] = {
    { 1, 0, "Hast du Game 2 gelesen? Ich steh\0auf Hijiki in \"Glitzertagebuch 2\"!\0\0" },
    { 0, 0, "Das Kissen von Shira hat bei der\0Auktion $ 2000 gebracht!\0" },
};

ccEvMsgData pcMsg8_27[1] = {
    { 0, 0, "Tetsukos Zwiebelkopf wird\0immer größer! Warum macht\0sie sowas nur?" },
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
    { 0x100, 0, "Wie geht´s dir?\0" },
};

ccEvMsgData pcMsg9_10[1] = {
    { 0, 0, "Ich geh mal kurz chatten,\0und meine Mailbox ist auch voll.\0Wart mal kurz, ich check das eben." },
};

ccEvMsgData pcMsg9_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg9_01[1] = {
    { 0, 0, "Ich bin ganz neu im Spiel und\0krieg den Dreh so langsam raus." },
};

ccEvMsgData pcMsg9_11[1] = {
    { 0, 0, "Ich will viele Freunde finden!\0\0" },
};

ccEvMsgData pcMsg9_21[1] = {
    { 0, 0, "In meiner Gruppe ist ständig\0Streit. Wenn wir doch nur besser\0miteinander auskommen würden." },
};

ccEvMsgData pcMsg9_02[2] = {
    { 0x1, 0, "Warst du nicht letztens\0mit Orca unterwegs?" },
    { 0, 0, "Echt beeindruckend, so eine\0Berühmtheit zu kennen." },
};

ccEvMsgData pcMsg9_12[2] = {
    { 0x1, 0, "Äh...wenn du Orca kennst,\0dann doch sicher auch Balmung." },
    { 0, 0, "Äh...meinst du, du könntest mich\0ihnen mal vorstellen?" },
};

ccEvMsgData pcMsg9_22[2] = {
    { 0x1, 0, "Ich glaube, mein Cousin hasst\0mich. Ziemlich traurig, was?" },
    { 0, 0, "Aber ich steh das durch.\0Ich gebe nicht auf." },
};

ccEvMsgData pcMsg9_03[1] = {
    { 0, 0, "War bei dir alles okay, als das\0Spiel gecrasht ist?" },
};

ccEvMsgData pcMsg9_13[1] = {
    { 0, 0, "Ich will 100 Freunde finden!\0Ich hab 38, also fehlen noch 62." },
};

ccEvMsgData pcMsg9_23[2] = {
    { 0x1, 0, "Ich hab den Crash erst später\0bemerkt. Ich war grad am Telefon,\0das hat mich gerettet." },
    { 0, 0, "Mein Freund hat einen gut bei mir!" },
};

ccEvMsgData pcMsg9_04[1] = {
    { 0, 0, "Ist das nicht toll, dass der\0\x83\xA9-Server wieder online ist?" },
};

ccEvMsgData pcMsg9_14[2] = {
    { 1, 0, "Ich hab letztens Lord Balmung\0in der Stadt gesehen! *seufz*\0Er sieht sooooo gut aus!" },
    { 0, 0, "Wenn ich mit ihm in eine Gruppe\0komme, falle ich in Ohnmacht!" },
};

ccEvMsgData pcMsg9_24[2] = {
    { 1, 0, "Die Leute sind so gemein\0und dabei so verletzlich." },
    { 0, 0, "Die Leute sollten mehr an andere\0denken. Frieden ist doch\0 das Beste, was es gibt." },
};

ccEvMsgData pcMsg9_05[1] = {
    { 0, 0, "Als ich ankam, war der Server\0im Eimer, da gehe ich lieber nicht\0in irgendwelche Gebiete..." },
};

ccEvMsgData pcMsg9_15[1] = {
    { 0, 0, "Die 100 Freunde-Liste! Ich hab\0jetzt 54! Schon über die Hälfte!\0" },
};

ccEvMsgData pcMsg9_25[2] = {
    { 1, 0, "Mein Freund und ich haben letztens\0eine irre Spazierfahrt gemacht!\0Ein Kabrio im Sommer, das hat was!" },
    { 0, 0, "Nur blöd, dass es auf dem Rückweg\0geregnet hat.:)" },
};

ccEvMsgData pcMsg9_06[1] = {
    { 0, 0, "Das gibt´s doch nicht, diese\0Hacker verbreiten überall Viren...\0" },
};

ccEvMsgData pcMsg9_16[2] = {
    { 1, 0, "Die 100 Freunde-Liste! Ich hab\0jetzt 70! Fehlen nur noch 30!\0" },
    { 0, 0, "In letzter Zeit sind viel weniger\0Spieler da. Mal sehen, ob ich´s\0trotzdem hinkrieg." },
};

ccEvMsgData pcMsg9_26[2] = {
    { 1, 0, "Meine Cousine hat einen Virus\0Ich glaub, sie mag mich nicht,\0da ist es gut zu reden, aber ich" },
    { 0, 0, "spiele nur auf meinem PC, also\0keine Ahnung. Was mach ich nur?\0\0" },
};

ccEvMsgData pcMsg9_07[1] = {
    { 0, 0, "Gut, dass die Server ganz passabel\0arbeiten." },
};

ccEvMsgData pcMsg9_17[2] = {
    { 1, 0, "Die 100 Freunde-Liste! Ich hab\0die 100 voll! Juuuhuuu" },
    { 0, 0, "Ich krieg täglich so viele Mails,\0da brauch ich immer den ganzen Tag\0nur zum Antworten." },
};

ccEvMsgData pcMsg9_27[2] = {
    { 1, 0, "Mein Freund hat mir PCs erklärt,\0so konnte ich den Computer meiner\0Cousine reparieren. Ich glaube," },
    { 0, 0, "ich war der Einzige, der dachte,\0dass sie mich nicht mag.\0Ich bin so froh." },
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
    { 0x100, 0, "Moin!" },
};

ccEvMsgData pcMsg10_10[1] = {
    { 0, 0, "Hoffentlich hören das die\0worüber wir uns unterhalten...na,\0ich muss los. Bis später." },
};

ccEvMsgData pcMsg10_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg10_01[1] = {
    { 0, 0, "Dein Charakter ist echt cool!\0\0\0" },
};

ccEvMsgData pcMsg10_11[1] = {
    { 0, 0, "Auch wenn´s nur ein Spiel ist,\0ich find´s echt cool. Genieße\0jede Minute." },
};

ccEvMsgData pcMsg10_21[1] = {
    { 0, 0, "Die Coolsten sehen auch gut aus." },
};

ccEvMsgData pcMsg10_02[2] = {
    { 0x1, 0, "Ich hab zwei total coole Spieler\0gesehen. Ich glaube, die hießen\0\"Die Nachfahren Fiannas\"..." },
    { 0, 0, "Würde sie gern wiedersehen." },
};

ccEvMsgData pcMsg10_12[1] = {
    { 0, 0, "Ich bin so froh, dass es jetzt die\0Stimmerkennung gibt. Die olle\0Tastatur hat fett genervt." },
};

ccEvMsgData pcMsg10_22[1] = {
    { 0, 0, "Unser Training ist töten. Das ist\0der Benimmkodex in dieser Welt..\0" },
};

ccEvMsgData pcMsg10_03[1] = {
    { 0, 0, "Irgendwas muss passiert sein.\0\0\0" },
};

ccEvMsgData pcMsg10_13[1] = {
    { 0, 0, "Vielleicht gibt´s ja noch andere\0Wege, Geld zu machen..." },
};

ccEvMsgData pcMsg10_23[1] = {
    { 0, 0, "Was gibt´s sonst in \"The World?\"" },
};

ccEvMsgData pcMsg10_04[1] = {
    { 0, 0, "Bin gerade gekillt worden. Der\0\x83\xA9-Server ist ein bisschen zu\0krass für mich... (TT)" },
};

ccEvMsgData pcMsg10_14[1] = {
    { 0, 0, "Die verdammten \x83\xA9-Monster. Wenn\0das die echte Welt wäre, würd ich\0mich mit damit nicht aufhalten!" },
};

ccEvMsgData pcMsg10_24[2] = {
    { 1, 0, "Ich komme aus einem großen Haus,\0und die Familie hat sich getrennt.\0Das Leben wird echt hart." },
    { 0, 0, "Und clean zu leben versuchen...das\0wird echt schwer." },
};

ccEvMsgData pcMsg10_05[1] = {
    { 0, 0, "Fühl mich irgendwie betrogen...nur\0Probleme. Eigentlich machte mir\0macht mir das Spiel einfach Spaß!" },
};

ccEvMsgData pcMsg10_15[1] = {
    { 0, 0, "Macht CC Corp. ihre Arbeit?\0Man müsste sie mal fragen." },
};

ccEvMsgData pcMsg10_25[2] = {
    { 1, 0, "Letztens habe ich einen der jungen\0Typen getroffen. Er ist clean\0und Vater von zwei Kindern.\0" },
    { 0, 0, "In so einer Welt clean zu leben,\0das ist echt stark. Ich bin stolz\0auf ihn." },
};

ccEvMsgData pcMsg10_06[1] = {
    { 0, 0, "Sie haben keine Ahnung, wann \x83\xB6 \0wieder online geht...ich glaub das\0alles noch nicht..." },
};

ccEvMsgData pcMsg10_16[1] = {
    { 0, 0, "Aber stimmt es, dass an allem\0ein Virus Schuld sein soll?" },
};

ccEvMsgData pcMsg10_26[1] = {
    { 0, 0, "Verdammte Hacker! Wenn der Chef\0nur ein Wort sagt, dann erzähl ich\0denen aber mal was!\0" },
};

ccEvMsgData pcMsg10_07[1] = {
    { 0, 0, "Dein Charakter ist echt cool!\0Wow, Déjà vu...\0" },
};

ccEvMsgData pcMsg10_17[2] = {
    { 1, 0, "Draußen in der echten Welt\0warten die Bullen auf mich." },
    { 0, 0, "Wie \"The World\" wohl\0in sieben Jahren aussehen\0wird." },
};

ccEvMsgData pcMsg10_27[1] = {
    { 0, 0, "Wenn ich nächstes Mal rauskomme,\0müssen wir uns mal treffen!\0\0\0" },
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
    { 0x100, 0, "Weißt du was?\0\0\0" },
};

ccEvMsgData pcMsg11_10[1] = {
    { 0, 0, "Was? Was willst du? Renn mir\0nicht hinterher! Ich hab zu tun." },
};

ccEvMsgData pcMsg11_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg11_01[1] = {
    { 0, 0, "Die Gegenstände in dieser Stadt\0sind echt Müll.\0" },
};

ccEvMsgData pcMsg11_11[1] = {
    { 0, 0, "Da sind echt ein paar total\0nervige Leute. Was ist mit\0Yuckey?! Die macht nur Mist." },
};

ccEvMsgData pcMsg11_21[1] = {
    { 0, 0, "Wir haben einen Lehrer, den alle\0hassen. Ich hoffe, dass er mal 'nen\0Radiergummi in die Fresse kriegt." },
};

ccEvMsgData pcMsg11_02[1] = {
    { 0, 0, "Die Gegenstände in dieser Stadt\0sind echt Müll.\0" },
};

ccEvMsgData pcMsg11_12[1] = {
    { 0, 0, "Und da ist ein Kerl, der spricht\0wie ein Yakuza. Aber er ist ein\0Zeitungsjunge oder so." },
};

ccEvMsgData pcMsg11_22[1] = {
    { 0, 0, "Dies Mädel wollte mit mir\0ausgehen. Aber sie ist so fett.\0Hoffentlich treff ich sie nicht." },
};

ccEvMsgData pcMsg11_03[1] = {
    { 0, 0, "\"The World\" hat ständig\0Servercrashes." },
};

ccEvMsgData pcMsg11_13[1] = {
    { 0, 0, "Ich wette, er ist Schuld an dem\0Servercrash. Total verrückt...\0\0" },
};

ccEvMsgData pcMsg11_23[1] = {
    { 0, 0, "Und? Was geht heute abend?" },
};

ccEvMsgData pcMsg11_04[1] = {
    { 0, 0, "Sie sollten alle öffnen\0und nicht nur \x83\xA9..." },
};

ccEvMsgData pcMsg11_14[2] = {
    { 1, 0, "Nervt Grid dich nicht? Der murmelt\0sich ständig was in den Bart." },
    { 0, 0, "Wenn´s dir nicht gefällt, dann\0logg dich halt nicht ein! Depp!\0\0" },
};

ccEvMsgData pcMsg11_24[2] = {
    { 1, 0, "Ich habe TASK gefragt, wie man \x83\xA9\0ausspricht und er hatte keine\0Ahnung! Wie unaufmerksam!" },
    { 0, 0, "Was? Wie man das ausspricht?\0Klar weiß ich´s, weiß doch jeder!\0\0" },
};

ccEvMsgData pcMsg11_05[1] = {
    { 0, 0, "Du meinst, wir würden von ihnen\0kostenlosen Service kriegen\0oder so...hm..." },
};

ccEvMsgData pcMsg11_15[2] = {
    { 1, 0, "Diese Hayate, die sich\0selbst Heldin nennt, die\0klaut Monster! Wie feige!" },
    { 0, 0, "Also komm, Heldin...Die hat\0zu viele Comics gelesen!" },
};

ccEvMsgData pcMsg11_25[2] = {
    { 1, 0, "Ich hab genug Problemein der\0echten Welt. Bitte nicht hier." },
    { 0, 0, "Ich muss Kenji anrufen.\0Der schmollt. Ich hasse das." },
};

ccEvMsgData pcMsg11_06[1] = {
    { 0, 0, "Die hätten vorher über Sicherheit\0nachdenken sollen! Vor dem Virus." },
};

ccEvMsgData pcMsg11_16[1] = {
    { 0, 0, "Yuji ist ja total irre, oder?!\0Was für ein Psychopath! Ich wette,\0der macht auch Viren und so." },
};

ccEvMsgData pcMsg11_26[1] = {
    { 0, 0, "Ich hab total viel Haarspliss.\0Hab sie zu lang wachsen lassen,\0total doof." },
};

ccEvMsgData pcMsg11_07[1] = {
    { 0, 0, "Na ja, auch wenn ich rummecker,\0mag ich das Spiel irgendwie." },
};

ccEvMsgData pcMsg11_17[1] = {
    { 0, 0, "Die Leute sind einfach ziemlich\0nett. Wer ist der Typ, der die\0fiesen Gerüchte streut?" },
};

ccEvMsgData pcMsg11_27[2] = {
    { 1, 0, "Der Typ, mit dem ich ein Date\0hatte, ist ganz in Ordnung,\0wenn er auch nicht toll aussieht." },
    { 0, 0, "Was? Ich soll nicht nach dem\0Äußeren urteilen. Pff, langweilig.\0" },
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
    { 0x100, 0, "Mir ist soo langweilig.\0\0\0" },
};

ccEvMsgData pcMsg12_10[1] = {
    { 0, 0, "Pah...ich bin müde.\0Ich hau ab. Tschüss!\0\0" },
};

ccEvMsgData pcMsg12_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg12_01[1] = {
    { 0, 0, "...und müde...ich muss schlafen...\0" },
};

ccEvMsgData pcMsg12_11[2] = {
    { 0x1, 0, "Hey, schaltet eure Radios an!\0\0\0" },
    { 0, 0, "Kennst du das? \"Talk ON\"?\0Urkomisch. ON-Stimmen...!!!\0Es geht los!" },
};

ccEvMsgData pcMsg12_21[2] = {
    { 0x1, 0, "Lalala. Wie heißt der Song?\0Der geht so: \"lalalala...\"" },
    { 0, 0, "Den hab ich schon die ganze Zeit\0im Kopf. Aber ich kann mich nicht\0mehr an den Titel erinnern." },
};

ccEvMsgData pcMsg12_02[1] = {
    { 0, 0, "...und müde...ich muss schlafen...\0" },
};

ccEvMsgData pcMsg12_12[2] = {
    { 0x1, 0, "A propos Radio, die haben letztes\0Wochenende meine Fanpost\0vorgelesen. Phantastisch!" },
    { 0, 0, "ON-Stimmen! Yeah!\0\0" },
};

ccEvMsgData pcMsg12_22[2] = {
    { 0x1, 0, "Lalala...du weißt schon, DER Song.\0Weißt du, was ich meine?" },
    { 0, 0, "Das ist der einzige Teil, an den\0ich mich erinnern kann." },
};

ccEvMsgData pcMsg12_03[1] = {
    { 0, 0, "Ich kriege langsam Hunger.\0Werd gleich mal los..." },
};

ccEvMsgData pcMsg12_13[2] = {
    { 0x1, 0, "Oh nein! Es geht gleich los!\0Ich geh dann. Bis später." },
    { 0, 0, "Die darf nie OFFhören...!" },
};

ccEvMsgData pcMsg12_23[2] = {
    { 0x1, 0, "Lalala..." },
    { 0, 0, "Jetzt weiß ich wieder! Das ist die\0Titelmelodie von dieser Show...\0Wie hieß die gleich???" },
};

ccEvMsgData pcMsg12_04[1] = {
    { 0, 0, "Verdammt, wird Zeit, dass ich\0mich mal wieder auslogge..." },
};

ccEvMsgData pcMsg12_14[2] = {
    { 1, 0, "Oh yeah. Ich hab noch ein paar\0Postkarten, die ich dem Sender\0schicken könnte." },
    { 0, 0, "E-Mails sind zwar jetzt Standard,\0aber Schneckenpost find ich gut." },
};

ccEvMsgData pcMsg12_24[1] = {
    { 0, 0, "Ich spiele hier, weil ich sonst\0nicht viel zu tun habe, aber hier\0gibt´s ja auch nicht viel zu tun." },
};

ccEvMsgData pcMsg12_05[1] = {
    { 0, 0, "Die Server sind ziemlich wacklig.\0Ich glaube, ich logg mich aus..." },
};

ccEvMsgData pcMsg12_15[2] = {
    { 1, 0, "In unserem Gebiet kriegen wir\0\"Sumi Sumi Nacht\" nicht." },
    { 0, 0, "Vielleicht muss ich auch einfach\0die Antenne ein bisschen drehen." },
};

ccEvMsgData pcMsg12_25[2] = {
    { 1, 0, "Die Server sind ziemlich wacklig.\0So fühl ich mich zur Zeit auch.\0" },
    { 0, 0, "Es wirkt so, als würde ich nicht\0viel nachdenken...aber das tu ich\0schon, z.B. übers Essen morgen." },
};

ccEvMsgData pcMsg12_06[1] = {
    { 0, 0, "Gut, dass sie das Problem gefunden\0haben...okay, ich logg mich dann\0jetzt aus..." },
};

ccEvMsgData pcMsg12_16[2] = {
    { 1, 0, "Hey, ich müsste dann jetzt mal\0ein paar Postkarten schreiben. Ich\0verschicke etwa 50 Stück im Monat." },
    { 0, 0, "Natürlich krieg ich nie\0eine Antwort..." },
};

ccEvMsgData pcMsg12_26[2] = {
    { 1, 0, "Ich brauch bald einen Job.\0Hab nicht mehr viel Geld über.\0\0" },
    { 0, 0, "Hab´s satt, immer nur Fertignudeln\0zu essen und ich muss auch meine\0monatlichen Rechnungen bezahlen.\0" },
};

ccEvMsgData pcMsg12_07[1] = {
    { 0, 0, "Muss dann bald mal gehen...\0Aber ich komm nicht davon los..." },
};

ccEvMsgData pcMsg12_17[2] = {
    { 1, 0, "Ich muss echt rausfinden, warum\0mir so langweilig ist, und was\0dagegen machen. Hmmm..." },
    { 0, 0, "Keinen Job, kein Geld, keine\0Freundin, und Freunde habe\0ich auch keine. Ich bin deprimiert" },
};

ccEvMsgData pcMsg12_27[2] = {
    { 1, 0, "und habe Hunger. Keinen Job,\0kein Einkommen. Ich habe nicht\0mal Geld für was zu essen." },
    { 0, 0, "Ich wünsche mir, dass die GM in\0\"The World\" echtes Geld wären.\0\0" },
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
    { 0x100, 0, "Das zieht mich irgendwie runter..." },
};

ccEvMsgData pcMsg13_10[1] = {
    { 0, 0, "So viele Fragen im Leben...Warum,\0warum, warum? Das ist DIE Frage\0aller Fragen.\0" },
};

ccEvMsgData pcMsg13_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg13_01[1] = {
    { 0, 0, "Hier sind immer Leute...womit\0verdienen die bloß alle ihr Geld?\0" },
};

ccEvMsgData pcMsg13_11[1] = {
    { 0, 0, "Warum kann ich nicht leveln?\0Ich hab so viele Feinde besiegt." },
};

ccEvMsgData pcMsg13_21[1] = {
    { 0, 0, "Früher sind hier Schiffe gefahren,\0aber jetzt nicht mehr.\0Wie kommt das?" },
};

ccEvMsgData pcMsg13_02[1] = {
    { 0, 0, "Orca vom Azurmeer...hab ihn lange\0nicht gesehen...warum nur?" },
};

ccEvMsgData pcMsg13_12[1] = {
    { 0, 0, "Ich habe um acht Uhr morgens\0ngefangen und ohne Pause bis zum\0nächsten Morgen durchgespielt." },
};

ccEvMsgData pcMsg13_22[1] = {
    { 0, 0, "Hey, ich finde, dass Balmungs\0Ärmel nach Elvis-Stil aussehen?" },
};

ccEvMsgData pcMsg13_03[1] = {
    { 0, 0, "Der Servercrash ist noch nicht\0lange her...aber schon wieder\0so viele Leute..." },
};

ccEvMsgData pcMsg13_13[1] = {
    { 0, 0, "Am Tag des Serverrash ging\0es meiner Beziehung auch so." },
};

ccEvMsgData pcMsg13_23[1] = {
    { 0, 0, "Hey, fressen Grunties ihr Gemüse\0eigentlich roh? Oh, Mann!" },
};

ccEvMsgData pcMsg13_04[1] = {
    { 0, 0, "Sie haben den \x83\xA9-Server geöffnet,\0aber wann kommen \x83\xB0 und \x83\xB6?\0\0" },
};

ccEvMsgData pcMsg13_14[1] = {
    { 0, 0, "In Carmina Gadelica stehen tausend\0Gebäude, aber wir kommen in keins\0rein." },
};

ccEvMsgData pcMsg13_24[1] = {
    { 0, 0, "Womit die Fahrzeuge in Carmina\0Gadelica wohl fliegen?" },
};

ccEvMsgData pcMsg13_05[1] = {
    { 0, 0, "Warum hören die Serverprobleme\0denn nicht auf?\0\0" },
};

ccEvMsgData pcMsg13_15[1] = {
    { 0, 0, "Warum sind gerade an dem Tag\0Serverprobleme, an dem ich Zeit zu\0spielen habe? Murphys Gesetz... :(" },
};

ccEvMsgData pcMsg13_25[1] = {
    { 0, 0, "Es ist immer Ausverkauf,\0wenn ich kein Geld habe!" },
};

ccEvMsgData pcMsg13_06[1] = {
    { 0, 0, "Warum sind hier so viele Leute,\0obwohl der Virus noch aktiv ist?" },
};

ccEvMsgData pcMsg13_16[1] = {
    { 0, 0, "Es überrascht mich, dass die\0Server immer noch funktionieren." },
};

ccEvMsgData pcMsg13_26[1] = {
    { 0, 0, "Der Hintergrund ist total kaputt,\0nur die Charaktere nicht. Wie\0kommt das bloß?\0" },
};

ccEvMsgData pcMsg13_07[1] = {
    { 0, 0, "Da muss noch irgendwas anderes\0sein...was in \"The World\" wohl\0passiert ist?" },
};

ccEvMsgData pcMsg13_17[1] = {
    { 0, 0, "Als wär irgendwas geklaut worden.\0Wie kommt das?" },
};

ccEvMsgData pcMsg13_27[1] = {
    { 0, 0, "Und warum sind die Leute\0ins Koma gefallen?" },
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
    { 0x100, 0, "Katzen sind soo süß!" },
};

ccEvMsgData pcMsg14_10[1] = {
    { 0, 0, "Miau! Oh, warte mal, meine Katzen\0rufen nach mir. Ich muss gehen." },
};

ccEvMsgData pcMsg14_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg14_01[1] = {
    { 0, 0, "Ich steh total auf ihre Tatzen..." },
};

ccEvMsgData pcMsg14_11[2] = {
    { 0x1, 0, "Heh-au! Das ist mein neuer Gruß.\0\0" },
    { 0, 0, "Wie findest du das? Halb Mensch,\0halb Katze. Cool, oder nicht?\0\0" },
};

ccEvMsgData pcMsg14_21[1] = {
    { 0, 0, "Das sind meine Katzen: Persi,\0eine Perserkatze, und Siami, eine\0Siamkatze. Gute Namen, was?!" },
};

ccEvMsgData pcMsg14_02[1] = {
    { 0, 0, "Katzen sehen immer zufrieden aus,\0wenn sie in der Sonne sitzen.\0" },
};

ccEvMsgData pcMsg14_12[2] = {
    { 0x1, 0, "Das werden alle Katzenliebhaber\0benutzen. Das verbreitet sich\0bestimmt wie ein Lauffeuer." },
    { 0, 0, "Glaubst du, dass es ankommt?\0\0" },
};

ccEvMsgData pcMsg14_22[1] = {
    { 0, 0, "Katzen klingen wie Babys, wenn sie\0nachts schreien. Grauslig! Aber\0irgendwie auch süß..." },
};

ccEvMsgData pcMsg14_03[1] = {
    { 0, 0, "Wenn ich trinke, bleibt meine\0Katze auf und sitzt neben mir.\0Sie will natürlich was zu fressen.\0" },
};

ccEvMsgData pcMsg14_13[1] = {
    { 0, 0, "Ich habe tolles Katzenspielzeug!\0" "100% aus Katzenhaaren.\0Ich liebe Katzen über alles." },
};

ccEvMsgData pcMsg14_23[1] = {
    { 0, 0, "Ich wär gerne auch so süß.\0Können Typen Katzenohren tragen?\0Hast du das schon mal gesehen?" },
};

ccEvMsgData pcMsg14_04[1] = {
    { 0, 0, "Meine Katze beißt mich immer... =)" },
};

ccEvMsgData pcMsg14_14[1] = {
    { 0, 0, "Ich mache gerne einen Buckel, aber\0meine Mama mault dann immer rum." },
};

ccEvMsgData pcMsg14_24[1] = {
    { 0, 0, "Wenn ich zu seltsamen Orten gehe,\0muss ich ein bisschen Zeit\0mit meinen Katzen verbringen." },
};

ccEvMsgData pcMsg14_05[1] = {
    { 0, 0, "Man soll Katzen nicht mit Zwiebeln\0oder Lauch füttern." },
};

ccEvMsgData pcMsg14_28[2] = {
    { 0x1, 0, "Ich bin richtig agil und schnell,\0weil ich Katzen liebe.\0\0" },
    { 0, 0, "Ich habe den chinesischen\0Katzenschlag geübt! Aber das\0bringt eigentlich gar nicht viel." },
};

ccEvMsgData pcMsg14_29[1] = {
    { 0, 0, "Meine Katze schlief unserem Auto\0da dachte ich, ich mach auch ein\0Nickerchen.Papa hat geschimpft." },
};

ccEvMsgData pcMsg14_15[1] = {
    { 0, 0, "Man soll Katzen nicht mit Zwiebeln\0oder Lauch füttern." },
};

ccEvMsgData pcMsg14_30[1] = {
    { 0, 0, "Ich esse nichts Heißes, wie meine\0Katzen. Ich muss immer alles\0kalt werden lassen." },
};

ccEvMsgData pcMsg14_31[1] = {
    { 0, 0, "Letztens bin ich mit Katzenohren\0rausgegangen. Das war GUUUT." },
};

ccEvMsgData pcMsg14_07[1] = {
    { 0, 0, "Ich glaube, inzwischen verstehe\0ich, was Katzen sagen..." },
};

ccEvMsgData pcMsg14_17[2] = {
    { 1, 0, "Es gibt da ein Mädchen, in die\0ich echt total verknallt bin." },
    { 0, 0, "Wir können uns über Katzen\0unterhalten! Aber ich sag nicht,\0wer sie ist." },
};

ccEvMsgData pcMsg14_27[2] = {
    { 1, 0, "zzzxsssssssssssssssssssssssssssss\0sssssssssssssssssssssssssssssssss\0ssoookiiiiiiiiiiiiiii" },
    { 0, 0, "......\0Oh, meine Katze latscht mir\0ständig über die Tastatur! Miau!" },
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
    { 0x100, 0, "Hiya! Willst du was tauschen?\0\0\0" },
};

ccEvMsgData pcMsg15_10[2] = {
    { 0x1, 0, "...Was? Nichts?! Ich dachte,\0ich hätte das Skript geschrieben.\0Ich muss geträumt haben.\0" },
    { 0, 0, "Das ist echt nicht gut.\0Ich sollte besser jetzt anfangen.\0Wir sprechen uns später." },
};

ccEvMsgData pcMsg15_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg15_01[2] = {
    { 0x1, 0, "Als ich im Büro gearbeitet habe,\0war das Abendessen echt eine Qual.\0Aber jetzt arbeite ich zuhause," },
    { 0, 0, "das Mittagessen auch..." },
};

ccEvMsgData pcMsg15_11[2] = {
    { 0x1, 0, "Ich muss echt mal hier aufhören.\0Mein Abgabetermin..." },
    { 0, 0, "Aber ich komm nicht los...\0Das hier macht echt abhängig..." },
};

ccEvMsgData pcMsg15_21[2] = {
    { 0x1, 0, "Hey, was gibt´s bei dir zum Essen?\0Gestern gebratenen Reis und heute\0gibt´s bei mir Curry..." },
    { 0, 0, "Hey, warte mal! Wie wär´s mit\0gebratenem Curryreis?! Nenn mich\0Chefkoch Gyokuro!\0" },
};

ccEvMsgData pcMsg15_02[2] = {
    { 0x1, 0, "Ich arbeite zu Hause, die haben\0angefangen zu bauen, deshalb krieg\0ich tagsüber nichts gepeilt..." },
    { 0, 0, "Also arbeite ich nachts. Aber wann\0soll ich dann schlafen?" },
};

ccEvMsgData pcMsg15_12[2] = {
    { 0x1, 0, "Manche Leute zahlen echtes\0Geld für seltene Gegenstände.\0CC will das verhindern... Ich find" },
    { 0, 0, "das schlimm... ich kann kaum meine\0Miete zahlen. Hoffentlich reicht\0es diesen Monat für Rechnungen." },
};

ccEvMsgData pcMsg15_22[2] = {
    { 0x1, 0, "Wenn ich nur eine Freundin hätte,\0dann müsste ich nicht immer\0alleine essen..." },
    { 0, 0, "Und wir könnten uns füttern...\0Ach, ich fühle mich so einsam,\0wenn ich alleine essen muss..." },
};

ccEvMsgData pcMsg15_03[1] = {
    { 0, 0, "Ich fühl mich einfach mies." },
};

ccEvMsgData pcMsg15_13[2] = {
    { 0x1, 0, "Ich muss zurück an die Arbeit.\0..." },
    { 0, 0, "Okay, nur ein Level noch..." },
};

ccEvMsgData pcMsg15_23[2] = {
    { 0x1, 0, "Ich hab ein bisschen Curry über\0meinen gebratenen Reis getan,\0total gut! Eine Revolution!" },
    { 0, 0, "Ich hätte Koch werden sollen.\0Ob´s jetzt wohl zu spät dafür ist?" },
};

ccEvMsgData pcMsg15_04[1] = {
    { 0, 0, "Wo gibt es gute Ramen?" },
};

ccEvMsgData pcMsg15_14[2] = {
    { 1, 0, "Das ist echt was anderes, ob ich\0die Nacht durcharbeite oder das\0Spiel mache.\0" },
    { 0, 0, "Ob die Leute, die Spiele debuggen,\0auch so denken?" },
};

ccEvMsgData pcMsg15_24[2] = {
    { 1, 0, "Ich mach jetzt so Heimtherapie.\0Aber ich weiß nicht, ob das\0irgendwas bringt.\0" },
    { 0, 0, "Eine Freundin wäre wohl\0die beste Therapie. Heh heh." },
};

ccEvMsgData pcMsg15_05[1] = {
    { 0, 0, "Ich hatte mal ein Nasenhaar,\0aber ich hab´s verloren. Was soll\0ich denn jetzt machen?" },
};

ccEvMsgData pcMsg15_15[1] = {
    { 0, 0, "Der Illustrator für meine Kolumne\0hat gewechselt. Künstler sind\0echt eine seltsame Spezies." },
};

ccEvMsgData pcMsg15_25[2] = {
    { 1, 0, "Kannst du tippen, ohne zu kucken?\0Ich kann´s, wegen meiner Arbeit,\0aber perfekt bin ich nicht." },
    { 0, 0, "Manchmal muss ich hinsehen,\0um zu überprüfen, ob meine Finger\0auf den richtigen Tasten sind..." },
};

ccEvMsgData pcMsg15_06[1] = {
    { 0, 0, "Findest du das nicht auch total\0bescheuert, wenn dir die Nase\0juckt, wenn du ausgehst?" },
};

ccEvMsgData pcMsg15_16[1] = {
    { 0, 0, "Ein echt cooler Job wäre,\0\"The World\" zu spielen." },
};

ccEvMsgData pcMsg15_26[1] = {
    { 0, 0, "Mich langweilt das übliche Essen,\0habe ich angefangen, neue Sachen\0zu kreiern! Aal-Ramen ist lecker!" },
};

ccEvMsgData pcMsg15_07[1] = {
    { 0, 0, "Ich hab jetzt eine Freundin.\0Hab sie hier getroffen." },
};

ccEvMsgData pcMsg15_17[2] = {
    { 1, 0, "Hm...ich müsste arbeiten...\0Ach, Arbeit..." },
    { 0, 0, "Gut, dass ich dieses Spiel nicht\0betatesten musste..." },
};

ccEvMsgData pcMsg15_27[2] = {
    { 1, 0, "Ich find´s gut, eine Freundin\0zu haben! Muss ich mich nicht\0mehr ums Essen sorgen und so." },
    { 0, 0, "Ich hab sie noch nicht getroffen,\0aber sie ist bestimmt toll.\0...hoffe ich.\0" },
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
    { 0x100, 0, "Guten Morgen! Oder guten\0Abend?\0" },
};

ccEvMsgData pcMsg16_10[1] = {
    { 0, 0, "Ich sollte nicht so viel drüber\0reden...das ist echt peinlich.\0Und wird nur schlimmer." },
};

ccEvMsgData pcMsg16_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg16_01[2] = {
    { 0x1, 0, "Im Sommer sehne ich mich immer\0nach der beißenden Winterkälte.\0\0" },
    { 0, 0, "Und im Winter vermisse ich die\0Sonne... ist das egoistisch?" },
};

ccEvMsgData pcMsg16_11[2] = {
    { 0x1, 0, "Ich hatte ne Menge Bares hier,\0aber jetzt hab ich fast nix mehr\0im Portemonnaie..." },
    { 0, 0, "Träumst du nie von solchen\0Episoden?" },
};

ccEvMsgData pcMsg16_21[1] = {
    { 0, 0, "Manchmal mache ich ein Nickerchen\0und verpenn den ganzen Tag." },
};

ccEvMsgData pcMsg16_02[2] = {
    { 0x1, 0, "Im Winter stelle ich mich an die\0Heizung und esse Eis..." },
    { 0, 0, "Im Sommer stehe ich am Kühlschrank\0und esse heiße Brühe." },
};

ccEvMsgData pcMsg16_12[1] = {
    { 0, 0, "So als würdest du nach etwas\0suchen, das du aber selbst in der\0Hand hältst." },
};

ccEvMsgData pcMsg16_22[1] = {
    { 0, 0, "Gestern war ich einkaufen,\0aber ich hatte die Schuhe\0falschrum an." },
};

ccEvMsgData pcMsg16_03[1] = {
    { 0, 0, "Ich bin essen gegangen und konnte\0mich nicht entscheiden. Dann hab\0ich vergessen, was ich wollte." },
};

ccEvMsgData pcMsg16_13[1] = {
    { 0, 0, "Manchmal vergesse ich Frühstück,\0Mittag und Abendesses, und am\0Ende hab ich dann nichts gegessen." },
};

ccEvMsgData pcMsg16_23[2] = {
    { 0x1, 0, "Wie findest du das: Ich bin total\0romantisch...Ich blicke in den\0Sommerhimmel...Feuerwerke überall," },
    { 0, 0, "und halte inne und berühr\0die Schneeflocken, die durch den\0Winterhimmel wirbeln...\0" },
};

ccEvMsgData pcMsg16_04[1] = {
    { 0, 0, "Wenn du nicht schlafen kannst,\0weil du an irgendwas denkst, und\0verschläfst du den ganzen Tag?" },
};

ccEvMsgData pcMsg16_14[1] = {
    { 0, 0, "Jungen, die als Mädchen spielen,\0klar, aber andersrum?" },
};

ccEvMsgData pcMsg16_24[1] = {
    { 0, 0, "Hast du mal eine Full Screen-DVD\0gekauft, obwohl du Wide-Screen\0wolltest?" },
};

ccEvMsgData pcMsg16_05[1] = {
    { 0, 0, "Hast du mal gedacht, du hättest\0eine Kontaktlinsen verloren, und\0gemerkt, dass du beide drin hast?" },
};

ccEvMsgData pcMsg16_15[1] = {
    { 0, 0, "Wenn ich raus gehe, regnet es.\0Ich hasse das Leben." },
};

ccEvMsgData pcMsg16_25[1] = {
    { 0, 0, "Warum beißen die Fische immer,\0wenn ich gehen will? Liegt das\0etwa an mir?" },
};

ccEvMsgData pcMsg16_06[1] = {
    { 0, 0, "Letztens habe ich eine warme\0Dose Orangensaft aus dem Automaten\0gezogen...\0" },
};

ccEvMsgData pcMsg16_16[1] = {
    { 0, 0, "Als ich das letzte Mal einkaufen\0war, habe ich das Eis in den\0Kühlschrank getan." },
};

ccEvMsgData pcMsg16_26[1] = {
    { 0, 0, "Ich hab mir die Zähne geputzt,\0da hab ich Nasenbluten bekommen.\0War eine ganz schöne Sauerei!" },
};

ccEvMsgData pcMsg16_07[1] = {
    { 0, 0, "Kennst du das, dass du Curry\0kriegst, wenn du Eintopf willst?\0Oder passiert das nur mir?" },
};

ccEvMsgData pcMsg16_17[1] = {
    { 0, 0, "Als ich ein Taxi gewunken habe,\0hat ein Typ auf der anderen\0Straßenseite zurückgewunken." },
};

ccEvMsgData pcMsg16_27[2] = {
    { 1, 0, "Wie sehen deine Haare aus, wenn\0du aufwachst? Ich muss immer erst\0duschen, sonst sehe ich wüst aus." },
    { 0, 0, "Ich bilde mir das doch nur ein,\0wenn ich denke, dass ich am\0Hinterkopf Haare verliere, oder?" },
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
    { 0x100, 0, "Hallo! Hast du dich inzwischen\0an das Spiel gewöhnt?" },
};

ccEvMsgData pcMsg17_10[1] = {
    { 0, 0, "Äh...ich muss mal ins Badezimmer.\0Wir reden später weiter." },
};

ccEvMsgData pcMsg17_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg17_01[2] = {
    { 0x1, 0, "Zufällige Schlüsselwörter sind\0nett,aber du kannst auch in einem\0Gebiet mit hohem Level landen.\0" },
    { 0, 0, "Am besten nimmt man Wörter,\0um das Level zu bestimmen." },
};

ccEvMsgData pcMsg17_11[2] = {
    { 0x1, 0, "Hast du Haustiere? Ich hab eine\0Katze, sie ist ganz toll!!" },
    { 0, 0, "...oh nein! Ich habe vergessen,\0sie zu füttern!!! Tschüüs!!" },
};

ccEvMsgData pcMsg17_21[1] = {
    { 0, 0, "Ich habe die ganze Nacht\0gespielt. Ich bin voll auf\0Adrenalin." },
};

ccEvMsgData pcMsg17_02[2] = {
    { 0x1, 0, "Zufällige Schlüsselwörter sind\0nett,aber du kannst auch in einem\0Gebiet mit hohem Level landen.\0" },
    { 0, 0, "Am besten nimmt man Wörter,\0um das Level zu bestimmen." },
};

ccEvMsgData pcMsg17_12[2] = {
    { 0x1, 0, "Haustiere? Ich hab eine Katze.\0\0" },
    { 0, 0, "Ich habe mich mit Miaumann über\0Katzen unterhalten. Der ist noch\0viel extremer als ich!" },
};

ccEvMsgData pcMsg17_22[1] = {
    { 0, 0, "Ich will den Rekord brechen.\0" "48 Stunden ohne Pause! Ich weiß\0nicht, ob ich es schaffe." },
};

ccEvMsgData pcMsg17_03[1] = {
    { 0, 0, "Manchmal sehe ich was Komisches\0am Himmel...weißt du, was das ist?" },
};

ccEvMsgData pcMsg17_13[1] = {
    { 0, 0, "Der Servercrash war nicht schlimm,\0aber ich musste alles noch mal von\0vorne anfangen...na ja...\0" },
};

ccEvMsgData pcMsg17_23[1] = {
    { 0, 0, "War krass, die ganze Nacht\0durchzuspielen. Aber \"The World\"\0macht einfach total Spaß!" },
};

ccEvMsgData pcMsg17_04[1] = {
    { 0, 0, "Wenn du starke Waffen benutzen\0willst, musst du dein Level\0erhöhen." },
};

ccEvMsgData pcMsg17_14[1] = {
    { 0, 0, "Meine Katze scheint mit der von\0meinem Nachbarn gut auszukommen.\0Vielleicht gibt's ja Junge!" },
};

ccEvMsgData pcMsg17_24[1] = {
    { 0, 0, "\"The World\" sollte Katzen haben.\0Grunties sind süß, aber ich mag\0das Rülpsen nicht. :-)" },
};

ccEvMsgData pcMsg17_05[1] = {
    { 0, 0, "Speichern ist immer gut, falls die\0Katze mal auf Reset drückt..." },
};

ccEvMsgData pcMsg17_28[1] = {
    { 0, 0, "Katzen sind so nett und warm!\0Ich schlafe mit meinen Katzen.\0Naja, im Sommer nicht." },
};

ccEvMsgData pcMsg17_29[1] = {
    { 0, 0, "Meine Verbindung ist sehr langsam.\0Ich muss mir wohl mal eine\0Raketenverbindung besorgen." },
};

ccEvMsgData pcMsg17_15[1] = {
    { 0, 0, "Speichern ist immer gut, falls die\0Katze mal auf Reset drückt..." },
};

ccEvMsgData pcMsg17_30[2] = {
    { 0x1, 0, "Meine Katze heißt Bonsoir\0François! Ein eleganter Name,\0findest du nicht?\0" },
    { 0, 0, "Sie ist zwar in Japan geboren,\0aber..." },
};

ccEvMsgData pcMsg17_31[1] = {
    { 0, 0, "Ich habe ne Raketenverbindung.\0Ultraschnell! 1 GB pro Sekunde.\0\0" },
};

ccEvMsgData pcMsg17_07[1] = {
    { 0, 0, "Ich spiele nur eine Stunde am Tag!\0...ab morgen =)" },
};

ccEvMsgData pcMsg17_17[2] = {
    { 1, 0, "Hab mich mit Nekoski über Katzen\0unterhalten. Er ist total verrückt\0und superlustig." },
    { 0, 0, "\"Wenn du Katzen magst, magst du\0mich dann auch?\" Das ist lustig?" },
};

ccEvMsgData pcMsg17_27[2] = {
    { 1, 0, "Ich habe eine Katzentoilette.\0Ich dachte, das wär ne gute Idee,\0" },
    { 0, 0, "aber Katzen hassen Wasser. Sie\0benutzt sie einfach nicht. :-(" },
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
    { 0x100, 0, "Hey, was ist los?\0" },
};

ccEvMsgData pcMsg18_10[1] = {
    { 0, 0, "Ich kriege meinen neuen Song nicht\0auf die Reihe, da reimt sich nix.\0Da werd ich eine Weile dransitzen." },
};

ccEvMsgData pcMsg18_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg18_01[1] = {
    { 0, 0, "Am Anfang sind Schriftrollen\0gut, weil du ja noch nicht\0so viele Skills hast." },
};

ccEvMsgData pcMsg18_11[1] = {
    { 0, 0, "Ich habe angefangen zu rappen. Zum\0Entspannen. Check, check it out." },
};

ccEvMsgData pcMsg18_21[1] = {
    { 0, 0, "Ich habe in Russland gelebt.\0Ich kann ein bisschen Russisch.\0Ich kann es dir beibringen." },
};

ccEvMsgData pcMsg18_02[1] = {
    { 0, 0, "Oft beim Registrator zu speichern\0ist vernünftig. Oh Mist! Ich muss\0Hausaufgaben machen!" },
};

ccEvMsgData pcMsg18_12[2] = {
    { 0x1, 0, "Aber weil ich Anfänger bin,\0darf ich noch nicht scratchen\0oder die Turntables bedienen." },
    { 0, 0, "Was?! Rapper und DJ ist nicht\0das Gleiche?!" },
};

ccEvMsgData pcMsg18_22[2] = {
    { 0x1, 0, "Hier ein russisches Wort:\0Vodka. Wie findest du das?" },
    { 0, 0, "Russischer\0geht´s nicht." },
};

ccEvMsgData pcMsg18_03[2] = {
    { 0x1, 0, "Ich habe mich letztens mit\0Kikurin angefreundet, und es\0hat sich rausgestellt, dass er" },
    { 0, 0, "schon mein Freund war." },
};

ccEvMsgData pcMsg18_13[1] = {
    { 0, 0, "Ich hab gerappt, als der\0Server kaputt war.\0Da name's Borscht!\0" },
};

ccEvMsgData pcMsg18_23[2] = {
    { 0x1, 0, "Hier ein russisches Wort:\0Gorbatschow. Wie findest du das?" },
    { 0, 0, "Klingt total russisch." },
};

ccEvMsgData pcMsg18_04[1] = {
    { 0, 0, "Meine Lieblingsband löst sich auf.\0Lass mich in Ruhe..." },
};

ccEvMsgData pcMsg18_28[1] = {
    { 0, 0, "TOSHIKI, danke für die Träume!\0\0" },
};

ccEvMsgData pcMsg18_29[1] = {
    { 0, 0, "Dass HEX sich auflösen....\0Danke für die Erinnerungen." },
};

ccEvMsgData pcMsg18_14[1] = {
    { 0, 0, "Meine Lieblingsband löst sich auf.\0Lass mich in Ruhe..." },
};

ccEvMsgData pcMsg18_30[1] = {
    { 0, 0, "Ich finde ihre Songs gut, aber der\0beste ist \"Silent Rain\".\0Der ist echt ein Meisterwerk." },
};

ccEvMsgData pcMsg18_31[1] = {
    { 0, 0, "Ich war so deprimiert, dass ich\0drei Tage nichts essen konnte!\0Aber jetzt geht´s wieder." },
};

ccEvMsgData pcMsg18_06[1] = {
    { 0, 0, "Mein Freund zieht weg...wir haben\0uns gerade erst kennen gelernt..." },
};

ccEvMsgData pcMsg18_16[2] = {
    { 1, 0, "Freunde haben mich eingeladen,\0mal bei Proben vorbeizukommen,\0die saßen da alle im Dunkeln rum.\0" },
    { 0, 0, "Ich kam rein, auf einmal dieser\0Sound aus dem Nichts! Freakig.\0\0" },
};

ccEvMsgData pcMsg18_26[2] = {
    { 1, 0, "Ich will eine Kappe wie Tetsuya\0von Oregon Ash, aber umsonst.\0" },
    { 0, 0, "Ich kann doch keine vom\0letzten Jahr tragen!" },
};

ccEvMsgData pcMsg18_07[1] = {
    { 0, 0, "Das Internet ist meutergeil!\0Ich kann meine Freunde treffen,\0egal wie weit sie weg sind!" },
};

ccEvMsgData pcMsg18_17[2] = {
    { 1, 0, "Tetsuya hat angerufen und mir eine\0Rolle in Oregon Ash angeboten." },
    { 0, 0, "Geil! Ich werde richtig groß\0rauskommen, das versprech ich dir!\0" },
};

ccEvMsgData pcMsg18_27[2] = {
    { 1, 0, "Ich lass mirt ein  Goatie wachsen,\0aber meine Freunde lachen nur!" },
    { 0, 0, "Sie sehen einfach nicht,\0wie schön es ist!\0\0\0" },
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
    { 0x100, 0, "Heh heh heh." },
};

ccEvMsgData pcMsg19_10[2] = {
    { 0x1, 0, "Heh heh. Nächstes Mal sollte ich\0wohl von ihnen profitieren, was?" },
    { 0, 0, "Hey! Nicht lauschen!\0Ich arbeite noch dran.\0\0" },
};

ccEvMsgData pcMsg19_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg19_01[1] = {
    { 0, 0, "Ich habe gehört, hier rumzulaufen\0erhöht deine Verteidigung.\0heh heh heh!" },
};

ccEvMsgData pcMsg19_11[1] = {
    { 0, 0, "Die Mac Anu-Brücke ist alt,\0sie könnte brechen.\0Pass gut auf...\0" },
};

ccEvMsgData pcMsg19_21[2] = {
    { 0x1, 0, "Hey, ist das nicht Balmung?!" },
    { 0, 0, "Du hast hingekuckt! Haha, Tölpel!\0\0" },
};

ccEvMsgData pcMsg19_02[1] = {
    { 0, 0, "Ich habe gehört, hier rumzulaufen\0erhöht deine Angriffskraft.\0heh heh heh!" },
};

ccEvMsgData pcMsg19_12[2] = {
    { 0x1, 0, "Man wird von so vielen Leuten\0angelogen, vor allem die Neuen.\0" },
    { 0, 0, "Hey, du solltest aber\0auch aufpassen, klar?!" },
};

ccEvMsgData pcMsg19_22[1] = {
    { 0, 0, "Hey, ich habe am Ende einer\0Gasse 10.000 GM auf dem Boden\0gesehen. Echt! Kuck´s dir an!" },
};

ccEvMsgData pcMsg19_03[1] = {
    { 0, 0, "Ich habe gehört, hier rumzulaufen\0erhöht deine maximalen LP.\0heh heh heh!" },
};

ccEvMsgData pcMsg19_13[1] = {
    { 0, 0, "Hey, wenn deine Gruppe im Feld\0stirbt, musst du den Dreck vom \0Feld mit nach Hause nehmen musst?" },
};

ccEvMsgData pcMsg19_23[1] = {
    { 0, 0, "Hey, ich hab das nur gehört, aber\0\"The World\" soll irgendwann\0diesen Monat zumachen.\0" },
};

ccEvMsgData pcMsg19_04[1] = {
    { 0, 0, "Ich habe gehört, hier rumzulaufen\0zeigt einem verborgene Türen,\0heh heh heh!\0" },
};

ccEvMsgData pcMsg19_25[2] = {
    { 0x1, 0, "Kennst du den Eingang zum Dungeon\0in den Pilzfeldern?" },
    { 0, 0, "Das Ding lebt und manchmal\0frisst es Leute!\0Heh heh heh." },
};

ccEvMsgData pcMsg19_26[2] = {
    { 0x1, 0, "Nur unter uns, ich bin\0kein Mensch. Ich suche durch\0dieses Spiel nach Erdlingen." },
    { 0, 0, "Echt wahr! Ihr seid alle so\0misstrauisch. Heh heh heh." },
};

ccEvMsgData pcMsg19_14[1] = {
    { 0, 0, "Ich habe gehört, hier rumzulaufen\0bringt einem mehr Geld,\0heh heh heh!" },
};

ccEvMsgData pcMsg19_27[2] = {
    { 0x1, 0, "Kennst du das Feld mit dem\0untergetauchten Giganten?\0Den mit den Fingern?" },
    { 0, 0, "Wenn du zu nah rankommst, holt es\0frisst er manchmal dein Grunty!" },
};

ccEvMsgData pcMsg19_28[2] = {
    { 0x1, 0, "Schnapp dir deine Freundinnen und\0geh zu \x83\xA6 Beschämende Verbotene\0Jungfrau!" },
    { 0, 0, "Da werden die Klamotten\0durchsichtig! Heh heh heh." },
};

ccEvMsgData pcMsg19_24[1] = {
    { 0, 0, "Ich habe gehört, hier rumzulaufen\0verschwendet nur Zeit,\0heh heh heh!" },
};

ccEvMsgData pcMsg19_29[1] = {
    { 0, 0, "Bring den Cursor übers Skill-Menü\0und gib im Kampf D, U, R, L ein,\0um Sabbath zu benutzen! Heh heh." },
};

ccEvMsgData pcMsg19_30[1] = {
    { 0, 0, "Der Virus hat Daten korrumpiert\0und man kann nicht mehr speichern!\0Ich gehe wieder runter in Level 1!" },
};

ccEvMsgData pcMsg19_05[1] = {
    { 0, 0, "Ich habe gehört, hier rumzulaufen\0erhöht deine Verteeidigung.\0heh heh heh!" },
};

ccEvMsgData pcMsg19_31[2] = {
    { 0x1, 0, "\"Schlüssel des Zwielichts\" ist in\0\x83\xB6 Wimpy Enttäuschendes Paradies!" },
    { 0, 0, "Sag es niemandem! Heh heh heh!\0\0" },
};

ccEvMsgData pcMsg19_32[2] = {
    { 0x1, 0, "\"The World\" ist ein simuliertes\0Online-Spiel, in dem alle außer\0dir NSCs sind." },
    { 0, 0, "Ich z. B. sag die ganze Zeit\0immer das Gleiche. Stimmt´s?\0Heh heh heh." },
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
    { 0x100, 0, "Hey, hey, hey, wie geht´s?" },
};

ccEvMsgData pcMsg20_10[1] = {
    { 0, 0, "Hey, hey, hey, du nervst mich.\0Musst du jetzt mit mir reden?" },
};

ccEvMsgData pcMsg20_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg20_01[1] = {
    { 0, 0, "Hey, hey, hey, was magst du\0lieber, Curry oder Ramen?" },
};

ccEvMsgData pcMsg20_11[1] = {
    { 0, 0, "Hey, hey, hey! Magst du lieber\0Brot oder Reis?\0\0" },
};

ccEvMsgData pcMsg20_21[2] = {
    { 0x1, 0, "Heyheyheyheyheyheyheyhey\0Heyheyheyheyheyheyheyhey\0Heyheyheyheyheyheyheyhey" },
    { 0, 0, "Und? Wie oft hab ich jetzt\0\"hey\" gesagt?" },
};

ccEvMsgData pcMsg20_02[1] = {
    { 0, 0, "Hey, hey, hey, hast du ein\0komisches Ding am Himmel gesehen?" },
};

ccEvMsgData pcMsg20_12[1] = {
    { 0, 0, "Hey, hey, hey, wenn das mal\0kein lästiger Typ ist, der einem\0ständig Fragen stellt." },
};

ccEvMsgData pcMsg20_22[1] = {
    { 0, 0, "Hey, hey, hey! Magst du mich\0oder hasst du mich?\0\0" },
};

ccEvMsgData pcMsg20_03[1] = {
    { 0, 0, "Hey, hey, ich hab ein komisches\0Geräusch gehört. Du auch? Kennst\0du das?" },
};

ccEvMsgData pcMsg20_13[1] = {
    { 0, 0, "Hey, hey, hey! Belästige ich\0dich?" },
};

ccEvMsgData pcMsg20_23[1] = {
    { 0, 0, "Hey, hey, hey! Oder jo, jo, jo, \0jo! Was findest du besser?" },
};

ccEvMsgData pcMsg20_04[1] = {
    { 0, 0, "Hey, hey, hey, ich hab das Spiel\0ewig nicht mehr gespielt trotzdem\0heißt es, ich spiele zuviel.\0" },
};

ccEvMsgData pcMsg20_14[2] = {
    { 1, 0, "Hey, hey, hey..." },
    { 0, 0, "warte, was wollte ich noch fragen?" },
};

ccEvMsgData pcMsg20_24[1] = {
    { 0, 0, "Hey, hey, hey, stimmt es,\0dass Japaner nur Sushi essen\0und Amerikaner nur Steaks?" },
};

ccEvMsgData pcMsg20_05[1] = {
    { 0, 0, "Hey, hey, hey, hat dir schon mal\0jemand die Daten gespeichert?\0\0" },
};

ccEvMsgData pcMsg20_15[1] = {
    { 0, 0, "Hey, hey, hey, hast du schon mal\0jemand in der Familie gehabt, der\0dir die Reste weggegessen hat?" },
};

ccEvMsgData pcMsg20_25[1] = {
    { 0, 0, "Hey, hey, hey, stimmt es, dass das\0Auge des Sturms 20/20-Sicht hat?" },
};

ccEvMsgData pcMsg20_06[1] = {
    { 0, 0, "Hey, hey, hey, weißt du was\0über den Servercrash?" },
};

ccEvMsgData pcMsg20_16[2] = {
    { 1, 0, "Hey, hey, hey, gib her! Das da!\0" },
    { 0, 0, "Oh, warte. Ich hab's vergessen.\0" },
};

ccEvMsgData pcMsg20_26[1] = {
    { 0, 0, "Hey, hey, hey, vergiss es. Du bist\0mir nicht zuverlässig genug!\0" },
};

ccEvMsgData pcMsg20_07[1] = {
    { 0, 0, "Hey, hey, hey, nimmst du Sojasauce\0oder scharfe Sauce zu Gebratenem?" },
};

ccEvMsgData pcMsg20_17[1] = {
    { 0, 0, "Hey, hey, hey, was willst du?\0\0\0\0\0\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg20_27[2] = {
    { 1, 0, "Waldo finden!\0\0\0" },
    { 0, 0, "Hey, hey, hey, hey, hey, hey, hey,\0hey, hey, hey, hey, hey, hey, hey,\0hey, hey, hay, hey, hey, hey, hey." },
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
    { 0x100, 0, "Ähh...kennen wir uns?" },
};

ccEvMsgData pcMsg21_10[1] = {
    { 0, 0, "Ähh...wer bist du noch mal?\0Es liegt mir auf der Zunge. Egal,\0nächstes Mal weiß ich es wieder." },
};

ccEvMsgData pcMsg21_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg21_01[1] = {
    { 0, 0, "Schwache Feinde töten bringt dir\0nicht viel für deine ERF." },
};

ccEvMsgData pcMsg21_11[2] = {
    { 0x1, 0, "Tut mir Leid! Ich bin vergesslich.\0Moment, gleich hab ich´s.\0\0" },
    { 0, 0, "Kennen wir uns in echt?\0" },
};

ccEvMsgData pcMsg21_21[2] = {
    { 0x1, 0, "Wenn ich zu lange spiele,\0tut mir der Nacken weh. Meine Mama\0sagt, ich soll aufhören." },
    { 0, 0, "Aber das tu ich nicht." },
};

ccEvMsgData pcMsg21_02[1] = {
    { 0, 0, "Du solltest das Board oft lesen." },
};

ccEvMsgData pcMsg21_12[2] = {
    { 0x1, 0, "Hey, du bist Yoshida, oder?\0Ich bin immer so. Darfst du nicht\0persönlich nehmen, okay?\0" },
    { 0, 0, "Sorry, dass ich dich letztes Mal\0 verlassen habe ...Sag was!" },
};

ccEvMsgData pcMsg21_22[2] = {
    { 0x1, 0, "Warte mal! Oh nein, mein Rücken!!\0Mein Rücken ist wieder ausgerenkt!" },
    { 0, 0, "Oh Mann, das nervt..." },
};

ccEvMsgData pcMsg21_03[1] = {
    { 0, 0, "Du solltest nett sein zu Spielern,\0mit denen du eine Gruppe willst." },
};

ccEvMsgData pcMsg21_13[2] = {
    { 1, 0, "Hmmm...ist vielleicht nicht gut,\0so viele Freunde zu haben. Ich\0weiß gar nicht mehr, wer wer ist." },
    { 0, 0, "Oh. Sieht so aus, als hättest\0du nicht so viele Freunde, was?" },
};

ccEvMsgData pcMsg21_23[2] = {
    { 0x1, 0, "Mein Rücken macht mich noch\0wahnsinnig. Hoffentlich bin ich\0nicht krank oder so..." },
    { 0, 0, "Ich muss wohl vorsichtiger sein\0und mal´n bisschen ausspannen.\0\0" },
};

ccEvMsgData pcMsg21_04[1] = {
    { 0, 0, "Ich hab gehört, dass sie die\0Server öffnen, bis auf \x83\xA9." },
};

ccEvMsgData pcMsg21_28[2] = {
    { 0x1, 0, "Hey, gutes Timing! Du hast mir die\0" "3000 GM noch nicht zurückgezahlt,\0die ich dir letztens geliehen hab!" },
    { 0, 0, "Das warst nicht du? Hmmm.... \0Ich kann mir die Namen von\0Typen einfach nicht merken." },
};

ccEvMsgData pcMsg21_29[2] = {
    { 0x1, 0, "Ich hab ein neues Auto!\0Eins aus Europa! Yeah!\0\0" },
    { 0, 0, "Aber das Lenkrad ist auf der\0rechten Seite. Ihr fahrt also\0links, hab ich recht?" },
};

ccEvMsgData pcMsg21_14[1] = {
    { 0, 0, "Ich hab gehört, dass sie die\0Server öffnen, bis auf \x83\xA9." },
};

ccEvMsgData pcMsg21_30[2] = {
    { 0x1, 0, "Die einzigen, an die ich mich\0erinnere, sind Balmung und Orca.\0\0" },
    { 0, 0, "Was? Der heißt anders?\0Auch egal. Spielt keine Rolle." },
};

ccEvMsgData pcMsg21_31[2] = {
    { 0x1, 0, "Letztens bin ich mit dem Mädchen,\0das ich gerade kennengelernt hab,\0runter zum Wasser gefahren.\0" },
    { 0, 0, "Ich war richtig gut drauf, aber\0dann war der Sprit alle. Sie\0fand´s nicht so lustig." },
};

ccEvMsgData pcMsg21_06[1] = {
    { 0, 0, "Dieses Spiel soll gefährlich sein." },
};

ccEvMsgData pcMsg21_16[2] = {
    { 1, 0, "Ich weiß! Nishikawa, stimmt´s?\0Kaufst du immer noch diese\0albernen Sammelkarten?" },
    { 0, 0, "Was? Du bist nicht Nishikawa?\0Oh, ich hab dich schon mal\0verwechselt. Tut mir echt Leid!" },
};

ccEvMsgData pcMsg21_26[2] = {
    { 1, 0, "Sorry, ich kann mich einfach nicht\0an Gesichter erinnern. Bei unserm\0letzten Treffen hab ich zu\0" },
    { 0, 0, "meinem eigenen Lehrer gesagt:\0\"Wer zum Teufel bist du denn?\"\0Da hat er aber bedröppelt gekuckt.\0" },
};

ccEvMsgData pcMsg21_07[1] = {
    { 0, 0, "Ich hab gehört, dass dieses Spiel\0gar kein Ende hat." },
};

ccEvMsgData pcMsg21_17[2] = {
    { 1, 0, "Ich bin echt vergesslich. Ich habe\0sogar meinen Namen vergessen." },
    { 0, 0, "Nein. Im Ernst. Wer bin ich?" },
};

ccEvMsgData pcMsg21_27[2] = {
    { 1, 0, "Mädchennamen, kein Problem. Meg,\0Yuki, Shoko, Kana, Sayaka... \0Keinen einzigen hab ich vergessen!" },
    { 0, 0, "Hey, du bist der andere Charakter\0von Kaori, oder? Du klingst so.\0Was? Nein? Hmmmm...." },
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
    { 0x100, 0, "Hey, soll ich dir was sagen?" },
};

ccEvMsgData pcMsg22_10[1] = {
    { 0, 0, "Gefällt dir der Hirami-Insider?\0Wenn wir uns wiedersehen, hab ich\0mehr für dich. Wie klingt das?" },
};

ccEvMsgData pcMsg22_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg22_01[1] = {
    { 0, 0, "Du kannst nur eine begrenzte Zahl\0an Gegenständen tragen, aber du\0kannst sie im Elfenhafen lagern." },
};

ccEvMsgData pcMsg22_11[1] = {
    { 0, 0, "Wenn du Geld sparen willst, musst\0du Gegenstände verkaufen." },
};

ccEvMsgData pcMsg22_21[1] = {
    { 0, 0, "Hirami sagt, du musst dich vor\0Spinnern im Feld in Acht nehmen...\0Pass auf deine Umgebung auf." },
};

ccEvMsgData pcMsg22_02[2] = {
    { 0x1, 0, "Mit deiner Ausrüstung ändern\0sich auch deine Skills." },
    { 0, 0, "Wenn du neue Ausrüstung kaufst,\0musst du auf die Skills achten,\0nicht auf die Parameter." },
};

ccEvMsgData pcMsg22_12[1] = {
    { 0, 0, "Es gibt einem Gegenstand, der\0\"Hyakkidouran\" heißt. Welche\0Sprache ist das? Echt cool!" },
};

ccEvMsgData pcMsg22_22[2] = {
    { 0x1, 0, "Hirami findet, dass Flügel total\0durchgeknallt ist. Sein Rat?\0GROSSEN Abstand nehmen!" },
    { 0, 0, "Mit Cima habe ich auch gesprochen.\0Das war in Trance.\0Zwei Bekloppte!\0" },
};

ccEvMsgData pcMsg22_03[1] = {
    { 0, 0, "Ich hab gehört, es ist gibt Magie\0zum Rufen eines Riesen-Goblin.\0" },
};

ccEvMsgData pcMsg22_13[2] = {
    { 0x1, 0, "Die jap. Version von \"The World\"\0ist immer noch Version 2.75." },
    { 0, 0, "Die Patches für mehrere Länder\0werden wohl etwas dauern." },
};

ccEvMsgData pcMsg22_23[2] = {
    { 0x1, 0, "Hirami hat herausgefunden,\0dass Giftwellen aus Henako\0extrahiert worden sind!" },
    { 0, 0, "Sieh mal nach!\0\0" },
};

ccEvMsgData pcMsg22_04[1] = {
    { 0, 0, "Es gibt Gegenstände, die\0\"Bücher\" heißen und deinen\0Status dauerhaft anheben." },
};

ccEvMsgData pcMsg22_28[2] = {
    { 0x1, 0, "Es gibt da irgendwo eine seltene\0Waffe, die \"Geminiseele\" heißt." },
    { 0, 0, "Eine Twin Blade-Waffe, denke\0ich, wegen  des \"Gemini.\"\0\0" },
};

ccEvMsgData pcMsg22_29[2] = {
    { 0x1, 0, "Ich will nicht gegen TASK als\0Informant verlieren!" },
    { 0, 0, "Seine Informationen sind Cheats!\0Ich will die Wahrheit sagen!" },
};

ccEvMsgData pcMsg22_30[1] = {
    { 0, 0, "Es gibt alte Grunties mit lausigen\0Gegenständen, und welche,\0die seltene Gegenstände haben." },
};

ccEvMsgData pcMsg22_31[2] = {
    { 0x1, 0, "Ich hab gehört, dass es den\0\"Goldgrunty\", wirklich gibt!" },
    { 0, 0, "Ich wollte es geheim halten,\0aber als Informant muss ich´s\0den Leuten ja sagen.\0" },
};

ccEvMsgData pcMsg22_32[1] = {
    { 0, 0, "Bell ist verrückt. Ich glaube,\0sie ist Schauspielerin oder sonst\0irgendeine Berühmtheit." },
};

// Unused
ccEvMsgData pcMsg22_05[1];
ccEvMsgData pcMsg22_15[1];
ccEvMsgData pcMsg22_25[1];

ccEvMsgData pcMsg22_06[1] = {
    { 0, 0, "Ich hab von einem Gegenstand\0namens Ladykillers gehört." },
};

ccEvMsgData pcMsg22_16[1] = {
    { 0, 0, "Ich hab gehört, wenn man ein\0ganzes Set sammelt, dann kann man\0etwas beschwören! Es ist so süß!\0" },
};

ccEvMsgData pcMsg22_26[2] = {
    { 1, 0, "Meiner Meinung nach ist M-78\0ein scheußlicher Lügner." },
    { 0, 0, "Ich war fast der Meinung, dass er\0von einem anderen Planeten kommt." },
};

ccEvMsgData pcMsg22_07[1] = {
    { 0, 0, "Die Erfinder des Spiels sind dir\0sehr dankbar, dass du bis hierhin\0durchgespielt hast." },
};

ccEvMsgData pcMsg22_17[1] = {
    { 0, 0, "Sie erfinden neue Jobklassen,\0in die man wechseln kann!" },
};

ccEvMsgData pcMsg22_27[2] = {
    { 1, 0, "Es soll eine Waffe geben, die\0einen \"Verwundeten Krieger\" ruft.\0" },
    { 0, 0, "Das ist wohl eine große Explosion.\0Ganz schön unheimlich, was?\0\0" },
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
    { 0x100, 0, "Oh ja! Los! Na komm!" },
};

ccEvMsgData pcMsg23_10[1] = {
    { 0, 0, "Henako ist müde...Henako hat keine\0Energie mehr. Zeit zu schlafen.\0Henako sagt Gute Nacht." },
};

ccEvMsgData pcMsg23_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg23_01[1] = {
    { 0, 0, "Du bist ein Gentleman. Hast du\0deine Hormone an? Du machst mich\0ganz heiß!" },
};

ccEvMsgData pcMsg23_11[1] = {
    { 0, 0, "Ich bin Henako, Göttin der Liebe!" },
};

ccEvMsgData pcMsg23_21[1] = {
    { 0, 0, "Lalalalalala Lalalalalala\0Lalalalalala" },
};

ccEvMsgData pcMsg23_02[1] = {
    { 0, 0, "Ich kriege diese...diese\0starke Aura von dir." },
};

ccEvMsgData pcMsg23_12[2] = {
    { 0x1, 0, "Lass mich Henakos Liebesstrahl\0auf die Leute senden, die diesen\0Pfad hinaufgehen." },
    { 0, 0, "Und? Spürst du jetzt die Liebe?\0" },
};

ccEvMsgData pcMsg23_22[1] = {
    { 0, 0, "Du da! Identifiziere dich\0in höchstens 16 Buchstaben!" },
};

ccEvMsgData pcMsg23_03[1] = {
    { 0, 0, "Also, ich achte ja auf diese\0seltsamen Vibes. Aber du,\0du hast was anderes." },
};

ccEvMsgData pcMsg23_13[2] = {
    { 0x1, 0, "Berühr mich und du verglühst.\0Ich bin so heiß! Ich bin die\0Henako-Bombe 2002!" },
    { 0, 0, "Heeey!! Alles klar bei dir?\0Wer tut denn so was?\0\0" },
};

ccEvMsgData pcMsg23_23[2] = {
    { 0x1, 0, "Ich bin so glücklich! Bitte, du\0musst zu Henakos Papa gehen.\0\"Du bist also ihr Freund.\"" },
    { 0, 0, "Papa, hast du was dagegen, wenn\0wir heiraten? \"Nein, ist okay.\"\0Coool!!! Danke, Papa!" },
};

ccEvMsgData pcMsg23_04[1] = {
    { 0, 0, "Hey, weißt du, was \x83\xA9 bedeutet?\0Ich glaube, das hat irgendwas mit\0dem Kosmos zu tun!!" },
};

ccEvMsgData pcMsg23_28[2] = {
    { 0x1, 0, "Bist du der Patient? Die Symptome\0gefallen mir nicht, wir müssen\0dich zur Chirurgie bringen!" },
    { 0, 0, "Brust aufschneiden! Dein Herz ist\0so schön! Henamin C injizieren!\0Magst du Henako, wird alles gut!" },
};

ccEvMsgData pcMsg23_29[2] = {
    { 0x1, 0, "Un, deux, trois? Meine Beine\0werden weich! Halt mich fest!" },
    { 0, 0, "Du hast was in meine Schuhe getan!\0Jetzt kann ich tanzen! Yeah!\0" },
};

ccEvMsgData pcMsg23_30[1] = {
    { 0, 0, "Am letzten Servercrash waren\0meine aufgestauten Vibes Schuld!\0Ist dir das klar?\0" },
};

ccEvMsgData pcMsg23_31[2] = {
    { 0x1, 0, "Hier! Henako hat was für dich!\0Liebesessenz zum Würzen!" },
    { 0, 0, "Die Zutaten sind spitze!\0Du kannst es so essen!\0" },
};

ccEvMsgData pcMsg23_32[2] = {
    { 0x1, 0, "Tut tut! Der Henako-Zug fährt ab!\0Endstation: dein Herz!" },
    { 0, 0, "Wenn du ihn verpasst, werden Leute\0sterben! Natürlich ist es ein Zug,\0also wirst auch du sterben." },
};

// Unused
ccEvMsgData pcMsg23_05[1];
ccEvMsgData pcMsg23_15[1];
ccEvMsgData pcMsg23_25[1];

ccEvMsgData pcMsg23_06[1] = {
    { 0, 0, "Hacker und Rocker. Gut in Fahrt\0und machen eine schöne Tour!" },
};

ccEvMsgData pcMsg23_16[2] = {
    { 1, 0, "Henako-Festival! Hey, du! Komm her\0und tanz!" },
    { 0, 0, "Henako-Song! Hena~ Hena~ (piep!)\0Hena~ Song und Hena!" },
};

ccEvMsgData pcMsg23_26[2] = {
    { 1, 0, "Hallo zum Henako 1 Grand Prix!\0Was für eine üble Henapin-Kurve!\0Ein Fluch von Hena?!" },
    { 0, 0, "Oh nein! Wach auf! Henako küsst\0dich wach!" },
};

ccEvMsgData pcMsg23_07[2] = {
    { 0x1, 0, "Die Vibes scheinen weg zu sein\0und ich bin ganz normal.%9%A" },
    { 0, 0, "Aber ohne Vibes ist die Aura des\0Kosmos geschwächt und ich kriege\0Lust, dich zu küssen! Ja! Küssen!!" },
};

ccEvMsgData pcMsg23_17[2] = {
    { 0x1, 0, "Hey du! Komm her, Henako liest\0für dich die Zukunft!" },
    { 0, 0, "ch kann sie sehen! Ich habe dich\0und Henako gesehen, als Verliebte!" },
};

ccEvMsgData pcMsg23_27[2] = {
    { 0x1, 0, "Henamon! Henapi (Level 5 bil.)\0Angriffe: Hena Vibe, Hena Halten." },
    { 0, 0, "Ich greife an mit Hena Vibe und\0kriege dich mit Hena Halten!" },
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
    { 0x100, 0, "..........\0...50RRY...\0Ich h48 9r4d n4ch93d4ch7..." },
};

ccEvMsgData pcMsg24_10[1] = {
    { 0, 0, "W3iß7 du w45? Könn7357 du m1ch\0" "4113in 14553n? Ich k4nn mich nich7\0m17 all d3n 13u73 k0nz3n7ri3r3n." },
};

ccEvMsgData pcMsg24_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg24_01[1] = {
    { 0, 0, "Wie lange spielst du dieses Spiel\0denn schon?" },
};

ccEvMsgData pcMsg24_11[1] = {
    { 0, 0, "Was? Was willst du?" },
};

ccEvMsgData pcMsg24_21[2] = {
    { 0x1, 0, "Oh... Warte mal.... Ähmm...öh...\0Mann, ich hab vergessen, was\0ich sagen wollte!\0" },
    { 0, 0, "Halt, sag jetzt nichts! Mir fällt\0gleich ein, was ich sagen wollte.\0Sekunde mal!" },
};

ccEvMsgData pcMsg24_02[1] = {
    { 0, 0, "Ich hab mal ein böses Gerücht\0gehört über dieses Spiel... \0hoffentlich nur ein Gerücht...\0" },
};

ccEvMsgData pcMsg24_12[1] = {
    { 0, 0, "Du willst Gegenstände bekommen?\0Das ist leicht! Streng dich an!\0" },
};

ccEvMsgData pcMsg24_22[2] = {
    { 0x1, 0, "Oh... Warte mal.... Ähmm...öh...\0Vergessen, was ich sagen wollte." },
    { 0, 0, "Ach, ich erinnere mich wieder!\0Der Gegenstand, öh...\0\0" },
};

ccEvMsgData pcMsg24_03[1] = {
    { 0, 0, "Dieses Geräusch...das ist doch..." },
};

ccEvMsgData pcMsg24_13[1] = {
    { 0, 0, "Okay, jetzt hab ich´s. Mensch,\0dieses Spiel ist echt unstabil.\0\0" },
};

ccEvMsgData pcMsg24_23[2] = {
    { 0x1, 0, "Oh, okay! Hab´s gerafft..." },
    { 0, 0, "Aber...nein, das kann nicht sein.\0\0" },
};

ccEvMsgData pcMsg24_04[1] = {
    { 0, 0, "Der Server ist wieder down...\0Hoffentlich nur bei mir..." },
};

ccEvMsgData pcMsg24_14[2] = {
    { 1, 0, "Der \x83\xA9-Server öffnet, ohne dass es\0echte Antworten gibt." },
    { 0, 0, "Ich hab das Gefühl, dass sie etwas\0vor den Usern verbergen, seit\0der Server abgestürzt ist." },
};

ccEvMsgData pcMsg24_24[2] = {
    { 1, 0, "Ich habe auf meiner Website etwas\0über die Probleme veröffentlicht.\0Hier, sieh´s dir an!\0" },
    { 0, 0, "Die Adresse ist www.big_a ...\0Oh, tut mir Leid, bin gerade etwas\0ins Stolpern geraten." },
};

ccEvMsgData pcMsg24_05[1] = {
    { 0, 0, "Das Netz ist voller Gerüchte...\0Aber es ärgert mich immer noch..." },
};

ccEvMsgData pcMsg24_15[2] = {
    { 1, 0, "Hmmm...ich frage mich..." },
    { 0, 0, "Ich habe das Gefühl, dass sie neue\0Server öffnen, um die Probleme\0zu verbergen.\0" },
};

ccEvMsgData pcMsg24_25[2] = {
    { 1, 0, "Die Website, von der ich dir\0erzählt habe, ist weg." },
    { 0, 0, "Es war auf einer Website, aber\0die ist eingegangen. Die Dinge\0laufen einfach nicht." },
};

ccEvMsgData pcMsg24_06[1] = {
    { 0, 0, "CC´5 4nkündi9un9. D45 m4ch7 51nn.\0...483r...k1in97 415 Lö5un9 zu\0" "3inf4ch." },
};

ccEvMsgData pcMsg24_16[2] = {
    { 1, 0, "CC cORp., H4ck3r, Vir3n und\0\"7h3 W0R1d.\" Ir93ndw45\0" "57imm7 mi7 d3m 5pi31 nich7!" },
    { 0, 0, "483r ich w3iß nich7, w45!11!" },
};

ccEvMsgData pcMsg24_26[2] = {
    { 1, 0, "W45 w4r d45? V3rd4mm7, ich h48´5\0v3r93553n! 105, 549, w45 w4r d45?" },
    { 0, 0, "Oh j4! M0r93n k0mm3n di3 n3u3n\0F0705 v0n Yuk4 h3r4u5!!!1" },
};

ccEvMsgData pcMsg24_07[1] = {
    { 0, 0, "Ich 914ub3, ich w3rd3 3in3n\0" "74754ch3nr0m4n 5chr3ib3n üb3r d45,\0w45 in \"7h3 W0R1d\" p455i3r7 i47.\0" },
};

ccEvMsgData pcMsg24_17[2] = {
    { 1, 0, "Ich h48 d4 m3in3 5ch1ü553 93z093n,\0w45 di3 8u95 und K0m45 4n93h7." },
    { 0, 0, "Ich v3r573h3 d45 94nz3\0ü83rh4up7 nich7!!!!!111\0\0" },
};

ccEvMsgData pcMsg24_27[2] = {
    { 1, 0, "W45 w4r d45? V3rd4mm7, ich h48´5\0v3r93553n! 105, 549, w45 w4r d45?" },
    { 0, 0, "Hmm, oh, j4! H3u73 h47 m3in3 Fr4u\0938ur75749! Di3 8rin97 mich um,\0w3nn 1ch d45 v3r93553!!11!!!1\0" },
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
    { 0x100, 0, "Oh, hallo." },
};

ccEvMsgData pcMsg25_10[2] = {
    { 0x1, 0, "Hey hey, sieh mich nicht so an\0mit deinen Hundewelpenaugen!" },
    { 0, 0, "Sieht ganz so aus, als wären\0Genies ein bisschen bekloppt...\0Haha." },
};

ccEvMsgData pcMsg25_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg25_01[1] = {
    { 0, 0, "Ich habe lange gespielt,\0aber es ist genau wie andere RPGs.\0Gibt es ein richtiges RPG?" },
};

ccEvMsgData pcMsg25_11[2] = {
    { 0x1, 0, "Immer Sicherheit und Stabilität.\0RPGs, die Gesellschaft, \0alles bleibt immer gleich." },
    { 0, 0, "So wollen´s die Leute doch.\0\0" },
};

ccEvMsgData pcMsg25_21[1] = {
    { 0, 0, "Ach, wie friedlich. Also leben wir\0genauso? Oder leben wir nach\0unseren eigenen Regeln?" },
};

ccEvMsgData pcMsg25_02[1] = {
    { 0, 0, "Wenn hier nichts mehr passiert,\0dann logg ich mich erstmal\0nicht mehr ein. Das ist zu doof." },
};

ccEvMsgData pcMsg25_12[1] = {
    { 0, 0, "Es muss ja keine Revolution sein,\0aber wenn du Angst vor Veränderung\0hast, wie sollen wir uns dann" },
};

ccEvMsgData pcMsg25_22[1] = {
    { 0, 0, "entwickeln? Woran glaubst du?\0Ich sage: Folge deinem Instinkt!\0\0" },
};

ccEvMsgData pcMsg25_03[1] = {
    { 0, 0, "Ich wusste nichts von versteckten\0Ereignissen! Vielleicht ist es\0doch tiefgründiger, als gedacht." },
};

ccEvMsgData pcMsg25_13[1] = {
    { 0, 0, "Es passiert was, ich spür´s.\0Blutig wird es sein. Vertrau mir!\0Kein Krieg, kein Sieg!" },
};

ccEvMsgData pcMsg25_23[1] = {
    { 0, 0, "Ich weiß nicht, ob es einmalig ist\0oder der Anfang von etwas Großem.\0Wer weiß das schon?" },
};

ccEvMsgData pcMsg25_04[1] = {
    { 0, 0, "Oh, sie haben Effekte hinzugefügt\0wenn der Server crasht. Muss\0meine Meinung wohl überdenken." },
};

ccEvMsgData pcMsg25_14[2] = {
    { 1, 0, "Ich schätze, der neue Server wurde\0geöffnet, weil wir gesiegt haben.\0Liege ich da falsch?" },
    { 0, 0, "Aber wenn das der Fall ist,\0warum ist der Server dann erst\0zusammengebrochen?" },
};

ccEvMsgData pcMsg25_24[2] = {
    { 1, 0, "Diese Friedensfanatiker schreien\0sich die Hälse aus dem Kopf\0wegen der letzten Ereignisse." },
    { 0, 0, "Aber so muss ein Online-Spiel\0sein! Der ALTIMIT-Mythos ist jetzt\0zerstört!\0" },
};

ccEvMsgData pcMsg25_05[1] = {
    { 0, 0, "Das wird richtig gut! So muss ein\0RPG sein!" },
};

ccEvMsgData pcMsg25_15[2] = {
    { 1, 0, "Die ständigen Servercrashs\0sind wohl ein ominöses Zeichen für\0\"The World\"." },
    { 0, 0, "Die gesättigte Welt löscht alles\0und fängt von vorne an! Ha\0ha ha! Interessant!\0" },
};

ccEvMsgData pcMsg25_25[2] = {
    { 1, 0, "Das Vorspiel der Zerstörung\0hat begonnen! Jetzt kommt\0die Serenade der Zerstörung!" },
    { 0, 0, "Zerstören! Alles zerstören!\0Zerstörung ist der Anfang der\0Schöpfung!" },
};

ccEvMsgData pcMsg25_06[1] = {
    { 0, 0, "Genau auf dieses Chaos habe ich\0gewartet. Jetzt bin ich dran,\0ich ergreife die Initiative!" },
};

ccEvMsgData pcMsg25_16[1] = {
    { 0, 0, "Ha ha ha ha! Dieses Chaos ist das\0Vorspiel zur Revolution! Hoch die\0Waffen! Hört auf mich!" },
};

ccEvMsgData pcMsg25_26[2] = {
    { 1, 0, "Der Mensch ist sündig! Die Götter\0machen alles dem Erdboden gleich\0und erschaffen ein neues Utopia!" },
    { 0, 0, "Nicht schlecht!\0" },
};

ccEvMsgData pcMsg25_07[1] = {
    { 0, 0, "Zerschellte Träume...verlorene\0Hoffnungen...Nein...ich werde\0das Chaos wiedererschaffen!" },
};

ccEvMsgData pcMsg25_17[2] = {
    { 1, 0, "Man nennt mich Rebell, und die\0im lauwarmen Wasser des Friedens\0plantschen, fürchten mich." },
    { 0, 0, "Egal! Nein. Was ich auch sage, es\0klingt wie das Winseln eines\0Verlierers. Ich geh jetzt lieber." },
};

ccEvMsgData pcMsg25_27[1] = {
    { 0, 0, "Die Welt ist ein flüchtiger Traum\0Aber die Zeit vergeht, und die\0Geschichte wird sich wiederholen!" },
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
    { 0x100, 0, "Du musst weit gehen, bevor du\0mit mir reden kannst." },
};

ccEvMsgData pcMsg26_10[2] = {
    { 0x1, 0, "Bist du noch hier?! Hast du´n\0Problem?! Raffst du´s nicht?!" },
    { 0, 0, "Wenn du´s raffst, verschwinde!\0\0" },
};

ccEvMsgData pcMsg26_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg26_01[1] = {
    { 0, 0, "Nichts als Verlierer. Merken\0die Leute denn nicht, dass dieses\0Spiel zu schwer für sie ist?" },
};

ccEvMsgData pcMsg26_11[1] = {
    { 0, 0, "Alle kümmern sich nur um Balmung\0oder Orca. \"The World\" dreht\0sich doch nicht um SIE!" },
};

ccEvMsgData pcMsg26_21[1] = {
    { 0, 0, "Was denkst du, mit wem du redest!\0Ich bin sicher, dass du mich\0verstanden hast... Stimmt´s?!" },
};

ccEvMsgData pcMsg26_02[1] = {
    { 0, 0, "Ob ich hier wohl der Stärkste bin?\0Hab diesen nervigen Orca\0lange nicht gesehen..." },
};

ccEvMsgData pcMsg26_12[1] = {
    { 0, 0, "Hahaha! Wir sind doch alle\0ziemlich gleich." },
};

ccEvMsgData pcMsg26_22[2] = {
    { 0x1, 0, "Ich hab schon gespielt, als\0Balmung noch ein Winzling war..." },
    { 0, 0, "Erwischt! Charaktere können nicht\0\"erwachsen werden\" im Spiel.\0Das solltest du inzwischen wissen.\0" },
};

ccEvMsgData pcMsg26_03[1] = {
    { 0, 0, "Das wird ja richtig interessant.\0Die üblichen User haben schon\0angefangen, mich zu langweilen." },
};

ccEvMsgData pcMsg26_13[1] = {
    { 0, 0, "Also, worum geht´s?" },
};

ccEvMsgData pcMsg26_23[1] = {
    { 0, 0, "Flügel ist nicht gut, aber süß.\0Der weckt den Mutterinstinkt.\0Ich will" },
};

ccEvMsgData pcMsg26_04[1] = {
    { 0, 0, "Anscheinend spinnt der \x83\xA9-Server.\0Das zeigt halt, wie stark ich bin." },
};

ccEvMsgData pcMsg26_14[2] = {
    { 1, 0, "Ich habe Flügel benutzt, um mir\0Gegenstände zu kaufen. Nicht übel." },
    { 0, 0, "Ich sag einfach was Nettes und\0er ist glücklich. Wie ein Hund.\0\0" },
};

ccEvMsgData pcMsg26_24[2] = {
    { 1, 0, "Balmung macht einen auf cool, aber\0der Charakter, den er hat,\0hat er in einem Ereignis gekriegt." },
    { 0, 0, "Sein alter Körper war so lahm!\0Du würdest lachen." },
};

ccEvMsgData pcMsg26_05[1] = {
    { 0, 0, "Unglaublich, was ich letztens\0für ein Monster gesehen hab!\0Wo kommt das bloß her?!" },
};

ccEvMsgData pcMsg26_15[2] = {
    { 1, 0, "Flügel ist ein Idiot! Der braucht\0eine Viertelstunde, um mir einen\0Heiltrank zu bringen." },
    { 0, 0, "Ich wär beinahe gestorben!\0In letzter Minute ist er gekommen,\0da hab ich ihn als Köder benutzt.\0" },
};

ccEvMsgData pcMsg26_25[2] = {
    { 1, 0, "Ist echt irre, diese bekloppten\0Monster und der Servercrashs." },
    { 0, 0, "Aber je nachdem wie man´s sieht,\0eigentlich auch interessant!\0\0" },
};

ccEvMsgData pcMsg26_06[1] = {
    { 0, 0, "Tod und Zerstörung! Ich alleine\0werde überleben! Ich ganz allein!\0hahahahaha...\0" },
};

ccEvMsgData pcMsg26_16[2] = {
    { 1, 0, "Du, Hund! Verbeug dich vor mir!\0" },
    { 0, 0, "Chaos und Zerstörung überall!\0Eine Wahnsinns-Ekstase!" },
};

ccEvMsgData pcMsg26_26[1] = {
    { 0, 0, "Tut mir Leid, ich hab keine Zeit,\0um mit einem Hund zu reden!\0Geh mir aus den Augen!" },
};

ccEvMsgData pcMsg26_07[1] = {
    { 0, 0, "Das macht keinen Spass mehr...\0Es ist ja wieder genau wie früher.\0\0" },
};

ccEvMsgData pcMsg26_17[1] = {
    { 0, 0, "Langweilig! Wir sind wieder im\0normalen Alltag. Vielleicht mach\0ich mir ein Späßchen mit Flügel." },
};

ccEvMsgData pcMsg26_27[2] = {
    { 1, 0, "Was? Willst du was von mir?\0Mir ist langweilig, also erzähl,\0ich hör dir zu." },
    { 0, 0, "Wenn´s langweilig ist, kostet´s\0dich 50K! Wenn´s gut ist, 3K!" },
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
    { 0x100, 0, "Mir geht´s gut, danke." },
};

ccEvMsgData pcMsg27_10[1] = {
    { 0, 0, "Was? Ja, kann ich dir helfen?\0\0\0" },
};

ccEvMsgData pcMsg27_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg27_01[1] = {
    { 0, 0, "Ich hab gerade erst angefangen,\0aber es gefällt mir gut, danke.\0" },
};

ccEvMsgData pcMsg27_11[1] = {
    { 0, 0, "Richtig. Da sind so´n paar\0unheimliche Gegner.\0\0" },
};

ccEvMsgData pcMsg27_21[1] = {
    { 0, 0, "Ich werde oft für einen\0Kosakenpolizisten gehalten." },
};

ccEvMsgData pcMsg27_02[1] = {
    { 0, 0, "Schätze, ich krieg langsam\0ein Gefühl für das Spiel." },
};

ccEvMsgData pcMsg27_12[1] = {
    { 0, 0, "Richtig. Ich krieg einfach\0keine guten Waffen.\0\0" },
};

ccEvMsgData pcMsg27_22[1] = {
    { 0, 0, "Richtig, null Orientierungssinn,\0aber dadurch wird die Sache\0natürlich auch spannend." },
};

ccEvMsgData pcMsg27_03[1] = {
    { 0, 0, "Der Server ist abgestürzt, aber\0ich hatte keine Probleme, danke." },
};

ccEvMsgData pcMsg27_13[2] = {
    { 0x1, 0, "Der Servercrash war ok,\0aber ein Blitz ist eingeschlagen\0und es gab einen Stromausfall." },
    { 0, 0, "Ja genau. Ich habe sechs Stunden\0Spieldaten verloren..." },
};

ccEvMsgData pcMsg27_23[1] = {
    { 0, 0, "Werd mich bald ausloggen.\0Muss früh raus." },
};

ccEvMsgData pcMsg27_04[1] = {
    { 0, 0, "Seit \x83\xA9 geöffnet hat, gibt´s mehr\0Abenteuer, danke." },
};

ccEvMsgData pcMsg27_14[1] = {
    { 0, 0, "CC Corp. ist eine Firma, die sich\0zuerst um den User kümmert,\0ich finde CC Corp. großartig!" },
};

ccEvMsgData pcMsg27_24[1] = {
    { 0, 0, "Ich sollte aufhören, manche Wörter\0zu sagen, ich höre mich doof an." },
};

ccEvMsgData pcMsg27_05[1] = {
    { 0, 0, "Es gibt eine Menge Serverprobleme,\0aber ich denke, die werden bald\0behoben sein, danke." },
};

ccEvMsgData pcMsg27_15[1] = {
    { 0, 0, "Geil fand ich das Spiel von CC\0Corp., wo man Katzen fangen muss." },
};

ccEvMsgData pcMsg27_25[2] = {
    { 1, 0, "Gewohnheiten aufgeben ist schwer." },
    { 0, 0, "Da, schon wieder. Verdammt!" },
};

ccEvMsgData pcMsg27_06[1] = {
    { 0, 0, "Hacker...ich bin besorgt. Danke." },
};

ccEvMsgData pcMsg27_16[1] = {
    { 0, 0, "Wo kriegen Hacker ihr Wissen her?\0Sowas kriegt man ja wohl nicht\0in der Schule beigebracht." },
};

ccEvMsgData pcMsg27_26[1] = {
    { 0, 0, "Mein Nachname ist nicht Watanabe\0oder Okada oder Jokura." },
};

ccEvMsgData pcMsg27_07[1] = {
    { 0, 0, "Ich werde das Gefühl nicht los,\0dass sich was geändert hat, danke." },
};

ccEvMsgData pcMsg27_17[2] = {
    { 1, 0, "Morgens Laufen gehen ist ein\0guter Start in den Tag!\0" },
    { 0, 0, "Letztens bin ich dem Mädchen\0begegnet, hinter der ich her bin!\0\0" },
};

ccEvMsgData pcMsg27_27[1] = {
    { 0, 0, "Ich hab ne neue Grafikkarte!\0Die Grafiken sind spitze!" },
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
    { 0x100, 0, "A/S/L? ...Oh, hi, #0." },
};

ccEvMsgData pcMsg28_10[2] = {
    { 0x1, 0, "Wegen unserem Gespräch würde\0ich gerne etwas mehr herausfinden.\0" },
    { 0, 0, "Das ist alles, was ich auf dem\0Herzen habe. Wir reden dann\0später weiter." },
};

ccEvMsgData pcMsg28_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg28_01[1] = {
    { 0, 0, "Das ist mein erstes Online-Spiel,\0ich blick noch nicht ganz durch." },
};

ccEvMsgData pcMsg28_11[1] = {
    { 0, 0, "Mein Fach ist Bio, mit Computern\0bin ich echt ein Analphabet." },
};

ccEvMsgData pcMsg28_21[1] = {
    { 0, 0, "Was mich schon länger beschäftigt:\0Warum gibt es nur sechs Noten,\0von 1 bis 6?" },
};

ccEvMsgData pcMsg28_02[1] = {
    { 0, 0, "Ich hab erst kürzlich angefangen,\0Schlüsselwörter zu benutzen.\0\0" },
};

ccEvMsgData pcMsg28_12[2] = {
    { 0x1, 0, "Hmmm...ganz erstaunlich, die\0evolutionäre Struktur der\0Organismen in dieser Welt.\0" },
    { 0, 0, "Wie vermehren sich Monster?\0Das wäre ein spannender Aufsatz." },
};

ccEvMsgData pcMsg28_22[2] = {
    { 0x1, 0, "Ich habe noch nie mit einem\0Mädchen geredet, ich habe mein\0ganzes Leben lang nur studiert." },
    { 0, 0, "Das ist peinlich, aber ich hoffe,\0dass es vielleicht irgendwann in\0der Zukunft zu etwas führt." },
};

ccEvMsgData pcMsg28_03[1] = {
    { 0, 0, "Ich war echt geschockt, als der\0Server zusammengebrochen ist." },
};

ccEvMsgData pcMsg28_13[2] = {
    { 0x1, 0, "Wie bricht ein Server zusammen?\0Gibt es jemanden, der ihn steuert?\0Was passiert denn da?" },
    { 0, 0, "Was?! Das stimmt nicht?!\0Wie peinlich! Ich weiß\0echt gar nichts." },
};

ccEvMsgData pcMsg28_23[2] = {
    { 0x1, 0, "Hat mich umgehauen hat, dass\0das Mädchen, mit dem ich gestern\0gesprochen habe, ein Typ war!" },
    { 0, 0, "Abgefahren! Wo ist die Welt bloß\0hingekommen?! Aber genau deswegen\0betreiben wir ja Forschung." },
};

ccEvMsgData pcMsg28_28[1] = {
    { 0, 0, "Ich bin noch nicht mal in die \x83\xA9-\0Gebiete gekommen. Die Feinde\0dort sind ziemlich stark." },
};

ccEvMsgData pcMsg28_29[2] = {
    { 0x1, 0, "Inzwischen spielen sicher ziemlich\0viele Leute in \x83\xA9-Servern." },
    { 0, 0, "Das ist lustig. Ich hab mir gerade\0eine Massenwanderung vorgestellt,\0wie bei den Zehn Geboten." },
};

ccEvMsgData pcMsg28_30[1] = {
    { 0, 0, "Ich hab gehört, dass deine Noten\0schlechter werden sollen, wenn du\0was spielst, aber das ist gelogen!" },
};

ccEvMsgData pcMsg28_31[1] = {
    { 0, 0, "Ich bin noch nicht mal in die \x83\xA9-\0Gebiete gekommen. Die Feinde\0dort sollen recht stark zu sein.\0" },
};

ccEvMsgData pcMsg28_32[2] = {
    { 0x1, 0, "Ich bin letztens von einem neuen\0Monster getötet worden, noch bevor\0ich Beobachtungen machen konnte." },
    { 0, 0, "Sehr aggressiv. Aber wenn ich ihm\0mit Liebe begegne, wird es\0bestimmt zutraulicher." },
};

ccEvMsgData pcMsg28_33[2] = {
    { 0x1, 0, "Kleine Wesen zeigen nie ihre\0Schwäche, das würde für sie\0den Tod bedeuten." },
    { 0, 0, "Lärm und Servercrashs.\0\"The World\" ist sehr ehrlich.\0Hoffentlich ist es bald repariert." },
};

ccEvMsgData pcMsg28_06[1] = {
    { 0, 0, "Ein kleiner Virus hat so einen\0großen Effekt auf das Spiel?" },
};

ccEvMsgData pcMsg28_16[1] = {
    { 0, 0, "Ich habe Bio-LK, zu echten Viren\0könnte ich ne Menge sagen.\0aber der hier ist digital." },
};

ccEvMsgData pcMsg28_26[1] = {
    { 0, 0, "Henako glaubt, dass die Hacker,\0die die Viren verteilen, auch\0Fussballfans sind." },
};

ccEvMsgData pcMsg28_07[1] = {
    { 0, 0, "Ich frag mich... Was war da los..." },
};

ccEvMsgData pcMsg28_17[2] = {
    { 1, 0, "Hast du schon mal von Internet-\0Transvestiten gehört? Ich hab\0letztens so jemanden getroffen." },
    { 0, 0, "Ich frage mich, ob der Grund dafür\0Frustration im echten Leben ist.\0Das wäre eine interessante Studie." },
};

ccEvMsgData pcMsg28_27[2] = {
    { 1, 0, "Henako hat meine Zukunft gelesen,\0sie meinte, ich würde heiraten!" },
    { 0, 0, "Ich glaube nicht an so was\0Unwissenschaftliches, aber ich\0hoffe, dass es trotzdem stimmt." },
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
    { 0x100, 0, "Hi." },
};

ccEvMsgData pcMsg29_10[2] = {
    { 0x1, 0, "....................." },
    { 0, 0, "Sorry...! Der Server...i...s...t\0wie..der...ge...crasht...Re...den\0w...ir...spä...ter." },
};

ccEvMsgData pcMsg29_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg29_01[1] = {
    { 0, 0, "Es kommt mir so vor, als wär ich\0immer wieder am gleichen Ort.\0\0" },
};

ccEvMsgData pcMsg29_11[1] = {
    { 0, 0, "Ich habe Yuckey gesagt, dass ich\0Curry mag, und sie sagt \"Oh\".\0Was hat das zu bedeuten?" },
};

ccEvMsgData pcMsg29_21[1] = {
    { 0, 0, "Ich habe Yuckey gesagt, dass ich\0Brot mag, und sie sagt \"Oh\".\0Was hat das zu bedeuten?" },
};

ccEvMsgData pcMsg29_02[1] = {
    { 0, 0, "Weißt du etwas über die Zeitstatue\0auf dem Board? Das fängt an,\0mich zu interessieren." },
};

ccEvMsgData pcMsg29_12[1] = {
    { 0, 0, "Ich hab einen tollen Gegenstand!\0Ich bin sooo glücklich!" },
};

ccEvMsgData pcMsg29_22[1] = {
    { 0, 0, "Ich hab Balmung gesehen. Solche\0Flügel hätte ich auch gern..." },
};

ccEvMsgData pcMsg29_03[1] = {
    { 0, 0, "Ein Serverproblem also...\0Ich dachte, es wär mein Computer." },
};

ccEvMsgData pcMsg29_13[1] = {
    { 0, 0, "Das Serverproblem ist ernst, aber\0mein Rechner zu Hause spinnt auch.\0Ich hoffe, er stürzt nicht ab!" },
};

ccEvMsgData pcMsg29_23[2] = {
    { 0x1, 0, "Ich habe gehört, dass Balmung\0mit seinen Flügeln wirklich\0fliegen kann. Stimmt das? Wenn ja," },
    { 0, 0, "dann bin ich echt neidisch...\0\0\0" },
};

ccEvMsgData pcMsg29_04[1] = {
    { 0, 0, "Jetzt wo sie den \x83\xA9-Server wieder\0geöffnet haben, kriegen wir\0vielleicht mehr Spieler." },
};

ccEvMsgData pcMsg29_14[2] = {
    { 1, 0, "In der Stadt des \x83\xA9-Server ist es\0immer Nacht. Ich hasse es,\0wenn´s dunkel ist.\0" },
    { 0, 0, "Ich kehre immer sofort um, wenn\0ich nachts in einem Feld bin." },
};

ccEvMsgData pcMsg29_24[1] = {
    { 0, 0, "Ich hatte einen Unfall und meine\0Versicherung ist abgelaufen.\0Was soll ich denn jetzt tun?" },
};

ccEvMsgData pcMsg29_05[1] = {
    { 0, 0, "Mein seltener Gegenstand ist\0futsch gegangen, als der Server\0gecrasht ist :-(" },
};

ccEvMsgData pcMsg29_15[1] = {
    { 0, 0, "Ein schlechtes Zeichen, wenn\0die Server ständig zusammen-\0brechen, oder?" },
};

ccEvMsgData pcMsg29_25[1] = {
    { 0, 0, "Das mit dem Unfall letztens\0hab ich regeln können. Bin\0total erleichtert." },
};

ccEvMsgData pcMsg29_06[1] = {
    { 0, 0, "Es ist vielleicht keine so gute\0Idee, jetzt zu spielen." },
};

ccEvMsgData pcMsg29_16[1] = {
    { 0, 0, "Diese Welt ist ziemlich kaputt,\0aber mein Rechner auch. Die Fest-\0platte macht komische Geräusche." },
};

ccEvMsgData pcMsg29_26[1] = {
    { 0, 0, "Ich habe Gegenstände entsorgt und\0versehentlich 84 Heiltranks mit\0weggetan." },
};

ccEvMsgData pcMsg29_07[1] = {
    { 0, 0, "Gut. Ich werd einfach alles, was\0ich bisher gelagert hab, wegwerfen\0und mir ein bisschen Spaß machen." },
};

ccEvMsgData pcMsg29_17[2] = {
    { 1, 0, "Meine Festplatte macht Geräusche,\0die klingen wie ein Lied." },
    { 0, 0, "Glaubst du, da ist irgendwas drin?\0Ich hab Angst, das aufzumachen." },
};

ccEvMsgData pcMsg29_27[2] = {
    { 1, 0, "Ich habe aus Versehen den\0Gegenstand eines Freundes in\0die Quelle geworfen." },
    { 0, 0, "Jetzt ist er ein lahmer Gegen-\0stand geworden. Ich weiß nicht, \0was ich ihm sagen soll.\0" },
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
    { 0x100, 0, "Wie geht´s?\0" },
};

ccEvMsgData pcMsg30_10[1] = {
    { 0, 0, "Also...vielleicht interessierst\0du dich ja für das Buch über\0Katzenohren, das ich geschrieben habe." },
};

ccEvMsgData pcMsg30_20[1] = {
    { 0x100, 0, "habe. Wird dir gefallen!" },
};

ccEvMsgData pcMsg30_01[1] = {
    { 0, 0, "Es soll ein Schlüsselwort geben,\0mit dem man die Schwierigkeit des\0Gebiets bestimmen kann." },
};

ccEvMsgData pcMsg30_11[1] = {
    { 0, 0, "Ich bin ein echter Katzen-\0Experte. Hoffentlich gibt´s davon\0ein paar in \"The World\"." },
};

ccEvMsgData pcMsg30_21[1] = {
    { 0, 0, "Eine Gruppenzeitschrift! Cool!\0Das ist eine gute Möglichkeit,\0ne Menge Leute zu treffen." },
};

ccEvMsgData pcMsg30_02[1] = {
    { 0, 0, "Es soll 'nen Brunnen geben, in dem\0man Gegenstände aufwerten kann.\0Ich hab´s gewusst." },
};

ccEvMsgData pcMsg30_12[1] = {
    { 0, 0, "Gibt es Katzenspieler?! Ich will\0auch... Weißt du, wie das geht?" },
};

ccEvMsgData pcMsg30_22[2] = {
    { 0x1, 0, "Ich arbeite für dieselbe\0Zeitschrift, aber worüber \0er schreibt, das ist echt gewagt.\0" },
    { 0, 0, "Na, eigentlich bin ich ja nicht\0derjenige, der hier reden sollte\0...Hahaha." },
};

ccEvMsgData pcMsg30_03[1] = {
    { 0, 0, "Es heißt, die guten Gegenstände\0sind bei der Statue...\0Ich hab´s geahnt." },
};

ccEvMsgData pcMsg30_13[1] = {
    { 0, 0, "Ich bin eine Katze! Ne Katze!\0Stimmt´s, Beni?" },
};

ccEvMsgData pcMsg30_23[2] = {
    { 0x1, 0, "Bald ist Abgabeschluss für die\0Zeitschrift. Er muss sich echt\0beeilen mit seinem Text." },
    { 0, 0, "Ja, ich muss meinen Text auch noch\0fertig kriegen, also halt ich mal\0lieber die Klappe arbeite.\0" },
};

ccEvMsgData pcMsg30_04[1] = {
    { 0, 0, "In den ungeöffneten Servern\0soll es bessere Gegenstände geben.\0Hab´s mir fast gedacht." },
};

ccEvMsgData pcMsg30_14[1] = {
    { 0, 0, "Teria und Alicia sind echt süß!\0Die sind beide genau mein Ding!\0" },
};

ccEvMsgData pcMsg30_24[2] = {
    { 1, 0, "Ich schreibe gerade ein Fanfic,\0aber mir fällt einfach keine gute\0Handlung ein.\0" },
    { 0, 0, "Bald ist Abgabe. Hast du\0vielleicht ne Idee, was\0interessant sein könnte?" },
};

ccEvMsgData pcMsg30_05[1] = {
    { 0, 0, "Es soll Gegenstände geben, die\0kriegt man nur durchs Tauschen...\0Hab´s mir fast gedacht." },
};

ccEvMsgData pcMsg30_15[1] = {
    { 0, 0, "Oboro verhält sich in letzter Zeit\0etwas wunderlich. Ob´s da jemanden\0gibt, der ihn interessiert?" },
};

ccEvMsgData pcMsg30_25[2] = {
    { 1, 0, "Verdammt, ich hab keine Zeit mehr.\0Aber Oboro hat auch noch\0nichts geschickt." },
    { 0, 0, "Ich werd warten, aber sowas\0happens when I try to put together\0ein Fanfic schreiben will.\0" },
};

ccEvMsgData pcMsg30_06[1] = {
    { 0, 0, "Es heißt, es gibt Skills, die man\0nur bei Ereignissen kriegt...\0Hab´s mir fast gedacht." },
};

ccEvMsgData pcMsg30_16[2] = {
    { 1, 0, "In letzter Zeit hängt ständig so´n\0Typ bei meiner Alicia ab." },
    { 0, 0, "Irgendwoher kenn ich den...\0\0" },
};

ccEvMsgData pcMsg30_26[2] = {
    { 1, 0, "Mist, ich hab kein Webspace mehr.\0Wo soll ich das bloß posten?\0\0" },
    { 0, 0, "Ah, genau, ich bring ihn einfach\0bei... (Nachricht gelöscht)" },
};

ccEvMsgData pcMsg30_07[1] = {
    { 0, 0, "...Weißt du...\"The World\" ist echt\0okay, aber das Spiel mit der\0Katzenjagd find ich auch gut...\0" },
};

ccEvMsgData pcMsg30_17[2] = {
    { 1, 0, "Der Typ bei  Alicia war Oboro.\0Da muss er sich aber Mühe geben,\0wenn er die anbaggern will!" },
    { 0, 0, "Hoffentlich gräbt keiner Teria an.\0Ich schauh besser mal nach.\0Hey, ich bin nicht auf der Pirsch!" },
};

ccEvMsgData pcMsg30_27[2] = {
    { 1, 0, "Oboro hat nichts geschickt, darum\0hab ich´s schon hochgeladen. Er\0läuft wohl lieber Alicia nach." },
    { 0, 0, "Tja, ich bin auch nicht fertig,\0Was soll's. Oh, warte mal, \0wessen Site ist das denn hier?" },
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
    { 0x100, 0, "Mein Ziel! 10 Gebiete in einem\0Tag erobern!" },
};

ccEvMsgData pcMsg31_10[2] = {
    { 0x1, 0, "Ich darf mal kurz verschwinden,\0ich schreibe nämlich gerade einen\0Liebesbrief an meine Alicia." },
    { 0, 0, "Bitte sag ihr nichts über meine\0wahren Gefühle für sie. Das wäre\0mir peinlich." },
};

ccEvMsgData pcMsg31_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg31_01[1] = {
    { 0, 0, "Ich war in einem Gebiet mit hohem\0Level und bin draufgegangen.\0Ich muss noch viel lernen." },
};

ccEvMsgData pcMsg31_11[1] = {
    { 0, 0, "Ooooh, ich liebe es, Webseiten\0von Katzen zu besuchen..." },
};

ccEvMsgData pcMsg31_21[2] = {
    { 0x1, 0, "Ich schreibe an einem Artikel,\0es ist eine ziemlich heiße Sache.\0Ich hoffe, es ist okay..." },
    { 0, 0, "Aber Mutsuki wird mich zerfetzen.\0Ich werde mit meinen Ninjaskills\0die Story ein bisschen dämpfen." },
};

ccEvMsgData pcMsg31_02[1] = {
    { 0, 0, "Ich habe von dem berühmten Spieler\0Orca gehört. Ich würde gerne\0mit ihm spielen." },
};

ccEvMsgData pcMsg31_12[2] = {
    { 0x1, 0, "Oh, manchmal, wenn ich Alicia\0und Starren begegne, habe ich\0Schmetterlinge im Bauch." },
    { 0, 0, "Das wird wohl Liebe sein." },
};

ccEvMsgData pcMsg31_22[1] = {
    { 0, 0, "Hmmm...meine Katzenohren-Comics...\0Ich wünschte, der berühmte Orca\0würde sie lesen...\0" },
};

ccEvMsgData pcMsg31_03[1] = {
    { 0, 0, "Ich habe meine Daten verloren,\0als der Server gecrasht ist." },
};

ccEvMsgData pcMsg31_13[2] = {
    { 0x1, 0, "Hmm, ich würde gerne meine\0Ninjaskills benutzen, um...\0" },
    { 0, 0, "Oh! Hör dir das nicht an!\0" },
};

ccEvMsgData pcMsg31_23[2] = {
    { 0x1, 0, "Ja! Der Servercrash ist an dem\0verspäteten Manuskript Schuld!\0" },
    { 0, 0, "Tja, dann wird Mutsuki wohl von\0einer Beschwerde absehen." },
};

ccEvMsgData pcMsg31_04[1] = {
    { 0, 0, "Der \x83\xA9-Server ist offen, ich werde\0einen Spielmarathon hinlegen.\0\0\0\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg31_14[1] = {
    { 0, 0, "Lady Alicia...\0\0" },
};

ccEvMsgData pcMsg31_24[2] = {
    { 1, 0, "Ich hab den Fanfic vergessen,\0um den Mutsuki mich gebeten hat!\0\0" },
    { 0, 0, "Naja. Ist ja nicht das erste Mal!\0Du musst positiv denken!" },
};

ccEvMsgData pcMsg31_05[1] = {
    { 0, 0, "In letzter Zeit scheint´s ziemlich\0viele Serverprobleme zu geben..." },
};

ccEvMsgData pcMsg31_15[2] = {
    { 1, 0, "Ich trau mich nicht, sie\0anzusprechen, deshalb beobachte\0ich sie aus einiger Entfernung!" },
    { 0, 0, "Mit meinen Ninjaskills merkt sie\0nichts, aber..." },
};

ccEvMsgData pcMsg31_25[2] = {
    { 1, 0, "Der Abgabetermin für Mutsukis\0Fanfic ist lange überschritten.\0Das ist gar nicht gut." },
    { 0, 0, "Ich müsste irgendwas schreiben...\0Aber was..." },
};

ccEvMsgData pcMsg31_06[1] = {
    { 0, 0, "Diese Hacker sind echt\0unangenehm..." },
};

ccEvMsgData pcMsg31_16[1] = {
    { 0, 0, "Es ist meine täglichen Routine,\0Alicia zu beobachten.\0Meine Ninjakräfte verbergen mich!" },
};

ccEvMsgData pcMsg31_26[2] = {
    { 1, 0, "Ich soll, ein Fanfic für Mutsuki\0schreiben, aber das ist zu intim!" },
    { 0, 0, "Es ist eine Romanze zwischen mir\0und Lady Alicia, aber ich glaube,\0es ist zu gewagt, um es andern" },
};

ccEvMsgData pcMsg31_07[1] = {
    { 0, 0, "Leuten zu zeigen. Ich werde\0mit frischem Geist spielen!!" },
};

ccEvMsgData pcMsg31_17[2] = {
    { 1, 0, "Mutsuki hat herausgefunden,\0dass ich Alicia beobachtet habe, \0und hat´s ihr gesagt!" },
    { 0, 0, "Aber Alicia hat nur gelacht und\0mir verziehen. Lady Alicia ist\0mein Stern am Himmel!" },
};

ccEvMsgData pcMsg31_27[1] = {
    { 0, 0, "Ich werde erst mal was essen\0gehen und mir später überlegen,\0was ich schreibe." },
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
    { 0x100, 0, "Guten Tag! Ich bin Bell, ein Twin\0Blade!" },
};

ccEvMsgData pcMsg32_10[1] = {
    { 0, 0, "Du weißt nicht, wer ich bin, oder?\0Was? Oh...äh...ach, nichts.\0Ich halt lieber den Mund." },
};

ccEvMsgData pcMsg32_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg32_01[1] = {
    { 0, 0, "Du hast gerade erst zu spielen\0angefangen?" },
};

ccEvMsgData pcMsg32_11[1] = {
    { 0, 0, "Siehst du viel fern? Was hältst du\0von diesen Reality-Shows?" },
};

ccEvMsgData pcMsg32_21[1] = {
    { 0, 0, "Ich hab so viel zu tun, ich hab\0keine Zeit, aufzuleveln.\0Das nervt!" },
};

ccEvMsgData pcMsg32_02[1] = {
    { 0, 0, "Hast du schon mal von Orca gehört?\0Er ist total berühmt!" },
};

ccEvMsgData pcMsg32_12[2] = {
    { 0x1, 0, "Hast du die australie Show\0gesehen? Mann, das war hart!" },
    { 0, 0, "Ich muss zugeben, ich bin ziemlich\0süchtig nach diesen Shows." },
};

ccEvMsgData pcMsg32_22[2] = {
    { 0x1, 0, "Wenn ich keine Zeit, dann spielt\0jemand anders meinen Charakter\0und holt Levels für mich." },
    { 0, 0, "Er ist arbeitslos, von daher hat\0er alle Zeit der Welt." },
};

ccEvMsgData pcMsg32_03[1] = {
    { 0, 0, "Es gab eine Menge Probleme, als\0der Server zusammengebrochen ist." },
};

ccEvMsgData pcMsg32_13[1] = {
    { 0, 0, "Die Raketensession war der Hammer!\0Bist du dabeigewesen?\0" },
};

ccEvMsgData pcMsg32_23[1] = {
    { 0, 0, "Ich hab gehört, es gibt Sammel-\0karten für diese Reality-Shows... \0Wer kauft denn so was?!" },
};

ccEvMsgData pcMsg32_04[1] = {
    { 0, 0, "Der \x83\xA9-Server ist endlich offen.\0Das ist schon aufregend!" },
};

ccEvMsgData pcMsg32_14[2] = {
    { 1, 0, "Weißt du, was eine Figur ist?\0Das ist eigentlich nur eine Puppe,\0aber mit total vielen Details!\0" },
    { 0, 0, "Besonders die weiblichen. Für mich\0ist das ist sexuelle Belästigung." },
};

ccEvMsgData pcMsg32_24[2] = {
    { 1, 0, "Carmina Gadelica erinnert mich\0an die Serie \"Heaven´s Gate\", \0die gerade im Fernsehen läuft." },
    { 0, 0, "Wo der Hauptcharakter zuerst\0in... Was? Du hast das nicht\0gesehen?!" },
};

ccEvMsgData pcMsg32_05[1] = {
    { 0, 0, "Nach der ganzen Arbeit beim Leveln\0war alles vergebens wegen der\0 Serverprobleme! Mist!!!" },
};

ccEvMsgData pcMsg32_15[2] = {
    { 1, 0, "Ich bin fertig mit meiner Arbeit,\0endlich Zeit zu spielen." },
    { 0, 0, "S gibt ständig Crashs, darum\0speicher ich möglichst oft.\0" },
};

ccEvMsgData pcMsg32_25[2] = {
    { 1, 0, "Berühmte Leute kriegen viel Post,\0aber das Meiste ist echt Schrott." },
    { 0, 0, "eine lange Haarsträhne z. B.,\0Das war gruselig!\0" },
};

ccEvMsgData pcMsg32_06[1] = {
    { 0, 0, "Diese Hacker sollten aufhören,\0zu stressen, und spielen!" },
};

ccEvMsgData pcMsg32_16[2] = {
    { 1, 0, "Kennst du die Gruppe,\0in der Yuka ist?" },
    { 0, 0, "Ich hab gehört, ihr Manager steht\0auf junge Mädels! Aber bitte\0sag´s keinem weiter!" },
};

ccEvMsgData pcMsg32_26[2] = {
    { 1, 0, "Ich war den ganzen Tag im Studio.\0...hab einer Band bei den\0Aufnahmen zugesehen! Yeah!" },
    { 0, 0, "Aber du kaufst dir doch sicher\0Yukas Soloalbum, oder?" },
};

ccEvMsgData pcMsg32_07[1] = {
    { 0, 0, "Jetzt geht´s los! Showtime!\0\0" },
};

ccEvMsgData pcMsg32_17[2] = {
    { 1, 0, "Sie haben schon wieder ein neues\0Mädchen in die Gruppe gebracht!\0Yuka ist viel süßer!" },
    { 0, 0, "ODER?\0\0\0" },
};

ccEvMsgData pcMsg32_27[2] = {
    { 1, 0, "Hey, ich hab´s keinem gesagt, aber\0du kennst doch Yuka, oder?!\0\0" },
    { 0, 0, "Ach, vergiss es. Ein Mädchen\0muss auch seine Geheimnisse\0haben. :)" },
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
    { 0x100, 0, "Hah! Das Patroullieren heute\0macht echt Spass!\0\0" },
};

ccEvMsgData pcMsg33_10[1] = {
    { 0, 0, "Ja, Sir! Keine weiteren\0Vorkommnisse, Sir!" },
};

ccEvMsgData pcMsg33_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg33_01[1] = {
    { 0, 0, "Hah! Ich gehe jetzt Patrouille,\0damit das Spiel sicher bleibt.\0\0" },
};

ccEvMsgData pcMsg33_11[1] = {
    { 0, 0, "Oh, ich will so stark werden\0wie die Crimson-Ritter!" },
};

ccEvMsgData pcMsg33_21[1] = {
    { 0, 0, "Oi, ich tanze für mein Leben gern!\0Am liebsten wie die Kosaken!\0" },
};

ccEvMsgData pcMsg33_02[1] = {
    { 0, 0, "Hah! Mein Ziel ist es, genau so\0ein Spieler zu werden wie Orca!\0" },
};

ccEvMsgData pcMsg33_12[2] = {
    { 0x1, 0, "Oi, da wo ich bin, ist ein irrer\0Spieler... Ich will niemals so\0werden wie der.\0" },
    { 0, 0, "Er könnte sich schon von Orca ein\0paar Sachen beibringen lassen...\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg33_22[2] = {
    { 0x1, 0, "Oi! Was zum?!\0\0\0" },
    { 0, 0, "Ich hab´n Stein in meinem Burger!!\0\0\0" },
};

ccEvMsgData pcMsg33_03[1] = {
    { 0, 0, "Hah! Nicht mal ein Crash kann\0mich von der Patrouillie abhalten." },
};

ccEvMsgData pcMsg33_13[1] = {
    { 0, 0, "Oi, der Server ist nicht im\0Meetingraum gecrasht sondern in\0\"The World\"." },
};

ccEvMsgData pcMsg33_23[2] = {
    { 0x1, 0, "Oi! Kabelmodems liegen über dem\0legalen Speedlimit. Alle User\0werden verhaftet!\0" },
    { 0, 0, "Ich benutze immer noch ein\0Wählmodem..." },
};

ccEvMsgData pcMsg33_04[1] = {
    { 0, 0, "Hah! Jetzt wo der \x83\xA9-Server offen\0ist, hab ich die Patrouillengänge\0ausgedehnt.\0" },
};

ccEvMsgData pcMsg33_28[2] = {
    { 0x1, 0, "Hah! Carmina Gadelica ist eine\0Nachtstadt, da muss ich gut\0aufpassen!" },
    { 0, 0, "Kinder sollten nachts nicht\0spielen! Und keine Drinks für\0Erwachsene!\0\0" },
};

ccEvMsgData pcMsg33_29[2] = {
    { 0x1, 0, "Hah! Ich suche nach einem\0Individuum in einem Fall von\0sexueller Belästigung!" },
    { 0, 0, "Das Individuum redet ständig über\0Nonnen! Wenn du ihn findest,\0sag mir Bescheid!" },
};

ccEvMsgData pcMsg33_14[1] = {
    { 0, 0, "Hah! Sollen die Serverprobleme\0eine Warnung sein?" },
};

ccEvMsgData pcMsg33_30[2] = {
    { 0x1, 0, "Hah! Gerne würde ich denjenigen\0verhaften, der für die Server-\0probleme verantwortlich ist, aber\0" },
    { 0, 0, "Selbst nach drei Tagen Verhör\0hab ich nichts rausgekriegt.\0Echt enttäuschend." },
};

ccEvMsgData pcMsg33_31[2] = {
    { 0x1, 0, "Hah! Ich hab das Individuum, das\0andere belästigt hat, erwischt\0und seinen Account gelöscht!" },
    { 0, 0, "Sexuelle Belästigung ist ein\0schweres Vergehen! Du solltest \0auch lieber vorsichtig sein!\0" },
};

ccEvMsgData pcMsg33_24[1] = {
    { 0, 0, "Hah! Ich fasse es nicht, dass\0Hacker dahinter stecken!\0\0" },
};

ccEvMsgData pcMsg33_32[1] = {
    { 0, 0, "Hach, damals...Hah! Ich hab nur\0an die gute alte Zeit gedacht, als\0ich noch auf Patrouille war!\0" },
};

ccEvMsgData pcMsg33_33[1] = {
    { 0, 0, "Hah! Yasu muss sich endlich\0zusammenreißen!\0Er hat doch eine Familie!" },
};

ccEvMsgData pcMsg33_07[1] = {
    { 0, 0, "Hah! Seltsam! Die gleiche Stadt\0sieht jetzt irgendwie ganz anders\0aus." },
};

ccEvMsgData pcMsg33_17[2] = {
    { 1, 0, "Nicht schlecht, oder: Ich habe\0Gürtel in Karate, Judo und Kenpo." },
    { 0, 0, "Ich bin ein Kämpfer!\0\0" },
};

ccEvMsgData pcMsg33_27[2] = {
    { 1, 0, "Hah! Ganz schön langweilig,\0wenn nichts passiert." },
    { 0, 0, "Hey du, mach mal was! Damit\0ich dich verhaften kann!" },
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
    { 0x100, 0, "Hey, wie geht´s?" },
};

ccEvMsgData pcMsg34_10[2] = {
    { 0x1, 0, "Hey, wenn wir noch länger reden,\0werden meine Fans fuchsig. Die\0Regel ist: 3 Minuten pro Person." },
    { 0, 0, "Bald hab ich sicher mehr Zeit.\0Mach einen Termin bei meiner\0Sekretärin." },
};

ccEvMsgData pcMsg34_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg34_01[1] = {
    { 0, 0, "Wenn du irgendwelche Fragen hast,\0frag mich einfach." },
};

ccEvMsgData pcMsg34_11[1] = {
    { 0, 0, "Ich sehe nicht danach aus,\0aber ich bin ein Idol in\0\"The World\", klar?" },
};

ccEvMsgData pcMsg34_21[1] = {
    { 0, 0, "Wenn du immer \"klar\" sagst,\0wenn du was gesagt hast, kannst\0du reden wie ich, klar?" },
};

ccEvMsgData pcMsg34_02[1] = {
    { 0, 0, "Jau, Orca ist berühmt, aber nicht\0so berühmt wie ich." },
};

ccEvMsgData pcMsg34_12[1] = {
    { 0, 0, "Balmung ist eifersüchtig auf mich,\0weil jetzt alle nur noch mich\0beachten, klar?\0" },
};

ccEvMsgData pcMsg34_22[1] = {
    { 0, 0, "Das wird sich wie ein Lauffeuer\0ausbreiten, klar? Ich werde über\0die Welt herrschen, klar?" },
};

ccEvMsgData pcMsg34_03[1] = {
    { 0, 0, "Jau, Serverprobleme sind normal\0bei Online-Spielen... Mach dir\0darüber keine Sorgen!" },
};

ccEvMsgData pcMsg34_13[1] = {
    { 0, 0, "Letzte Woche gab es ein Ereignis,\0das \"Surround Alue\" hieß.\0Ich bin total beliebt, klar?" },
};

ccEvMsgData pcMsg34_23[1] = {
    { 0, 0, "Du kannst von dir behaupten, dass\0du die Person kennst, mit der das\0alles hier angefangen hat, klar?" },
};

ccEvMsgData pcMsg34_04[1] = {
    { 0, 0, "Jau, der \x83\xA9-Server ist geöffnet!\0Ich werde den ganzen Tag forschen!" },
};

ccEvMsgData pcMsg34_14[2] = {
    { 1, 0, "Alue ist echt beliebt, deshalb\0muss er gar nichts machen, seine \0Fans bringen ihm nämlich immer\0" },
    { 0, 0, "Geld und Gegenstände. Aber ich\0rede die ganze Zeit, deshalb ist\0mein Level immer noch so niedrig.\0" },
};

ccEvMsgData pcMsg34_24[2] = {
    { 1, 0, "Ich bin sicher, dass einige Fans\0unsere Unterhaltung abhören.\0" },
    { 0, 0, "Wenn du irgendwas Negatives sagst,\0jagen sie dich im echten Leben,\0also pass auf, was du sagst.\0" },
};

ccEvMsgData pcMsg34_05[1] = {
    { 0, 0, "Es gibt zu viele Serverprobleme.\0Glaube, ich bleibe lieber\0niedrig..." },
};

ccEvMsgData pcMsg34_15[1] = {
    { 0, 0, "Alle wollen mit mir losgehen,\0das macht echt keinen Spaß." },
};

ccEvMsgData pcMsg34_25[1] = {
    { 0, 0, "Es gibt ein paar Fanfics von mir.\0Die sind echt gut, bis auf die\0gekürzten. Die gefallen mir nicht." },
};

ccEvMsgData pcMsg34_06[1] = {
    { 0, 0, "Jau, ich hasse Hacker!!" },
};

ccEvMsgData pcMsg34_16[1] = {
    { 0, 0, "Die Hacker sind eifersüchtig auf\0mich, deshalb tun die sowas!" },
};

ccEvMsgData pcMsg34_26[2] = {
    { 1, 0, "Game 2 hat mich gebeten,\0eine Kolumne für sie zu schreiben.\0Beliebt sein ist nicht schlecht." },
    { 0, 0, "Aber es ist ja Alue, der berühmt\0ist, nicht ich selbst.\0Ist das nicht deprimierend?" },
};

ccEvMsgData pcMsg34_07[1] = {
    { 0, 0, "Ich find´s total aufregend, in\0\"The World\" zu kommen!" },
};

ccEvMsgData pcMsg34_17[2] = {
    { 1, 0, "Ich hab letztens ein Konzert in\0Carmina Gadelica gegeben." },
    { 0, 0, "Seitdem treffen sich meine Fans\0nicht mehr. Wie kommt das bloß?\0" },
};

ccEvMsgData pcMsg34_27[2] = {
    { 1, 0, "Ich fange an, mich im richtigen\0Leben wie Alue zu benehmen." },
    { 0, 0, "Wie peinlich! Ich glaube, da\0kann ich nicht mehr hingehen." },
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
    { 0x100, 0, "Bonjour! Ich bin Alpha Ichigoro!\0\0\0" },
};

ccEvMsgData pcMsg35_10[2] = {
    { 0x1, 0, "Ähh...ich versteh dich nicht.\0Werd versuchen, es\0herauszukriegen." },
    { 0, 0, "Reden wir später. Ich gehe jetzt\0lernen. Tschau." },
};

ccEvMsgData pcMsg35_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg35_01[1] = {
    { 0, 0, "Wie geht´s? Mir geht´s blendend!" },
};

ccEvMsgData pcMsg35_11[1] = {
    { 0, 0, "In Italien essen wir nur Pasta!\0Frühstück, Mittag- und Abendessen.\0Pasta, den ganzen Tag Pasta.\0" },
};

ccEvMsgData pcMsg35_21[2] = {
    { 0x1, 0, "Ich bin aus Rom, aber jetzt lebe\0ich in Tokio. Kennst du Sushi Co.?" },
    { 0, 0, "Am liebsten mag ich Pastabrötchen." },
};

ccEvMsgData pcMsg35_02[1] = {
    { 0, 0, "Oh! Bravo! Du warst doch mit\0Orca zusammen, oder?" },
};

ccEvMsgData pcMsg35_12[1] = {
    { 0, 0, "Nächstes Mal esst ihr,\0du und Orca, selbst gemachte\0Spaghetti, si?" },
};

ccEvMsgData pcMsg35_22[1] = {
    { 0, 0, "Sushi, mangia mangia." },
};

ccEvMsgData pcMsg35_03[1] = {
    { 0, 0, "Schrecklich! Der Server ist down!\0Ich werde nicht lange bleiben." },
};

ccEvMsgData pcMsg35_13[2] = {
    { 0x1, 0, "Ich hab ein bisschen Heimweh...\0Wie...was sag ich...ah...ganz gut.\0Mir geht´s ganz gut.\0\0" },
    { 0, 0, "Hoffentlich geht´s meinen Eltern\0auch ganz gut..." },
};

ccEvMsgData pcMsg35_23[1] = {
    { 0, 0, "Ich bin OK, aber der Server nicht.\0Ich esse Sushi, besonderes Sushi\0mit Erdnussbutter und Marmelade!" },
};

ccEvMsgData pcMsg35_04[1] = {
    { 0, 0, "Bravissimo! Der \x83\xA9-Server ist\0jetzt geöffnet! Ich brenne wieder\0vor Leidenschaft!" },
};

ccEvMsgData pcMsg35_14[2] = {
    { 1, 0, "Wie ist mein Lambada? Oh...\0Es ist ja ein Spiel, da kannst du\0es gar nicht sehen." },
    { 0, 0, "Seit \x83\xA9 geöffnet ist, wackel ich\0nur noch mit den Hüften, Amigo!\0Es ist très très bien!" },
};

ccEvMsgData pcMsg35_24[2] = {
    { 1, 0, "Ich hatte eine Erscheinung!\0Sushi braucht auch Toppings,\0genau wie Eis, non?" },
    { 0, 0, "Thunfisch mit Avocado- und Aal!\0Hmmm! Superlecker!" },
};

ccEvMsgData pcMsg35_05[1] = {
    { 0, 0, "Ich mache mir Sorgen. Ich frage\0mich, ob die gute alte Zeit in\0\"The World\" jemals zurückkehrt." },
};

ccEvMsgData pcMsg35_28[2] = {
    { 0x1, 0, "Ich hab Lambada getanzt, und der\0Kosakenchef hat mir gesagt,\0ich soll aufhören. Wie traurig!" },
    { 0, 0, "Außerdem hat er mich gefragt,\0ob ich ein Visum hätte! Braucht\0man in einem Spiel ein Visum?" },
};

ccEvMsgData pcMsg35_29[2] = {
    { 0x1, 0, "Mamma mia! Ich habe Sushi in die\0 Pasta getan! Es war très bien,\0 Amigo!" },
    { 0, 0, "Kulturelle Vielfalt! Solltest du\0mal versuchen, mein Freund!\0\0" },
};

ccEvMsgData pcMsg35_15[1] = {
    { 0, 0, "Ich mache mir Sorgen. Ich frage\0mich, ob die gute alte Zeit in\0\"The World\" jemals zurückkehrt." },
};

ccEvMsgData pcMsg35_30[2] = {
    { 0x1, 0, "Ich bin jetzt echt fett im Slang!\0Pass auf, Mann, pass auf!\0" },
    { 0, 0, "Krass, Alter, was redest du?\0Pass auf, was redest du?\0" },
};

ccEvMsgData pcMsg35_31[2] = {
    { 0x1, 0, "Japaner essen gerne Thunfisch!\0Thunfisch mit Koiherzen!" },
    { 0, 0, "Was willst du, Thunfisch oder\0Koi? Japanisch, voll der Fisch!" },
};

ccEvMsgData pcMsg35_07[1] = {
    { 0, 0, "Grazie!\0Grazie euch allen!" },
};

ccEvMsgData pcMsg35_17[2] = {
    { 1, 0, "Typ mit Namen Alue hat in\0Carmina Gadelica gesungen!" },
    { 0, 0, "Echt schlecht. Total schlecht!\0\0" },
};

ccEvMsgData pcMsg35_27[2] = {
    { 1, 0, "Meine Land, Italien, iste supero!\0Essen Tomaten, werfen Tomaten\0und tanzen mitte Tomaten!" },
    { 0, 0, "Yeah, cool! Wie finds´n das?\0\0\0" },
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
    { 0x100, 0, "Willst du etwas tauschen?" },
};

ccEvMsgData* tpcMsg0[1] = { tpcMsg0_01 };

ccEvMsgData tpcMsg1_01[1] = {
    { 0x100, 0, "Willst du etwas tauschen?" },
};

ccEvMsgData* tpcMsg1[1] = { tpcMsg1_01 };

ccEvMsgData tpcMsg2_01[1] = {
    { 0x100, 0, "Willst du etwas tauschen?" },
};

ccEvMsgData* tpcMsg2[1] = { tpcMsg2_01 };

ccEvMsgData tpcMsg3_01[1] = {
    { 0x100, 0, "Willst du etwas tauschen?" },
};

ccEvMsgData* tpcMsg3[1] = { tpcMsg3_01 };

ccEvMsgData tpcMsg4_01[1] = {
    { 0x100, 0, "Willst du etwas tauschen?" },
};

ccEvMsgData* tpcMsg4[1] = { tpcMsg4_01 };

ccEvMsgData tpcMsg5_01[1] = {
    { 0x100, 0, "Willst du etwas tauschen?" },
};

ccEvMsgData* tpcMsg5[1] = { tpcMsg5_01 };

ccEvMsgData tpcMsg6_01[1] = {
    { 0x100, 0, "Willst du etwas tauschen?" },
};

ccEvMsgData* tpcMsg6[1] = { tpcMsg6_01 };

ccEvMsgData tpcMsg7_01[1] = {
    { 0x100, 0, "Willst du etwas tauschen?" },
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
    { 0x100, 0, "Mit dir wird´s einem nie\0langweilig." },
    { 0, 0, "Ich will heute unbedingt die Macht\0des Armbands sehen." },
};

ccEvMsgData spcMsg1_02[2] = {
    { 0x100, 0, "Mi tir wirz ei m niel ank weil ig." },
    { 0, 0, "Ichw ill hoit unbe dinktiem achtes\0Ahm ban zehn." },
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
    { 0x100, 0, "Jo! Schon ans Spiel gewöhnt?\0\0\0" },
    { 0, 0, "Keine Angst. Ich passe auf!\0\0\0" },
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
    { 0x100, 0, "Was, hast du´n Problem?" },
    { 0, 0, "Geh nicht zu weit vor.\0Du bist zu schwach." },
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
    { 0x100, 0, "Hey, was ist los?\0" },
    { 0, 0, "Wenn du Schwerter hast,\0gib sie mir, okay?\0\0" },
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
    { 0x100, 0, "Hi! Willst du´n Autogramm von mir?" },
    { 0, 0, "Du solltest mich nicht hassen,\0nur weil ich schön bin." },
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
    { 0x100, 0, "Wie is´ die Lage?" },
    { 0, 0, "Sei auf der Hut, auch wenn die\0Feinde schwach sind!\0\0" },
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
    { 0x100, 0, "...oh.\0\0" },
    { 0, 0, "Ich muss...stärker werden." },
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
    { 0x100, 0, "Hach, er mit den hellen Augen!\0Soll ich dir meinen Mut leihen?\0\0" },
    { 0, 0, "Gib mir deine seltenen Gegenstände\0und nimm meinen Dank als Lohn!" },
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
    { 0x100, 0, "Nun, was kann ich für dich tun?\0" },
    { 0, 0, "Wenn du willst, können wir\0was tauschen." },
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
    { 0x100, 0, "Ja, worum geht´s?" },
    { 0, 0, "Aromagras...Hast du davon\0zufällig was gefunden?" },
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
    { 0x100, 0, "Ja! Kann ich dir helfen?" },
    { 0, 0, "Ich hoffe, wir können noch viel\0stärker werden!\0" },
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
    { 0x100, 0, "Yeah, stimmt was nicht?" },
    { 0, 0, "Wo wir schon mal hier sind,\0will ich gern ein Geschenk\0annehmen." },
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
    { 0x100, 0, "Was?\0\0\0" },
    { 0, 0, "Ich habe nichts zu sagen." },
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
    { 0x100, 0, "Ja, wie kann ich dir helfen?" },
    { 0, 0, "Wegen dir verirre ich\0mich nicht mehr." },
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
    { 0x100, 0, "Jaa? Was ist los?" },
    { 0, 0, "Was, du willst was tauschen?\0Aber wehe du gibst mir Müll." },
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
    { 0x100, 0, "Ha ha ha :) Ist das aufregend! ;D" },
    { 0, 0, "Und was jetzt? Willst du tauschen?" },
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
    { 0x100, 0, "Kann ich dir helfen?\0" },
    { 0, 0, "Gut, mal das Tempo zu ändern.\0\0\0\0\0\0\0\0\0\0\0" },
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
    { 0x100, 0, "Was willst du?\0\0" },
    { 0, 0, "Es gibt nichts zu besprechen....\0\0\0\0\0\0\0\0" },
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
    { 0x100, 0, "Worum geht´s?\0\0\0" },
    { 0, 0, "Ich bin sicher, es gibt einen Weg\0in die Richtung, in die du willst." },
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
    { 0x100, 0, "Du k4nn57 v0n mir nur pr0fi7i3r3n." },
    { 0, 0, "1455 un5 zum Dun930n 93h3n~" },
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

ccEvMsgData spcMsgPartyIn10_1 = { 0x100, 0, "Okay, lass uns gehen.\0\0\0" };

ccEvMsgData spcMsgPartyIn10_2 = { 0x100, 0, "Okay!" };

ccEvMsgData spcMsgPartyIn10_3 = { 0x100, 0, "Oh, in Ordnung...lass die Hose an!" };

ccEvMsgData spcMsgPartyIn10_4 = { 0x100, 0, "Ach, du bist´s. Warte mal kurz.\0" };

ccEvMsgData spcMsgPartyIn10_5 = { 0x100, 0, "Willst du mit mir spielen?\0Cool! Bin sofort da!\0" };

ccEvMsgData spcMsgPartyIn10_6 = { 0x100, 0, "Ich kümmer mich drum.\0\0\0\0\0\0\0\0\0" };

ccEvMsgData spcMsgPartyIn10_7 = { 0x100, 0, "...ich komme.\0\0\0" };

ccEvMsgData spcMsgPartyIn10_8 = { 0x100, 0, "Hark! Er mit den hellen Augen!\0Lass uns ein Abenteuer bestehen!\0" };

ccEvMsgData spcMsgPartyIn10_9 = { 0x100, 0, "Hey, hallo. Momentchen noch.\0Bin gleich da." };

ccEvMsgData spcMsgPartyIn10_10 = { 0x100, 0, "Hmm...okay." };

ccEvMsgData spcMsgPartyIn10_11 = { 0x100, 0, "Danke, dass du mich genommen hast!\0Ich werde mein Bestes geben!\0" };

ccEvMsgData spcMsgPartyIn10_12 = { 0x100, 0, "Danke für die Einladung. Heute\0werde ich reich, ich fühle es!" };

ccEvMsgData spcMsgPartyIn10_13 = { 0x100, 0, "Ach du bist´s, schon unterwegs.\0" };

ccEvMsgData spcMsgPartyIn10_14 = { 0x100, 0, "Vielen Dank für die Einladung\0heute.\0\0\0\0" };

ccEvMsgData spcMsgPartyIn10_15 = { 0x100, 0, "Okay. Komme!" };

ccEvMsgData spcMsgPartyIn10_16 = { 0x100, 0, "Juppiee, ich komme!" };

ccEvMsgData spcMsgPartyIn10_17 = { 0x100, 0, "Jetzt wollen wir mal so richtig\0Spass haben!" };

ccEvMsgData spcMsgPartyIn10_18 = { 0x100, 0, "...jaa, ich könnte heute wohl\0gehen...schätze ich..." };

ccEvMsgData spcMsgPartyIn10_19 = { 0x100, 0, "Sag mal...gibt es etwas, wobei\0ich dir helfen kann?\0" };

ccEvMsgData spcMsgPartyIn10_20 = { 0x100, 0, "H3y! 8in 913ich d4. 1455 un5\0w45 5pi313n!" };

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

ccEvMsgData spcMsgPartyIn11_1 = { 0x100, 0, "Lut, gass unz gähn." };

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

ccEvMsgData spcMsgPartyIn20_1 = { 0x100, 0, "Oh?\0Hast du deine Meinung geändert?" };

ccEvMsgData spcMsgPartyIn20_2 = { 0x100, 0, "Ich wusste es!...Ich wusste es!\0Ohne mich bist du aufgeschmissen!" };

ccEvMsgData spcMsgPartyIn20_3 = { 0x100, 0, "Hey, jetzt entscheide dich\0endlich mal!" };

ccEvMsgData spcMsgPartyIn20_4 = { 0x100, 0, "Was?\0Brauchst du mich doch?" };

ccEvMsgData spcMsgPartyIn20_5 = { 0x100, 0, "Yeah, yeah!\0Ich spiel die ganze Zeit.\0\0" };

ccEvMsgData spcMsgPartyIn20_6 = { 0x100, 0, "Hast du deine Meinung geändert?\0Tja, also ich hab nichts dagegen.\0\0" };

ccEvMsgData spcMsgPartyIn20_7 = { 0x100, 0, "...schon wieder?" };

ccEvMsgData spcMsgPartyIn20_8 = { 0x100, 0, "Du brauchst mich also doch!\0Ja, natürlich!" };

ccEvMsgData spcMsgPartyIn20_9 = { 0x100, 0, "Pläne geändert?\0Du usst dir deiner Entscheidungen\0sicher sein." };

ccEvMsgData spcMsgPartyIn20_10 = { 0x100, 0, "Oh, gehen wir schon wieder?\0Mir egal..." };

ccEvMsgData spcMsgPartyIn20_11 = { 0x100, 0, "Ja! Verstanden!\0Wir wollen unser Bestes geben!\0\0" };

ccEvMsgData spcMsgPartyIn20_12 = { 0x100, 0, "Huh? Schon wieder losgehen?\0Ich bin dabei." };

ccEvMsgData spcMsgPartyIn20_13 = { 0x100, 0, "Gehen wir schon wieder?\0...in Ordnung." };

ccEvMsgData spcMsgPartyIn20_14 = { 0x100, 0, "Also dann auf ein Neues?\0Würde mich sehr freuen." };

ccEvMsgData spcMsgPartyIn20_15 = { 0x100, 0, "Was?\0Angst, ohne mich zu gehen, was?" };

ccEvMsgData spcMsgPartyIn20_16 = { 0x100, 0, "Hm, noch ein Abenteuer? Gut!\0Ich will noch weiterspielen!" };

ccEvMsgData spcMsgPartyIn20_17 = { 0x100, 0, "Oh?\0Brauchst du mich immer noch?\0\0" };

ccEvMsgData spcMsgPartyIn20_18 = { 0x100, 0, "Du bist echt die Pest.\0\0" };

ccEvMsgData spcMsgPartyIn20_19 = { 0x100, 0, "Gehen wir? Allet klar!" };

ccEvMsgData spcMsgPartyIn20_20 = { 0x100, 0, "W3nn du dich nich7 3n75ch3id3n\0k4nn57, wir57 du nich7 14n93\0" "1383n." };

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

ccEvMsgData spcMsgPartyIn21_1 = { 0x100, 0, "Oh?\0Mein unge entert?" };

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

ccEvMsgData spcMsgPartyOut10_1 = { 0x100, 0, "Heute hat´s echt Spass gemacht!\0Bis zum nächsten Mal...vielleicht." };

ccEvMsgData spcMsgPartyOut10_2 = { 0x100, 0, "Bald! Sei pünktlich in der Schule!" };

ccEvMsgData spcMsgPartyOut10_3 = { 0x100, 0, "Später! Vielleicht gehe ich\0bald mal wieder mit dir los." };

ccEvMsgData spcMsgPartyOut10_4 = { 0x100, 0, "Danke für alles! Bis die Tage!\0\0" };

ccEvMsgData spcMsgPartyOut10_5 = { 0x100, 0, "Bis dann! Das müssen wir\0wiederholen!" };

ccEvMsgData spcMsgPartyOut10_6 = { 0x100, 0, "Ruf mich an, wenn du wieder\0meine Hilfe brauchst! Tschüss!" };

ccEvMsgData spcMsgPartyOut10_7 = { 0x100, 0, "...tschüss." };

ccEvMsgData spcMsgPartyOut10_8 = { 0x100, 0, "Ein formidables Abenteuer!\0Bis bald, Hellauge!\0\0" };

ccEvMsgData spcMsgPartyOut10_9 = { 0x100, 0, "Ein exzellentes Abenteuer.\0Lade mich gern wieder ein!" };

ccEvMsgData spcMsgPartyOut10_10 = { 0x100, 0, "Vielen Dank. Tschüss dann..." };

ccEvMsgData spcMsgPartyOut10_11 = { 0x100, 0, "Besten Dank! Darfst mich gerne\0mal wieder einladen!" };

ccEvMsgData spcMsgPartyOut10_12 = { 0x100, 0, "Hmmm, nicht gerade viel Geld...\0Nächstes Mal müssen wir echt\0reich werden!" };

ccEvMsgData spcMsgPartyOut10_13 = { 0x100, 0, "Hmpf! Na gut. Bis dahin." };

ccEvMsgData spcMsgPartyOut10_14 = { 0x100, 0, "Schöner Tag. Pass auf dich auf!\0" };

ccEvMsgData spcMsgPartyOut10_15 = { 0x100, 0, "Bis dann! Meld dich, wenn du\0wieder losziehst!\0\0" };

ccEvMsgData spcMsgPartyOut10_16 = { 0x100, 0, "Tschüss. Heute war echt klasse! :)" };

ccEvMsgData spcMsgPartyOut10_17 = { 0x100, 0, "Also dann, bis bald.\0\0\0\0\0" };

ccEvMsgData spcMsgPartyOut10_18 = { 0x100, 0, "Kann ich jetzt gehen?\0\0\0" };

ccEvMsgData spcMsgPartyOut10_19 = { 0x100, 0, "Wir hatten eine erfüllte Reise.\0Wir müssen uns wiedersehen." };

ccEvMsgData spcMsgPartyOut10_20 = { 0x100, 0, "W4r73 3inf4ch 4uf d3n nächs73n\0" "4nruf, 0k4y? T5chü55i!" };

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

ccEvMsgData spcMsgPartyOut11_1 = { 0x100, 0, "Hoit wahs echt klatze.\0Unpis nexte Mahl...vleicht." };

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
    { 0x100, 0, "Hmmm...was is´n das?\0" },
    { 0x100, 0, "Danke! Nehme ich gerne an!" },
    { 0x100, 0, "Danke! Du bist echt nett!" },
    { 0x100, 0, "Als wüsstest du genau,\0was ich brauche." },
    { 0x100, 0, "Danke...ist mir peinlich, mich\0jetzt so bei dir zu bedanken.\0" },
};

ccEvMsgData spcMsgPresent10_2[5] = {
    { 0x100, 0, "Tja...na klar, ich nehm´s." },
    { 0x100, 0, "Fettes Merci! Ich nehm´s!" },
    { 0x100, 0, "Das ist echt spendabel von dir.\0Ein echt cooler Gegenstand. Danke!" },
    { 0x100, 0, "Wow, das nenn ich Glück! Genau\0was ich brauche, Mann." },
    { 0x100, 0, "Bist du sicher, dass ich das haben\0kann? Verdammt! Danke, Mann!\0" },
};

ccEvMsgData spcMsgPresent10_3[5] = {
    { 0x100, 0, "Hey, was soll ich\0denn damit?!\0\0" },
    { 0x100, 0, "Wenn du´s verschenkst,\0dann nehm ich´s wohl." },
    { 0x100, 0, "Echt...bist´n Pfundskerl." },
    { 0x100, 0, "Du bist ja wahnsinnig! Das kann\0ich ja gar nicht wieder gutmachen." },
    { 0x100, 0, "Verdammt...schätze, ich muss mich\0wohl... bb - bedanken..." },
};

ccEvMsgData spcMsgPresent10_4[5] = {
    { 0x100, 0, "Ich nehm´s...auch wenn´s\0nur Schrott ist...\0\0" },
    { 0x100, 0, "Hey, danke!" },
    { 0x100, 0, "Danke. Das kann ich gebrauchen.\0" },
    { 0x100, 0, "Wow, das kann ich echt gebrauchen.\0Vielen Dank!\0" },
    { 0x100, 0, "Könnte ich doch nur mehr zeigen,\0wie dankbar ich dir bin...\0Vielen herzlichen Dank.\0\0" },
};

ccEvMsgData spcMsgPresent10_5[5] = {
    { 0x100, 0, "Hey, Sekunde mal! Wofür kann ich\0das denn benutzen?\0\0" },
    { 0x100, 0, "Okay! Ich nehm´s!" },
    { 0x100, 0, "Hey danke. Das kommt mir aber\0sehr gelegen." },
    { 0x100, 0, "Der Hammer! Nicht gerade billig!\0Besten Dank!" },
    { 0x100, 0, "Huuuuuuuh! Der Wahnsinn! Genau das\0wollte ich haben. Hast was gut!" },
};

ccEvMsgData spcMsgPresent10_6[5] = {
    { 0x100, 0, "...gut, ich nehm´s." },
    { 0x100, 0, "Hm, danke dir.\0\0" },
    { 0x100, 0, "Danke! Ich akzeptiere.\0\0" },
    { 0x100, 0, "Danke für den seltenen Gegenstand.\0Ich werde behutsam damit umgehen.\0\0" },
    { 0x100, 0, "So einen teuren Gegenstand?\0Vielen Dank. Ich nehme ihn\0als Zeichen deiner Freundschaft.\0" },
};

ccEvMsgData spcMsgPresent10_7[5] = {
    { 0x100, 0, "Hmm...\0\0" },
    { 0x100, 0, "Danke.\0\0" },
    { 0x100, 0, "Ich danke dir.\0\0" },
    { 0x100, 0, "Besten Dank. Das freut mich sehr.\0\0\0" },
    { 0x100, 0, "Danke sehr...diesen Tag werd\0ich nie vergessen.\0" },
};

ccEvMsgData spcMsgPresent10_8[5] = {
    { 0x100, 0, "Vielleicht kann ich den Gegenstand\0irgendwann gebrauchen..." },
    { 0x100, 0, "Oh, vielen Dank, Hellauge!\0" },
    { 0x100, 0, "Danke, danke, ihr hellen Augen!\0Eure Liebenswürdigkeit rührt mich." },
    { 0x100, 0, "Wie großzügig! Vielen vielen Dank.\0Du bist mein allerbester Freund!!" },
    { 0x100, 0, "Was für ein feiner Gegenstand!\0Du bist ein echter Freund!!" },
};

ccEvMsgData spcMsgPresent10_9[5] = {
    { 0x100, 0, "Verstanden. Ich kümmer mich drum." },
    { 0x100, 0, "Danke. Ich bin sicher, es wird\0einmal von Nutzen sein." },
    { 0x100, 0, "Kein schlechter Gegenstand. Kann\0ich gut einsetzen.\0\0" },
    { 0x100, 0, "Wow, guter Gegenstand! Deine\0Großherzigkeit ist bewundernswert!\0" },
    { 0x100, 0, "Unglaublich! So ein Gegenstand!\0Vielen Dank! Da hast du was gut\0bei mir!" },
};

ccEvMsgData spcMsgPresent10_10[5] = {
    { 0x100, 0, "Ich...äh...mmm...Danke." },
    { 0x100, 0, "Ähh...ich kann das haben?\0Danke." },
    { 0x100, 0, "Ich kann das echt haben? Umsonst?\0Vielen herzlichen Dank." },
    { 0x100, 0, "Oh! So ein feiner Gegenstand...\0Danke, tausend Dank." },
    { 0x100, 0, "Danke sehr...ich bin so glücklich!\0Normalerweise kriege ich keine\0Geschenke." },
};

ccEvMsgData spcMsgPresent10_11[5] = {
    { 0x100, 0, "Oh, danke, vielen Dank." },
    { 0x100, 0, "Besten Dank! Ich werde\0mein Bestes geben." },
    { 0x100, 0, "Dass du an mich gedacht hast!\0Ich danke dir." },
    { 0x100, 0, "So ein wertvoller Gegenstand...\0Kann ich den wirklich haben?\0Tausend Dank!" },
    { 0x100, 0, "Ein irrer Gegenstand! Vielen Dank!\0Ich werde ihn in Ehren halten!" },
};

ccEvMsgData spcMsgPresent10_12[5] = {
    { 0x100, 0, "Na ja, wenn du´s mir schenken\0willst, dann nehm ich´s gern." },
    { 0x100, 0, "Oh, danke. Ich nehm´s gerne." },
    { 0x100, 0, "Gutes Timing! Ich hab genau\0so was gesucht." },
    { 0x100, 0, "Wow, danke. Bist du sicher, dass\0du so einen tollen Gegenstand\0abgeben willst?" },
    { 0x100, 0, "Oh wow! Das ist spitze!\0Tausend Dank!" },
};

ccEvMsgData spcMsgPresent10_13[5] = {
    { 0x100, 0, "Hmpf! Ja, ich nehm´s." },
    { 0x100, 0, "Kann ich wohl gebrauchen." },
    { 0x100, 0, "Ein schöner Gegenstand.\0Der kommt mir grad recht." },
    { 0x100, 0, "Ein gutes Stück. Besten Dank.\0\0\0" },
    { 0x100, 0, "Ein famoser Gegenstand! Ich danke\0dir für das Geschenk." },
};

ccEvMsgData spcMsgPresent10_14[5] = {
    { 0x100, 0, "Vielen herzlichen Dank." },
    { 0x100, 0, "Vielen herzlichen Dank.\0Das werde ich dir nie vergessen.\0" },
    { 0x100, 0, "Danke. Ich bin total glücklich!\0" },
    { 0x100, 0, "Ein wunderbares Geschenk! Tausend\0Dank! Es wird mir immer gut sein." },
    { 0x100, 0, "Oh, ein phantastisches Geschenk!\0Du hast mich glücklich gemacht." },
};

ccEvMsgData spcMsgPresent10_15[5] = {
    { 0x100, 0, "Was ist das für ein Gegenstand?\0" },
    { 0x100, 0, "Ja, ich nehm´s. Danke." },
    { 0x100, 0, "Hey, du kannst ja Gedanken lesen.\0Genau das hab ich mir gewünscht." },
    { 0x100, 0, "Wow, das ist echt nett von dir.\0Ich nehm´s gern." },
    { 0x100, 0, "Bist du sicher, das ist für mich?\0Ich...äh...mmm...Danke." },
};

ccEvMsgData spcMsgPresent10_16[5] = {
    { 0x100, 0, "Hmmmmm... :/ Ich weiß zwar nicht,\0was es ist, aber ich nehm´s.\0\0" },
    { 0x100, 0, "Danke! Ich nehm´s, gern sogar. :)" },
    { 0x100, 0, "Oh, wow! Danke! Heh heh, ich hab\0echt Glück ;)\0\0" },
    { 0x100, 0, "Oh Mann! Genau das wollte ich\0immer haben! Danke, Mann! :D" },
    { 0x100, 0, "Nee echt?! Das gibst du mir?\0Yeaaaah!:* Wieder eins für meine\0Sammlung!" },
};

ccEvMsgData spcMsgPresent10_17[5] = {
    { 0x100, 0, "Du bist sehr aufmerksam,\0mir so ein Geschenk zu geben.\0\0" },
    { 0x100, 0, "So ein feines Geschenk." },
    { 0x100, 0, "Danke. Ich nehm´s gern." },
    { 0x100, 0, "Meiner Treu! So ein kostbarer\0Gegenstand. Wow. Vielen Dank." },
    { 0x100, 0, "Was ich mich frage... Erwartest\0du eine Gegenleistung\0für diesen Gegenstand?" },
};

ccEvMsgData spcMsgPresent10_18[5] = {
    { 0x100, 0, "Ich will ihn nicht." },
    { 0x100, 0, "Schon okay...\0\0\0\0" },
    { 0x100, 0, "Hmmm... Danke.\0\0" },
    { 0x100, 0, "Kann ich... das wirklich haben?\0" },
    { 0x100, 0, "Ähmm...ich bin dir sehr dankbar." },
};

ccEvMsgData spcMsgPresent10_19[5] = {
    { 0x100, 0, "Mach dir um mich keine Sorgen.\0\0" },
    { 0x100, 0, "Verstehe. Ich nehm´s, danke." },
    { 0x100, 0, "Besten Dank. Ich weiß das\0wirklich zu schätzen.\0" },
    { 0x100, 0, "Ein großartiger Gegenstand, das!\0Heute werde ich nie vergessen.\0" },
    { 0x100, 0, "Tut mir Leid...ich weiß gar nicht,\0wie ich meiner Dankbarkeit\0Ausdruck verleihen soll." },
};

ccEvMsgData spcMsgPresent10_20[5] = {
    { 0x100, 0, "8i11i9.\0\0" },
    { 0x100, 0, "Ok4y, ich n3hm´5." },
    { 0x100, 0, "W0w, d45 i47 7011!" },
    { 0x100, 0, "94fä117 mir w0h1." },
    { 0x100, 0, "W0w!... Du 8i57 3ch7 9r0ßzü9i9.\0" },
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
    { 0x100, 0, "Pff...mmm...watzol datten seyn?\0" },
    { 0x100, 0, "Dankschee! Nähmich ge ähn!" },
    { 0x100, 0, "Danke! Dubis echma ned." },
    { 0x100, 0, "Duweiß echge nau wa sich brau.\0\0" },
    { 0x100, 0, "Donke... Weisich garn ich, wiech\0diada füa dan kansol." },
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
    { 0x100, 0, "Ich bin Johnny, Streuner-Grunty." },
    { 0x1, 0, "Ich sterbe, wenn ich aufhöre.\0\0\0" },
    { 0, 0, "Quatsch mich nicht voll!" },
    { 0x1, 0, "Ich hab dich hier noch nie\0vorher gesehen." },
    { 0, 0, "Wer...wer bist du?\0" },
    { 0x1, 0, "Hast du schon mal was von\0Steingrunty gehört?" },
    { 0x1, 0, "Er war der schnellste in\0unserer ganzen Sippe.\0\0" },
    { 0, 0, "Wenn du ihn mal zufällig triffst,\0sag ihm \"hallo\" von mir." },
};

ccEvMsgData inuMsg1[7] = {
    { 0x100, 0, "Der Name is Sal, Streuner-Grunty,\0issat klaa?" },
    { 0x1, 0, "Ziehssu Junge auf\0innem Stall da drühm?" },
    { 0, 0, "Die gehörens mir, issat klaa!\0Also machet orntlich, klaa?" },
    { 0x1, 0, "De Luft hier inne Stadt is echt\0wat gut un´ sauber." },
    { 0, 0, "Finze nich auch?" },
    { 0x1, 0, "Schomma wat von Eisengrunty\0gehöat?" },
    { 0, 0, "Is schon okay, wennich.\0Vagisett einfach.\0" },
};

ccEvMsgData inuMsg2[7] = {
    { 0x100, 0, "Äh, ich bin, äh, Lottel, der\0Streuner-Grunty." },
    { 0x1, 0, "Ich, äh, geh halt hier spazieren." },
    { 0, 0, "Also, äh, lass mich jetzt in\0Ruhe, ja?\0\0\0" },
    { 0x1, 0, "Die Leute hier, die, äh, können\0sich nie so richtig locker machen." },
    { 0, 0, "Die, äh, die müssten mal...\0mal langsamer laufen,\0findest du nicht?\0" },
    { 0x1, 0, "Hast du, äh, schon mal was von\0Knochengrunty gehört?" },
    { 0, 0, "Echt? Na, na dann. Ach, egal.\0\0\0" },
};

ccEvMsgData inuMsg3[7] = {
    { 0x100, 0, "Ich bin Suzie, Streuner-Grunty.\0" },
    { 0x1, 0, "Ich finde diese Stadt toll.\0Warum, fragst du?" },
    { 0, 0, "Heh heh heh.. Das geht dich\0gar nichts an." },
    { 0x1, 0, "Hm...Sag mal, worauf\0glotzt du denn da so?" },
    { 0, 0, "Du kannst glotzen, wie du willst,\0aber mit dir tausche ich nichts." },
    { 0x1, 0, "Kennst du Wassergrunty?" },
    { 0, 0, "Nein? Na dann ist auch egal." },
};

ccEvMsgData chibiMsg[35] = {
    { 0x100, 0, "Papa! Ich hab Hunger, oink!" },
    { 0, 0, "Ich hab so einen Hunger, ich\0würd alles essen!\0\0" },
    { 0, 0, "Ich hab Hunger, oink! Gib mir was\0zu essen, oink!\0" },
    { 0x1, 0, "Ich will Pfefferminz, oink!" },
    { 0, 0, "Das wächst auf einem heißen\0rechteckigen Gesicht, oink!" },
    { 0x1, 0, "Ich will was Rohes,\0Scharfes, oink!" },
    { 0, 0, "Das wächst auf einer alten,\0verrückten Knarre, oink!" },
    { 0x1, 0, "Ich will was Saftiges, oink!" },
    { 0, 0, "Das wächst auf Rippen, die mal\0ein Meer waren, oink!" },
    { 0x1, 0, "Ich will was Süßes,\0Rundes, oink!" },
    { 0, 0, "Das wächst auf einem Krebs, oink!\0\0" },
    { 0x1, 0, "Ich will was Kaltes,\0Scharfes, oink!" },
    { 0, 0, "Das wächst auf einer\0Buddha-Statue, oink!" },
    { 0x1, 0, "Ich will was Kaltes,\0Süßes, oink!" },
    { 0, 0, "Das wächst auf einer eisig\0kalten Säule, oink!\0\0" },
    { 0x1, 0, "Ich will was Weißes und\0Scharfes, oink!" },
    { 0, 0, "Das wächst auf einer Mauer am\0Ende eines Irrgartens, oink!\0" },
    { 0x1, 0, "Ich will was richtig\0Süßes, oink!" },
    { 0, 0, "Das wächst auf einem großen\0Kokon, oink!" },
    { 0x1, 0, "Ich will was, das mich groß\0macht, oink!\0\0" },
    { 0, 0, "Das wächst im Schatten eines\0pilzförmigen Felsblocks, oink!\0" },
    { 0x1, 0, "Ich will was Lautes, oink!" },
    { 0, 0, "Das wächst auf einem spitzen\0Turm, oink!" },
    { 0x1, 0, "Ich will was Knuspriges und\0Süßes, oink!" },
    { 0, 0, "Das wächst tief im grünen\0Wald, oink!" },
    { 0x1, 0, "Ich will was richtig\0Bitteres, oink!" },
    { 0, 0, "Das wächst tief in einem dunklen\0Labyrinth, oink!" },
    { 0x1, 0, "Ich will was richtig\0Saures, oink!" },
    { 0, 0, "Das wächst tief in einer schicken\0Galerie, oink!\0" },
    { 0x1, 0, "Ich will was richtig\0Salziges, oink!" },
    { 0, 0, "Das wächst in einer richtig tiefen\0Höhle, oink!\0" },
    { 0x1, 0, "Ich will was, das nach Blut\0schmeckt, oink!" },
    { 0, 0, "Das wächst im Magen eines\0gruseligen Monsters, oink!" },
    { 0x1, 0, "Ich will was richtig\0Teures, oink!" },
    { 0, 0, "Etwas davon wächst in einer\0wichtigen Geschichte, oink!" },
};

ccEvMsgData chibiMsgB[35] = {
    { 0x100, 0, "Vater! Ich habe Hunger, oink!\0\0\0" },
    { 0, 0, "Ich hab so einen Hunger, ich würd\0alles essen!\0\0" },
    { 0, 0, "Ich hab Hunger, oink! Gib mir was\0zu essen, oink!\0" },
    { 0x1, 0, "Ich will ein paar Gruntbonbons,\0oink!" },
    { 0, 0, "Die wachsen auf einem heißen\0rechteckigen Gesicht, oink!" },
    { 0x1, 0, "Ich will Nachtzwiebeln, oink!\0\0\0" },
    { 0, 0, "Die wachsen bei einer alten,\0wunderlichen Waffe, oink!" },
    { 0x1, 0, "Ich will Schlangenkaktus, oink!\0" },
    { 0, 0, "Der wächst bei Rippen, die einmal\0ein Meer waren, oink!" },
    { 0x1, 0, "Ich will Oh No Melone, oink!\0\0" },
    { 0, 0, "Die wächst bei den Krebsen, oink!\0" },
    { 0x1, 0, "Ich will Cordyceps, oink!" },
    { 0, 0, "Das wächst bei einer großen\0Buddha-Statue, oink!\0\0" },
    { 0x1, 0, "Ich will Weiße Kirschen, oink!\0\0" },
    { 0, 0, "Die wachsen bei einer sehr kalten\0Säule, oink!\0\0" },
    { 0x1, 0, "Ich will Wurzelgemüse, oink!" },
    { 0, 0, "Das wächst bei einer Mauer am Ende\0eines Labyrinths, oink!" },
    { 0x1, 0, "Ich will La Kürbisse, oink!\0\0" },
    { 0, 0, "Die wachsen bei riesigen Kokons,\0oink!" },
    { 0x1, 0, "Ich will Pilze, oink!" },
    { 0, 0, "Die wachsen im Schatten von\0Pilzfelsen, oink!" },
    { 0x1, 0, "Ich will Mandragoras, oink!\0\0" },
    { 0, 0, "Die wachsen bei spitzen Türmen,\0oink!" },
    { 0x1, 0, "Ich will Ananas, oink!\0" },
    { 0, 0, "Die wächst tief in den grünen\0Wäldern, oink!" },
    { 0x1, 0, "Ich will Junge Eier, oink!" },
    { 0, 0, "Die wachsen tief in einem dunklen\0Labyrinth, oink!\0\0" },
    { 0x1, 0, "Ich will Bärkatzeneier, oink!\0\0\0" },
    { 0, 0, "Die wachsen tief in einer schicken\0Galerie, oink!" },
    { 0x1, 0, "Ich will Unsichtbare Eier, oink!" },
    { 0, 0, "Die wachsen in einer tiefen\0Höhle, oink!" },
    { 0x1, 0, "Ich will Blutige Eier, oink!\0\0" },
    { 0, 0, "Die wachsen im Magen eines ganz\0grausligen Monsters, oink!" },
    { 0x1, 0, "Ich will Goldene Eier, oink!\0\0" },
    { 0, 0, "Davon wachsen nur ganz ganz wenige\0in einer wichtigen Geschichte,\0oink!" },
};

ccEvMsgData pgEvoMsg[2] = {
    { 0x100, 0, "Huh!? Irgendwas ist da los!" },
    { 0x100, 0, "In dem Körper verändert sich\0irgendwas. Es verwandelt sich\0in einen Erwachsenen!" },
};

ccEvMsgData kusoKizokuMsg[16] = {
    { 0x100, 0, "Oh, mon ami! Brauchst du mich?\0\0" },
    { 0x1, 0, "Oh, mon ami! Danke! Deinetwegen\0bin ich ein Gentleman geworden.\0" },
    { 0x1, 0, "Als Dank für all dein liebevolles\0Tun möchte ich dir dies hier\0geben, mon ami!" },
    { 0x1, 0, "Du kannst mich damit rufen, wenn\0du im Feld bist, mon ami!" },
    { 0, 0, "Ich stehe tief in deiner Schuld,\0mon ami!" },
    { 0x1, 0, "Obwohl ich ein Gentleman bin,\0brauchen wir doch keine zwei Edlen\0Grunties in der Stadt." },
    { 0, 0, "Adieu! Vielen Dank, mon ami!" },
    { 0x1, 0, "Oh, mon ami! Möchtest du meine\0Schätze ertauschen?" },
    { 0, 0, "Wenn du mich verehrst, gibst du\0mir sicher was ganz Feines, oui?\0" },
    { 0, 0, "Mon ami! Mon ami! Hahaha!!!" },
    { 0x1, 0, "Oh, entschuldige...\0\0\0" },
    { 0, 0, "...Ich hab an Felzen gedacht...\0Und, wer bist du?" },
    { 0x1, 0, "Verglichen mit Marie Antoinette\0bist du ein Nichts. Du wirst ihr\0bis in alle Ewigkeit dienen." },
    { 0, 0, "Und mir auch! AHAHAHAHAHA!" },
    { 0x1, 0, "Oh, mon ami! Danke! Deinetwegen\0bin ich ein Gentleman geworden!\0" },
    { 0, 0, "Ich stehe tief in deiner Schuld,\0mon ami!" },
};

ccEvMsgData kusoIronMsg[13] = {
    { 0x100, 0, "Herr? Wie kann ich dienen, klirr?" },
    { 0x1, 0, "Oh, Herr! Vielen vielen Dank!\0Dank Euch bin ich jetzt erwachsen,\0klirr!" },
    { 0x1, 0, "Als Dank für alles\0nehmt dies von mir, klirr!" },
    { 0x1, 0, "So kannst du mich im Feld rufen,\0klirr!" },
    { 0, 0, "Ich stehe tief in Eurer Schuld,\0klirr!" },
    { 0x1, 0, "Obwohl ich jetzt erwachsen bin...\0Braucht diese Stadt doch keine\0zwei Eisengrunties, klirr!" },
    { 0, 0, "Danke klirr! Machs gut klirr!\0\0\0" },
    { 0, 0, "Herr, ich hab Euch vermisst klirr!\0Wollen wir was tauschen, klirr?" },
    { 0, 0, "Irgendwann will ich wieder mit\0Euch über das Feld laufen, klirr!\0" },
    { 0, 0, "Mein Herr...Mein Rücken ist\0kein Käfer, klirr!\0\0" },
    { 0, 0, "Oh Herr...Meine Rüstung ist vom\0meinem ehemaligen Herrn, klirr!\0" },
    { 0x1, 0, "Oh, Herr! Vielen vielen Dank!\0Dank Euch bin ich jetzt erwachsen,\0klirr!" },
    { 0, 0, "Ich stehe tief in Eurer Schuld,\0klirr!" },
};

ccEvMsgData poisonGusoMsg[15] = {
    { 0x100, 0, "Herr? Was gibt´s, rabbab?" },
    { 0x1, 0, "Oh, Herr! Vielen Dank, rabbab!\0Dank Euch bin ich jetzt erwachsen,\0rabbab!" },
    { 0x1, 0, "Als Dank für alles\0nehmt dies von mir, rabbab!\0\0" },
    { 0x1, 0, "Ihr könnt es benutzen, um mich\0im Feld zu rufen, rabbab!" },
    { 0, 0, "Ich stehe tief in Eurer Schuld,\0rabbab!" },
    { 0, 0, "Obwohl ich jetzt erwachsen bin...\0Brauchen wir doch keine zwei\0Giftgrunties in der Stadt, rabbab!" },
    { 0, 0, "Tschüss, rabbab! Vielen Dank,\0rabbab!" },
    { 0, 0, "Herr? Ihr seit heute so extrarot,\0rabbab! Wollen wir was tauschen,\0rabbab?\0" },
    { 0x1, 0, "Ich bin ganz allein, rabbab.\0Keiner will mein Freund sein,\0rabbab." },
    { 0, 0, "Ist denn keiner so wie ich,\0rabbab?\0\0" },
    { 0x1, 0, "Aber ich sehe und verstehe\0eine Menge, rabbab!\0\0" },
    { 0, 0, "Ich passe immer auf Euch auf,\0Herr, rabbab!" },
    { 0, 0, "Es wäre schön, wenn Ihr mehr mit\0mir reden würdet, rabbab...Herr,\0verachtet Ihr mich, rabbab?" },
    { 0x1, 0, "Oh, Herr! Danke, rabbab!\0Dank Euch bin ich jetzt erwachsen,\0rabbab!" },
    { 0, 0, "Ich stehe tief in Eurer Schuld,\0rabbab!" },
};

ccEvMsgData kusoBoneMsg[17] = {
    { 0x100, 0, "Herr? Worum geht´s, klapper!?\0\0\0" },
    { 0x1, 0, "Herr! Vielen Dank, klapper!\0Dank Euch bin ich jetzt erwachsen,\0klapper!" },
    { 0x1, 0, "Als Dank dafür will ich Euch\0dies hier geben, klapper!" },
    { 0x1, 0, "So kannst du mich im Feld rufen,\0klapper!" },
    { 0, 0, "Ich stehe tief in Eurer Schuld,\0klapper!" },
    { 0x1, 0, "Obwohl ich erwachsen bin, klapper,\0Braucht diese Stadt doch keine\0zwei Knochengrunties, klapper." },
    { 0, 0, "Tschüss, klapper! Danke, klapper!" },
    { 0, 0, "Ich gebe Euch einen teuren und\0feinen Gegenstand für einen dicken\0und leckeren, klapper!" },
    { 0, 0, "Meine Knochen sind voller Träume,\0klapper!" },
    { 0, 0, "Und wenn von mir nur Knochen\0bleiben, werden die Träume wahr,\0klapper! klapper?\0" },
    { 0, 0, "Egal was passiert, meine Knochen\0werde ich immer haben, klapper!" },
    { 0, 0, "Herr! Vielen Dank, klapper!\0Dank Euch bin ich jetzt erwachsen,\0\0" },
    { 0, 0, "Ich stehe tief in Eurer Schuld,\0klapper!]" },
    { 0, 0, "Wollen wir etwas tauschen,\0klapper?" },
    { 0, 0, "Ist das in Ordnung, klapper? Okay,\0klapper!" },
    { 0, 0, "Wollen wir noch mehr tauschen,\0klapper?" },
    { 0, 0, "Wir sollten wieder mal tauschen,\0klapper!" },
};

ccEvMsgData suneGusoMsg[18] = {
    { 0x100, 0, "Chef? Wass iss loss, zsss?" },
    { 0x1, 0, "Chef! Danke, zsss! Dank Euch bin\0ich jetzsss erwachsen, zsss!\0\0" },
    { 1, 0, "Alsss Dank für allesss will ich\0Euch diesss hier geben, zsss!" },
    { 0, 0, "Damit könnt Ihr mich auf dem Feld\0rufen, zsss!\0\0" },
    { 0, 0, "Ich mache gute Arbeit, zsss!" },
    { 0x1, 0, "Obwohl ich jetzt erwachsen bin,\0Braucht diese Stadt keine zwei\0Schlangengrunties, zsss!" },
    { 0, 0, "Tschüsss, zsss! Danke, zsss!" },
    { 0, 0, "Ich tausche meine schönen Güter\0gegen schöne Güter vom Chef, zsss!" },
    { 0, 0, "Ich bin ein kleiner Teufel, zsss!\0\0" },
    { 0, 0, "Wohin? Wir sollten zusammen gehen,\0zsss!\0" },
    { 0x1, 0, "Zsss..." },
    { 0, 0, "Zu laut, zsss? Ich kann nur ssso\0sprechen, zsss!" },
    { 0x1, 0, "Chef!! Danke, zsss! Dank Euch\0bin ich jetzt erwachsen, zsss!\0" },
    { 0, 0, "Ich mache gute Arbeit, zsss!" },
    { 0, 0, "Wollt Ihr was tauschen, zsss?\0\0\0" },
    { 0, 0, "In Ordnung, zsss? Okay, zsss!\0\0\0" },
    { 0, 0, "Noch mehr tauschen, zsss?" },
    { 0, 0, "Bisss bald, zsss!" },
};

ccEvMsgData kusoAquaMsg[19] = {
    { 0, 0, "Roter König? Braucht Ihr etwas,\0blubblub?" },
    { 0x1, 0, "Danke, Roter König, blubblub!\0Dank Euch bin ich jetzt erwachsen,\0blubblub!" },
    { 0x1, 0, "Als Dank für alles möchte ich Euch\0dies hier geben, blubblub!\0" },
    { 0x1, 0, "So kannst du mich im Feld rufen,\0blubblub!" },
    { 0, 0, "Ich stehe tief in Eurer Schuld,\0blubblub!" },
    { 0x1, 0, "Obwohl ich jetzt erwachsen bin,\0Braucht diese Stadt keine zwei\0Aquagrunties, blubblub!" },
    { 0, 0, "Tschüs, blubblub! Danke,\0blubblub!" },
    { 0, 0, "Tauschen wir den Gegenstand vom\0Roten König gegen den hier.\0blubblub!" },
    { 0, 0, "Mein Herz ist so rein, wie mein\0Körper, blubblub...\0\0" },
    { 0, 0, "Mein Leben wird nicht einfach wie\0Schaum davonfliegen, es wird wild,\0blubblub!" },
    { 0x1, 0, "Wellen...vor und zurück...\0vor und zurück...blubblub..." },
    { 0x1, 0, "...das will ich nicht." },
    { 0, 0, "Ich gehe, wann ich will, blubblub!\0\0" },
    { 0x1, 0, "Danke, Roter König, blubblub!\0Dank Euch bin ich jetzt erwachsen,\0blubblub!" },
    { 0, 0, "Ich stehe tief in Eurer Schuld,\0blubblub!" },
    { 0, 0, "Was wollt Ihr tauschen? Blubblub?" },
    { 0, 0, "Ist das in Ordnung, blubblub?\0Okay, blubblub!" },
    { 0, 0, "Noch mehr tauschen, blubblub?\0\0\0" },
    { 0, 0, "Lass uns das noch mal machen,\0blubblub!\0\0" },
};

ccEvMsgData kusoMilkMsg[17] = {
    { 0x100, 0, "Oh, worum geht´s, Liebling%9%A?\0" },
    { 0x1, 0, "Liebling! Vielen Dank%9%A! Danke\0bin ich jetzt erwachsen%9%A!" },
    { 0x1, 0, "Jetzt kann ich endlich die Liebe\0erwidern%9%A! Nimm dies%9%A!" },
    { 0x1, 0, "Oh, damit kannst du mich auf dem\0Feld anrufen%9%A!" },
    { 0, 0, "Oh, ich werde mich revanchieren,\0gut revanchieren%9%A!" },
    { 0x1, 0, "Obwohl ich jetzt erwachsen bin,\0Brauchen wir doch keine zwei\0Milchgrunties hier! Danke%9%A." },
    { 0, 0, "Aber wir sehen uns wieder%9%A.\0\0" },
    { 0, 0, "Oh, möchtest du gern etwas\0tauschen, Liebling%9%A?" },
    { 0, 0, "Liebling, ich liebe dich!! Hee hee\0hee...%9%A.\0\0" },
    { 0, 0, "Liebling, wenn du mich betrügst,\0schlag ich dich mit der super-\0mega-atomaren Quetsche! Klar%9%A?!" },
    { 0, 0, "Liebling, lass uns ausgehen,\0ja%9%A? Oh, ich würde überall\0mit dir hingehen, Liebling%9%A." },
    { 0x1, 0, "Liebling! Vielen Dank%9%A! Danke\0bin ich jetzt erwachsen%9%A!" },
    { 0, 0, "Oh, ich werde mich revanchieren,\0gut revanchieren%9%A!" },
    { 0, 0, "Oh, was sollen wir tauschen%9%A?\0" },
    { 0, 0, "Ist das in Ordnung%9%A? Okay%9%A!" },
    { 0, 0, "Willst du noch mehr tauschen%9%A?\0" },
    { 0, 0, "Oh, dann nächstes Mal%9%A!" },
};

ccEvMsgData kusoRockerMsg[17] = {
    { 0, 0, "Baby! Was brauchst du?" },
    { 0x1, 0, "Danke, Baby! Dank dir\0bin ich jetzt groß, Baby!\0" },
    { 0x1, 0, "Obwohl ich nur ein Kind aus den\0Slums bin, du warst gut zu mir!\0Bitte nimm dies von mir, Baby!" },
    { 0x1, 0, "Damit kannst du mich jederzeit auf\0dem Feld anrufen, Baby!" },
    { 0, 0, "Samstag Nacht kannst du\0mich nicht mehr halten, Baby!\0" },
    { 0x1, 0, "Obwohl ich jetzt groß bin...\0Baby, brauchen wir doch keine\0zwei Steingrunties hier, Baby!" },
    { 0, 0, "Tschüss, Baby! Mein süßes Baby!\0\0" },
    { 0, 0, "Sollen wir meine brennende\0Seele gegen was Heißes von\0dir tauschen, Baby?" },
    { 0, 0, "Was richtig Heißes, Baby..." },
    { 0, 0, "Ich verbrenne, Baby..." },
    { 0, 0, "Ich fang so richtig Feuer, Baby..." },
    { 0x1, 0, "Danke, Baby! Dank dir\0bin ich jetzt groß, Baby!\0" },
    { 0, 0, "Samstag Nacht kannst du\0mich nicht mehr halten, Baby!\0" },
    { 0, 0, "Was willst du tauschen, Baby?\0\0\0" },
    { 0, 0, "Ist das in Ordnung, Baby?\0Okay, Baby!\0\0\0" },
    { 0, 0, "Willst du noch mehr tauschen,\0Baby?" },
    { 0, 0, "Bis zum nächsten Mal, Baby!!" },
};

ccEvMsgData kusoWoodMsg[22] = {
    { 0x100, 0, "Heh heh! Kann ich dir wat helfen?" },
    { 0x1, 0, "Heh heh! Danke sehr! Fühl mich\0wie´n neuer Mensch!\0\0" },
    { 0x1, 0, "Als Dank für deine Güte will ich\0dir das hier geben." },
    { 0x1, 0, "Damit kannst du mich auf dem Feld\0anrufen." },
    { 0, 0, "Schon in Ordnung, ein alter Mann\0will seine Schulden begleichen.\0" },
    { 0x1, 0, "Es ist eine Schande...aber in\0dieser Stadt wird wohl kein neuer\0Waldgrunty gebraucht...hah!?" },
    { 0, 0, "Bis dann! Hab Dank..." },
    { 0, 0, "Sogar Kauze wie ich finden\0\"seltenen Gegenstände\".\0Willst du einen davon zum Tausch?" },
    { 0x1, 0, "Ich weiß..." },
    { 0, 0, "Ich weiß verdammt gut, wie viele\0Abenteuer du bestanden hast." },
    { 0x1, 0, "Du..." },
    { 0x1, 0, "Du bist das Spiegelbild\0meines Sohnes!\0\0\0" },
    { 0x1, 0, "Heh heh heh...\0\0" },
    { 0, 0, "Ich habe gelogen. Vergib mir!\0\0\0" },
    { 0x1, 0, "Als wäre...dieser alte Mann...\0von dir erschaffen worden..." },
    { 0, 0, "Ich werde dir doch wohl kaum\0deine Bitte abschlagen können." },
    { 0x1, 0, "Heh heh! Danke sehr! Fühl mich\0wie´n neuer Mensch!\0\0" },
    { 0, 0, "Schon in Ordnung, ein alter Mann\0will seine Schulden begleichen.\0" },
    { 0, 0, "Hmmm...welchen willst du haben?\0" },
    { 0, 0, "Den da? Gut, in Ordnung!\0" },
    { 0, 0, "Willst du noch mehr tauschen?\0\0\0" },
    { 0, 0, "Dann beim nächsten Mal!!" },
};

ccEvMsgData kiteSelfTalk[2] = {
    { 0x100, "#0", "(Macht null Sinn, hier zu sein...)" },
    { 0x100, "#0", "(Ich hab´n schlechtes Gefühl.\0Lassen wir´s lieber erstmal sein.)" },
};

ccEvMsgData bearMsg_00[1] = {
    { 0x100, 0, "Hmm? Willst du was von diesem\0alten Kerl?" },
};

ccEvMsgData bearMsg_01[1] = {
    { 0, 0, "Oh, tut mir Leid. Das ist nur das\0Geschwafel eines alten Mannes.\0Also, bis später." },
};

ccEvMsgData bearMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData bearMsg_03[2] = {
    { 0x1, 0, "Jetzt wo wir nicht mehr PK können,\0ist die Welt viel friedlicher..." },
    { 0, 0, "Vorher gab es PK... Das Schlimmste\0war, als die Crimsonritter sich\0aufgelöst haben..." },
};

ccEvMsgData bearMsg_04[2] = {
    { 0x1, 0, "Bei Problemem helfe ich dir.\0Nein, es ist wohl eher der Alte,\0der nicht mehr weiterkommt..." },
    { 0, 0, "Sorry, es geht um die echte Welt.\0Mein Abgabetermin naht...hmmm..." },
};

ccEvMsgData bearMsg_05[2] = {
    { 0x1, 0, "Ich frage mich, was Tsukasa wohl\0gerade macht.\0\0" },
    { 0, 0, "Oh...den Spieler kenn ich.\0Tja, es ist eine ganze Menge\0passiert..." },
};

ccEvMsgData bearMsg_06[2] = {
    { 0x1, 0, "Wo du schon mal da bist, warum\0tauschst du nicht was mit mir?\0" },
    { 0, 0, "Ich bin schon ziemlich lange hier,\0ich hab´n paar gute Sachen.\0\0" },
};

ccEvMsgData bearMsg_07[2] = {
    { 0x1, 0, "In dieser Welt bin ich kein\0gieriger Geschäftsmann...\0sondern ein Mann des Schwertes.\0" },
    { 0, 0, "Eigentlich ist es Realitätsflucht,\0aber deswegen finde ich diese\0Welt so genial." },
};

ccEvMsgData bearMsg_08[2] = {
    { 0x1, 0, "Ich rekapituliere, was los war.\0Wir hätten genausogut von einer\0Welle verschluckt werden können..." },
    { 0, 0, "Der Alte redet mit sich selbst.\0Lass dich nicht stören." },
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
    { 0x100, 0, "Hi! Ich bin Mimiru!" },
};

ccEvMsgData mimiruMsg_01[2] = {
    { 0x1, 0, "Oh, tut mir Leid. Neue Mail.\0Wir reden später.\0\0" },
    { 0, 0, "Was? Ändern wir den Treffpunkt\0etwa schon wieder?!\0\0" },
};

ccEvMsgData mimiruMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData mimiruMsg_03[1] = {
    { 0, 0, "Dein Freund sieht aus wie ich. Ich\0hätte wohl lebendigere Farben\0nehmen für meinen Charakter nehmen" },
};

ccEvMsgData mimiruMsg_04[2] = {
    { 0x1, 0, "sollen... Yeah. \0A-20 verfolgt immer noch ihren\0geisteskranken Plan." },
    { 0, 0, "Oder?\0\0\0" },
};

ccEvMsgData mimiruMsg_05[2] = {
    { 0x1, 0, "Sieht nicht so gut aus,\0die Stadt ist ja total im\0Arsch...oh, aber das..." },
    { 0, 0, "...woher kommt das? Oh, sorry.\0Kümmer dich nicht um mich." },
};

ccEvMsgData mimiruMsg_06[1] = {
    { 0, 0, "Es gibt ein Gerücht, dass ein\0Hantel-Monster hier herumgelaufen\0sein soll... stimmt das?" },
};

ccEvMsgData mimiruMsg_07[1] = {
    { 0, 0, "Ich spiele dieses Spiel schon ewig\0Ich sehe nicht danach aus.\0Ich hatte nur Langeweile..." },
};

ccEvMsgData mimiruMsg_08[1] = {
    { 0, 0, "Wenn du ständig spielst, kannst du\0irgendwann nicht mehr ausloggen!" },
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
    { 0x100, 0, "Was ist los!? Ich bin Crim, der\0Rote Donner? Was willst du?" },
};

ccEvMsgData crimMsg_01[1] = {
    { 0, 0, "Okay! Sind wir fertig? Ich hab\0viel zu tun in letzter Zeit..." },
};

ccEvMsgData crimMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData crimMsg_03[1] = {
    { 0, 0, "Ich hasse diese Ticks. Hast du\0eine heiße Seele?\0\0" },
};

ccEvMsgData crimMsg_04[2] = {
    { 0x1, 0, "Die Leute haben alle Probleme\0mit ihrer Angst...aber die Antwort\0findest du in deinem Herzen." },
    { 0, 0, "Höre auf dich...höre auf dein Herz\0und auf deine Seele, und du\0kriegst deine Antwort!" },
};

ccEvMsgData crimMsg_05[2] = {
    { 0x1, 0, "\"Nashan. Wenn du die Wahrheit\0erfahren möchtest, dann musst du\0sie auch akzeptieren.\"" },
    { 0, 0, "...mein eigener kleiner Zauber.\0Ich sehe etwas Großes\0in deinen Augen!" },
};

ccEvMsgData crimMsg_06[1] = {
    { 0, 0, "Kennst du Steingrunty? Er hat eine\0genauso heiße Seele wie ich!\0" },
};

ccEvMsgData crimMsg_07[2] = {
    { 0x1, 0, "Schätze, ihr seid die Typen, die \0wir weggekickt haben..." },
    { 0, 0, "Sieht so aus, als wär´s vorbei...\0Jetzt können wir das Spiel\0einfach genießen!" },
};

ccEvMsgData crimMsg_08[1] = {
    { 0, 0, "\"The World\" ist ein Spiel!\0Man muss es auch genießen!" },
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
    { 0x100, 0, "Heh heh..." },
};

ccEvMsgData a20Msg_01[1] = {
    { 0, 0, "Ich hab gleich eine Verabredung.\0Ich muss weg. Hoffentlich sterbe\0ich diesmal nicht..." },
};

ccEvMsgData a20Msg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData a20Msg_03[2] = {
    { 0x1, 0, "Ich renne immer nur weg, deshalb\0steigt mein Level nicht..." },
    { 0, 0, "Aber in den einfachen Gebieten\0wird es langsam langweilig." },
};

ccEvMsgData a20Msg_04[1] = {
    { 0, 0, "Ich suche Leute, die mitkommen,\0aber wenn sie hören, wohin ich\0gehe, dann wollen sie nicht mehr." },
};

ccEvMsgData a20Msg_05[1] = {
    { 0, 0, "A-3 sucht immer noch den\0Goldgrunty. Ist wahrscheinlich\0sauer, dass ich einen hab..." },
};

ccEvMsgData a20Msg_06[1] = {
    { 0, 0, "Ich glaube, ich bin gewachsen,\0aber vielleicht bilde ich´s mir\0auch nur ein." },
};

ccEvMsgData a20Msg_07[1] = {
    { 0, 0, "Willst du was mit mir tauschen?\0Aber nicht den Goldgrunty!" },
};

ccEvMsgData a20Msg_08[1] = {
    { 0, 0, "Die Leute in meiner Klasse spielen\0jetzt mit mir, obwohl mein Level\0sich gar nicht geändert hat >_<" },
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
    { 0x100, 0, "Oh, du bist der Freund von\0sis...öh äh...hallo.\0" },
};

ccEvMsgData kazMsg_01[1] = {
    { 0, 0, "Sag sis nichts davon, was ich\0gesagt habe! Sie ist schrecklich,\0wenn sie genervt ist~! :)" },
};

ccEvMsgData kazMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData kazMsg_03[2] = {
    { 0x1, 0, "Sie hat mir meinen Terminal\0weggenommen. Jetzt muss ich\0immer ins Internetcafé..." },
    { 0, 0, "Sie wird wild und meint: \"Sieh dir\0doch an, was passiert ist!\"\0...aber spielen findet sie okay.\0" },
};

ccEvMsgData kazMsg_04[2] = {
    { 0x1, 0, "In letzter Zeit redet sis nur noch\0über dich...Ihr wart da und da und\0bla bla bla und so weiter..." },
    { 0, 0, "............\0............\0Pass für mich auf Sis auf... :)" },
};

ccEvMsgData kazMsg_05[2] = {
    { 0x1, 0, "Aber wie kannst du Sis\0nur ertragen?" },
    { 0, 0, "Wenn sie nicht meine Schwester\0wär, würd ich gar nichts mit ihr\0zu tun haben wollen... :)" },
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
    { 0x100, 0, "Oh, du bist´s! Vielen Dank!" },
};

ccEvMsgData siegMsg_01[1] = {
    { 0, 0, "Bestimmt levelt Balmung gerade\0wieder hoch! Kann ich gehen?" },
};

ccEvMsgData siegMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData siegMsg_03[2] = {
    { 0x1, 0, "Balmung ist stärker geworden, als\0ich geschlafen habe..." },
    { 0, 0, "Aber ich hol das noch auf!\0Ist traurig, wenn das Schwert\0besser ist als man selbst! :-)" },
};

ccEvMsgData siegMsg_04[2] = {
    { 0x1, 0, "Bei Mai entschuldigen muss ich\0mich auch noch. Siekonnte nicht\0für den Geigenwettbewerb üben." },
    { 0, 0, "Aber ihr geht´s bestimmt gut!\0Wenn sie damit fertig ist, dann\0spielen wir das Spiel zusammen!" },
};

ccEvMsgData siegMsg_05[2] = {
    { 0x1, 0, "Ich will Edajima meine Freundin\0vorstellen. Ich suche ihn,\0wenn ich mich das nächste Mal" },
    { 0, 0, "mit Mai einlogge. Immerhin war\0er es, der mir geholfen hat, bevor\0ich mit ihr ausgegangen bin..." },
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
    { 0x100, 0, "Willst du mitmachen beim\0Alle Gegenstände-Wettbewerb?" },
    { 0x1, 0, "Du kannst dich hier für\0den Wettbewerb eintragen.\0\0" },
    { 0x1, 0, "Wenn du die Gegenstand-Liste\0öffnest, werden alle Gegenstände,\0auch gelagerte, eingeloggt." },
    { 0, 0, "Du kannst dich in jeder Stadt\0eintragen lassen.\0" },
};

ccEvMsgData* registMsg[5] = {
    registMsg_00,
    registMsg_00,
    registMsg_00,
    registMsg_00,
    registMsg_00,
};

ccEvMsgData registCompleteMsg[3] = {
    { 0x1, 0, "Glückwunsch! Du hast den\0Wettbewerb vollendet.\0\0" },
    { 0x1, 0, "Es war ein schwerer Weg. Vielen\0Dank für die Hilfe. Du hast viel\0Zeit mit diesem Spiel verbracht." },
    { 0, 0, "CC Corp. möchte dir zum Dank\0diese besonderen Gegenstände\0geben." },
};
