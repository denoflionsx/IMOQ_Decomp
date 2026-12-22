#line 2 "include/german/source/menumsg_text.inc"
// Menu labels, help and warnings; an embedded \0 splits lines

char* personalMenuHelp[10] = {
    "Einen verwendbaren Skill\0auswählen.\0\0\0",
    "Gegenstand im Besitz auswählen.\0\0\0",
    "Schlüsselgegenstand im Besitz \0auswählen.\0\0",
    "Gegenstand im Besitz wergwerfen.\0\0\0",
    "Charakter-Status einsehen.\0\0\0",
    "Ausrüstung wechseln.\0\0\0",
    "Gruppe mit Spielern gründen,\0die ihre Adressen gegeben haben.\0\0",
    "Aus dem Feld in die Stadt\0zurückkehren.\0\0\0",
    "Ausloggen und in The World\0Einlog-Bildschirm zurückkehren.\0\0",
    "Informationen zum aktuellen\0Gebiet.\0\0\0",
};

char* optionMenuHelp[8] = {
    "Controllereinstellungen ändern.\0\0\0",
    "Vibration AN/AUS.\0\0\0",
    "Bildschirmposition anpassen.\0\0\0",
    "Toneinstellungen ändern.\0\0\0",
    "Datenentzug-Demo AN/AUS.\0\0\0",
    "Stimmen AN/AUS.\0\0\0",
    "Dialogbox in Filmen AN/AUS.\0\0",
    "Spiel beenden und zum\0Titelbildschirm zurückkehren.\0\0",
};

char* resetMenuInfo[2] = {
    "#YBeenden#W und zum #YTitelbildschirm#W\0zurückkehren.\0\0\0",
    "#YNicht gespeicherte Daten gehen\0#Yverloren.#W Weiter?\0\0",
};

char* vibrationMenuInfo[2] = {
    "Vibration ist #YAN#W.\0\0\0",
    "Vibration ist #YAUS#W.\0\0\0",
};

char* datadrainDemoMenuInfo[2] = {
    "Demo läuft während Datenentzug.\0\0\0",
    "Kein Demo während Datenentzug.\0\0",
};

// Second line of the controller help, shown under ctrlMenuHelp
char* ctrlMenuCameraHelp[4] = {
    "",
    "Kameradrehung ist das Gegenteil von A-1.",
    "",
    "Kameradrehung ist das Gegenteil von B-1.",
};

char* ctrlMenuHelp[4] = {
    "Aktuelle Einstellungen: #YA-1#W.",
    "Aktuelle Einstellungen: #YA-2#W.",
    "Aktuelle Einstellungen: #YB-1#W.",
    "Aktuelle Einstellungen: #YB-2#W.",
};

char* voiceMenuInfo[2] = {
    "Stimmen sind in #Yenglisch#W.\0\0\0",
    "Stimmen sind in #Yjapanisch#W.\0\0\0",
};

char* strwinMenuInfo[2] = {
    "Dialogbox ist #YAN#W.\0\0\0",
    "Dialogbox ist #YAUS#W.\0\0\0",
};

char* ctrlMenuStr = "A-1             A-2             B-1             B-2           ";

char* soundMenuStr = "GesamtlautstärkeHGM-Lautstärke  SE-Lautstärke   Output          Mono            Stereo          ";

char* ctrlMenuStrBtn = " Persönl. Menü   Chat-Menü       Aktion/Ausf.    Abbrechen       Optionen        Kartenmodus    ";

char* ctrlMenuStrCam = " Reinzoomen      Rauszoomen     Drehen          Ansicht ändern  Zurücksetzen    ";

char* ctrlMenuStrMov = " Spieler bew.    Menüauswahl    ";

char* dialogDefault = "OK              Abbrechen ";

char* dialogOnOff = "AN              AUS             ";

char* dialogVoice = "englisch        japanisch       ";

char* chatMenuStr = "Skills!\0Erste Hilfe!\0Schwächen!\0Stärken!\0Keine Skills verwenden!\0Angriff!\0Magie!\0Geist-Okarina verwenden!\0Operation Wunder-Kampf\0Operation Unions-Kampf\0Operation Folge Mir\0Operation Erholung\0Ziel zuweisen\0Skill zuweisen\0Zusammensetzen\0Standby\0Alle sammeln!\0Aufteilen!\0Ausrüstung\0";

char* chatMenuTag = "Skill-Verwendung\0Strategie       \0Mitglieder      \0";

