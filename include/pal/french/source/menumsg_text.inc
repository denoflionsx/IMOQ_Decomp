#line 2 "include/french/source/menumsg_text.inc"
// Menu labels, help and warnings; an embedded \0 splits lines

char* personalMenuHelp[10] = {
    "Sélectionne un don utilisable.\0\0\0",
    "Sélectionne un objet possédé.\0\0\0",
    "Sélectionne un objet-clé possédé.\0\0",
    "Abandonner un objet possédé.\0\0\0",
    "Statut du personnage.\0\0\0",
    "Changer équipement.\0\0\0",
    "Forme un groupe avec les joueurs\0qui ont donné leurs adresses.\0\0",
    "Retourne du champ à la ville.\0\0\0",
    "Délogge et retourne à The World\0Ecran de log.\0\0",
    "Informations sur la zone.\0\0\0",
};

char* optionMenuHelp[8] = {
    "Règle la manette.\0\0\0",
    "Active/Désactive la fonction\0vibration.\0\0\0",
    "Ajuste la position de l'écran.\0\0\0",
    "Règle le son.\0\0\0",
    "Active/Désactive la démo\0Pompe données.\0\0\0",
    "Fonction voiceover.\0\0\0",
    "Active/Désactive les boîtes de\0dialogues.\0\0",
    "Quitte la partie et retourne à\0l'écran titre.\0\0",
};

char* resetMenuInfo[2] = {
    "#YQuitte#W et retourne à\0#Yl'écran titre#W.\0\0\0",
    "#YLes données non sauvegardées#W\0#Yseront perdues.#W Continuer ?\0\0",
};

char* vibrationMenuInfo[2] = {
    "Vibration #Yactivée#W.\0\0\0",
    "Vibration #Ydésactivée#W.\0\0\0",
};

char* datadrainDemoMenuInfo[2] = {
    "Démo active pendant\0Pompage données.\0\0\0",
    "Démo inactive pendant\0Pompage données.\0\0",
};

// Second line of the controller help, shown under ctrlMenuHelp
char* ctrlMenuCameraHelp[4] = {
    "",
    "Rotation caméra face à A-1.",
    "",
    "Rotation caméra face à B-1.",
};

char* ctrlMenuHelp[4] = {
    "Réglages actuels : #YA-1#W.",
    "Réglages actuels : #YA-2#W.",
    "Réglages actuels : #YB-1#W.",
    "Réglages actuels : #YB-2#W.",
};

char* voiceMenuInfo[2] = {
    "Voiceover sur #Yanglais#W.\0\0\0",
    "Voiceover sur #Yjaponais#W.\0\0\0",
};

char* strwinMenuInfo[2] = {
    "Boîte de dialogue #Yactivée#W.\0\0\0",
    "Boîte de dialogue #Ydésactivée#W.\0\0\0",
};

char* ctrlMenuStr = "A-1             A-2             B-1             B-2             ";

char* soundMenuStr = "Volume princ.   Volume MdF      Volume ES       Sortie          Mono            Stéréo          ";

char* ctrlMenuStrBtn = "Menu personnel  Menu Chat       Action/Exécuter Annuler         Options         Mode Carte        ";

char* ctrlMenuStrCam = "Zoomer          Dézoomer        Pivoter         Changer vue     Réinitialiser           ";

char* ctrlMenuStrMov = "Déplacer joueur Sélection menu  ";

char* dialogDefault = "OK              Annuler          ";

char* dialogOnOff = "Activée         Désactivée      ";

char* dialogVoice = "Anglais         Japonais        ";

char* chatMenuStr = "Dons !\0" "1ers secours !\0Affaiblissez !\0Renforcez !\0N'utilisez pas de dons !\0Attaquez !\0Magique !\0Utilisez Ocarina lutin !\0Opération Super Combat\0Opération Combat Union\0Opération Suis-moi\0Opération Guérison\0Désignez cible\0Désignez un don\0Rassemblez\0Halte !\0Réunion !\0Dispersion !\0Ch. équipement\0";

char* chatMenuTag = "Utilis. don   \0Stratégie     \0Membres       \0";

char* chatMenuHelp[19] = {
    "Utilisez des dons d'attaque phy-\0sique et magique dans ce combat.\0(Si pas de don, utilisez objets.)\0",
    "Utilisez des dons de guérison.\0(Si pas de don, utilisez objets.)\0\0",
    "Utilisez des dons d'affaiblissement\0sur les ennemis.\0(Si pas de don, utilisez objets.)\0\0",
    "Utilisez des dons de renfort sur\0les alliés.\0(Si pas de don, utilisez objets.)\0",
    "N'utilisez ni dons ni objets.\0\0\0",
    "Utilisez des dons physiques dans\0ce combat.\0\0",
    "Utilisez des dons magiques dans\0ce combat.\0(Si pas de don, utilisez objets.)\0",
    "Utilisez l'Ocarina lutin.\0\0\0",
    "Attaquez l'ennemi le plus proche.\0N'utilisez ni dons ni objets.\0\0",
    "Tout le monde sur le même ennemi.\0N'utilisez ni dons ni objets.\0\0",
    "Déplacez-vous en formation.\0Attaquez les ennemis proches.\0N'utilisez ni dons ni objets.\0",
    "Ne bougez pas et guérissez.\0\0\0",
    "Choisissez une cible à attaquer.\0\0",
    "Choisissez le don à utiliser.\0\0\0",
    "Rassemblez tout le monde.\0\0\0",
    "Les alliés seront seuls.\0\0\0",
    "Sélectionnez le membre que vous\0voulez commander.\0\0\0",
    "Changez l'équipement du membre\0du groupe sélectionné.\0\0",
    "Utilisez des dons de guérison.\0(Si pas de don, utilisez objets.)\0\0",
};

char* chatMenuWarn[3] = {
    "Vous n'avez pas de don à utiliser.\0\0\0",
    "L'équipement ne peut être changé\0pendant l'utilisation de dons.\0\0",
    "Changement équipement impossible.\0\0\0",
};

char* chatActionStr[1] = {
    ", \0attaque \0toi !\0 sur \0utilise \0Tout le monde, \0\0 allez !\0 halte !\0" "1ers secours !\0 !\0",
};

char* skillMenuTag = "Attaque       \0Magique       \0Guérison      \0Renforcez     \0Affaiblissez  \0Pompe données \0";

char* skillMenuHelp[4] = {
    "Dons inutilisables en ville.\0\0\0",
    "PD insuffisants.\0\0\0",
    "J'ai promis.\0Je ne peux l'utiliser.\0\0",
    "Pompage données inutilisable.\0\0\0",
};

char* itemMenuTag = "Objets        \0Parchemins    \0Livres        \0Trésors       \0Equipements   \0Objets-clés   \0";

char* impItemMenuTag = "Objet épreuve \0Bouffe Grunty \0Ame virus     \0Livre de 1000 \0";

char* itemMenuHelp[10] = {
    "Objet inutilisable.\0\0\0",
    "Objet inutilisable en ville.\0\0\0",
    "Objet utilisable uniquement dans\0les champs.\0\0",
    "Objet utilisable uniquement dans\0les donjons.\0\0",
    "Objet utilisable uniquement ici.\0\0\0",
    "Inutilisable en combat.\0\0\0",
    "Combien veux-tu en abandonner ?\0\0\0",
    "Abandonner \0\0\0",
    "Objet utilisable uniquement\0dans les villes.\0\0",
    "Retourner au champ.\0\0\0",
};

char* targetMenuInfo = "Sélectionner la cible à utiliser \0.\0\0";

char* targetMenuWarn = "Pas de cible à portée.\0\0\0";

char* targetMenuDrainWarn = "Pompage données impossible !\0#YINFILTRATION#W ennemi obligatoire !\0\0";

char* dataDrainWarn = "#YInfection virale#W répandue !\0#YPompage données incontrôlé !#W\0Tout le monde #Yregagne PV et PD#W !\0#YAttaque physique#W en baisse !\0#YDéfense physique#W en baisse !\0#YPrécision physique#W en baisse !\0#YAttaque magique#W en baisse !\0#YDéfense magique#W en baisse !\0#YPrécision magique#W en baisse !\0#YDuk Lei#W lancé !\0#YSuvi Lei#W lancé !\0#YDek Do#W lancé !\0#YMiu Lei#W lancé !\0#YRanki Lei#W lancé !\0#YMumyn Lei#W lancé !\0#YMaj Lei#W lancé !\0#YDuk Lei#W lancé sur tous !\0#YSuvi Lei#W lancé sur tous !\0#YDek Do#W lancé sur tous !\0#YMiu Lei#W lancé sur tous !\0#YRanki Lei#W lancé sur tous !\0#YMumyn Lei#W lancé sur tous !\0#YMaj Lei#W lancé sur tous !\0#YPV pompés#W sur tous !\0#YPD pompés#W sur tous !\0#Y200 EXP#W perdus !\0#Y400 EXP#W perdus !\0#Y600 EXP#W perdus !\0#Y800 EXP#W perdus !\0#Y1000 EXP#W perdus !\0Tout le monde à #Y1 PV et 1 PD#W!\0 a disparu !\0#RERREUR SYSTEME#W\0Mais rien ne s'est produit.\0";