char* chatMenuHelp[19] = {
    "Sowohl magische als auch physische\0Skills in diesem Kampf einsetzen.\0(Ohne Skills Gegenstände nutzen.)\0",
    "Recovery-Skills verwenden.\0(Ohne Skills Gegenstände nutzen.)\0\0",
    "Schwächen-Skills auf Gegner anwenden.\0(Ohne Skills Gegenstände nutzen.)\0\0",
    "Stärken-Skills auf Freunde\0anwenden.\0(Ohne Skills Gegenstände nutzen.)\0",
    "Keine Skills, Gegenstände verwenden.\0\0\0",
    "Physische Angriffe in diesem Kampf\0einsetzen\0\0",
    "Magische Angriffe in diesem Kampf\0einsetzen\0(Ohne Skills Gegenstände nutzen.)\0",
    "Geist-Okarina verwenden.\0\0\0",
    "Nächsten Gegner angreifen.\0Keine Skills, Gegenstände verwenden.\0\0",
    "Alle den gleichen Gegner angreifen.\0Keine Skills, Gegenstände verwenden.\0\0",
    "Versammeln, in Formation bewegen.\0Nahe Gegner angreifen.\0Keine Skills, Gegenstände verwenden.\0",
    "Nicht bewegen und sich erholen.\0\0\0",
    "Ziel zum angreifen auswählen\0\0",
    "ZU verwendenden Skill auswählen.\0\0\0",
    "alle versammeln.\0\0\0",
    "Freunde sind auf sich\0allein gestellt.\0\0\0",
    "Mitglied zum kommandieren\0auswählen.\0\0\0",
    "Ausrüstung des gewählten\0Gruppenmitglieds auswählen.\0\0",
    "Recovery-Skills verwenden.\0(Ohne Skills Gegenstände nutzen.)\0\0",
};

char* chatMenuWarn[3] = {
    "Kein anwendbarer Skill vorhanden.\0\0\0",
    "Ausrüstung kann nicht gewechselt\0werden, solange Skills angewendet\0werden.\0\0",
    "Ausrüstung kann nicht gewechselt\0werden.\0\0\0",
};

char* chatActionStr[1] = {
    ", \0 angreifen!\0 dich selbst \0 auf \0 verwenden!\0Alle: \0\0 weiter!\0 warten!\0erste Hilfe!!\0",
};

char* skillMenuTag = "Angriff         \0Magie           \0Erholung        \0Stärken         \0Schwächen       \0Datenentzug     \0";

char* skillMenuHelp[4] = {
    "In der Stadt können keine\0Skills verwendet werden.\0\0\0",
    "Nicht genug SP.\0\0\0",
    "Ich habe es versprochen.\0Ich kann das nicht benutzen.\0\0",
    "Datenentzug kann nicht angewendet werden.\0\0\0",
};

char* itemMenuTag = "Gegenstände     \0Rollen          \0Bücher          \0Schätze         \0Ausrüstung      \0Schlüsselgegens.\0";

char* impItemMenuTag = "Ereignisgegens. \0Grunty-Nahrung  \0Viruskern       \0Buch der 1000   \0";

char* itemMenuHelp[10] = {
    "Gegenstand kann nicht\0verwendet werden.\0\0\0",
    "Gegenstand kann nicht in der Stadt\0verwendet werden.\0\0\0",
    "Gegenstand kann nur im\0Feld verwendet werden.\0\0",
    "Gegenstand kann nur im\0Dungeon verwendet werden.\0\0",
    "Gegenstand kann hier nicht\0verwendet werden.\0\0\0",
    "Gegenstand kann nicht im Kampf\0verwendet werden.\0\0\0",
    "Wie viele sollen weggeworfen\0werden?\0\0\0",
    " wegwerfen.\0\0\0",
    "Gegenstand kann nur\0in der Stadt verwendet werden.\0\0",
    "Zurück ins Feld.\0\0\0",
};

char* targetMenuInfo = "Zu verwendendes Ziel auswählen \0.\0\0";

char* targetMenuWarn = "Kein Ziel in Reichweite.\0\0\0";

char* targetMenuDrainWarn = "Datenentzug nicht möglich!\0#YSCHUTZ GEBROCHEN#W muss auf \0Gegner angewendet werden!\0\0";

char* dataDrainWarn = "#YVirus-Infektion#W ausgebreitet!\0#YDatenentzug außer Kontrolle!#W\0Alle haben ihre #YLP und SP erholt#W!\0#YPhysischer Angriff#W außer Betrieb!\0#YPhysische Abwehr#W außer Betrieb!\0#YPhysische Geneuigkeit#W außer Betrieb!\0#YMagischer Angriff#W außer Betrieb!\0#YMagische Abwehr#W außer Betrieb!\0#YMagische Genauigkeit#W außer Betrieb!\0#YDuk Lei#W wurde gezaubert!\0#YSuvi Lei#W wurde gezaubert!\0#YDek Do#W wurde gezaubert!\0#YMiu Lei#W wurde gezaubert!\0#YRanki Lei#W wurde gezaubert!\0#YMumyn Lei#W wurde gezaubert!\0#YMaj Lei#W wurde gezaubert!\0#YDuk Lei#W wurde auf alle gezaubert!\0#YSuvi Lei#W wurde auf alle gezaubert!\0#YDek Do#W wurde auf alle gezaubert!\0#YMiu Lei#W wurde auf alle gezaubert!\0#YRanki Lei#W wurde auf alle gezaubert!\0#YMumyn Lei#W wurde auf alle gezaubert!\0#YMaj Lei#W wurde auf alle gezaubert!\0#YLP werden entzogen #W von allen!\0#YSP werden entzogen #W von allen!\0#Y200 ERF#W verloren!\0#Y400 ERF#W verloren!\0#Y600 ERF#W verloren!\0#Y800 ERF#W verloren!\0#Y1000 ERF#W verloren!\0Alle #YLP und SP sind auf 1#W!\0 ist verschwunden!\0#RSYSTEMFEHLER#W\0Aber nichts ist passiert.\0";