char* dataDrainEvolutionStr[11][4] = {
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0Livre de 1000 !\0\0\0", "#GLivre Ryu I#W généré\0par le bracelet.\0\0", "#GLivre Ryu I#W ajouté à\0la liste #Yobjets-clés#W .\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0Livre de 1000 !\0\0\0", "#GLivre Ryu II#W généré\0par le bracelet.\0\0", "#GLivre Ryu II#W ajouté à\0la liste #Yobjets-clés#W .\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0Livre de 1000 !\0\0\0", "#GLivre Ryu III#W généré\0par le bracelet.\0\0", "#GLivre Ryu III#W ajouté à\0la liste #Yobjets-clés#W .\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0Livre de 1000 !\0\0\0", "#GLivre Ryu IV#W généré\0par le bracelet.\0\0", "#GLivre Ryu IV#W ajouté à\0la liste #Yobjets-clés#W .\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0Livre de 1000 !\0\0\0", "#GLivre Ryu V#W généré\0par le bracelet.\0\0", "#GLivre Ryu V#W ajouté à\0la liste #Yobjets-clés#W .\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0Livre de 1000 !\0\0\0", "#GLivre Ryu VI#W généré\0par le bracelet.\0\0", "#GLivre Ryu VI#W ajouté à\0la liste #Yobjets-clés#W .\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0\0\0", "#GLivre Ryu VII#W généré\0par le bracelet.\0\0", "#GLivre Ryu VII#W ajouté à\0la liste #Yobjets-clés#W.\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0\0\0", "#GLivre Ryu VIII#W généré\0par le bracelet.\0\0", "#GLivre Ryu VIII#W ajouté à\0la liste #Yobjets-clés#W.\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Bracelet amélioré par\0\0\0", "#YMulti-pompe#W utilisable.\0\0\0", "Disponible dans l'option\0#YPompe données#W du menu Dons.\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Nouvelle amélioration par\0Livre de 1000 !\0\0\0", "#YPompe 2128#W utilisable.\0\0\0", "Disponible dans l'option\0#YPompe données#W du menu Dons.\0\0" },
    { "!!!!\0Le bracelet brille...!!!\0\0", "Amélioration finale par\0Livre de 1000 !\0\0\0", "#YPompe cœur#W utilisable.\0\0\0", "Disponible dans l'option\0#YPompe données#W du menu Dons.\0\0" },
};

char* statusBeffStr[5] = {
    "Effet suppl. pdt le combat\0Possibilité de pomper les\0PV de l'adversaire.\0Pompe vie\0",
    "Effet suppl. pdt le combat\0Possibilité de pomper les\0PD de l'adversaire.\0Pompe dons\0",
    "Effet suppl. pdt le combat\0Possibilité d'infliger double\0dégâts.\0Coup critique\0",
    "Effet suppl. pdt le combat\0Possibilité de mettre l'adversaire\0en état critique.\0Mort\0",
    "Effet suppl. pdt le combat\0Possibilité de ne recevoir\0aucun dégât des attaques ennemies.\0Aucun dégât\0",
};

char* statusMenuStr[6] = {
    "Niveau          EXP             Argent          Classe          ",
    "Physique :      Magique :       Attaque         Défense         Précision       Esquive         Autres :        ",
    "Dons :          ",
    "Effets suppl. : ",
    "Equipement :    ",
    "Objets          ",
};

char* statusClassStr = "Twin Blade\0Blademaster\0Heavy Blade\0Heavy Axeman\0Long Arm\0Wavemaster\0";

char* statusMenuHelp[5][15] = {
    { "Arme équipée\0Touche %6 : voir statut arme.\0", "Prot. tête équipée\0Touche %6 : voir statut armure.\0", "Prot. corps équipée\0Touche %6 : voir statut armure.\0", "Prot. main équipée\0Touche %6 : voir statut armure.\0", "Prot. jambe équipée\0Touche %6 : voir statut armure.\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Puissance attaque.\0\0", "Défense contre attaques\0ennemies.\0", "Précision attaque.\0\0", "Esquive des attaques ennemies.\0\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Puissance magique.\0\0", "Défense contre magie\0ennemie.\0", "Précision magique.\0\0", "Esquive magie ennemie.\0\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Touche Elément Terre,\0attaque et défense.\0", "Touche Elément Eau,\0attaque et défense.\0", "Touche Elément Feu,\0attaque et défense.\0", "Touche Elément Bois,\0attaque et défense.\0" },
    { "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Touche Elément Tonnerre,\0attaque et défense.\0", "Touche Elément Ténèbres,\0attaque et défense.\0", "Empêche malédic., sommeil, charme,\0confusion et baisse magie.\0", "Empêche poison, paralysie, lenteur\0et baisses physique et élément.\0" },
    { "Touche %6 : voir statut.\0\0", "Touche \x81\x7E : changer équipement.\0Touche %6 : voir statut.\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "\0\0", "Puissance attaque.\0\0", "Défense contre attaques\0ennemies.\0", "Précision attaque.\0\0", "Esquive des attaques\0ennemies.\0" },
};

char* equipChangeStr[5] = {
    "Arme équipée :                  Arme disponible :               ",
    "Prot. tête équipée :            Prot. tête disponible :         ",
    "Prot. corps équipée :           Prot. corps disponible :        ",
    "Prot. main équipée :            Prot. main disponible :         ",
    "Prot. jambe équipée :           Prot. jambe disponible :        ",
};

// Unused
char* equipMenuHelp[5];

char* equipMenuWarn[2] = {
    "Impossible de posséder plus de 40\0objets différents.\0Impossible changer équipement.\0",
    "Impossible de posséder plus de 99\0fois cet objet.\0Impossible changer équipement.\0",
};

char* partyMenuHelp[3] = {
    "Ajouter des joueurs avec adresse\0membre au groupe.\0\0",
    "Retirer membre du groupe.\0\0\0",
    "Disperser groupe et quitter tous\0les membres.\0\0",
};

char* partyMenuWarn[5] = {
    "Groupes formables en ville\0uniquement.\0\0",
    "Commande utilisable en groupe\0uniquement.\0\0",
    "Juste 3 membres par groupe.\0Retirer membre actuel dans\0\"Retirer\" ou \"Disperser.\"\0",
    "Aucun membre pour rejoindre\0ton groupe.\0\0",
    "Aucune réponse au\0Flash Mail.\0Joueur absent de The World.\0",
};

char* partyInMenuInfo[2] = {
    "Ajouter \0 au groupe.\0\0",
    "Appel du membre du groupe.\0Patiente.\0\0",
};

char* partyOutMenuInfo[2] = {
    "Retirer \0 du groupe.\0\0",
    "Retrait de tous les membres.\0\0",
};

char* gateoutMenuInfo = "Retourner en ville.\0\0\0";

char* logoutMenuInfo = "Délogger et retourner à\0l'écran de log.\0\0\0";

char* inBattleMenuWarn = "Inutilisable en combat.\0\0\0";

char* getItemMenuStr = "Tu possèdes maintenant \0Tu possèdes déjà 99 \0Tu ne peux posséder que 40 objets.\0Echanger contre un objet ?\0Laissé \0Abandonné \0l'adresse membre de \0#W ajouté à la liste de mots.\0Ajouté aux #Yobjets-clés#W.\0 et possèdes maintenant \0Laisser \0Abandonner    \0#W contre \0";

char* getTrapMenuStr = "Piège déclenché !\0Dégâts critiques d'#YExplosion#W!\0Explosion #Ygaz poison#W !\0Explosion #Ygaz maléd.#W !\0Mais rien ne s'est produit.\0";

char* getSkillMenuStr = "Reçu effets de #Y";

char* timeIdolMenuHelp[4] = {
    "#YHors classement#W\0\0\0",
    "#YClassé#W\0\0\0",
    "Renouvelé \0 #Wrecord.\0Classé \0",
    "Temps actuel : #R\0\0\0",
};

char* timeIdolMenuStr = "#YPremier\0#YSecond\0#YTroisième\0#YQuatrième\0#YCinquième\0#YMaître suprême#W.\0#YHyper Rapace#W.\0#YFaucon sonique#W.\0#YLoup Mach#W.\0#YTigre Furieux#W.\0";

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
    "Cette source est étrange.\0Je devrais peut-être y jeter\0une arme ou une protection.\0",
    "Tu n'as rien à jeter.\0\0\0",
    "Jeter #G\0\0\0",
    " #Wa été jeté.\0\0\0",
    "As-tu perdu une hache or ?\0Ou une hache argent ?\0\0",
    "Une hache or, c'est ça ?\0\0\0",
    "Une hache argent, c'est ça ?\0\0\0",
    "Quoi ?! Aucune !\0\0\0",
    "Hmmm...\0\0\0",
    "Voyons...Alors, peut-être ça ?\0\0\0",
    "Entre nous...\0\0\0",
    "Avec une arme de ce niveau,\0je ne peux rien pour toi.\0\0",
    "Va à un niveau bcp plus élevé\0et demande à Grand-père.\0\0",
    "Pour te consoler, prends ça...\0\0\0",
    "A la prochaine.\0Au revoir...\0\0",
    "Tu as perdu une hache or ?\0Ou une hache argent ?\0\0",
    "Une hache or, c'est ça ?\0\0\0",
    "Une hache argent, c'est ça ?\0\0\0",
    "Quoi ?! Aucune !\0\0\0",
    "Hmmm...\0\0\0",
    "Voyons...Alors, peut-être ça ?\0\0\0",
    "Entre nous...\0\0\0",
    "Avec une arme de ce niveau,\0je ne peux rien pour toi.\0\0",
    "Va à la source\0d'un meilleur serveur.\0\0",
    "Pour te consoler, prends ça...\0\0\0",
    "A plus, Brutus...\0\0\0",
    "Parfait ! Cet objet est bien\0meilleur qu'avant.\0",
    "On dirait qu'il s'est\0amélioré.\0\0",
    "Hm...Cet objet s'est\0affaibli ?\0\0",
};