char* dataDrainEvolutionStr[11][4] = {
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "#GRyu Buch I#W wurde\0von dem Armreif erzeugt.\0\0", "#GRyu Buch I#W wurde zur Liste der\0#YSchlüsselgegenstände#W hinzugefügt.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "#GRyu Buch II#W wurde\0von dem Armreif erzeugt.\0\0", "#GRyu Buch II#W wurde zur Liste der\0#YSchlüsselgegenstände#W hinzugefügt.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "#GRyu Buch III#W wurde\0von dem Armreif erzeugt.\0\0", "#GRyu Buch III#W wurde zur Liste der\0#YSchlüsselgegenstände#W hinzugefügt.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "#GRyu Buch IV#W wurde\0von dem Armreif erzeugt.\0\0", "#GRyu Buch IV#W wurde zur Liste der\0#YSchlüsselgegenstände#W hinzugefügt.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "#GRyu Buch V#W wurde\0von dem Armreif erzeugt.\0\0", "#GRyu Buch V#W wurde zur Liste der\0#YSchlüsselgegenstände#W hinzugefügt.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "#GRyu Buch VI#W wurde\0von dem Armreif erzeugt.\0\0", "#GRyu Buch VI#W wurde zur Liste der\0#YSchlüsselgegenstände#W hinzugefügt.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "#GRyu Buch VII#W wurde\0von dem Armreif erzeugt.\0\0", "#GRyu Buch VII#W wurde zur Liste der\0#YSchlüsselgegenstände#W hinzugefügt.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "#GRyu Buch VIII#W wurde\0von dem Armreif erzeugt.\0\0", "#GRyu Buch VIII#W wurde zur Liste der\0#YSchlüsselgegenstände#W hinzugefügt.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Armreif durch Buch der 1000\0verbessert!\0\0\0", "Der #YEntzugsbogen#W kann jetzt\0verwendet werden.\0\0\0", "Verwendung durch Auswahl von\0#YDatenentzug#W im Skill-Menü.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Neue Verbesserung durch\0das Buch der 1000!\0\0\0", "#Y2128 Entzug#W kann jetzt\0verwendet werden.\0\0\0", "Verwendung durch Auswahl von\0#YDatenentzug#W im Skill-Menü.\0\0" },
    { "!!!!!\0Der Armreif leuchtet... !!!\0\0", "Ultimative Verbesserung durch\0das Buch der 1000!\0\0\0", "#YEntzug-Herz#W kann jetzt\0verwendet werden.\0\0\0", "Verwendung durch Auswahl von\0#YDatenentzug#W im Skill-Menü.\0\0" },
};

char* statusBeffStr[5] = {
    "Zusätzlicher Effekt im Kampf\0Mögliche Chance, dem Gegner\0LP zu entziehen.\0Lebensentzug\0",
    "Zusätzlicher Effekt im Kampf\0Mögliche Chance, dem Gegner\0SP zu entziehen.\0Skillentzug\0",
    "Zusätzlicher Effekt im Kampf\0Mögliche Chance auf doppelten\0Schaden.\0Krit. Treffer\0",
    "Zusätzlicher Effekt im Kampf\0Mögliche Chance, den Gegner dem\0Tode nahe zu bringen.\0Tod\0",
    "Zusätzlicher Effekt im Kampf\0Mögliche Chance, von gegnerischen\0Angriffen keinen Schaden zu nehmen.\0Kein Schaden",
};

char* statusMenuStr[6] = {
    "Level           ERF             Geld            Klasse          ",
    "Physisch:       Magisch:        Angriff         Abwehr          Genauigkeit     Ausweichen      Andere:         ",
    "Skills:         ",
    "Zus. Effekte:   ",
    "Ausrüstung:     ",
    "Gegenstände     ",
};

char* statusClassStr = "Twin Blade\0Blademaster\0Heavy Blade\0Heavy Axeman\0Long Arm\0Wavemaster\0";

char* statusMenuHelp[5][15] = {
    { "Ausgerüstete Waffe\0%6-Taste: Waffenstatus einsehen.\0", "Ausgerüsteter Kopfschutz\0%6-Taste: Rüstungsstatus einsehen.\0", "Ausgerüsteter Körperschutz\0%6-Taste: Rüstungsstatus einsehen.\0", "Ausgerüsteter Handschutz\0%6-Taste: Rüstungsstatus einsehen.\0", "Ausgerüsteter Beinschutz\0%6-Taste: Rüstungsstatus einsehen.\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Angriffskraft.\0\0", "Verteidige dich gegen die Angriffe\0des Gegners.\0", "Angriffsgenauigkeit.\0\0", "Weiche gegnerischen Angriffen aus.\0\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Magische Kraft.\0\0", "Verteidige dich gegen die Magie\0des Gegners.\0", "Magiegenauigkeit.\0\0", "Weiche gegnerischer Magie aus.\0\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Beinflusst des Erdelements\0Angriff und Verteidigung.\0", "Beinflusst des Wasserelements\0Angriff und Verteidigung.\0", "Beinflusst des Feuerelements\0Angriff und Verteidigung.\0", "Beinflusst des Waldelements\0Angriff und Verteidigung.\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Beinflusst des Donnerelements\0Angriff und Verteidigung.\0", "Beinflusst des Dunkelheitelements\0Angriff und Verteidigung.\0", "Verhindert Fluch, Schlaf, Charme,\0Verwirrung und magische Schwäche.\0", "Verhindert Gift, Lähmung, Verlangs.,\0physische und elementare Schwäche.\0" },
    { "%6-Taste: Status einsehen.\0\0", "\x81\x7E-Taste: Ausrüstung wechseln.\0%6-Taste: Status einsehen.\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Angriffskraft.\0\0", "Verteidige dich gegen die Angriffe\0des Gegners.\0", "Angriffsgenauigkeit.\0\0", "Ausweichen von gegnerischen\0Angriffe.\0" },
};