char* fountainMenuStr = "Aucune          Hache or        Hache argent    ";

char* fountainNameStr = "Monsieur Nv. 1\0Monsieur Nv. 2\0Monsieur Nv. 3\0Monsieur Nv. 4\0Monsieur Nv. 5\0Grand-père Nv. 1\0Grand-père Nv. 2\0Grand-père Nv. 3\0Grand-père Nv. 4\0Grand-père Nv. 5\0";

char* breederMenuStr = "Les Grunties  \0La nourriture \0L'élevage     \0Course drapeau\0Classements   \0";

char* breedingMenuStr = "Taille          Odeur corps     Rebelle         Brutalité       Intelligence    Pureté          ";

char* breedingMenuHelp[2] = {
    "Pas de bouffe.\0\0",
    "Donner \0\0",
};

char* tradeMenuStr = "%9%A%9%A%9%A%9%A        Approuver       ";

char* tradeMenuHelp[7] = {
    "Sélectionne un objet dans la liste\0d'objets présentée par \0le troqueur.\0\0",
    "Choisis les objets à troquer.\0Tu peux troquer si le mot \0\"Approuver\" s'éclaire.\0",
    "Troquer dans ces conditions ?\0\0\0",
    "Pas d'objet à troquer.\0\0\0",
    "Troc impossible à cause \0de la limite de 40 objets.\0\0",
    "Troc impossible à cause \0de la limite à 99 objets \0du même type.\0",
    "Désolé, rien à troquer.\0\0\0",
};

char* presentMenuHelp[6] = {
    "Choisis le nombre à donner.\0\0\0",
    "Donner \0\0\0",
    "Pas d'objet à donner.\0\0",
    " a reçu \0\0\0",
    " a équipé \0\0\0",
    " a utilisé \0\0",
};

char* shopStr = "Argent          Posséder        Ranger          Retirer         En rangement    Donner          Abandonner      ";

char* sellMenuHelp[2] = {
    "Combien en vends-tu ?\0\0\0",
    "Vente de \0#W pour \0PO.\0",
};

char* buyMenuHelp[5] = {
    "Combien en achètes-tu ?\0\0\0",
    "Achat de \0 #Wpour \0PO.\0",
    "Argent insuffisant.\0\0\0",
    "Achat impossible à cause \0de la limite d'objet fixée\0à 40.\0",
    "Achat impossible à cause \0de la limite à 99 objets \0du même type.\0",
};

char* itemDepositMenuHelp[4] = {
    "Combien en ranges-tu ?\0\0\0",
    "Rangement de \0\0\0",
    "Tu ne peux ranger que 99 types\0objets différents.\0\0",
    "Tu as déjà rangé 99 fois le\0même article.\0\0",
};

char* itemDrawMenuHelp[4] = {
    "Combien en retires-tu ?\0\0\0",
    "Retrait de \0\0\0",
    "Tu ne peux pas ranger à cause \0de la limite d'objet fixée\0à 40.\0",
    "Tu ne peux pas ranger à cause \0de la limite à 99 objets \0du même type.\0",
};

char* recordMenuStr = "Y CARD N°1      Y CARD N°2      Inutilisé       Données         Fente pour MEMOR";

char* clearFlagStr[4] = {
    "Tu as le Drapeau Données pour\0.hack//INFECTION.\0Sauvegarder ?\0",
    "Tu as le Drapeau Données pour\0.hack//MUTATION.\0Sauvegarder ?\0",
    "Tu as le Drapeau Données pour\0.hack//OUTBREAK.\0Sauvegarder ?\0",
    "Tu as le Drapeau Données pour\0.hack//QUARANTINE.\0Sauvegarder ?\0",
};

char* gateMenuHelp[5] = {
    "Combine au hasard pour former\0un mot-clé.\0\0\0",
    "Entre le mot-clé à la main.\0\0\0",
    "Listes de mots par épreuve.\0\0\0",
    "Historique des mots-clés entrés au\0hasard ou à la main.\0\0",
    "Changer de ville (serveur).\0\0\0",
};

char* gtNewInfo[3] = {
    "Choisis un mot pour la Section A.\0\0",
    "Choisis un mot pour la Section B.\0\0",
    "Choisis un mot pour la Section C.\0\0",
};

char* gtHackInfo = "#RPROTEGE#W\0Impossible de zapper\0vers cette zone.\0\0";

char* gtMenuInfo = "Zapper vers ";

char* gtNewStr0 = "Zapper          \0Annuler         \0Nv. combat :    \0Elément :       \0Terre           \0Eau             \0Feu             \0Bois            \0Tonnerre        \0Ténèbres        \0";

char* gtNewStr1[12] = {
    "Type champ",
    "Donjon",
    "Temps",
    "Niveau sol",
    "Structures",
    "Niveau zone",
    "Monstres",
    "Objets",
    "Port. Magiques",
    "Section A",
    "Section B",
    "Section C",
};

char* gtTownMenuStr = " \x83\xA2 Serveur\0 \x83\xA6 Serveur\0 \x83\xA9 Serveur\0 \x83\xB0 Serveur\0 \x83\xB6 Serveur\0";

char* gtTownMenuHelp[5] = {
    "Zapper vers \x83\xA2 ville racine du\0serveur, Capitale Aqua Mac Anu.\0\0",
    "Zapper vers \x83\xA6 ville racine du\0serveur, Highland City Dun\0Loireag.\0\0",
    "Zapper vers \x83\xA9 ville racine du\0serveur, Cultural City Carmina\0Gadelica.\0\0",
    "Zapper vers \x83\xB0 ville racine du\0serveur, Aerial City Fort Ouph.\0\0",
    "Zapper vers \x83\xB6 ville racine du\0serveur, Relic City Lia Fail.\0\0",
};

char* serverStr = "\x83\xA2\0\x83\xA6\0\x83\xA9\0\x83\xB0\0\x83\xB6\0";

char* gtHackStr = "Pivoter         Ajouter/Soust.  Exécuter        Annuler         ";

char* gtTownMenuWarn = "Aucun serveur enregistré.\0\0";

char* gtListMenuWarn = "Aucun code zone enregistré.\0\0";

// Unused
char* addAreaCodeStr;

char* deadInfo = "Inutilisable après la mort.\0\0";

char* showMapInfo = "Les fées reconnaissent la carte.\0\0";

char* statusUpStr = "augmentée de \0baissée de \0Attaque physique \0Défense physique \0Précision physique \0Evasion physique \0Attaque magique \0Défense magique \0Précision magique \0Evasion magique \0Elément Terre \0Elément Eau \0Elément Feu \0Elément Bois \0Elément Tonnerre \0Elément Ténèbres \0PV \0PD \0";

char* trapDischargeStr = "Piège désamorcé.\0\0";

char* puccigusoCallWarnStr = "Pas de Grunty à appeler\0sur ce serveur.\0\0";

char* puccigusoCallHelpStr = "Choisis le Grunty que tu veux\0appeler.\0\0";

char* installWarnStr = "#RERREUR INSTALLATION#W\0Ecrasement données personnage\0interdit.\0";

char* tpcTalkStr = "J'échange \0 #Wcontre \0\0";

char* helpStr[4] = {
    " : parler",
    " : attaquer",
    " : rechercher",
    " : détruire",
};

char* cheatHpStr = "01*#4>67%:";

char* newMailStr = " Nouveau message reçu.";

char* kyviaStatusStr = "Tol. physique.\0Tol. magique.\0Tol. Terre.\0Tol. Eau.\0Tol. Feu.\0Tol. Bois.\0Tol. Tonnerre.\0Tol. Ténèbres.\0Déf. suprême\0";

char* pgRaceMenuHelp[8] = {
    "Participation fixée à 100 PO.\0Continuer ?\0\0",
    "J'attends ton défi\0en retour.\0\0",
    "Tu n'as pas assez d'argent\0pour participer. J'attends\0que tu reviennes me défier.\0",
    "Choisis un Grunty\0\0",
    "Commencer la course avec ce Grunty ?\0\0\0",
    "Course en pause\0\0\0",
    "Souhaites-tu quitter ?\0\0\0",
    "Ton temps actuel est\0 :\0 :\0",
};