char* equipChangeStr[5] = {
    "Ausgerüstete Waffe:             Verfügbare Waffe:               ",
    "Ausg. Kopfschutz:               Verfügbarer Kopfschutz:         ",
    "Ausg. Körperschutz:             Verfügb. Körperschutz:          ",
    "Ausg. Handschutz:               Verfügbare Handschutz:          ",
    "Ausg. Beinschutz:               Verfügbarer Beinschutz:         ",
};

// Unused
char* equipMenuHelp[5];

char* equipMenuWarn[2] = {
    "Kann nicht mehr als 40\0Gegenstände fassen. Ausrüstung\0kann nicht gewechselt werden.\0",
    "Kann nicht mehr als 99 Stück\0dieses Gegenstandes fassen.\0kann nicht gewechselt werden.\0",
};

char* partyMenuHelp[3] = {
    "Spieler mit Mitgliedsadresse\0zur Gruppe hinzufügen.\0\0",
    "Mitglied aus Gruppe entfernen.\0\0\0",
    "Gruppe auflösen und sich von\0allen Mitgliedern trennen.\0\0",
};

char* partyMenuWarn[5] = {
    "Gruppen können nur in der Stadt\0gegründet werden.\0\0",
    "Befehl kann nicht verwendet werden,\0wenn man nicht in einer Gruppe ist.\0\0",
    "Nur 3 Mitglieder pro Gruppe.\0Aktuelles Mitglied durch \"Entfernen\" \0oder \"Auflösen\" ausschließen.\0",
    "Keine Mitglieder für die Gruppe\0vorhanden.\0\0",
    "Keine Antwort auf die\0Flash Mail.\0Spieler ist nicht in The World.\0",
};

char* partyInMenuInfo[2] = {
    " Zur Gruppe \0 hinzufügen.\0\0",
    "Gruppenmitglied wird gerufen.\0Bitte warten.\0\0",
};

char* partyOutMenuInfo[2] = {
    " Aus Gruppe \0 entfernen.\0\0",
    "Alle Mitglieder entfernen.\0\0",
};

char* gateoutMenuInfo = "Zur Stadt zurückkehren.\0\0\0";

char* logoutMenuInfo = "Ausloggen und zum\0Log IN-Bildschirm zurükkehren.\0\0\0";

char* inBattleMenuWarn = "Kann nicht während dem Kampf\0verwendet werden.\0\0\0";

char* getItemMenuStr = "Du hast jetzt \0Du hast schon 99 Stück von \0Nur 40 verschiedene Gegenstände möglich.\0Gegen anderen Gegenstand tauschen?\0 wurde aufgegeben \0 wurde wegwerfen\0 die Mitgliedsadresse von \0#W wurde der Wortliste hinzugefügt.\0Es wird den #YSchlüsselgegenständen#W hinzug.\0Du hast jetzt \0aufgeben\0Wegwerfen \0und #W einpacken\0";

char* getTrapMenuStr = "Falle ausgelöst!\0Kritischer Schaden durch #YExplosion#W!\0#YGiftgas#W-Schlag!\0#YFluchgas#W-Schlag!\0Aber nichts ist passiert.\0";

char* getSkillMenuStr = "Received effects of #Y";

char* timeIdolMenuHelp[4] = {
    "#YNicht in der Rangliste#W\0\0\0",
    "#YPlatziert#W\0\0\0",
    "Neuer \0 #WRekord.\0Neuen Rang erhalten:\0",
    "Aktuelle Zeit: #R\0\0\0",
};

char* timeIdolMenuStr = "#YErster Platz\0#YZweiter Platz\0#YDritter Platz\0#YVierter Platz\0#YFünfter Platz\0#YOberster Meister#W.\0#YHyperfalke#W.\0#YSchallhabicht#W.\0#YMachwolf#W.\0#YFurioser Tiger#W.\0";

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
    "Diese Quelle fühlt sich merkwürdig\0an. Vielleicht sollte ich eine Waffe\0oder einen Gegenstand hineinwerfen.\0",
    "Du hast nichts zum Hineinwerfen.\0\0\0",
    "#W hineinwerfen?\0\0\0",
    " #Wwurde hineingeworfen.\0\0\0",
    "Hast du eine Goldaxt verloren?\0Oder war es eine Silberaxt?\0\0",
    "Eine Goldaxt, meinst du?\0\0\0",
    "Eine Silberaxt, meinst du?\0\0\0",
    "Was? Keins von beiden?\0\0\0",
    "Hmmm...\0\0\0",
    "Mal sehen... dann war es das hier?\0\0\0",
    "Unter uns...\0\0\0",
    "Mit einer Waffe dieses Levels\0kann ich nichts anfangen.\0\0",
    "Gehe zu einem schwierigeren\0 Level, und frage Großvater.\0\0",
    "Nimm zum Trost das hier...\0\0\0",
    "Bis zum nächsten Mal.\0Machs gut...\0\0",
    "Hast du eine Goldaxt fallen\0lassen? Oder war es eine\0Silberaxt?\0\0",
    "Eine Goldaxt, meinst du?\0\0\0",
    "Eine Silberaxt, meinst du?\0\0\0",
    "Was? Keins von beiden?\0\0\0",
    "Hmmm...\0\0\0",
    "Mal sehen... dann war es das hier?\0\0\0",
    "Unter uns...\0\0\0",
    "Mit einer Waffe dieses Levels\0kann ich nichts anfangen.\0\0",
    "Du musst zu einer Quelle\0auf einem stärkeren Server gehen.\0\0",
    "Nimm zum Trost das hier...\0\0\0",
    "See you later, alligator...\0\0\0",
    "Bravo! Dieser Gegenstand ist viel\0besser als vorher.\0",
    "Er scheint sich in etwas\0stärkeres verwandelt zu haben.\0\0",
    "Hmm... ist dieser Gegenstand\0etwa schwächer geworden?\0\0",
};

char* fountainMenuStr = "Keine           Goldaxt         Silberaxt       ";

char* fountainNameStr = "Monsieur Lv. 1\0Monsieur Lv. 2\0Monsieur Lv. 3\0Monsieur Lv. 4\0Monsieur Lv. 5\0Großvater Lv. 1\0Großvater Lv. 2\0Großvater Lv. 3\0Großvater Lv. 4\0Großvater Lv. 5\0";

char* breederMenuStr = "Über Grunties   \0Über Nahrung    \0Über Zucht      \0Flaggen-Rennen  \0Rangliste       \0";

char* breedingMenuStr = "Größe           Körpergeruch    Rebell          Brutalität      Intelligenz     Reinheit        ";

char* breedingMenuHelp[2] = {
    "Keine Nahrung vorhanden.\0\0",
    "Stück  geben.\0\0",
};

char* tradeMenuStr = "%9%A%9%A%9%A%9%A        Zustimmen       ";

char* tradeMenuHelp[7] = {
    "Bitte Gegenstand aus der\0Liste des Händlers auswählen.\0\0",
    "Gegenstand zum Handeln auswählen.\0Du kannst handeln, wenn das Wort\0\"Zustimmen\" aufleuchtet.\0",
    "Zu diesen Konditionen handeln?\0\0\0",
    "Keine Gegenstände zum handeln vorhanden.\0\0\0",
    "Du kannst nicht handeln, weil du\0das Limit von 40 verschiedenen\0Gegenständen überschreiten würdest.\0\0",
    "Du kannst nicht handeln, weil du\0das Limit von 99 Gegenständen des\0gleichen Typs erreicht hast.\0",
    "Verzeihung, ich habe keine\0Gegenstände mehr.\0\0\0",
};

char* presentMenuHelp[6] = {
    "Zu gebende Anzahl wählen.\0\0\0",
    " Stück \0 geben.\0\0\0",
    "Keine Gegenstände können gegeben werden.\0\0",
    " hat \0 erhalten.\0\0\0",
    " mit \0 ausgerüstet.\0\0\0",
    " hat  verwendet.\0\0",
};

char* shopStr = "Geld            Besitz          Lagern          Einpacken       Gelagert        Geben           Wergwerfen      ";

char* sellMenuHelp[2] = {
    "Wieviele willst du verkaufen?\0\0\0",
    "Verkauf: \0 #Wfür \0GM.\0",
};

char* buyMenuHelp[5] = {
    "Wie viele willst du kaufen?\0\0\0",
    "Kauf: \0 #Wfür \0GM.\0",
    "Nicht genug Geld.\0\0\0",
    "Du kannst nicht kaufen, weil du\0das Limit von 40 verschiedenen\0Gegenständen überschreiten würdest.\0",
    "Du kannst nicht kaufen, weil du\0das Limit von 99 Gegenständen des\0gleichen Typs erreicht hast.\0",
};

char* itemDepositMenuHelp[4] = {
    "Wie viele willst du lagern?\0\0\0",
    " Stück \0 werden gelagert.\0\0\0",
    "Du kannst nur 99 verschiedene\0Gegenstände lagern.\0\0",
    "Du hast schon 99 Stück\0dieses Gegenstandes.\0\0",
};

char* itemDrawMenuHelp[4] = {
    "Wie viele willst du einpacken?\0\0\0",
    " Stück \0 werden eingepackt.\0\0\0",
    "Du kannst nicht einpacken, weil du\0das Limit von 40 verschiedenen\0Gegenständen überschreiten würdest.\0",
    "Du kannst nicht einpacken, weil du\0das Limit von 99 Gegenständen des\0gleichen Typs erreicht hast.\0",
};

char* recordMenuStr = "Steckplatz 1    Steckplatz 2    Nicht benutzt   Daten           MEMORY CARD-    ";

char* clearFlagStr[4] = {
    "Du hast nun eine Datenflagge für\0.hack//INFECTION.\0Speichern?\0",
    "Du hast nun eine Datenflagge für\0.hack//MUTATION.\0Speichern?\0",
    "Du hast nun eine Datenflagge für\0.hack//OUTBREAK.\0Speichern?\0",
    "Du hast nun eine Datenflagge für\0.hack//QUARANTINE.\0Speichern?\0",
};