char* dialogPgRace = "Continuer       Quitter         ";

char* pgRaceStatusStr[4] = {
    "Classement      Premier         Second          Troisième       ",
    " :",
    "Vitesse         Accélération    Tournant        ",
    "%8 %5 %6 %9%A        ",
};

char* itemCompleteMenuStr = "Armes           Protections     Objets          Objets-clés     ";

char* itemCompleteMenuHelp[4] = {
    "Il n'y a aucun objet à\\0inscrire.\0\0",
    " objets ont été inscrits sur\0la liste en votre possession.\0\0",
    " objets ont été inscrits sur\0la liste de l'Abri Elfe.\0\0",
    "Nombre d'objets inscrits : \0 objets doivent encore être inscrits\0pour terminer la liste.\0",
};

char* itemCompleteMenuTag[4] = {
    "Twin Blade      \0Blademaster     \0Heavy Blade     \0Heavy Axeman    \0Long Arm        \0Wavemaster      ",
    "Tête          \0Corps         \0Main          \0Jambe         \0                \0                ",
    "Objets        \0Parchemins    \0Trésors       \0                \0                \0                \0",
    "Bouffe Grunty \0Ame virus     \0                \0                \0                \0                ",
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
    "mot-clé pour zapper direct\0vers Cyberlouche.\0\0\0",
    "Zone révélée par Orca.\0Pour débutants.\0\0",
    "Zone révélée par Rose noire.\0Pour le moins suspect...\0\0",
    "Zone décrite dans un e-mail\0de ROY@BANDAI. Débloque le mystère\0de la flotte aérienne !\0",
    "Zone placée sur le Forum, où\0la silhouette de fille a\0été vue.\0",
    "Zone du mail de Mia.\0Venir seul.\0\0",
    "Zone connue sous le nom de \"Zone\0protégée\" selon un message sur le Forum.\0\0",
    "Zone placée sur le Forum, où\0la silhouette de fille a\0été vue.\0",
    "Zone d'invitation d'Elan.\0\0\0",
    "Zone révélée par Mistral.\0Réputée dangereuse.\0\0",
    "Zone révélée par les recherches\0de Rose noire.\0\0",
    "Zone révélée par Bob.\0\0\0",
    "Zone révélée par Linda.\0\0\0",
    "Zone désignée pour la rencontre avec\0l'ami d'Alf, qui a disparu et qui\0a été contacté par Rose noire.\0",
    "Zone dans laquelle l'ami de Meg\0a disparu. Effacée du Forum, mais\0Helba te l'a envoyée par mail.\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Premier tour\0",
    "Zone pour débutants décrite sur\0le Forum.\0\0",
    "Zone où Piros t'a demandé\0d'être témoin pour sa\0victoire sur le monstre.\0",
    "Zone où l'objet de guérison\0pour Piros est caché.\0\0",
    "Selon le Forum, \0l'épée Kotetsu se trouve ici.\0\0",
    "mot-clé dans le message du fan\0club de Gardenia.\0\0",
    "Zone d'invitation de Gardenia.\0\0\0",
    "Selon le Forum,\0Bord spirale se trouve ici.\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Second tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Troisième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Quatrième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Cinquième tour\0",
    "mot-clé dans un e-mail anonyme.\0Donnera peut-être des infos sur \0les joueurs dans le coma...\0",
    "Zone placée sur le Forum, où\0la silhouette de fille a\0été vue.\0",
    "Nouvelle zone protégée placée sur\0le Forum.\0\0",
    "Zone à reconnaître, comme Lios l'a\0demandé. Pollution de données\0en progression.\0",
    "Zone décrite dans l'e-mail d'Aura.\0S'y trouve-t-elle ?\0\0",
    "Zone décrite dans un e-mail de Linda.\0Balmung s'y est dirigé\0quand il pistait Orca.\0",
    "Selon 01, Le Sage, qui connaît\0l'épitaphe de crépuscule, \0se trouve dans cette zone.\0",
    "Zone où l'épée étincelle est cachée.\0Echange-la avec Le Sage contre infos\0sur l'épitaphe de crépuscule.\0",
    "Zone placée sur le Forum, où\0une silhouette étrange a été vue.\0\0",
    "Zone révélée par l'IA errante\0Plaird.\0Cyberlouche doit être là...\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Sixième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Septième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Huitième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Neuvième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Dixième tour\0",
    "Zone dans un sujet du Forum.\0Le spectacle Nuke Usagimaru aura lieu.\0\0",
    "Zone où Marlo à ordonné a\0#0 de venir seul.\0\0",
    "Selon le sujet du forum,\0la bourse d'échange aura lieu\0à l'étage S1 du donjon.\0",
    "Zone décrite dans un e-mail de Piros.\0Le chat qui l'a fait souffrir\0s'y trouve.\0",
    "Zone d'invitation de Gardenia.\0\0\0",
    "Zone d'invitation de Sanjuro.\0On y trouve de bonnes épées.\0\0",
    "Selon le Forum, Liane\0Niveau 10 se trouve ici...\0Ca a pourtant l'air d'un canular.\0",
    "Zone d'invitation de Moonstone.\0\0\0",
    "Zone décrite dans un e-mail\0RIKA@BANDAI. Débloque le mystère\0d'Aerial City !\0",
    "Dummy\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Selon le Forum, une zone où\0Orca faisait des recherches.\0\0",
    "Zone désignée par Helba.\0Pour la rencontrer tu dois être seul.\0\0",
    "D'après les recherches d'Helba,\0la contenance de cette zone grandit.\0Peut-être une des 8 Phases.\0",
    "Zone que Lios a demandé de\0reconnaître.\0Pollution des données en progression.\0",
    "Dois obtenir l'Ame virus sans\0Pompe données pour être aidé\0par Lios.\0",
    "Connue sous le nom de Zone maudite\0selon le Forum.\0\0",
    "Zone placée sur le Forum, où\0une pièce mystérieuse a été vue.\0\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Onzième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Douzième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Treizième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Quatorzième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Quinzième tour\0",
    "Zone d'invitation de Nuke Usagimaru.\0\0\0",
    "Most de passe d'un message du Forum.\0œil de mort, que recherche Marlo,\0a l'air d'être là.\0",
    "Zone dans le mail de livraison\0de Rachel. Le client attend dans\0le donjons.\0",
    "Zone révélée par Piros.\0On y trouve un objet rare en lançant\0un sort dans le donjon...\0",
    "Zone d'invitation de Gardenia.\0\0\0",
    "Zone d'invitation de Sanjuro.\0Maître Epée Quiz Donjon\0s'y trouve.\0",
    "Zone d'invitation de Moonstone.\0Le couteau lune y est caché.\0\0",
    "mot-clé dans un message sur le Forum.\0Terajima Ryoko attend de\0l'aide.\0",
    "Zone décrite dans un e-mail\0MIN@BANDAI. Débloque le mystère\0de la Créature Flottante !\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Zone que Lios a demandé de\0reconnaître.\0\0",
    "Zone révélée par Spiritas, un\0habitant de Cyberlouche.\0Il y a une pièce mystérieuse.\0",
    "Suivant le plan du Sage, zone\0désignée pour battre the Wave\0avec l'anti-virus.\0",
    "Zone révélée par Jinn, un\0habitant de Cyberlouche.\0\0",
    "Zone révélée par Sconk, un\0habitant de Cyberlouche.\0\0",
    "Zone révélée par Culhwch, un\0habitant de Cyberlouche.\0\0",
    "Zone révélée par Dorin, un\0habitant de Cyberlouche.\0\0",
    "Selon Helba, une soudaine montée\0de données est confirmée dans\0cette zone.\0\0",
    "Zone révélée par Tartarga, un\0habitant de Cyberlouche. L'IA errante\0Harald s'y est dirigée.\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Seizième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Dix-septième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Dix-huitième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Dix-neuvième tour\0",
    "Zone mise au défi par le Gobelin\0or pour jouer au loup.\0Vingtième tour\0",
    "Zone d'invitation de Moonstone.\0\0\0",
    "Zone d'invitation de Marlo.\0\0\0",
    "Zone comprenant requête de\0travail de chez Rachel Secours.\0\0",
    "Zone d'invitation de Piros pour battre\0un joueur méchant.\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "Il y a peut-être un objet caché.\0\0\0",
    "mot-clé sur le Forum.\0Ours et Mimiru s'y rencontrent.\0\0",
    "mot-clé sur le Forum.\0Une baguette rouge y a été vue.\0\0",
    "mot-clé sur le Forum.\0Un joueur appelle Subaru.\0Va-t-elle venir ?\0",
    "Zone d'invitation de Terajima Ryoko.\0Un objet intéressant s'y trouve.\0\0",
    "Zone d'invitation de Rose noire\0et Terajima Ryoko. Je ne le sens\0pas bien...\0",
    "mot-clé du mail d'Aura.\0Une vie va bientôt naître dans\0cette zone.\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
    "Dummy Message\0\0\0",
};

char* epitaphStr0X[1] = {
    "Il est illisible.\0\0\0",
};