char* gateMenuHelp[5] = {
    "Zufällig kombinieren, um\0Schlüsselwort zu formen.\0\0\0",
    "Schlüsselwort eingeben.\0\0\0",
    "Wortliste von Ereignissen.\0\0\0",
    "Verlauf der zufälligen und\0eingegebenen Schlüsselwörter.\0\0",
    "Stadt (Server) wechseln.\0\0\0",
};

char* gtNewInfo[3] = {
    "Wort für Teil A auswählen.\0\0",
    "Wort für Teil B auswählen.\0\0",
    "Wort für Teil C auswählen.\0\0",
};

char* gtHackInfo = "#RGESCHÜTZT#W\0Du kannst dieses Gebiet nicht\0per Warp betreten.";

char* gtMenuInfo = "Warp nach";

char* gtNewStr0 = "Warp            \0Abbrechen       \0Kampflevel:     \0Element:        \0Erde            \0Wasser          \0Feuer           \0Holz            \0Donner          \0Dunkelheit      \0";

char* gtNewStr1[12] = {
    "Feldtyp",
    "Dungeon",
    "Wetter",
    "Erdgeschoss",
    "Strukturen",
    "Gebietslevel",
    "Monster",
    "Gegenstände",
    "Magische Portale",
    "Teil A",
    "Teil B",
    "Teil C",
};

char* gtTownMenuStr = " \x83\xA2 Server\0 \x83\xA6 Server\0 \x83\xA9 Server\0 \x83\xB0 Server\0 \x83\xB6 Server\0";

char* gtTownMenuHelp[5] = {
    "Warp zum Root Town des \x83\xA2 Servers,\0Aqua Capital Mac Anu.\0\0",
    "Warp zum Root Town des \x83\xA6 Servers,\0Highland City Dun Loireag.\0\0",
    "Warp zum Root Town des \x83\xA9 Servers,\0Cultural City Carmina Gadelica.\0\0",
    "Warp zum Root Town des \x83\xB0 Servers,\0Aerial City Fort Ouph.\0\0",
    "Warp zum Root Town des \x83\xB6 Servers,\0Relic City Lia Fail.\0\0",
};

char* serverStr = "\x83\xA2\0\x83\xA6\0\x83\xA9\0\x83\xB0\0\x83\xB6\0";

char* gtHackStr = "Drehen          Hinzuf./Abzieh. Ausführen       Abbrechen       ";

char* gtTownMenuWarn = "Es wurden keine Server\0registriert.\0\0";

char* gtListMenuWarn = "Es wurden keine Gebietscodes\0registriert.\0\0";

// Unused
char* addAreaCodeStr;

char* deadInfo = "Kann nicht verwendet werden, wenn tot.\0\0";

char* showMapInfo = "Feen untersuchen die Karten.\0\0";

char* statusUpStr = "erhöht um \0gesenkt um \0Physischer Angriff \0Physische Abwehr \0Physische Genauigkeit \0Physisches Ausweichen \0Magischer Angriff \0Magische Abwehr \0Magische Genauigkeit \0Magische Ausweichen \0Erdelement \0Wasserelement \0Feuerelement \0Waldelement \0Donnerelement \0Dunkelheitelement \0LP \0SP \0";

char* trapDischargeStr = "Falle entschärft.\0\0";

char* puccigusoCallWarnStr = "Keine Grunties die gerufen werden\0können auf diesem Server.\0\0";

char* puccigusoCallHelpStr = "Bitte Grunty auswählen,\0der gerufen werden soll.\0\0";

char* installWarnStr = "#RINSTALLATIONS-FEHLER#W\0Es ist verboten, Charakter-Daten\0zu überschreiben.\0";

char* tpcTalkStr = "Ich tausche \0 #Wgegen \0\0";

char* helpStr[4] = {
    ": Reden",
    ": Angreifen",
    ": Untersuchen",
    ": Zerstören",
};

char* cheatHpStr = "01*#4>67%:";

char* newMailStr = " Neue E-Mail.      ";

char* kyviaStatusStr = "Physische Tol.\0MagischeTol.\0Erd-Tol.\0Wasser-Tol.\0Feuer-Tol.t\0Wald-Tol.\0Donner-Tol.\0Dunkelh.-Tol.\0Hohe Abwehr\0";

char* pgRaceMenuHelp[8] = {
    "Es kostet 100 GM, teilzunhmen.\0Weiter?\0\0",
    "Ich warte auf die Harausforderung,\0wenn du wiederkommst.\0\0",
    "Leider hast du nicht\0genug Geld, um teilzunehmen.  I\0Ich warte, dass du mich wieder herausforderst.\0",
    "Grunty auswählen\0\0",
    "Rennen mit diesem Grunty starten?\0\0\0",
    "Rennen pausiert\0\0\0",
    "Willst du aufhören?\0\0\0",
    "Dein letzter Rekord war\0:\0:\0",
};

char* dialogPgRace = "Weiter          Beenden         ";

char* pgRaceStatusStr[4] = {
    "Rangliste       1. Platz        2. Platz        3. Platz        ",
    ":",
    "Geschw.         Beschl.         Drehung         ",
    "%8 %5 %6 %9%A        ",
};

char* itemCompleteMenuStr = "Waffen          Rüstung         Gegenstände     Schlüsselgegens.";

char* itemCompleteMenuHelp[4] = {
    "Keine Gegenstände zum eintragen\0vorhanden.\0\0",
    " deiner Gegenstände wurden in\0die Liste deines Besitzes eingetragen.\0\0",
    " deiner Gegenstände wurden in\0die Liste des Elfen Hafens eingetragen.\0\0",
    "Number of items registered:\0#Y more items need to be registered\0to complete the list.\0",
};

char* itemCompleteMenuTag[4] = {
    "Twin Blade      \0Blademaster     \0Heavy Blade     \0Heavy Axeman    \0Long Arm        \0Wavemaster      ",
    "Kopf            \0Körper          \0Hand            \0Bein            \0                \0                ",
    "Gegenstände     \0Rollen          \0Schätze         \0                \0                \0                ",
    "Grunty-Nahrung  \0Viruskern       \0                \0                \0                \0                ",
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
    "verwende dieses Schlüsselwort,\0um direkt zum Net-Slum zu warpen.\0\0\0",
    "Gebiet wurde durch Orca enthüllt.\0Für Anfänger.\0\0",
    "Gebiet wurde durch Black Rose enthüllt.\0Sehr verdächtig...\0\0",
    "Gebiet aus der E-Mail von\0ROY@BANDAI. Entdecke das Geheimnis\0der Aerial Fleet!\0",
    "Gebiet, geposted im Board,\0wo die Mädchengestalt\0gesehen wurde.\0",
    "Gebiet aus Mias Mail.\0Soll alleine kommen.\0\0",
    "Gebiet ist als \"Geschütztes Gebiet\"\0bekannt, sagt eine Nachricht auf \0dem Board.\0\0",
    "Gebiet, geposted im Board,\0wo die Mädchengestalt\0gesehen wurde.\0",
    "Gebiet, in das Elk eingeladen hat.\0\0\0",
    "Von Mistral enthülltes Gebiet.\0Den Gerüchten nach gefährlich.\0\0",
    "Gebiet, dass durch BlackRoses\0Untersuchung entdeckt wurde.\0\0",
    "Von Bob enthülltes Gebiet.\0\0\0",
    "Von Linda enthülltes Gebiet.\0\0\0",
    "Gebiet, dass dazu bestimmt wurde,\0Alfs Freund zu treffen, der vermisst wird,\0und von BlackRose kontaktiert wurde.\0",
    "Gebiet, in dem Megs Freund vermisst wird.\0Es wurde vom Board gelöscht,\0aber Helba hat dir eine E-Mail geschickt.\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Erste Runde\0",
    "Gebiet für Anfänger,\0laut Board.\0\0",
    "Gebiet, in dem du von Piros\0gebeten wurdest, Zeuge zu sein,\0wenn er das Monster besiegt.\0",
    "Gebiet in dem der Erholungs-Gegenstand\0zum Heilen von Piros versteckt ist.\0\0",
    "Laut dem Board ist hier\0das Kotetsuschwert zu finden.\0\0",
    "Schlüsselwort aus Gardenias\0Fan Club-Nachricht.\0\0",
    "Gebiet, in das Gardenia eingeladen hat.\0\0\0",
    "Laut dem Board ist hier\0die Spiralschneide zu finden.\0\0",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Zweite Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Dritte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Vierte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Fünfte Runde\0",
    "Schlüsselwort aus anonymer E-Mail.\0Könnte zu Informationen über die \0komatösen Spieler führen...\0",
    "Gebiet, geposted im Board,\0wo die Mädchengestalt\0gesehen wurde.\0",
    "Neues geschütztes Gebiet,\0laut Board.\0\0",
    "ZU untersuchendes Gebiet,\0wie von Lios gefordert. Daten-\0verschmutzung breitet sich aus.\0",
    "Gebiet aus Auras E-Mail.\0Ist sie hier?\0\0",
    "Gebiet aus Lindas E-Mail.\0Balmung kam hierher,\0als er Orcas Spur folgte.\0",
    "Laut 01 ist Wiseman, der Informationen\0über den Epithaph der Dämmerung hat,\0in diesem Gebiet.\0",
    "Gebiet mit Funkenschwert. Tausche\0es mit Wisemann gegen Info\0über den Epithaph der Dämmerung.\0",
    "Gebiet, geposted im Board,\0in dem eine mystreriöse Gestalt gesichtet\0wurde.\0\0",
    "Gebiet, das v durch wandernden KI-\0Plaid enthüllt wurde.\0Der Netz-Slum scheint hier zu sein...\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Sechste Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Siebte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Achte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Neunte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Zehnte Runde\0",
    "Gebiet aus der Diskussion auf dem Board.\0Nuke Usagimaru Show wird aufgeführt.\0\0",
    "Gebiet, zu dem Marlo\0#0 angewiesen hat,\0alleine zu kommen.\0\0",
    "Laut der Diskussion auf dem Board\0wird im Stockwerk B1 des Dungeons\0ein Tausch-Treffen stattfinden.\0",
    "Gebiet aus Piros E-Mail.\0Die Katze, die ihn leiden ließ,\0ist hier.\0",
    "Gebiet, in das Gardenia eingeladen hat.\0\0\0",
    "Gebiet, in das Sanjuro eingeladen hat.\0Hier gibt es gute Schwerter.\0\0",
    "Laut dem Board ist hier\0Level 10 Vine zu finden.\0Scheint jedoch ein Scherz zu sein...\0",
    "Gebiet, in das Moonstone eingeladen hat.\0\0\0",
    "Gebiet aus der E-Mail von\0RIKA@BANDAI. Ergründe das\0Rätsel hinter Aerial City!\0",
    "Dummy\0\0\0",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Laut dem Board hat Orca\0dieses Gebiet untersucht.\0\0",
    "Gebiet das von Helba gewählt wurde.\0Um sie zu treffen musst du alleine\0kommen.",
    "Laut Helbas Nachforschungen, vergrößert \0sich die Kapazität dieses Gebiets.\0Vielleicht eine der 8 Phasen.\0",
    "Gebiet, das Lios untersucht\0haben möchte.\0Datenverschmutzung breitet sich aus.\0",
    "Der Viruskern muss ohne Datenentzug\0gewonnen werden, um\0Hilfe von Lios zu erhalten.\0",
    "Aus einer Nachricht auf dem Board\0als verfluchtes Gebiet bekannt.\0\0",
    "Gebiet, geposted im Board,\0wo ein mysteriöser Raum gesichtet wurde.\0\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Elfte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Zwölfte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Dreizehnte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Vierzehnte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Fünfzehnte Runde\0",
    "Gebiet, in das Nuke Usagimaru eingeladen\0hat.",
    "Schlüsselwort aus dem Board.\0Das Nekro-Auge, nach dem Marlo sucht,\0scheint hier zu sein.\0",
    "Gebiet aus Rachels E-Mail\0über die Gegenstands-Lieferung.\0Der Kunde wartet im Dungeon.\0",
    "Gebiet, das Piros enthüllt hat. Ein\0seltener Gegenstand erscheint, wenn\0du im Dungeon einen Zauber sprichst...\0",
    "Gebiet, in das Gardenia eingeladen hat.\0\0\0",
    "Gebiet, in das Sanjuro eingeladen hat.\0Meister-Schwertquiz-Dungeon\0liegt hier.\0",
    "Gebiet, in das Moonstone eingeladen hat.\0Mondmesser ist hier versteckt.\0\0",
    "Schlüsselwort aus dem Board.\0Terajima Ryoko wartet auf\0Hilfe.\0",
    "Gebiet aus der E-Mail von\0RIKA@BANDAI. Ergründe das\0Rätsel der Schwebenden Kreatur!\0",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Gebiet, das Lios untersucht\0haben möchte.\0\0",
    "Gebiet, das von Spiritas enthüllt wurde,\0einem Bewohner des Netz-Slums.\0Es gibt einen mysteriösen Raum.\0",
    "Laut Wisemans Plan ist dieses Gebiet\0zum Besiegen der Welle mit dem\0Impfungs-Programm bestimmt.\0",
    "Gebiet, das von Jinn enthüllt wurde,\0einem Bewohner des Netz-Slums.\0\0",
    "Gebiet, das von Sconk enthüllt wurde,\0einem Bewohner des Netz-Slums.\0\0",
    "Gebiet, das von Culhwch enthüllt wurde,\0einem Bewohner des Netz-Slums.\0\0",
    "Gebiet, das von Jinn enthüllt wurde,\0einem Bewohner des Netz-Slums.\0\0",
    "Laut Helba wurde in diesem Gebiet\0ein plötzlicher Datenanstieg festgestellt.\0\0",
    "Gebiet, das von Tartarga enthüllt wurde,\0einem Bewohner des Netz-Slums.\0Die wandernde KI Harald kam hierher.\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Sechzehnte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Siebzehnte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Achtzehnte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Neunzehnte Runde\0",
    "Gebiet, in dem der Goldgoblin\0zum Fangen herausgefordert hat.\0Zwanzigste Runde\0",
    "Gebiet, in das Moonstone eingeladen hat.\0\0\0",
    "Gebiet, in das Marlo eingeladen hat.\0\0\0",
    "Gebiet mit Job-Angebot\0von Rachels Rettungsdienst.\0\0",
    "Gebiet, in das Piros eingeladenn hat,\0um einen bösen Spieler zu besiegen.\0\0",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Es könnte einen versteckten Gegenstand\0geben.",
    "Schlüsselwort aus dem Board.\0Bär und Mimiru treffen sich hier.\0\0",
    "Schlüsselwort aus dem Board.\0Eine rote Wand wurde hier gesichtet.\0\0",
    "Schlüsselwort aus dem Board.\0Ein Spieler ruft nach Subaru.\0Wird sie erscheinen?\0",
    "Gebiet, in das Terajima Ryoko eingeladen\0hat. Dort ist ein interessanter\0Gegenstand.\0\0",
    "Gebiet, in das sowohle BlackRose\0als auch Terajima Ryoko eingeladen\0haben. Die Schae gefällt mir nicht...\0",
    "Schlüsselwort aus Auras E-Mail.\0Ein neues leben wird bald in diesem\0Gebiet geboren werden.\0",
    "Platzhaltermeldung\0\0\0",
    "Platzhaltermeldung\0\0\0",
    "Platzhaltermeldung\0\0\0",
    "Platzhaltermeldung\0\0\0",
    "Platzhaltermeldung\0\0\0",
    "Platzhaltermeldung\0\0\0",
    "Platzhaltermeldung\0\0\0",
};

char* epitaphStr0X[1] = {
    "Es ist unlesbar.\0\0\0",
};
