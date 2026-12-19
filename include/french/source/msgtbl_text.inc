#line 2 "include/french/source/msgtbl_text.inc"
// Field, item and character messages (mode, speaker, three lines)

ccEvMsgData weaponMsg_01[3] = {
    { 0x100, 0, "Bienvenue au magasin d'armes.\0\0\0" },
    { 0x1, 0, "Vous pouvez utiliser certains dons\0grâce à des armes et armures." },
    { 0, 0, "Lorsque vous achetez, faites bien\0attention aux dons ainsi qu'aux\0paramètres." },
};

ccEvMsgData* weaponMsg[sMerchantServerCount] = {
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
};

ccEvMsgData fairyMsg_01[4] = {
    { 0x100, 0, "Bienvenue. Vous pouvez stocker ici\0vos objets inutilisés." },
    { 0x1, 0, "Vous pouvez stocker jusqu'à\099 types d'objets différents." },
    { 0x1, 0, "99 exemplaires de chaque objet.\0" },
    { 0, 0, "Vous pouvez récupérer les objets\0stockés dans tous les abris elfes." },
};

ccEvMsgData* fairyMsg[sMerchantServerCount] = {
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
};

ccEvMsgData itemMsg_01[3] = {
    { 0x100, 0, "Soyez prévoyant ! Nous avons de\0nombreux remèdes à vous proposer." },
    { 0x1, 0, "Emporter un stock de remèdes\0relève du bon sens." },
    { 0, 0, "En emportant des remèdes pour\0restaurer vos PD, vous pourrez\0utiliser vos dons tranquillement !\0" },
};

ccEvMsgData* itemMsg[sMerchantServerCount] = {
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
};

ccEvMsgData magicMsg_01[3] = {
    { 0x100, 0, "Bienvenue ! Seriez-vous intéressé\0par des parchemins magiques ?\0" },
    { 0x1, 0, "Les parchemins sont à usage unique\0mais ils ne coûtent aucun PD." },
    { 0, 0, "Et des dons élémentaires que vous\0n'avez pas pourraient vous servir." },
};

ccEvMsgData* magicMsg[sMerchantServerCount] = {
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
};

ccEvMsgData recordMsg_01[2] = {
    { 0x100, 0, "Bienvenue ! Et si vous\0sauvegardiez votre aventure ?" },
    { 0, 0, "Je peux sauvegarder vos données.\0N'oubliez pas de passer souvent\0pendant votre aventure." },
};

ccEvMsgData* recordMsg[sMerchantServerCount] = {
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
};

ccEvMsgData breedMsg_01[5] = {
    { 0x100, 0, "Bienvenue au Ranch de Dun Loireag." },
    { 0x1, 0, "Ici, vous pouvez nourrir les\0petits du légendaire Grunty." },
    { 0, 0, "Ils ont toujours faim. Rapportez\0de la nourriture des différents\0champs et donjons." },
    { 0x1, 0, "La flûte Grunty appelle seulement\0un Grunty élevé dans la ville du\0serveur sur lequel vous êtes." },
    { 0, 0, "En effet, si vous êtes sur le\0serveur \x83\xA6, vous ne pouvez appeler\0qu'un Grunty élevé sur ce serveur." },
};

ccEvMsgData breedMsg_02[5] = {
    { 0x100, 0, "Bienvenue au Ranch des Grunties\0de Carmina Gadelica." },
    { 0x1, 0, "Ici, vous pouvez nourrir les\0petits du légendaire Grunty." },
    { 0, 0, "Ils ont toujours faim. Rapportez\0de la nourriture des différents\0champs et donjons." },
    { 0x1, 0, "La flûte Grunty appelle seulement\0un Grunty élevé dans la ville du\0serveur sur lequel vous êtes." },
    { 0, 0, "En effet, si vous êtes sur le\0serveur \x83\xA9, vous ne pouvez appeler\0qu'un Grunty élevé sur ce serveur." },
};

ccEvMsgData breedMsg_03[5] = {
    { 0x100, 0, "Bienvenue au Ranch de Fort Ouph." },
    { 0x1, 0, "Ici, vous pouvez nourrir les\0petits du légendaire Grunty." },
    { 0, 0, "Ils ont toujours faim. Rapportez\0de la nourriture des différents\0champs et donjons." },
    { 0x1, 0, "La flûte Grunty appelle seulement\0un Grunty élevé dans la ville du\0serveur sur lequel vous êtes." },
    { 0, 0, "En effet, si vous êtes sur le\0serveur \x83\xB0, vous ne pouvez appeler\0qu'un Grunty élevé sur ce serveur." },
};

ccEvMsgData breedMsg_04[5] = {
    { 0x100, 0, "Bienvenue au Ranch des Grunties\0de Lia Fail." },
    { 0x1, 0, "Ici, vous pouvez nourrir les\0petits du légendaire Grunty." },
    { 0, 0, "Ils ont toujours faim. Rapportez\0de la nourriture des différents\0champs et donjons." },
    { 0x1, 0, "La flûte Grunty appelle seulement\0un Grunty élevé dans la ville du\0serveur sur lequel vous êtes." },
    { 0, 0, "En effet, si vous êtes sur le\0serveur \x83\xB6, vous ne pouvez appeler\0qu'un Grunty élevé sur ce serveur." },
};

ccEvMsgData* breedMsg[sMerchantServerCount] = {
    breedMsg_01,
    breedMsg_01,
    breedMsg_02,
    breedMsg_03,
    breedMsg_04,
};

ccEvMsgData breedTeachMsg0[6] = {
    { 0x1, 0, "Ils ont été vénérés comme des\0êtres divins et dans ce monde, ils\0sont appelés \"Sitters\"." },
    { 0x1, 0, "Leur nombre a diminué et l'espèce\0est considérée comme menacée.\0" },
    { 0x1, 0, "De nos jours, il est même encore\0plus rare de voir des petits... Il\0faut de la chance pour en élever.\0" },
    { 0x1, 0, "Les Grunties qui errent en ville\0sont sauvages et n'acceptent rien." },
    { 0x1, 0, "C'est parce qu'ils sont adultes." },
    { 0, 0, "Donnez la nourriture que vous avez\0trouvée à ce petit." },
};

ccEvMsgData breedTeachMsg1[5] = {
    { 0x1, 0, "Avez-vous noté que la nourriture\0pousse dans toutes les zones ?\0" },
    { 0x1, 0, "Récupérez de la nourriture dans\0les champs et les donjon pour la\0donner au Grunty." },
    { 0x1, 0, "Si vous parlez à un Grunty, il\0vous dira ce qu'il veut, alors\0donnez-lui ce qu'il demande." },
    { 0x1, 0, "Il mangera ce que vous lui\0donnerez, mais il est impossible\0de dire comment il se développera." },
    { 0, 0, "Encore une fois, il est peut-être\0préférable de varier la nourriture\0que vous leur donnez." },
};

ccEvMsgData breedTeachMsg2[5] = {
    { 0x1, 0, "Un Grunty deviendra adulte si vous\0lui donnez assez à manger." },
    { 0x1, 0, "Au fur et à mesure de sa\0croissance, son corps grossira et\0il parlera différemment." },
    { 0x1, 0, "Au départ, ses demandes seront\0vagues, mais plus il grandira,\0plus ses requêtes seront précises." },
    { 0x1, 0, "Au début, il suffit de le nourrir.\0" },
    { 0, 0, "Quand ses requêtes deviennent plus\0spécifiques, essayez de lui donner\0plutôt ce qu'il veut." },
};

ccEvMsgData breedTeachMsg3[4] = {
    { 0x1, 0, "Ils ont été vénérés comme des\0êtres divins et dans ce monde, ils\0sont appelés \"Sitters\"." },
    { 0x1, 0, "Leur nombre a diminué et l'espèce\0est considérée comme\0menacée.\0" },
    { 0x1, 0, "De nos jours, il est même encore\0plus rare de voir des petits... Il\0faut de la chance pour en élever.\0" },
    { 0, 0, "Les Grunties qui errent en ville\0sont sauvages et n'acceptent rien." },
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
    { 0x1, 0, "Les règles de la course drapeau\0sont simples. Sur votre Grunty,\0récupérez les 3 drapeaux en ville." },
    { 0x1, 0, "Sur votre Grunty, les commandes\0ne changent pas. Pour quitter la\0course, appuyez sur la touche %5.\0" },
    { 0x1, 0, "Vous pouvez récupérer les drapeaux\0dans n'importe quel ordre." },
    { 0x1, 0, "Parmi vos trois Grunties, prenez\0celui qui vous correspond en\0fonction de ses caractéristiques.\0" },
    { 0x1, 0, "Faites attention aux joueurs qui\0passent pendant la course." },
    { 0, 0, "Evitez-les et vous irez plus vite." },
};

ccEvMsgData raceEntryMsg[2] = {
    { 0x1, 0, "Merci de participer à la\0course drapeau." },
    { 0, 0, "Chaque course coûte 100 PO." },
};

ccEvMsgData raceResultMsg0[2] = {
    { 0x1, 0, "Vous ne figurez pas dans le\0classement. Essayez encore !" },
    { 0, 0, "Veuillez accepter ce prix de\0consolation de notre part." },
};

ccEvMsgData raceResultMsg8[2] = {
    { 0x1, 0, "Félicitations ! Vous venez de\0battre le record ! Vous êtes le\0plus rapide de cette ville !" },
    { 0, 0, "Voici des images spéciales\0destinées aux joueurs qui arrivent\0en tête pour la première fois." },
};

ccEvMsgData raceResultMsg1[2] = {
    { 0x1, 0, "Félicitations ! Vous venez de\0battre votre record personnel !" },
    { 0, 0, "Veuillez accepter ce prix pour\0votre victoire.\0\0" },
};

ccEvMsgData raceResultMsg2[2] = {
    { 0x1, 0, "Oh ! Presque ! Vous arrivez en\0deuxième place. Vous avez failli\0être le plus rapide." },
    { 0, 0, "Veuillez accepter ce prix pour\0votre deuxième place." },
};

ccEvMsgData raceResultMsg3[2] = {
    { 0x1, 0, "Belle course ! Vous arrivez à la\0troisième place." },
    { 0, 0, "Veuillez accepter ce prix pour\0votre troisième place." },
};

ccEvMsgData raceResultMsg4[2] = {
    { 0x1, 0, "Oh, vous avez presque réussi à\0monter sur le podium.\0\0" },
    { 0, 0, "Veuillez accepter ce prix de\0consolation." },
};

ccEvMsgData raceResultMsg5[2] = {
    { 0x1, 0, "Oh, il ne reste plus de prix pour\0cette place.\0\0" },
    { 0, 0, "Prenez celui-ci en échange." },
};

ccEvMsgData raceResultMsg6[1] = {
    { 0, 0, "Veuillez aussi accepter ce prix\0pour la première place.\0" },
};

ccEvMsgData raceResultMsg7[2] = {
    { 0x1, 0, "Vous avez fait le Grand Chelem des\0courses drapeau ! Vous êtes le\0plus rapide de tous les serveurs !" },
    { 0, 0, "Pour cette performance\0exceptionnelle, nous vous offrons\0ceci." },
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
    { 0x1, 0, "Merci de jouer à \"The World\".\0\0\0" },
    { 0x1, 0, "Zone instable pour le moment, à\0cause de données corrompues." },
    { 0, 0, "Veuillez retourner immédiatement\0dans le champ et riper vers la\0ville." },
};

ccEvMsgData pcMsg0_00[1] = {
    { 0x100, 0, "Oh, ah... Salut..." },
};

ccEvMsgData pcMsg0_10[1] = {
    { 0, 0, "Heum... Je n'aime pas trop parler.\0Je n'ai rien à dire.\0\0" },
};

ccEvMsgData pcMsg0_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg0_01[1] = {
    { 0, 0, "Salut... Je ne suis pas habitué à\0tout ça..." },
};

ccEvMsgData pcMsg0_11[1] = {
    { 0, 0, "C'est tout nouveau pour moi." },
};

ccEvMsgData pcMsg0_21[1] = {
    { 0, 0, "Les gens se moquent de moi car je\0suis un peu maladroit parfois." },
};

ccEvMsgData pcMsg0_02[2] = {
    { 0x1, 0, "Au début, je ne savais pas comment\0utiliser la Porte chaos." },
    { 0, 0, "Mais un certain Orca m'a montré.\0J'aimerais bien le remercier..." },
};

ccEvMsgData pcMsg0_12[2] = {
    { 0x1, 0, "Je ne savais pas comment équiper\0des objets, alors j'ai demandé à\0Cima, qui m'a suggéré de quitter" },
    { 0, 0, "\"The World\". Les jeux en ligne\0attirent toutes sortes de gens..." },
};

ccEvMsgData pcMsg0_22[2] = {
    { 0x1, 0, "Tu n'as jamais dû rester à l'école\0parce que tu n'avais pas fini ton\0déjeuner ?\0" },
    { 0, 0, "Je détestais les carottes, alors\0je les ai mises discrètement dans\0mon sac. Hé hé." },
};

ccEvMsgData pcMsg0_03[1] = {
    { 0, 0, "J'ai été surpris par la panne du\0serveur. Je ne savais pas que ça\0pouvait arriver." },
};

ccEvMsgData pcMsg0_13[1] = {
    { 0, 0, "Cima ?! Je ne voudrais même pas\0lui adresser la parole ! Ha ha.\0" },
};

ccEvMsgData pcMsg0_23[1] = {
    { 0, 0, "Tout à coup, le serveur est tombé\0en panne et je l'ai perdu ! Mais\0personne ne voit que tu flippes !" },
};

ccEvMsgData pcMsg0_04[1] = {
    { 0, 0, "On dirait que tout est rétabli. Je\0vais pouvoir retourner sur le\0serveur \x83\xA9, maintenant." },
};

ccEvMsgData pcMsg0_14[2] = {
    { 1, 0, "Je dois faire une course.\0Cima m'a demandé d'aller chercher\0des potions de soin..." },
    { 0, 0, "Elle dit que je suis fiable ! Il\0faut faire ce qu'on a à faire.\0Hé hé hé..." },
};

ccEvMsgData pcMsg0_24[1] = {
    { 0, 0, "Il fait toujours nuit sur le\0serveur \x83\xA9 et ma mère m'a dit que\0je ne pouvais pas jouer la nuit.\0" },
};

ccEvMsgData pcMsg0_05[1] = {
    { 0, 0, "Il y a eu beaucoup de problèmes de\0serveur ces derniers temps...\0C'est toujours comme ça ?" },
};

ccEvMsgData pcMsg0_15[2] = {
    { 1, 0, "Cima me demande toujours des trucs\0mais elle ne me paye jamais. :-(" },
    { 0, 0, "Mais si c'est pour Cima... ça\0m'est égal de dépenser toutes mes\0économies pour elle ! Cima !!!" },
};

ccEvMsgData pcMsg0_25[1] = {
    { 0, 0, "Entre les problèmes avec les gens\0dans la réalité et ceux des\0serveurs du jeu, ça n'arrête pas !\0" },
};

ccEvMsgData pcMsg0_06[1] = {
    { 0, 0, "Selon eux, ce sont les hackers...\0Je me demande si c'est vrai.\0\0" },
};

ccEvMsgData pcMsg0_16[2] = {
    { 1, 0, "Cima est de bonne humeur ces\0temps-ci, ça fait un bail qu'elle\0ne m'a pas crié dessus ! :-)" },
    { 0, 0, "Mais c'est triste comme ça... :(\0Cima, reviens t'acharner sur moi !" },
};

ccEvMsgData pcMsg0_26[1] = {
    { 0, 0, "Je pense que les hackers ont dû\0subir des moqueries quand ils\0étaient petits. Je les comprends.\0" },
};

ccEvMsgData pcMsg0_07[1] = {
    { 0, 0, "Je me sens bien dans\0ce jeu." },
};

ccEvMsgData pcMsg0_17[2] = {
    { 1, 0, "\"The World\" est revenu à la\0normale et Cima aussi ! Elle a\0recommencé à me hurler dessus..." },
    { 0, 0, "Cima ! Je t'aime !!!" },
};

ccEvMsgData pcMsg0_27[2] = {
    { 1, 0, "Tu n'aurais pas des carences en\0calcium ? On est irritable quand\0on manque de calcium." },
    { 0, 0, "Peut-être que les brutes ne\0prennent pas assez de calcium." },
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
    { 0x100, 0, "Salut ! Quel est ton niveau ?\0\0\0" },
};

ccEvMsgData pcMsg1_10[1] = {
    { 0, 0, "Quoi ? Tu veux que je te parle de\0mon entraînement ? Plus tard, ok ?" },
};

ccEvMsgData pcMsg1_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg1_01[1] = {
    { 0, 0, "C'est moi ou c'est dur de passer\0au niveau supérieur ?" },
};

ccEvMsgData pcMsg1_11[2] = {
    { 0x1, 0, "J'essaie de m'entraîner plus et\0de rester en forme." },
    { 0, 0, "Je bois des protéines, mais c'est\0vraiment infect. Tu connais un\0moyen de les rendre meilleures ?" },
};

ccEvMsgData pcMsg1_21[1] = {
    { 0, 0, "Enfin, bref. Je me dégonfle\0toujours dans les moments les plus\0importants. Qu'est-ce qui cloche ?" },
};

ccEvMsgData pcMsg1_02[1] = {
    { 0, 0, "Une fois, ce type appelé Orca m'a\0sorti d'une situation délicate..." },
};

ccEvMsgData pcMsg1_12[2] = {
    { 0x1, 0, "J'essaie de m'entraîner plus et\0de rester en forme." },
    { 0, 0, "Une fois, j'ai suivi ce régime\0d'entraînement draconien et j'ai\0dû aller à l'hôpital." },
};

ccEvMsgData pcMsg1_22[1] = {
    { 0, 0, "Pour prendre confiance en moi,\0j'ai joué dans une pièce, mais le\0stress m'a fait oublier mon texte." },
};

ccEvMsgData pcMsg1_03[1] = {
    { 0, 0, "Le serveur est tombé en panne et\0j'ai perdu tout ce que j'ai fait\0pour passer au niveau supérieur..." },
};

ccEvMsgData pcMsg1_13[2] = {
    { 0x1, 0, "J'essaie de m'entraîner plus et\0de rester en forme." },
    { 0, 0, "Je commence à prendre des muscles,\0mais on dit que les protéines ne\0développent pas de vrais muscles." },
};

ccEvMsgData pcMsg1_23[1] = {
    { 0, 0, "Si je n'avance pas dans le jeu, je\0vais progresser dans la vraie vie\0en m'entraînant..." },
};

ccEvMsgData pcMsg1_04[1] = {
    { 0, 0, "\x83\xA9 est rétabli, alors je vais\0m'acharner pour changer de niveau." },
};

ccEvMsgData pcMsg1_14[2] = {
    { 1, 0, "Ce n'est pas grave, un type de\0la télé a adoré mon entraînement\0et je vais avoir mon émission !\0" },
    { 0, 0, "Elle va s'appeler \"Entraînement\0" "1, 2, 3 ! Et vous ?\"." },
};

ccEvMsgData pcMsg1_24[2] = {
    { 1, 0, "Je pense à montrer mes exercices\0pour fêter la réouverture du\0serveur \x83\xA9" },
    { 0, 0, "Gonflez vos muscles ! Gonflez vos\0muscles ! Allez !" },
};

ccEvMsgData pcMsg1_05[1] = {
    { 0, 0, "Avec tous ces problèmes, je ne\0peux pas passer au niveau suivant." },
};

ccEvMsgData pcMsg1_15[2] = {
    { 1, 0, "Hé, est-ce que tu as vu mon\0émission \"Entraînement 1, 2, 3\" ?" },
    { 0, 0, "Elle a été annulée après seulement\0" "2 émissions... Tout le monde ne\0saisit pas la beauté des muscles." },
};

ccEvMsgData pcMsg1_25[2] = {
    { 1, 0, "Je crois que le serveur tombe en\0panne pendant mes entraînements.\0\0" },
    { 0, 0, "Quoi, le serveur ne prend pas mes\0exercices ? Il doit se muscler !\0\0" },
};

ccEvMsgData pcMsg1_06[1] = {
    { 0, 0, "Ce sont sans doute les hackers\0qui m'empêchent de progresser." },
};

ccEvMsgData pcMsg1_16[1] = {
    { 0, 0, "Est-ce que ce sont aussi les\0hackers qui me rendent si mou ?" },
};

ccEvMsgData pcMsg1_26[2] = {
    { 1, 0, "Je me sens vraiment mou en ce\0moment. Les gars trouvent que je\0deviens faiblard." },
    { 0, 0, "Ceci dit, je ne me sens pas mal...\0" },
};

ccEvMsgData pcMsg1_07[1] = {
    { 0, 0, "Depuis que je forme des groupes\0avec des amis, quel intérêt de\0passer au niveau supérieur ? =)" },
};

ccEvMsgData pcMsg1_17[2] = {
    { 1, 0, "Mon corps réel, lui, est passé\0au niveau inférieur. Mes muscles\0sont tout mous maintenant." },
    { 0, 0, "Alors je me suis mis au sumo !\0\0" },
};

ccEvMsgData pcMsg1_27[2] = {
    { 1, 0, "Tu as vu Solomon Grunty ?\0\0\0" },
    { 0, 0, "J'ai un nouveau pantalon pour\0lui..." },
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
    { 0x100, 0, "Hé, tu tiens bon ?" },
};

ccEvMsgData pcMsg2_10[2] = {
    { 0x1, 0, "Hé, tu peux me dire ce que tu\0penses de mon accent anglais ?" },
    { 0, 0, "C'est difficile. Ca donne quoi ?" },
};

ccEvMsgData pcMsg2_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg2_01[1] = {
    { 0, 0, "Tu débutes, non ? Je le vois à la\0manière dont tu te déplaces.\0\0" },
};

ccEvMsgData pcMsg2_11[2] = {
    { 0x1, 0, "Tu regardes souvent des films\0d'animation ? Moi, pas trop." },
    { 0, 0, "Est-ce que tu as vu \"Supernova\"\0cette semaine ? C'est génial !\0C'est Kaneto Shiozame la voix du\0" },
};

ccEvMsgData pcMsg2_21[1] = {
    { 0, 0, "capitaine ? Il faut que je me\0perfectionne en anglais pour\0pouvoir discuter en ligne." },
};

ccEvMsgData pcMsg2_02[1] = {
    { 0, 0, "Tu débutes, non ? Je le vois à la\0manière dont tu te déplaces.\0\0" },
};

ccEvMsgData pcMsg2_12[2] = {
    { 0x1, 0, "Tu regardes souvent des films\0d'animation ? Moi, pas trop." },
    { 0, 0, "Est-ce que tu as vu \"Magique Miss\0Nova\" ? J'adore ses \"Bippity bop\"\0quand elle lance des sorts.\0" },
};

ccEvMsgData pcMsg2_22[2] = {
    { 0x1, 0, "Mon anglais s'améliore.\0Ecoute !" },
    { 0, 0, "Am I a flower? Yes. I am. Alors ?\0Parfait." },
};

ccEvMsgData pcMsg2_03[1] = {
    { 0, 0, "Tu te souviens de la dernière\0panne de serveur ? N'appuie pas\0sur Reset et reste calme." },
};

ccEvMsgData pcMsg2_13[2] = {
    { 0x1, 0, "Tu regardes souvent des films\0d'animation ? Moi, pas trop." },
    { 0, 0, "Quand le serveur a planté, je\0regardais \"Novamon\", alors ça va.\0\0" },
};

ccEvMsgData pcMsg2_23[1] = {
    { 0, 0, "Je pense que c'est mieux pour moi\0d'aller étudier à l'étranger.\0" },
};

ccEvMsgData pcMsg2_04[1] = {
    { 0, 0, "Hé, tu es pâle... Je plaisante,\0c'est le jeu. =)" },
};

ccEvMsgData pcMsg2_14[2] = {
    { 1, 0, "Il y a eu des tours de batte\0supplémentaires au match, alors\0j'ai raté \"Space Ship Super Nova\".\0" },
    { 0, 0, "Oh... Hachiro a fait un home run,\0alors je crois que tout va bien.\0\0" },
};

ccEvMsgData pcMsg2_24[2] = {
    { 1, 0, "J'essaie d'apprendre l'anglais,\0alors j'ai regardé des séries,\0mais ça ne me fait pas rire." },
    { 0, 0, "Est-ce un problème culturel ?\0\0\0" },
};

ccEvMsgData pcMsg2_05[1] = {
    { 0, 0, "C'est de la folie ces temps-ci.\0Et si tu arrêtais aussi... ?" },
};

ccEvMsgData pcMsg2_15[2] = {
    { 1, 0, "La nouvelle anim' \"New Generation\0Novangelion\" est géniale, non ?" },
    { 0, 0, "J'adore les animations japonaises." },
};

ccEvMsgData pcMsg2_25[2] = {
    { 1, 0, "Maintenant, je commence à\0comprendre les séries, mais...\0\0" },
    { 0, 0, "Je ne comprends toujours pas les\0ampoules !" },
};

ccEvMsgData pcMsg2_06[1] = {
    { 0, 0, "Tu as entendu ? Les problèmes\0seraient dus à des hackers." },
};

ccEvMsgData pcMsg2_16[2] = {
    { 1, 0, "Tu as entendu ?\0" },
    { 0, 0, "Shiosame, celui qui faisait la\0voix du capitaine dans \"Space\0Ship Super Nova\", est mort." },
};

ccEvMsgData pcMsg2_26[2] = {
    { 1, 0, "L'autre jour, j'ai crié \"I am\0a hacker !\" pour tester mon\0anglais et ils ont failli fermer" },
    { 0, 0, "mon compte. J'ai dit ça parce que\0les gens en parlaient. Mais\0qu'est-ce que ça veut dire ?" },
};

ccEvMsgData pcMsg2_07[2] = {
    { 0x1, 0, "Mmm ? Tu as l'air guilleret. Une\0bonne nouvelle ?" },
    { 0, 0, "Ouais... C'est le jeu... =)" },
};

ccEvMsgData pcMsg2_17[2] = {
    { 0x1, 0, "Ils sont en train d'analyser la\0voix de M. Shiosame dans \"Space\0Ship Super Nova\"." },
    { 0, 0, "M. Shiosame est le seul à pouvoir\0doubler le capitaine, alors c'est\0plutôt cool." },
};

ccEvMsgData pcMsg2_27[2] = {
    { 0x1, 0, "J'ai un ami aux Etats-Unis !\0J'espère que mon anglais va\0s'améliorer maintenant !" },
    { 0, 0, "Nous ne parlons que d'animations.\0Nous ne sommes que des otakus. ;-)" },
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
    { 0x100, 0, "J'aimerais trouver de bons objets.\0\0" },
};

ccEvMsgData pcMsg3_10[1] = {
    { 0, 0, "Quand tu entends parler\0d'incidents, tu ne te dis pas que\0tu as de la chance d'être là ?" },
};

ccEvMsgData pcMsg3_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg3_01[1] = {
    { 0, 0, "Je n'ai jamais de chance... et\0avec les zones non plus..." },
};

ccEvMsgData pcMsg3_11[1] = {
    { 0, 0, "Il m'est arrivé quelque chose\0d'inquiétant aujourd'hui. 50 chats\0noirs sont apparus devant moi et" },
};

ccEvMsgData pcMsg3_21[2] = {
    { 0x1, 0, "m'ont fixée. Qu'en dis-tu ?\0Hé, tu as un truc sur l'épaule !" },
    { 0, 0, "Quoi ? Non, je n'ai jamais vu de\0puissants guerriers fantômes !\0" },
};

ccEvMsgData pcMsg3_02[2] = {
    { 0x1, 0, "Le seul objet rare que j'ai...\0\0" },
    { 0, 0, "C'est Orca qui me l'a donné... Je\0me demande ce qu'il devient..." },
};

ccEvMsgData pcMsg3_12[2] = {
    { 0x1, 0, "Je dois faire partie de ces filles\0qui sont maudites à jamais...\0Tu vois ce que je veux dire ?" },
    { 0, 0, "Ouais, c'est ça. Je me demande ce\0qui va se passer maintenant ?\0" },
};

ccEvMsgData pcMsg3_22[2] = {
    { 0x1, 0, "Tu sais quoi ? Ca reste entre toi\0et moi... je vois des fantômes..." },
    { 0, 0, "Il y a une fille au teint blême\0derrière toi !!!\0\0" },
};

ccEvMsgData pcMsg3_03[1] = {
    { 0, 0, "J'ai perdu l'objet rare quand le\0serveur a planté... Je n'ai\0vraiment pas de chance... J'espère\0" },
};

ccEvMsgData pcMsg3_13[1] = {
    { 0, 0, "que ce n'est pas ma poisse qui a\0fait planter le serveur ?! Hé,\0pourquoi tu détournes les yeux ?!" },
};

ccEvMsgData pcMsg3_23[2] = {
    { 1, 0, "Que ça reste entre toi et moi\0hein... je vois... des fantômes..." },
    { 0, 0, "Je vois une silhouette de pierre\0derrière toi... mais pourquoi ?" },
};

ccEvMsgData pcMsg3_04[1] = {
    { 0, 0, "Je trouverai peut-être quelque\0chose de nouveau sur \x83\xA9. Mouais..." },
};

ccEvMsgData pcMsg3_14[2] = {
    { 1, 0, "Chez moi, toute la vaisselle est\0en plastique.\0\0" },
    { 0, 0, "Tout serait déjà cassé si elle\0était en verre. C'est juste l'un\0de ces fameux \"pressentiments\"..." },
};

ccEvMsgData pcMsg3_24[2] = {
    { 1, 0, "Les lumières de Carmina Gadelica\0sont magnifiques. On dirait des\0bijoux dans le ciel." },
    { 0, 0, "Elles brillent trop pour moi.\0\0\0" },
};

ccEvMsgData pcMsg3_05[1] = {
    { 0, 0, "Ils m'appellent \"Dame Malchance\".\0Je n'ai de la chance que pour...\0les intoxications alimentaires..." },
};

ccEvMsgData pcMsg3_15[2] = {
    { 1, 0, "Il n'y a jamais de lacets sur mes\0chaussures." },
    { 0, 0, "Je ne sais pas pourquoi, mais sur\0moi, ils se cassent tout le temps." },
};

ccEvMsgData pcMsg3_25[2] = {
    { 1, 0, "J'ai rencontré quelqu'un pour la\0première fois et nous avons fini\0par jouer toute la nuit." },
    { 0, 0, "Mais quelqu'un m'a dit que le\0serveur était en panne ce jour-là\0et que c'était impossible." },
};

ccEvMsgData pcMsg3_06[1] = {
    { 0, 0, "Les virus sont effrayants..." },
};

ccEvMsgData pcMsg3_16[2] = {
    { 1, 0, "Je reçois environ 10 e-mails par\0jour et au moins 4 d'entre eux ont\0des pièces attachées." },
    { 0, 0, "Alors mieux vaut être préparée.\0\0\0" },
};

ccEvMsgData pcMsg3_26[2] = {
    { 1, 0, "Ca reste entre toi et moi hein,\0mais l'autre jour, je me suis\0endormie pendant que je jouais." },
    { 0, 0, "A mon réveil, je me suis excusée,\0mais mes amis m'ont dit : \"Quoi ?\0Non, tu jouais bien !\" Bizarre..." },
};

ccEvMsgData pcMsg3_07[2] = {
    { 0x1, 0, "Regarde !! Même avec ma poisse,\0j'ai réussi à avoir un objet rare !" },
    { 0, 0, "Ils ne peuvent plus m'appeler\0\"Dame Malchance\" !!" },
};

ccEvMsgData pcMsg3_17[2] = {
    { 0x1, 0, "Oh, avant je ne recevais que de\0la pub, mais maintenant, je\0reçois aussi des prix !!" },
    { 0, 0, "J'ai eu un nouveau PC pour 200 $ !\0\0\0" },
};

ccEvMsgData pcMsg3_27[2] = {
    { 0x1, 0, "Oh, je me suis fait une amie.\0C'est la fille à la jupe rouge qui\0n'arrête pas de me regarder." },
    { 0, 0, "Quoi ? Un fantôme ? Il n'y a pas\0de fantômes ! Oh, attends. Je suis\0au troisième étage... Hein ?" },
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
    { 0x100, 0, "Yo yo ! Tu t'éclates ?" },
};

ccEvMsgData pcMsg4_10[1] = {
    { 0, 0, "Hé ! Tu n'es pas la sorcière !\0J'ai confondu à cause du rouge.\0Pardon, il faut que j'y aille." },
};

ccEvMsgData pcMsg4_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg4_01[1] = {
    { 0, 0, "Ce jeu est vraiment géééniaaal !\0Comment ? Non, je ne suis pas\0l'un des programmeurs. =)" },
};

ccEvMsgData pcMsg4_11[1] = {
    { 0, 0, "Ce jeu est dément ! Le scénario\0et le design déchirent tout !" },
};

ccEvMsgData pcMsg4_21[1] = {
    { 0, 0, "Dis bonjour à Piros de ma part.\0" },
};

ccEvMsgData pcMsg4_02[1] = {
    { 0, 0, "Le sélecteur aléatoire de zone est\0super ! Ca donne des frissons !" },
};

ccEvMsgData pcMsg4_12[2] = {
    { 0x1, 0, "Je suis allé me balader avec cette\0fille et ça semblait si réel !" },
    { 0, 0, "C'est le destin qui nous a réunis.\0\0" },
};

ccEvMsgData pcMsg4_22[2] = {
    { 0x1, 0, "J'ai eu une drôle de rougeur la\0semaine dernière. Le docteur a dit\0que c'était une piqûre d'insecte." },
    { 0, 0, "Attention où tu mets les pieds !" },
};

ccEvMsgData pcMsg4_03[1] = {
    { 0, 0, "Le serveur a planté ? Ca m'est\0égal. Tout va bien !!" },
};

ccEvMsgData pcMsg4_13[1] = {
    { 0, 0, "C'est intéressant parce que le\0serveur plante. Tu vois ce que je\0veux dire ?!" },
};

ccEvMsgData pcMsg4_23[1] = {
    { 0, 0, "Je suis complètement dingue. Mes\0devoirs s'accumulent, mais je\0préfère jouer à \"The World\"..." },
};

ccEvMsgData pcMsg4_04[1] = {
    { 0, 0, "Wouhou ! Le serveur \x83\xA9 est ouvert.\0Ca va devenir intéressant !\0\0" },
};

ccEvMsgData pcMsg4_14[2] = {
    { 1, 0, "Tu sembles beaucoup jouer avec des\0filles, mais il s'agit d'un jeu en\0ligne, alors ce ne sont peut-être" },
    { 0, 0, "pas des filles. Je ne veux pas me\0vanter, mais la fille avec qui je\0joue est en fait une nonne !" },
};

ccEvMsgData pcMsg4_24[1] = {
    { 0, 0, "Je suis si stressé quand je suis à\0Carmina Gadelica ! Attention hein,\0je n'ai aucune arrière-pensée." },
};

ccEvMsgData pcMsg4_05[1] = {
    { 0, 0, "Ouais, on dirait que ça va mal.\0Mais bon, ça fait partie du jeu." },
};

ccEvMsgData pcMsg4_15[1] = {
    { 0, 0, "Même si le monde s'écroule, je\0pourrai continuer à vivre tant que\0la nonne sera près de moi !\0" },
};

ccEvMsgData pcMsg4_25[2] = {
    { 1, 0, "Je ne sais pas pourquoi, mais ils\0ont fermé mon compte !" },
    { 0, 0, "J'ai créé un autre compte au cas\0où ce genre de chose arriverait,\0mais je n'arrive pas à le croire !" },
};

ccEvMsgData pcMsg4_06[1] = {
    { 0, 0, "Un virus ? Des hackers ? Et alors.\0Le jeu devient plus intéressant !!" },
};

ccEvMsgData pcMsg4_16[1] = {
    { 0, 0, "Si le hacker était une nonne,\0je lui pardonnerai ! Une nonne\0hacker, ce serait génial, non ?" },
};

ccEvMsgData pcMsg4_26[1] = {
    { 0, 0, "Ce n'est pas un bug ! Ce sont\0juste de jolis modèles !" },
};

ccEvMsgData pcMsg4_07[1] = {
    { 0, 0, "Plus les joueurs sont nombreux,\0plus le jeu devient intéressant." },
};

ccEvMsgData pcMsg4_17[2] = {
    { 1, 0, "J'ai rencontré la nonne dans\0la réalité.\0\0" },
    { 0, 0, "Je suis désolé, j'avais tort !\0\0" },
};

ccEvMsgData pcMsg4_27[1] = {
    { 0, 0, "Ne me parle pas comme ça, ça me\0tape sur les nerfs !\0\0" },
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
    { 0, 0, "Oh... Ca... re... commence... à...\0ra... len... tir... Je...\0reviendrai...plus... tard..." },
};

ccEvMsgData pcMsg5_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg5_01[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... Désolé... connexion lente...\0" },
};

ccEvMsgData pcMsg5_11[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Hé, c'est censé être du haut\0débit..." },
};

ccEvMsgData pcMsg5_21[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Puis-je... t'aider ? Désolée... \0ça va... encore... planter...\0\0" },
};

ccEvMsgData pcMsg5_02[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... Ma connexion... est... très\0lente... Essaie de... ne... pas\0trop... me... parler..." },
};

ccEvMsgData pcMsg5_12[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Attends... tu peux... me... voir ?\0C'est... si... lent..." },
};

ccEvMsgData pcMsg5_22[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "PING... 3000... Ca signifie quoi ?" },
};

ccEvMsgData pcMsg5_03[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... Le serveur a planté ? Ca\0m'arrive... tous... les jours...\0... hahahahahaha...=(" },
};

ccEvMsgData pcMsg5_13[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Heu... pardon... ça a planté...\0j'ai dû... redémarrer..." },
};

ccEvMsgData pcMsg5_23[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Est-ce que... j'ai vraiment...\0l'air de marcher... normalement ?\0On dirait que je zappe..." },
};

ccEvMsgData pcMsg5_04[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... le serveur \x83\xA9... est ouvert...\0Ca m'a pris... 20 min... pour...\0recevoir cet... e-mail..." },
};

ccEvMsgData pcMsg5_14[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "... C'est bizarre... \"The World\"\0bouffe... toute ma... mémoire...\0Je vais... appeler... CC Corp.\0" },
};

ccEvMsgData pcMsg5_24[3] = {
    { 0x1, 0, "........." },
    { 0x1, 0, "........." },
    { 0, 0, "Il y a... plus de monde... sur les\0nouveaux serveurs... alors c'est\0plus... lourd que... d'habitude." },
};

ccEvMsgData pcMsg5_05[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "... c'est... fou..." },
};

ccEvMsgData pcMsg5_15[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "Les gens... du service\0clientèle... de CC Corp... disent\0qu'ils... ne... savent pas......." },
};

ccEvMsgData pcMsg5_25[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "... Ca plante... à chaque fois...\0que je combats... des monstres.\0Alors je ne peux... pas avancer..." },
};

ccEvMsgData pcMsg5_06[2] = {
    { 1, 0, "........." },
    { 0, 0, "Les hackers... font... assez peur." },
};

ccEvMsgData pcMsg5_16[2] = {
    { 1, 0, "........." },
    { 0, 0, "Je crois que... je vais... être...\0dé... connectée... avant que le...\0virus ne soit... téléchargé..." },
};

ccEvMsgData pcMsg5_26[2] = {
    { 1, 0, "........." },
    { 0, 0, "... Je parie... que les hackers...\0ont des connexions phénoménales." },
};

ccEvMsgData pcMsg5_07[1] = {
    { 0, 0, "C'est incroyable ce que c'est\0agréable de parler à cette\0vitesse. Je suis enfin libre !!!" },
};

ccEvMsgData pcMsg5_17[1] = {
    { 0, 0, "Je crois que je suis en train de\0perdre ma forme à force de jouer\0toute la journée." },
};

ccEvMsgData pcMsg5_27[2] = {
    { 1, 0, "..........................." },
    { 0, 0, "... Oh, c'est réparé. Ca continue\0à planter par moments, mais c'est\0beaucoup mieux qu'avant !" },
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
    { 0x100, 0, "Salut ! Quoi de neuf ?" },
};

ccEvMsgData pcMsg6_10[1] = {
    { 0, 0, "Hé ! Je viens de recevoir un mail\0d'Ushiwaka. Il faut que j'y aille." },
};

ccEvMsgData pcMsg6_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg6_01[1] = {
    { 0, 0, "Les Heavy Axemen sont trop lents !\0J'aurais dû prendre un Twin Blade." },
};

ccEvMsgData pcMsg6_11[1] = {
    { 0, 0, "En y repensant, Benkei utilisait\0une lance, pas une hache... Je\0vais refaire mon personnage." },
};

ccEvMsgData pcMsg6_21[1] = {
    { 0, 0, "Tu vas me donner cet objet ?\0Je suis Benkei ; tu sais que je\0collectionne les armes, non ?\0" },
};

ccEvMsgData pcMsg6_02[1] = {
    { 0, 0, "Les Heavy Axemen sont trop lents !\0J'aurais dû prendre un Twin Blade." },
};

ccEvMsgData pcMsg6_12[1] = {
    { 0, 0, "J'ai un ami qui s'appelle Ushiwaka\0et il est trop cool. J'aimerais\0bien être comme lui." },
};

ccEvMsgData pcMsg6_22[1] = {
    { 0, 0, "Les gens me donnent souvent des\0objets, mais ils sont inutiles.\0" },
};

ccEvMsgData pcMsg6_03[2] = {
    { 0x1, 0, "Attaques sur fantômes inutiles.\0" },
    { 0, 0, "Il me faudrait de la magie...\0\0\0" },
};

ccEvMsgData pcMsg6_13[1] = {
    { 0, 0, "Quand j'en ai parlé à Hayate, elle\0m'a dit que le Heavy Axeman était\0cool. Ok, il est puissant, mais..." },
};

ccEvMsgData pcMsg6_23[1] = {
    { 0, 0, "J'en ai trouvé un super dans un\0trésor, mais j'ai dû le stocker\0car je ne pouvais pas tout porter." },
};

ccEvMsgData pcMsg6_04[2] = {
    { 0x1, 0, "La tolérance \"physique\" n'agit pas\0contre le sommeil et les charmes." },
    { 0, 0, "J'aimerais juste que ma tolérance\0\"spirituelle\" augmente..." },
};

ccEvMsgData pcMsg6_14[2] = {
    { 0x1, 0, "Bien que je ne sois qu'un\0personnage de jeu, j'ai un point\0faible, comme le vrai Benkei." },
    { 0, 0, "Il est fort possible que j'ai\0raté mes examens.\0" },
};

ccEvMsgData pcMsg6_24[2] = {
    { 0x1, 0, "Je collectionne des armes proches\0des vraies, mais le vrai moi\0gardait celles de ses ennemis." },
    { 0, 0, "J'peux pas tuer de joueur dans\0cette version de \"The World\"...\0tant pis.\0\0" },
};

ccEvMsgData pcMsg6_05[2] = {
    { 0x1, 0, "J'ai toutes les armures de \"Feu\"." },
    { 0, 0, "... mais elles n'ont servi à rien\0contre Dalaigon... je vais sans\0doute passer à \"l'Eau\" cette fois." },
};

ccEvMsgData pcMsg6_15[2] = {
    { 0x1, 0, "Je n'ai pas raté mes examens !\0Mais il s'en est fallu de peu. :-)" },
    { 0, 0, "Si je les avais ratés, ma mère\0m'aurait confisqué le jeu, mais\0je suis libre de jouer maintenant." },
};

ccEvMsgData pcMsg6_25[2] = {
    { 0x1, 0, "J'ai une jolie collection d'armes\0maintenant. Je me demande combien\0je pourrais en tirer..." },
    { 0, 0, "Oh ! Je ne devrais pas avoir ce\0genre d'idées !\0" },
};

ccEvMsgData pcMsg6_06[2] = {
    { 0x1, 0, "J'ai tous les dons d'attaque, mais\0je n'ai soigné personne, j'arrête." },
    { 0, 0, "Tu dois être capable de soigner." },
};

ccEvMsgData pcMsg6_16[2] = {
    { 0x1, 0, "Ushiwaka est en retard... Je\0l'attends pour venir, mais il\0n'est pas encore arrivé." },
    { 0, 0, "Est-ce qu'il a peur de ça ? Il ne\0deviendra jamais mon rival s'il a\0peur de ce genre de chose !\0" },
};

ccEvMsgData pcMsg6_26[2] = {
    { 0x1, 0, "Les joueurs m'ont donné de bonnes\0armes depuis que la ville est sens\0dessus dessous." },
    { 0, 0, "Une étrange rumeur circule. Je me\0demande si les gens vont quitter\0le jeu. Oh, on verra bien." },
};

ccEvMsgData pcMsg6_07[1] = {
    { 0, 0, "Les Heavy Axemen sont lents, mais\0ils sont solides." },
};

ccEvMsgData pcMsg6_17[1] = {
    { 0, 0, "Benkei a la force et Ushiwaka a\0les dons ! Nous sommes aussi bons\0que ces types de l'azur !" },
};

ccEvMsgData pcMsg6_27[1] = {
    { 0, 0, "Ah, j'ai aussi 100 armes, mais\0je ne peux plus récupérer\0d'objets. Que puis-je faire ?" },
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
    { 0x100, 0, "Bonsoir. Comment ça va ?" },
};

ccEvMsgData pcMsg7_10[1] = {
    { 0, 0, "Quoi ? Serait-ce un appel au\0secours ?! La belle Twin Blade\0Hayate arrive. Tiens bon !" },
};

ccEvMsgData pcMsg7_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg7_01[1] = {
    { 0, 0, "Les Twin Blades sont faibles ?\0Un Heavy Blade aurait été mieux.\0" },
};

ccEvMsgData pcMsg7_11[2] = {
    { 0x1, 0, "Twin Blade rugissant...Hayate Beam\0Maintenant, c'est à moi que tu as\0affaire, à la belle Hayate !" },
    { 0, 0, "Oh ! Depuis combien de temps\0es-tu là ?!" },
};

ccEvMsgData pcMsg7_21[2] = {
    { 0x1, 0, "Hé, attends un peu ! Je n'avais\0encore jamais vu cette arme !" },
    { 0, 0, "Oh... attends. C'est bon... tu\0n'aimerais pas avoir quelque chose\0de plus puissant ?" },
};

ccEvMsgData pcMsg7_02[1] = {
    { 0, 0, "Les Twin Blades sont faibles ?\0Un Heavy Blade aurait été mieux.\0" },
};

ccEvMsgData pcMsg7_12[2] = {
    { 0x1, 0, "Je veux faire de l'effet quand\0j'interviens...\0\0" },
    { 0, 0, "Mais il faut que je monte d'un\0niveau avant de tenter quoi que ce\0soit. Sinon, ce serait gênant." },
};

ccEvMsgData pcMsg7_22[2] = {
    { 0x1, 0, "Hé, attends un peu ! Je n'avais\0encore jamais vu cette arme !" },
    { 0, 0, "Où est-ce que tu l'as eue ? Je\0veux la même. Hahaha." },
};

ccEvMsgData pcMsg7_03[2] = {
    { 0x1, 0, "Les dons magiques ne marchent\0jamais très bien sur les Golems.\0\0" },
    { 0, 0, "J'aurais mieux fait de privilégier\0les dons d'attaque." },
};

ccEvMsgData pcMsg7_13[1] = {
    { 0, 0, "Quand j'ai parlé avec Benkei, nous\0étions tous les deux jaloux de nos\0métiers respectifs...\0" },
};

ccEvMsgData pcMsg7_23[2] = {
    { 0x1, 0, "Hé ! Tu as eu une nouvelle arme ?\0\0" },
    { 0, 0, "Comment as-tu rassemblé autant\0d'armes en si peu de temps ?!" },
};

ccEvMsgData pcMsg7_04[2] = {
    { 0x1, 0, "Malgré une tolérance spirituelle\0élevée, je suis encore vulnérable\0au poison et à la paralysie.\0" },
    { 0, 0, "Argh ! Que dois-je faire pour\0accroître ma tolérance physique ?\0" },
};

ccEvMsgData pcMsg7_14[2] = {
    { 0x1, 0, "Si tu as un quelconque problème,\0dis-le-moi et la belle guerrière\0Hayate s'en occupera !" },
    { 0, 0, "Oh, mais tu as l'air plus fort que\0moi. Je peux compter sur toi quand\0j'aurai des ennuis." },
};

ccEvMsgData pcMsg7_24[1] = {
    { 0, 0, "Quelle est l'arme de Twin Blade la\0plus puissante sur le serveur \x83\xA9 ?\0Je l'aurai en premier cette fois !" },
};

ccEvMsgData pcMsg7_05[2] = {
    { 0x1, 0, "Bon sang ! Les attaques avec dons\0des armures \"Eau\" sont restées\0sans effet..." },
    { 0, 0, "... contre l'Hydrosaure ! Je vais\0reprendre l'Elément \"Feu\" pour me\0venger." },
};

ccEvMsgData pcMsg7_15[2] = {
    { 0x1, 0, "L'autre jour, j'ai essayé d'aider\0des gens, comme tout bon héros." },
    { 0, 0, "Mais les monstres étaient plus\0puissants que prévu, alors je suis\0morte ! Il me faut plus de force !" },
};

ccEvMsgData pcMsg7_25[1] = {
    { 0, 0, "Quoi ? Où as-tu eu cette arme ?!\0J'ouvre tous les coffres, mais je\0ne l'avais encore jamais vue !\0" },
};

ccEvMsgData pcMsg7_06[2] = {
    { 0x1, 0, "J'avais plein de dons de soin,\0mais ils nous sont tombés dessus\0et la partie était finie..." },
    { 0, 0, "Tout ça pour dire qu'il te faut\0des dons d'attaque efficaces\0contre les plus balèzes." },
};

ccEvMsgData pcMsg7_16[1] = {
    { 0, 0, "Twin Blade rugissant, Justice\0Hayate Belle guerrière Hayate !" },
};

ccEvMsgData pcMsg7_26[2] = {
    { 0x1, 0, "Attends un peu ! Je n'avais\0encore jamais vu cette arme !" },
    { 0, 0, "Tu as plein d'armes différentes !\0Je suis impressionnée. Donne-moi\0tout ce que tu n'utilises pas ! ;)" },
};

ccEvMsgData pcMsg7_07[1] = {
    { 0, 0, "Les Twin Blades sont faibles, mais\0ils sont très rapides !" },
};

ccEvMsgData pcMsg7_17[2] = {
    { 1, 0, "Je m'améliore en tant qu'héroïne !\0Hayate Belle guerrière Hayate !" },
    { 0, 0, "Je devrais peut-être former une\0équipe. Je serai le Ranger Rouge !\0\0" },
};

ccEvMsgData pcMsg7_27[2] = {
    { 1, 0, "Hé, ce ne serait pas là l'une des\0plus puissantes armes de Twin\0Blade ? Tu es vraiment fascinant !" },
    { 0, 0, "Oh, je suis désolée ! Je ne\0devrais pas te parler comme ça." },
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
    { 0x100, 0, "Quoi de neuf !\0\0" },
};

ccEvMsgData pcMsg8_10[1] = {
    { 0, 0, "Tu aimes les ragots, non ? Eh bien\0prépare-toi car je vais bientôt\0avoir des infos croustillantes." },
};

ccEvMsgData pcMsg8_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg8_01[2] = {
    { 0x1, 0, "Ce n'est pas différent avec le W3\0à fond ? Je me disais que le patch\0ne pourrait pas y remédier." },
    { 0, 0, "Ceci dit, CC fait du bon boulot." },
};

ccEvMsgData pcMsg8_11[1] = {
    { 0, 0, "C'est si intense ! Pour moi, ça\0ressemble à un combo de 100 coups." },
};

ccEvMsgData pcMsg8_21[1] = {
    { 0, 0, "Apparemment, le prochain président\0sait ce qui se passe, mais je\0doute qu'il résolve le pb de GDO." },
};

ccEvMsgData pcMsg8_02[2] = {
    { 0x1, 0, "Le type de \x83\xB0 qui s'opposaient aux\0deux du ciel et de la mer azur..." },
    { 0, 0, "J'ai entendu qu'il serait très\0énervé. Ce n'est qu'une rumeur.\0\0" },
};

ccEvMsgData pcMsg8_12[2] = {
    { 0x1, 0, "Tu as lu Game Weekly ? Ca craint !\0Je déteste le BQ Gen." },
    { 0, 0, "C'est ce qui arrive quand on\0balance trop de rayons aux gens." },
};

ccEvMsgData pcMsg8_22[1] = {
    { 0, 0, "Le président de Jyoto Elec. s'est\0encore fait agresser. Mais qui\0garderait 1 million de $ sur lui ?" },
};

ccEvMsgData pcMsg8_03[1] = {
    { 0, 0, "Sur ce qu'on disait avant,\0il paraît que des gars de la\0maintenance se sont fait tabasser." },
};

ccEvMsgData pcMsg8_13[1] = {
    { 0, 0, "Alors quelles sont les nouvelles ?\0Est-ce que tu vas commencer à\0gagner du blé ? Je parie que oui." },
};

ccEvMsgData pcMsg8_23[1] = {
    { 0, 0, "Madame Cobalt ne fait pas du tout\0ses 95 ans ! Je suppose que toute\0cette chirurgie finit par payer..." },
};

ccEvMsgData pcMsg8_04[2] = {
    { 0x1, 0, "Si le serveur \x83\xA9 est ouvert, c'est\0qu'ils ont renforcé le NEL. Hé, il\0sera en vente dans 2 mois." },
    { 0, 0, "Même si tu ne connais pas bien PA,\0ils ne commenceraient pas avec du\0japonais uniquement, non ?\0" },
};

ccEvMsgData pcMsg8_14[2] = {
    { 0x1, 0, "L'autre jour, je suis allé au\0Comiket. \"Studio Red Frog\" avait\0un énorme stand et ils ont tout" },
    { 0, 0, "vendu ! 10 000 exemplaires en une\0heure ! J'en ai pris une et c'est\0super !" },
};

ccEvMsgData pcMsg8_24[2] = {
    { 0x1, 0, "Ce sera dans le \"Flesh!\" de ce\0mois-ci, mais Kaki et Sawa vont\0partir !" },
    { 0, 0, "Je suis complètement déprimé ! Je\0ne vais pas m'en remettre.\0\0" },
};

ccEvMsgData pcMsg8_05[2] = {
    { 0x1, 0, "Il y a des gens bizarres derrière\0CC Corp., mais la plupart ne\0sont-ils pas avec W ?" },
    { 0, 0, "Ils ne se mélangent pas avec les\0\"badges blancs.\" Je parie que\0" "2 ou 3 se sont fait virer..." },
};

ccEvMsgData pcMsg8_15[2] = {
    { 0x1, 0, "Le magazine que j'ai eu l'autre\0jour était génial ! Il est déjà à\0" "500 $ sur une enchère en ligne !" },
    { 0, 0, "Je crois que tout le monde\0l'adore. Vraiment." },
};

ccEvMsgData pcMsg8_25[2] = {
    { 0x1, 0, "Le roman \"Les liens du sang\" s'est\0vendu à plus de 5 millions\0d'exemplaires et George Stevens va" },
    { 0, 0, "en faire un film ! L'auteur était\0inconnu. Le rêve américain, quoi !\0" },
};

ccEvMsgData pcMsg8_06[2] = {
    { 0x1, 0, "Les types de la sécurité doivent\0être dégoûtés que PD et Ice aient\0été éliminés..." },
    { 0, 0, "Je parie qu'ils doivent regretter\0le temps des firewalls..." },
};

ccEvMsgData pcMsg8_16[1] = {
    { 0, 0, "Pour obtenir Shira dans \"Twinkle\0Diary\", tu dois danser la samba à\0" "5h à l'école et la nettoyer !" },
};

ccEvMsgData pcMsg8_26[1] = {
    { 0, 0, "Appelly s'est fait retirer son\0grain de beauté ! Je suis 100%\0avec elle !" },
};

ccEvMsgData pcMsg8_07[1] = {
    { 0, 0, "Une fracto-fusion ?\0C'est donc ça..." },
};

ccEvMsgData pcMsg8_17[2] = {
    { 1, 0, "Tu as lu Game 2 ? Je suis dans\0Hijiki dans \"Twinkle Diary 2\" !\0\0" },
    { 0, 0, "L'oreiller de Shira était à 2000 $\0sur le site de vente aux enchères.\0" },
};

ccEvMsgData pcMsg8_27[1] = {
    { 0, 0, "L'oignon de Tetsuko grandit à vue\0d'œil ! Je me demande pourquoi\0elle fait ça." },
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
    { 0x100, 0, "Comment ça va toi ?" },
};

ccEvMsgData pcMsg9_10[1] = {
    { 0, 0, "Je m'absente 1 sec pour discuter\0et ma boîte aux lettres explose.\0" "2 secondes, je vais faire du tri." },
};

ccEvMsgData pcMsg9_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg9_01[1] = {
    { 0, 0, "Je viens de commencer ce jeu et\0finalement, je m'y fais bien." },
};

ccEvMsgData pcMsg9_11[1] = {
    { 0, 0, "J'espère me faire plein d'amis.\0\0" },
};

ccEvMsgData pcMsg9_21[1] = {
    { 0, 0, "Il y a beaucoup de disputes dans\0mon groupe. J'aimerais que nous\0puissions tous nous entendre." },
};

ccEvMsgData pcMsg9_02[2] = {
    { 0x1, 0, "Tu ne te baladais pas avec Orca,\0l'autre jour ?\0" },
    { 0, 0, "Ce doit être impressionnant de\0connaître une telle star." },
};

ccEvMsgData pcMsg9_12[2] = {
    { 0x1, 0, "Mmm... si tu connais Orca, tu dois\0aussi connaître Balmung, non ?" },
    { 0, 0, "Mmm... tu crois que tu peux me\0les présenter ?\0\0" },
};

ccEvMsgData pcMsg9_22[2] = {
    { 0x1, 0, "Je crois que ma cousine me\0déteste. Plutôt triste, hein ?" },
    { 0, 0, "Mais je vais m'en sortir. Je\0n'abandonne pas." },
};

ccEvMsgData pcMsg9_03[1] = {
    { 0, 0, "Tu n'as pas eu de problème quand\0le jeu a planté ?" },
};

ccEvMsgData pcMsg9_13[1] = {
    { 0, 0, "Mon but est de me faire 100 amis !\0J'en suis à 38... plus que 62 !" },
};

ccEvMsgData pcMsg9_23[2] = {
    { 0x1, 0, "Je n'ai pas vu tout de suite que\0le serveur avait planté. J'étais\0au téléphone, un coup de bol ! Je" },
    { 0, 0, "peux dire merci à mon ami !" },
};

ccEvMsgData pcMsg9_04[1] = {
    { 0, 0, "C'est super que le serveur \x83\xA9 soit\0de nouveau opérationnel, non ?" },
};

ccEvMsgData pcMsg9_14[2] = {
    { 1, 0, "L'autre jour, j'ai vu Balmung dans\0cette ville ! *soupir* Il est\0trooooop mignon !" },
    { 0, 0, "Si je devais un jour faire équipe\0avec lui, je m'évanouirais." },
};

ccEvMsgData pcMsg9_24[2] = {
    { 1, 0, "Dans ce monde, les gens sont très\0méchants et blessants entre eux." },
    { 0, 0, "Si seulement ils pensaient plus\0aux autres. La paix, c'est ce\0qu'il y a de mieux." },
};

ccEvMsgData pcMsg9_05[1] = {
    { 0, 0, "Je suis venue, mais le serveur a\0eu des problèmes et donc je ne\0pourrai aller dans aucune zone.\0" },
};

ccEvMsgData pcMsg9_15[1] = {
    { 0, 0, "100 amis ! J'en ai 54 pour le\0moment ! Plus de la moitié !" },
};

ccEvMsgData pcMsg9_25[2] = {
    { 1, 0, "Mon ami et moi sommes allés faire\0un tour en voiture. C'était\0génial ! J'adore les décapotables\0" },
    { 0, 0, "quand il fait beau ! Dommage qu'il\0ait plu au retour. :)" },
};

ccEvMsgData pcMsg9_06[1] = {
    { 0, 0, "Je ne comprends pas ces hackers...\0S'amuser à répandre des virus..." },
};

ccEvMsgData pcMsg9_16[2] = {
    { 1, 0, "100 amis ! J'en suis à 70\0maintenant ! Plus que 30 !\0" },
    { 0, 0, "Il y a beaucoup moins de joueurs\0ces temps-ci, alors je ne sais pas\0si je vais pouvoir y arriver." },
};

ccEvMsgData pcMsg9_26[2] = {
    { 1, 0, "Le PC de ma cousine a été infecté.\0Je crois qu'elle me déteste, alors\0ça fait du bien de parler, mais..." },
    { 0, 0, "Je joue à \"The World\" uniquement\0sur mon PC... que dois-je faire ?" },
};

ccEvMsgData pcMsg9_07[1] = {
    { 0, 0, "Je suis ravi que les serveurs\0tournent bien." },
};

ccEvMsgData pcMsg9_17[2] = {
    { 1, 0, "100 amis ! Ca y est ! J'ai enfin\0atteint les 100 ! Ouaaiiis !" },
    { 0, 0, "Mais je reçois tellement d'e-mails\0tous les jours que je passe toute\0la journée à répondre." },
};

ccEvMsgData pcMsg9_27[2] = {
    { 1, 0, "Mon ami m'a donné quelques leçons\0sur les PC, alors j'ai pu réparer\0l'ordinateur de ma cousine !" },
    { 0, 0, "Je crois que j'étais la seule à\0croire qu'elle ne m'aimait pas.\0Je suis très content." },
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
    { 0x100, 0, "Salut !\0" },
};

ccEvMsgData pcMsg10_10[1] = {
    { 0, 0, "J'espère que la police n'espionne\0pas notre conversation... bon, il\0faut que j'y aille. A +." },
};

ccEvMsgData pcMsg10_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg10_01[1] = {
    { 0, 0, "Ton personnage est plutôt cool !\0\0" },
};

ccEvMsgData pcMsg10_11[1] = {
    { 0, 0, "Même si ce n'est qu'un jeu, c'est\0super cool. J'en apprécie chaque\0minute." },
};

ccEvMsgData pcMsg10_21[1] = {
    { 0, 0, "Les plus cool sont super à voir." },
};

ccEvMsgData pcMsg10_02[2] = {
    { 0x1, 0, "J'ai vu ces deux joueurs vraiment\0cool. Je crois qu'ils s'appelaient\0\"les descendants de Fianna\"..." },
    { 0, 0, "J'aimerais bien les revoir." },
};

ccEvMsgData pcMsg10_12[1] = {
    { 0, 0, "C'est chouette qu'il y ait la\0reconnaissance vocale maintenant.\0Je détestais taper au clavier." },
};

ccEvMsgData pcMsg10_22[1] = {
    { 0, 0, "S'entraîner en tuant. Voilà le\0code de conduite de ce monde...\0\0" },
};

ccEvMsgData pcMsg10_03[1] = {
    { 0, 0, "Il a dû se passer quelque chose." },
};

ccEvMsgData pcMsg10_13[1] = {
    { 0, 0, "Je me demande s'il y a d'autres\0moyens de gagner de l'argent...\0" },
};

ccEvMsgData pcMsg10_23[1] = {
    { 0, 0, "Qu'y a-t-il d'autre dans le jeu ?" },
};

ccEvMsgData pcMsg10_04[1] = {
    { 0, 0, "Je me suis fait éliminer. Le\0serveur \x83\xA9 est un peu trop dur\0pour moi... (TT)" },
};

ccEvMsgData pcMsg10_14[1] = {
    { 0, 0, "Fichus monstres de \x83\xA9... Dans la\0réalité, je ne perdrais pas face à\0de tels vermisseaux !" },
};

ccEvMsgData pcMsg10_24[2] = {
    { 1, 0, "Je sors de la zonzon et j'apprends\0que la famille s'est dispersée. Ca\0ne va pas être facile à vivre." },
    { 0, 0, "Et essayer de garder la tête\0haute... Ca ne va pas être facile.\0" },
};

ccEvMsgData pcMsg10_05[1] = {
    { 0, 0, "Je me sens un peu trahi avec tous\0ces problèmes... pourtant j'aimais\0ce jeu." },
};

ccEvMsgData pcMsg10_15[1] = {
    { 0, 0, "CC Corp. fait-elle vraiment son\0travail ? Je devrais aller voir." },
};

ccEvMsgData pcMsg10_25[2] = {
    { 1, 0, "J'ai rencontré l'un des jeunes\0l'autre jour. Maintenant, il va\0bien et il a deux enfants.\0" },
    { 0, 0, "C'est difficile de s'en sortir,\0une fois qu'on est entré dans ce\0monde. Je suis fier de lui." },
};

ccEvMsgData pcMsg10_06[1] = {
    { 0, 0, "Ils ne savent pas quand le serveur\0\x83\xB6 sera rétabli... C'est\0incroyable, tout ça..." },
};

ccEvMsgData pcMsg10_16[1] = {
    { 0, 0, "Mais est-ce que c'est vrai que\0tout est dû à un virus ?" },
};

ccEvMsgData pcMsg10_26[1] = {
    { 0, 0, "Foutus hackers ! Il suffirait que\0le chef me le demande et je leur\0donnerais une bonne leçon !\0" },
};

ccEvMsgData pcMsg10_07[1] = {
    { 0, 0, "Ton personnage est plutôt cool !\0Woah, impression de déjà vu...\0" },
};

ccEvMsgData pcMsg10_17[2] = {
    { 1, 0, "Les flics m'attendent dehors dans\0la réalité." },
    { 0, 0, "Je me demande à quoi \"The World\"\0ressemblera dans sept\0ans." },
};

ccEvMsgData pcMsg10_27[1] = {
    { 0, 0, "La prochaine fois que je sortirai,\0j'espère qu'on se verra !\0\0\0" },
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
    { 0x100, 0, "Tu sais quoi ?\0\0" },
};

ccEvMsgData pcMsg11_10[1] = {
    { 0, 0, "Quoi ? Qu'est-ce que tu veux ?\0Arrête de me suivre. J'ai à faire." },
};

ccEvMsgData pcMsg11_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg11_01[1] = {
    { 0, 0, "Les objets de cette ville sont\0assez nuls." },
};

ccEvMsgData pcMsg11_11[1] = {
    { 0, 0, "Il y a vraiment des gens pénibles\0ici. Qu'est-ce qui se passe avec\0Yuckey ?! Elle bugge complètement." },
};

ccEvMsgData pcMsg11_21[1] = {
    { 0, 0, "Il y a un prof que tout le monde\0déteste. Voyons comment il réagira\0quand on lui lancera une gomme." },
};

ccEvMsgData pcMsg11_02[1] = {
    { 0, 0, "Les objets de cette ville sont\0assez nuls." },
};

ccEvMsgData pcMsg11_12[1] = {
    { 0, 0, "Il y a ce type qui parle comme un\0yakuza. Il doit être vendeur de\0journaux ou un truc du genre.\0" },
};

ccEvMsgData pcMsg11_22[1] = {
    { 0, 0, "Une fille m'a invité à sortir avec\0elle, mais elle est moche...\0J'espère ne pas tomber sur elle." },
};

ccEvMsgData pcMsg11_03[1] = {
    { 0, 0, "Les serveurs de \"The World\"\0n'arrêtent pas de planter." },
};

ccEvMsgData pcMsg11_13[1] = {
    { 0, 0, "Je parie que c'est de sa faute si\0les serveurs plantent. Bizarre..." },
};

ccEvMsgData pcMsg11_23[1] = {
    { 0, 0, "Alors, que se passe-t-il ce soir ?" },
};

ccEvMsgData pcMsg11_04[1] = {
    { 0, 0, "Ils devraient tous les ouvrir et\0pas seulement le \x83\xA9..." },
};

ccEvMsgData pcMsg11_14[2] = {
    { 1, 0, "Grid ne t'agace pas ? Il n'arrête\0pas de marmonner dans sa barbe." },
    { 0, 0, "Si tu ne t'amuses pas, ne te logge\0pas en premier ! Espèce d'idiot !" },
};

ccEvMsgData pcMsg11_24[2] = {
    { 1, 0, "J'ai demandé à TASK comment lire\0\x83\xA9 et il n'en sait rien ! Il\0devrait faire attention !" },
    { 0, 0, "Quoi ? Si je sais le lire ? Bien\0sûr, c'est comme-tu-sais !\0\0" },
};

ccEvMsgData pcMsg11_05[1] = {
    { 0, 0, "Tu veux dire qu'ils nous\0appâteraient avec des services\0gratuits ou un truc du genre... ?" },
};

ccEvMsgData pcMsg11_15[2] = {
    { 1, 0, "Il y a cette joueuse qui se fait\0appeler Hayate et qui se prend\0pour une héroïne et qui pique" },
    { 0, 0, "mes monstres ! Quelle lâche !\0Elle a lu trop de comics !" },
};

ccEvMsgData pcMsg11_25[2] = {
    { 1, 0, "J'ai assez de problèmes dans ce\0monde, alors pas dans le jeu." },
    { 0, 0, "Il faut que j'appelle Kenji. Il\0boude. Je déteste les mecs jaloux !" },
};

ccEvMsgData pcMsg11_06[1] = {
    { 0, 0, "Avant l'apparition du virus, ils\0auraient dû contrôler la sécurité." },
};

ccEvMsgData pcMsg11_16[1] = {
    { 0, 0, "Yuji est à côté de ses pompes,\0non ? Quel taré ! Je suis sûre\0qu'il crée des virus." },
};

ccEvMsgData pcMsg11_26[1] = {
    { 0, 0, "J'ai vraiment plein de fourches !\0Je viens de faire une permanente,\0alors j'en ai plein." },
};

ccEvMsgData pcMsg11_07[1] = {
    { 0, 0, "Je me plains pas mal, mais j'aime\0toujours ce jeu, tu sais." },
};

ccEvMsgData pcMsg11_17[1] = {
    { 0, 0, "Tu sais, ce sont tous des gens\0plutôt gentils. Qui répand ces\0sales rumeurs ?" },
};

ccEvMsgData pcMsg11_27[2] = {
    { 1, 0, "Le type qui m'a proposé de sortir\0avec lui l'autre jour, n'était pas\0mal, mais pas très beau." },
    { 0, 0, "Quoi ? Je ne devrais pas juger son\0apparence ? Rabat-joie." },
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
    { 0x100, 0, "J'en ai marre.\0\0\0" },
};

ccEvMsgData pcMsg12_10[1] = {
    { 0, 0, "Pfffiou... Je suis crevé,\0j'arrête. Salut.\0\0" },
};

ccEvMsgData pcMsg12_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg12_01[1] = {
    { 0, 0, "... et j'ai envie de dormir...\0\0" },
};

ccEvMsgData pcMsg12_11[2] = {
    { 0x1, 0, "L'émission radio passe ce soir !" },
    { 0, 0, "Tu connais l'émission \"Talk ON\" ?\0C'est hi-la-rant. Talk ON !!\0C'est parti !" },
};

ccEvMsgData pcMsg12_21[2] = {
    { 0x1, 0, "Lalala. C'est quoi cette chanson ?\0Ca fait \"lalalala...\"" },
    { 0, 0, "Elle me trotte dans la tête depuis\0une éternité, mais je n'arrive pas\0à me souvenir du titre." },
};

ccEvMsgData pcMsg12_02[1] = {
    { 0, 0, "... et j'ai envie de dormir...\0\0" },
};

ccEvMsgData pcMsg12_12[2] = {
    { 0x1, 0, "En parlant de radio, ils ont lu\0mon mail de fan le week-end\0dernier. C'était absolument" },
    { 0, 0, "génial ! Talk ON ! Ouais !\0\0" },
};

ccEvMsgData pcMsg12_22[2] = {
    { 0x1, 0, "Lalalala... oui, CETTE chanson !\0Tu vois de laquelle je parle ?\0" },
    { 0, 0, "C'est la seule partie dont je me\0souvienne." },
};

ccEvMsgData pcMsg12_03[1] = {
    { 0, 0, "Je commence à avoir faim. Je crois\0que je vais y aller..." },
};

ccEvMsgData pcMsg12_13[2] = {
    { 0x1, 0, "Oh non ! Ca va bientôt commencer !\0J'y vais. A + !" },
    { 0, 0, "Que ça continue toujours !" },
};

ccEvMsgData pcMsg12_23[2] = {
    { 0x1, 0, "Lalalala..." },
    { 0, 0, "Oh ! Ca y est ! Tu sais, c'est le\0générique de cette émission...\0comment ça s'appelait déjà ?" },
};

ccEvMsgData pcMsg12_04[1] = {
    { 0, 0, "Mince... Je crois que c'est\0l'heure de se délogger..." },
};

ccEvMsgData pcMsg12_14[2] = {
    { 1, 0, "Oh oui. Je crois que j'ai encore\0des cartes postales à envoyer à la\0station de radio." },
    { 0, 0, "Les e-mails sont plus courants,\0mais j'aime le bon vieux courrier." },
};

ccEvMsgData pcMsg12_24[1] = {
    { 0, 0, "Je joue parce que je n'ai pas\0grand-chose à faire, mais ici non\0plus, je ne fais pas grand-chose." },
};

ccEvMsgData pcMsg12_05[1] = {
    { 0, 0, "Les serveurs disjonctent... je\0crois que je vais me délogger." },
};

ccEvMsgData pcMsg12_15[2] = {
    { 1, 0, "Nous ne recevons pas\"Sumi Sumi\0Night\" ici." },
    { 0, 0, "Je pense que je peux capter si je\0bouge l'antenne. Ce n'est pas mal." },
};

ccEvMsgData pcMsg12_25[2] = {
    { 1, 0, "Les serveurs disjonctent... mais\0moi aussi ces derniers temps.\0\0" },
    { 0, 0, "On dirait que je n'ai rien dans la\0tête, mais je pense... à ce que je\0vais manger demain, par exemple." },
};

ccEvMsgData pcMsg12_06[1] = {
    { 0, 0, "C'est bien qu'ils aient trouvé\0la cause du problème... bon, je\0vais me délogger, maintenant." },
};

ccEvMsgData pcMsg12_16[2] = {
    { 1, 0, "Il faut que j'écrive des cartes\0postales maintenant. J'en envoie\0environ 50 par mois." },
    { 0, 0, "Bien sûr, je ne reçois jamais de\0réponses..." },
};

ccEvMsgData pcMsg12_26[2] = {
    { 1, 0, "Il va falloir que je travaille. Je\0n'ai plus beaucoup d'argent.\0\0" },
    { 0, 0, "J'en ai marre des pâtes toutes\0prêtes et il faut que je paye mon\0abonnement aussi.\0" },
};

ccEvMsgData pcMsg12_07[1] = {
    { 0, 0, "Il est temps de partir... mais je\0n'arrive pas à m'arrêter..." },
};

ccEvMsgData pcMsg12_17[2] = {
    { 1, 0, "Il faut que je trouve la raison de\0ma lassitude et que j'y remédie.\0Voyons..." },
    { 0, 0, "Pas de travail, pas d'argent, ma\0copine m'a quitté et je n'ai pas\0d'amis. Ok, je suis dépressif." },
};

ccEvMsgData pcMsg12_27[2] = {
    { 1, 0, "J'ai faim. Je n'ai pas de travail,\0donc pas d'argent. Je ne peux même\0pas m'acheter à manger." },
    { 0, 0, "Parfois, j'aimerais que mes PO\0dans \"The World\" soient réelles.\0" },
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
    { 0x100, 0, "Ca me tape sur les nerfs..." },
};

ccEvMsgData pcMsg13_10[1] = {
    { 0, 0, "Il y a tant de questions dans la\0vie... Pourquoi, pourquoi ? C'est\0l'éternelle question." },
};

ccEvMsgData pcMsg13_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg13_01[1] = {
    { 0, 0, "Il y a toujours des gens ici...\0Comment gagnent-ils leur vie ?\0\0" },
};

ccEvMsgData pcMsg13_11[1] = {
    { 0, 0, "Je ne change pas de niveau alors\0que j'ai combattu plein d'ennemis." },
};

ccEvMsgData pcMsg13_21[1] = {
    { 0, 0, "Beaucoup de bateaux ont vogué sur\0ce fleuve, mais il n'y en a plus.\0Que s'est-il passé ?" },
};

ccEvMsgData pcMsg13_02[1] = {
    { 0, 0, "Orca de la mer azur... Je ne l'ai\0pas vu depuis longtemps, tiens..." },
};

ccEvMsgData pcMsg13_12[1] = {
    { 0, 0, "J'ai commencé à 8 heures et quand\0j'ai regardé l'heure à nouveau, il\0était 20 heures... Ca fait peur." },
};

ccEvMsgData pcMsg13_22[1] = {
    { 0, 0, "Tu crois que la chemise de Balmung\0est la même que celle d'Elvis ?" },
};

ccEvMsgData pcMsg13_03[1] = {
    { 0, 0, "Ca ne fait pas si longtemps que le\0serveur a planté... mais il y a\0toujours autant de monde..." },
};

ccEvMsgData pcMsg13_13[1] = {
    { 0, 0, "Le jour où le serveur a planté, ma\0relation aussi a planté." },
};

ccEvMsgData pcMsg13_23[1] = {
    { 0, 0, "Est-ce que les Grunties mangent\0les légumes crus ? Hou hou ?!" },
};

ccEvMsgData pcMsg13_04[1] = {
    { 0, 0, "Ils ont ouvert le serveur \x83\xA9, mais\0à quand le \x83\xB0 et le \x83\xB6 ?\0\0" },
};

ccEvMsgData pcMsg13_14[1] = {
    { 0, 0, "Il y a beaucoup de bâtiments à\0Carmina Gadelica, mais il est\0impossible d'y entrer." },
};

ccEvMsgData pcMsg13_24[1] = {
    { 0, 0, "Je me demande sur quoi volent tous\0ces véhicules à Carmina Gadelica." },
};

ccEvMsgData pcMsg13_05[1] = {
    { 0, 0, "Pourquoi ont-ils toujours des\0problèmes de serveurs ?" },
};

ccEvMsgData pcMsg13_15[1] = {
    { 0, 0, "Pourquoi y a-t-il des problèmes de\0serveur le jour où je peux jouer ?\0Sacrée loi de Murphy... :(" },
};

ccEvMsgData pcMsg13_25[1] = {
    { 0, 0, "Pourquoi les choses que je veux\0sortent quand je n'ai pas un sou ?" },
};

ccEvMsgData pcMsg13_06[1] = {
    { 0, 0, "Pourquoi y a-t-il toujours autant\0de gens malgré le virus ?" },
};

ccEvMsgData pcMsg13_16[1] = {
    { 0, 0, "Je suis étonnée que les serveurs\0fonctionnent encore." },
};

ccEvMsgData pcMsg13_26[1] = {
    { 0, 0, "Le décor est totalement sens\0dessus dessous, mais pas les\0persos. Je me demande pourquoi." },
};

ccEvMsgData pcMsg13_07[1] = {
    { 0, 0, "On dirait que quelque chose a\0changé... Je me demande ce qui\0s'est passé dans \"The World\" ?" },
};

ccEvMsgData pcMsg13_17[1] = {
    { 0, 0, "On dirait que quelque chose a été\0supprimé. Comment ça se fait ?" },
};

ccEvMsgData pcMsg13_27[1] = {
    { 0, 0, "Pourquoi tous ces gens sont-ils\0tombés dans le coma ?" },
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
    { 0x100, 0, "Les chats sont si mignons !" },
};

ccEvMsgData pcMsg14_10[1] = {
    { 0, 0, "Miaou ! Oh, mes chats m'appellent\0Il faut que j'y aille." },
};

ccEvMsgData pcMsg14_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg14_01[1] = {
    { 0, 0, "J'adore leurs pattes..." },
};

ccEvMsgData pcMsg14_11[2] = {
    { 0x1, 0, "Hé-oh ! C'est mon nouveau \"salut\".\0\0" },
    { 0, 0, "Qu'en penses-tu ? Moitié humain,\0moitié chat. Plutôt cool, hein ?" },
};

ccEvMsgData pcMsg14_21[1] = {
    { 0, 0, "Je vais te présenter mes chats :\0Maine, un Maine Coon et Blue, un\0Bleu russe. Originaux les noms," },
};

ccEvMsgData pcMsg14_02[1] = {
    { 0, 0, "hein ? Les chats qui se prélassent\0au soleil ont l'air si paisible." },
};

ccEvMsgData pcMsg14_12[2] = {
    { 0x1, 0, "Tous les amoureux des chats vont\0sans doute le choisir. Il va se\0répandre comme un feu de forêt." },
    { 0, 0, "Tu crois qu'il sera connu ?\0\0" },
};

ccEvMsgData pcMsg14_22[1] = {
    { 0, 0, "Quand les chats crient la nuit, on\0dirait des bébés. Ca fait froid\0dans le dos, mais c'est mignon..." },
};

ccEvMsgData pcMsg14_03[1] = {
    { 0, 0, "Mes chats sont à côté de moi quand\0je vais boire. C'est pour avoir à\0manger, mais c'est adorable." },
};

ccEvMsgData pcMsg14_13[1] = {
    { 0, 0, "J'ai acheté les meilleurs jouets\0pour chat : 100 %% poils de chats.\0J'adore ces animaux." },
};

ccEvMsgData pcMsg14_23[1] = {
    { 0, 0, "J'aimerais être un peu plus comme\0eux. Tu sais s'il y a des garçons\0qui portent ces oreilles de chat ?" },
};

ccEvMsgData pcMsg14_04[1] = {
    { 0, 0, "Mon chat me mord sans arrêt... =)" },
};

ccEvMsgData pcMsg14_14[1] = {
    { 0, 0, "J'ai tendance à me voûter et ma\0mère n'arrête pas de me disputer." },
};

ccEvMsgData pcMsg14_24[1] = {
    { 0, 0, "Quand je vais dans un endroit\0inconnu, j'ai besoin de passer du\0temps avec mes chats." },
};

ccEvMsgData pcMsg14_05[1] = {
    { 0, 0, "Il ne faut pas donner d'oignons ni\0de poireaux aux chats." },
};

ccEvMsgData pcMsg14_28[2] = {
    { 0x1, 0, "En fait, je suis assez agile\0parce que j'adore les chats.\0\0" },
    { 0, 0, "J'ai essayé la position du chat\0d'un art martial chinois ! Ceci\0dit, ce n'est pas très efficace." },
};

ccEvMsgData pcMsg14_29[1] = {
    { 0, 0, "Mon chat dormait sur la voiture\0et j'ai aussi voulu faire une\0sieste. Je me suis fait disputer.\0" },
};

ccEvMsgData pcMsg14_15[1] = {
    { 0, 0, "Il ne faut pas donner d'oignons ni\0de poireaux aux chats." },
};

ccEvMsgData pcMsg14_30[1] = {
    { 0, 0, "Je ne peux pas manger chaud, comme\0mes chats. Il faut que je laisse\0tout refroidir avant de manger." },
};

ccEvMsgData pcMsg14_31[1] = {
    { 0, 0, "L'autre jour, je suis sorti avec\0des oreilles de chat. C'est super." },
};

ccEvMsgData pcMsg14_07[1] = {
    { 0, 0, "Je crois que je comprends ce que\0les chats disent, ces temps-ci..." },
};

ccEvMsgData pcMsg14_17[2] = {
    { 1, 0, "En fait, il y a une fille qui me\0plaît bien." },
    { 0, 0, "On vient d'avoir une conversation\0géniale sur les chats ! Mais je ne\0te dirai pas qui c'est." },
};

ccEvMsgData pcMsg14_27[2] = {
    { 1, 0, "zzzxsssssssssssssssssssssssssssss\0sssssssssssssssssssssssssssssssss\0ssoookiiiiiiiiiiiiiii" },
    { 0, 0, "......\0Oh, mes chats n'arrêtent pas de\0marcher sur mon clavier ! Miaou !" },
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
    { 0x100, 0, "Salut ! Tu veux échanger ?" },
};

ccEvMsgData pcMsg15_10[2] = {
    { 0x1, 0, "... Quoi ? Rien ? Je croyais avoir\0écrit tout le script ! J'ai dû\0rêver !\0" },
    { 0, 0, "Ce n'est vraiment pas bon. Je\0ferais bien de m'y mettre tout de\0suite. A plus tard." },
};

ccEvMsgData pcMsg15_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg15_01[2] = {
    { 0x1, 0, "Quand j'allais au bureau, le dîner\0était une corvée, mais maintenant\0que je travaille chez moi..." },
    { 0, 0, "le déjeuner aussi en est une...\0" },
};

ccEvMsgData pcMsg15_11[2] = {
    { 0x1, 0, "Je ne devrais pas faire ça, j'ai\0un délai à respecter." },
    { 0, 0, "Mais je ne peux pas m'en\0empêcher... c'est une drogue..." },
};

ccEvMsgData pcMsg15_21[2] = {
    { 0x1, 0, "Qu'est-ce que tu manges ce soir ?\0Voyons... j'ai mangé du riz frit\0hier et du curry aujourd'hui..." },
    { 0, 0, "Hé, mais pourquoi pas du curry au\0riz frit ? A partir de maintenant,\0appelle-moi Chef Gyokuro.\0" },
};

ccEvMsgData pcMsg15_02[2] = {
    { 0x1, 0, "Je travaille à la maison, mais il\0y a des travaux, alors je ne peux\0rien faire de la journée... Donc" },
    { 0, 0, "j'ai décidé de travailler la nuit.\0Et quand vais-je dormir ?" },
};

ccEvMsgData pcMsg15_12[2] = {
    { 0x1, 0, "On dit que des gens payent des\0objets rares avec du vrai argent.\0C'est interdit... mais bon... je" },
    { 0, 0, "n'en suis pas là... j'ai déjà du\0mal pour le loyer... j'espère que\0je pourrai payer mes factures..." },
};

ccEvMsgData pcMsg15_22[2] = {
    { 0x1, 0, "Si j'avais une copine, je ne\0déprimerais pas parce que je vais\0manger tout seul au restaurant..." },
    { 0, 0, "Nous pourrions aussi faire à\0manger pour l'autre... C'est si\0triste de manger tout seul..." },
};

ccEvMsgData pcMsg15_03[1] = {
    { 0, 0, "J'ai un foutu bouton de fièvre.\0" },
};

ccEvMsgData pcMsg15_13[2] = {
    { 0x1, 0, "Je devrais me remettre au travail.\0..." },
    { 0, 0, "Bon, encore un niveau..." },
};

ccEvMsgData pcMsg15_23[2] = {
    { 0x1, 0, "Oh oui, j'ai versé mon curry sur\0du riz frit et c'était excellent.\0Mes menus vont changer maintenant." },
    { 0, 0, "J'aurais dû être cuisinier. Tu\0crois que c'est trop tard ?" },
};

ccEvMsgData pcMsg15_04[1] = {
    { 0, 0, "Tu sais où manger de bons ramen ?" },
};

ccEvMsgData pcMsg15_14[2] = {
    { 1, 0, "Travailler toute la nuit et passer\0une nuit blanche à jouer, c'est\0très différent.\0" },
    { 0, 0, "Est-ce que ceux qui débuggent les\0jeux ressentent la même chose ?" },
};

ccEvMsgData pcMsg15_24[2] = {
    { 1, 0, "Je fais vraiment mon auto-analyse.\0Mais je n'arrive pas à dire si ça\0marche.\0" },
    { 0, 0, "Une copine serait la meilleure\0des thérapies, bien sûr. Hé hé.\0\0" },
};

ccEvMsgData pcMsg15_05[1] = {
    { 0, 0, "J'avais ce super poil de nez que\0je gardais, mais je l'ai perdu...\0que dois-je faire ?" },
};

ccEvMsgData pcMsg15_15[1] = {
    { 0, 0, "La personne qui illustre ma\0rubrique a changé. Les artistes\0sont vraiment bizarres." },
};

ccEvMsgData pcMsg15_25[2] = {
    { 1, 0, "Tu sais taper sans regarder ? Moi,\0je suis assez doué grâce à mon\0boulot, mais ce n'est pas parfait." },
    { 0, 0, "Parfois, je regarde mes doigts\0pour être sûr qu'ils sont sur les\0bonnes touches..." },
};

ccEvMsgData pcMsg15_06[1] = {
    { 0, 0, "Tu ne trouves pas ça horrible\0quand ton nez te gratte quand\0tu sors ?" },
};

ccEvMsgData pcMsg15_16[1] = {
    { 0, 0, "Ce serait génial si mon travail\0consistait à jouer à \"The World\"." },
};

ccEvMsgData pcMsg15_26[1] = {
    { 0, 0, "J'en ai marre des repas normaux,\0alors j'ai créé de nouveaux plats.\0Exquis, le ramen à l'anguille !" },
};

ccEvMsgData pcMsg15_07[1] = {
    { 0, 0, "Hé hé hé, j'ai une copine. C'est\0ici que je l'ai rencontrée." },
};

ccEvMsgData pcMsg15_17[2] = {
    { 1, 0, "Hein ? Je devrais être en train de\0travailler ? Ah, le travail..." },
    { 0, 0, "Je suis content de ne pas avoir\0testé la version bêta de ce jeu..." },
};

ccEvMsgData pcMsg15_27[2] = {
    { 1, 0, "J'adore avoir une copine ! Je ne\0me fais plus de soucis pour le\0dîner et les trucs de ce genre.\0" },
    { 0, 0, "Je ne l'ai pas encore rencontrée\0dans la vraie vie, mais je suis\0sûr qu'elle est super... j'espère.\0" },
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
    { 0x100, 0, "Bonjour ! Ou faut-il plutôt dire\0bonsoir ?" },
};

ccEvMsgData pcMsg16_10[1] = {
    { 0, 0, "Je ne devrais pas parler de ça...\0C'est vraiment embarrassant. Ca ne\0peut qu'aggraver les choses." },
};

ccEvMsgData pcMsg16_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg16_01[2] = {
    { 0x1, 0, "En été, j'attends impatiemment la\0morsure du froid de l'hiver.\0\0" },
    { 0, 0, "Et en hiver, le soleil éclatant de\0l'été me manque. Suis-je égoïste ?" },
};

ccEvMsgData pcMsg16_11[2] = {
    { 0x1, 0, "Je suis sûr qu'il y avait beaucoup\0d'argent dans mon portefeuille,\0mais il ne reste plus rien..." },
    { 0, 0, "Tu ne rêves jamais de trucs comme\0ça ?" },
};

ccEvMsgData pcMsg16_21[1] = {
    { 0, 0, "Parfois, je fais une sieste et je\0finis par dormir toute la journée." },
};

ccEvMsgData pcMsg16_02[2] = {
    { 0x1, 0, "En hiver, je mange des glaces près\0du radiateur..." },
    { 0, 0, "Et en été, je mange du ragoût près\0de la clim... C'est mal ?" },
};

ccEvMsgData pcMsg16_12[1] = {
    { 0, 0, "Ouais, comme quand tu cherches\0quelque chose alors que tu l'as\0dans la main." },
};

ccEvMsgData pcMsg16_22[1] = {
    { 0, 0, "Je suis allée faire du shopping\0hier, mais j'avais inversé mes\0chaussures." },
};

ccEvMsgData pcMsg16_03[1] = {
    { 0, 0, "Je suis sortie manger et je ne\0savais pas quoi commander...et\0j'ai oublié ce que j'avais pris..." },
};

ccEvMsgData pcMsg16_13[1] = {
    { 0, 0, "Quand j'oublie mon petit-déjeuner,\0je me dis que je mangerais à midi\0et je finis par ne rien manger." },
};

ccEvMsgData pcMsg16_23[2] = {
    { 0x1, 0, "Ecoute ça... je suis si\0romantique... l'été, je contemple\0le ciel rempli de..." },
    { 0, 0, "... feux d'artifice et l'hiver, je\0m'arrête pour toucher les flocons\0qui tourbillonnent dans le ciel...\0" },
};

ccEvMsgData pcMsg16_04[1] = {
    { 0, 0, "Ca ne t'arrive jamais de passer\0une nuit à chercher un truc et de\0dormir toute la journée d'après ?" },
};

ccEvMsgData pcMsg16_14[1] = {
    { 0, 0, "Certains garçons jouent comme des\0filles, mais l'inverse ?" },
};

ccEvMsgData pcMsg16_24[1] = {
    { 0, 0, "Tu n'as jamais acheté la version\0plein écran d'un DVD alors que tu\0voulais la version 16/9ème ?\0" },
};

ccEvMsgData pcMsg16_05[1] = {
    { 0, 0, "Tu n'as jamais cru que tu avais\0perdu une lentille alors que les\0deux étaient sur un seul œil ?\0" },
};

ccEvMsgData pcMsg16_15[1] = {
    { 0, 0, "Dès que je suis sorti, il s'est\0mis à pleuvoir. La vie est dure." },
};

ccEvMsgData pcMsg16_25[1] = {
    { 0, 0, "Pourquoi le poisson mord-il quand\0je suis sur le point de partir ?\0Ca vient de moi ?" },
};

ccEvMsgData pcMsg16_06[1] = {
    { 0, 0, "L'autre jour, la canette de jus\0d'orange que j'ai achetée au\0distributeur était bien chaude...\0" },
};

ccEvMsgData pcMsg16_16[1] = {
    { 0, 0, "La dernière fois que j'ai fait les\0courses, j'ai mis de la glace dans\0le frigo par inadvertance." },
};

ccEvMsgData pcMsg16_26[1] = {
    { 0, 0, "Je me brossais les dents quand\0j'ai commencé à saigner du nez. Tu\0aurais vu la salle de bain !" },
};

ccEvMsgData pcMsg16_07[1] = {
    { 0, 0, "Tu n'as jamais fait un curry alors\0que tu voulais faire un ragoût au\0départ... ou il n'y a que moi ?" },
};

ccEvMsgData pcMsg16_17[1] = {
    { 0, 0, "J'ai levé la main pour appeler un\0taxi et un type de l'autre côté de\0la rue m'a répondu. " },
};

ccEvMsgData pcMsg16_27[2] = {
    { 1, 0, "Comment sont tes cheveux le\0matin ? Moi, il faut que je les\0lave ou ils restent en désordre." },
    { 0, 0, "C'est mon imagination qui\0travaille quand j'ai l'impression\0que je perds mes cheveux, hein ?" },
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
    { 0x100, 0, "Salut ! Tu t'es familiarisé avec\0le jeu ?" },
};

ccEvMsgData pcMsg17_10[1] = {
    { 0, 0, "Mmm... il faut que j'aille aux\0toilettes. A plus tard." },
};

ccEvMsgData pcMsg17_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg17_01[2] = {
    { 0x1, 0, "Les mots-clés aléatoires sont\0pratiques, mais on risque de se\0retrouver dans une zone difficile." },
    { 0, 0, "Au début, mieux vaut choisir des\0mots correspondant aux niveaux." },
};

ccEvMsgData pcMsg17_11[2] = {
    { 0x1, 0, "Tu as des animaux ? J'ai une\0chatte et elle est adorable !!" },
    { 0, 0, "... Oh non ! J'ai oublié de la\0nourrir !!! Salut !!" },
};

ccEvMsgData pcMsg17_21[1] = {
    { 0, 0, "J'ai passé la nuit à jouer à ce\0jeu. Maintenant, je ne joue plus\0que sur les nerfs." },
};

ccEvMsgData pcMsg17_02[2] = {
    { 0x1, 0, "Les mots-clés aléatoires sont\0pratiques, mais on risque de se\0retrouver dans une zone difficile." },
    { 0, 0, "Au début, mieux vaut choisir des\0mots correspondant aux niveaux." },
};

ccEvMsgData pcMsg17_12[2] = {
    { 0x1, 0, "Tu as des animaux ? J'ai un chat." },
    { 0, 0, "J'ai parlé chats avec Miaouman\0l'autre jour. Ce n'est pas bien ?\0Essaie de lui parler !" },
};

ccEvMsgData pcMsg17_22[1] = {
    { 0, 0, "J'essaie de battre le record. 48\0heures non-stop ! Je ne sais pas\0si je peux tenir plus longtemps." },
};

ccEvMsgData pcMsg17_03[1] = {
    { 0, 0, "Parfois, je vois de drôles de\0trucs dans le ciel... C'est quoi ?" },
};

ccEvMsgData pcMsg17_13[1] = {
    { 0, 0, "Le plantage n'a pas été gênant,\0mais j'ai dû redémarrer et tout\0recommencer... mais bon..." },
};

ccEvMsgData pcMsg17_23[1] = {
    { 0, 0, "Moi aussi, j'ai eu du mal quand\0j'ai joué toute la nuit... mais\0\"The World\" est tellement génial !" },
};

ccEvMsgData pcMsg17_04[1] = {
    { 0, 0, "Si tu veux utiliser des armes\0puissantes, il faut que tu\0augmentes ton niveau." },
};

ccEvMsgData pcMsg17_14[1] = {
    { 0, 0, "Mon chat et celui de mon voisin\0semblent bien s'entendre ! S'ils\0font des petits, tu en auras un !" },
};

ccEvMsgData pcMsg17_24[1] = {
    { 0, 0, "Dommage qu'il n'y ait pas de chats\0dans \"The World\". Les Grunties\0sont choux, mais ils rotent. :-)" },
};

ccEvMsgData pcMsg17_05[1] = {
    { 0, 0, "Il faut sauvegarder au cas où les\0chats appuieraient sur Reset..." },
};

ccEvMsgData pcMsg17_28[1] = {
    { 0, 0, "Les chats sont si chauds et si\0mignons ! Je dors toujours avec\0eux. Sauf en été." },
};

ccEvMsgData pcMsg17_29[1] = {
    { 0, 0, "Ma connexion a l'air lente. Il est\0temps que je prenne une connexion\0ultra-rapide ou plus stable." },
};

ccEvMsgData pcMsg17_15[1] = {
    { 0, 0, "Il faut sauvegarder au cas où les\0chats appuieraient sur Reset..." },
};

ccEvMsgData pcMsg17_30[2] = {
    { 0x1, 0, "Je t'ai dit le nom de mon chat ?\0C'est Bonsoir François ! N'est-ce\0pas élégant comme nom ?\0" },
    { 0, 0, "Bien sûr, il est né au Japon,\0mais..." },
};

ccEvMsgData pcMsg17_31[1] = {
    { 0, 0, "J'ai opté pour le haut débit et\0c'est ultra-rapide ! 1GB/s !" },
};

ccEvMsgData pcMsg17_07[1] = {
    { 0, 0, "Je ne joue qu'une heure par jour !\0... à partir de demain =)" },
};

ccEvMsgData pcMsg17_17[2] = {
    { 1, 0, "Nekoski... et je lui ai parlé de\0chats ! Il est si bizarre et\0marrant à la fois !" },
    { 0, 0, "Il a dit \"Si tu aimes les chats,\0tu m'aimes aussi ?\" Rigolo, non ?" },
};

ccEvMsgData pcMsg17_27[2] = {
    { 1, 0, "Oh, j'ai acheté des toilettes pour\0chat. Je trouvais ça bien, mais...\0" },
    { 0, 0, "Les chats détestent l'eau, alors\0ils ne les utiliseront pas ! :-(" },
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
    { 0x100, 0, "Hé, comment ça va ?\0" },
};

ccEvMsgData pcMsg18_10[1] = {
    { 0, 0, "J'ai du mal à écrire ma nouvelle\0chanson. Le rythme est mauvais.\0Je vais un peu la mettre de côté." },
};

ccEvMsgData pcMsg18_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg18_01[1] = {
    { 0, 0, "Comme tu n'as pas beaucoup de dons\0au départ, il est préférable\0d'avoir de nombreux parchemins.\0" },
};

ccEvMsgData pcMsg18_11[1] = {
    { 0, 0, "J'ai commencé le rap. C'est un bon\0moyen de se détendre. E-e-essaye." },
};

ccEvMsgData pcMsg18_21[1] = {
    { 0, 0, "J'ai vécu en Russie pendant un an.\0Je connais un peu le Russe, alors\0un jour, je t'apprendrai." },
};

ccEvMsgData pcMsg18_02[1] = {
    { 0, 0, "Sauvegarder souvent dans le\0Magnéto relève du bon sens.\0Mince, j'ai des devoirs à faire !" },
};

ccEvMsgData pcMsg18_12[2] = {
    { 0x1, 0, "Mais je débute, alors ils ne me\0laisseront pas scratcher ni\0manipuler les platines." },
    { 0, 0, "QUOI ?! Les rappeurs et les DJs,\0c'est différent ?!" },
};

ccEvMsgData pcMsg18_22[2] = {
    { 0x1, 0, "Voilà le mot russe du jour :\0vodka. Qu'en penses-tu ?" },
    { 0, 0, "Il n'y a pas plus typiquement\0russe que celui-là." },
};

ccEvMsgData pcMsg18_03[2] = {
    { 0x1, 0, "J'ai rencontré un type appelé\0Kikurin l'autre jour et en fait,\0on se connaissait déjà !" },
    { 0, 0, "Excellent, non ?" },
};

ccEvMsgData pcMsg18_13[1] = {
    { 0, 0, "Je rappais pendant que le serveur\0était en panne. Je m'appelle\0Borscht, écris-moi un petit mot.\0" },
};

ccEvMsgData pcMsg18_23[2] = {
    { 0x1, 0, "Voilà le mot russe du jour :\0Gorbachev. Qu'en penses-tu ?" },
    { 0, 0, "Ca sonne vraiment russe." },
};

ccEvMsgData pcMsg18_04[1] = {
    { 0, 0, "Mon groupe préféré se sépare...\0Laisse-moi tranquille..." },
};

ccEvMsgData pcMsg18_28[1] = {
    { 0, 0, "TOSHIKI, merci pour les rêves !\0" },
};

ccEvMsgData pcMsg18_29[1] = {
    { 0, 0, "Je suis triste que les HEX se\0séparent, mais j'ai des souvenirs." },
};

ccEvMsgData pcMsg18_14[1] = {
    { 0, 0, "Mon groupe préféré se sépare...\0Laisse-moi tranquille..." },
};

ccEvMsgData pcMsg18_30[1] = {
    { 0, 0, "J'adore toutes leurs chansons,\0mais la meilleure est \"Silent\0Rain\". Un vrai chef-d'œuvre." },
};

ccEvMsgData pcMsg18_31[1] = {
    { 0, 0, "J'étais si déprimé que je n'ai\0rien avalé pendant trois jours,\0mais ça va mieux maintenant." },
};

ccEvMsgData pcMsg18_06[1] = {
    { 0, 0, "Mon ami déménage... Nous avons à\0peine fait connaissance..." },
};

ccEvMsgData pcMsg18_16[2] = {
    { 1, 0, "Mes amis m'ont demandé de venir\0à leur entraînement, mais ils sont\0juste restés assis dans le noir." },
    { 0, 0, "Je suis entré et il y a eu ce\0bruit étrange ! C'était flippant.\0" },
};

ccEvMsgData pcMsg18_26[2] = {
    { 1, 0, "Je veux la casquette des Oregon\0Ash aussi, mais je suis ruiné.\0\0" },
    { 0, 0, "Attends, je ne peux pas en porter\0une de l'année dernière !" },
};

ccEvMsgData pcMsg18_07[1] = {
    { 0, 0, "Internet, c'est génial ! Je peux\0retrouver mes amis, quel que soit\0l'endroit où ils habitent !" },
};

ccEvMsgData pcMsg18_17[2] = {
    { 1, 0, "J'ai reçu un appel de Tetsuya pour\0faire partie des Oregon Ash !" },
    { 0, 0, "C'est hallucinant ! Je vais faire\0des étincelles, crois-moi !" },
};

ccEvMsgData pcMsg18_27[2] = {
    { 1, 0, "Je me fais pousser le bouc, mais\0tous mes amis se moquent de moi." },
    { 0, 0, "C'est juste qu'ils ne savent pas\0ce qui est beau !\0\0\0" },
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
    { 0x100, 0, "Hé hé hé." },
};

ccEvMsgData pcMsg19_10[2] = {
    { 0x1, 0, "Hé hé. Comment pourrais-je\0les avoir la prochaine fois ?" },
    { 0, 0, "Hé ! Ne m'espionne pas ! Je suis\0encore en train d'y travailler.\0\0" },
};

ccEvMsgData pcMsg19_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg19_01[1] = {
    { 0, 0, "On m'a dit qu'en passant par là,\0la défense augmentait,\0hé hé hé." },
};

ccEvMsgData pcMsg19_11[1] = {
    { 0, 0, "Le pont de Mac Anu est assez vieux\0et tu risques de passer à travers.\0Méfie-toi quand tu l'emprunteras." },
};

ccEvMsgData pcMsg19_21[2] = {
    { 0x1, 0, "Hé, ce ne serait pas Balmung là ?" },
    { 0, 0, "Tu as regardé ! Ha, quel crétin.\0\0" },
};

ccEvMsgData pcMsg19_02[1] = {
    { 0, 0, "On m'a dit qu'en passant par là,\0les attaques gagnent en puissance,\0hé hé hé." },
};

ccEvMsgData pcMsg19_12[2] = {
    { 0x1, 0, "Plein de joueurs te mentent. Les\0débutants se font souvent avoir.\0" },
    { 0, 0, "Hé, tu devrais faire attention\0aussi, tu sais.\0\0" },
};

ccEvMsgData pcMsg19_22[1] = {
    { 0, 0, "Hé, j'ai vu 10 000 PO par terre,\0au bout d'une allée. Tu devrais\0vraiment aller y jeter un œil !" },
};

ccEvMsgData pcMsg19_03[1] = {
    { 0, 0, "On m'a dit qu'en passant par là,\0les PV max augmentaient,\0hé hé hé." },
};

ccEvMsgData pcMsg19_13[1] = {
    { 0, 0, "Hé, tu savais que si ton groupe\0meurt sur le champ, tu dois\0rapporter la poussière du champ ?" },
};

ccEvMsgData pcMsg19_23[1] = {
    { 0, 0, "Ce n'est qu'une rumeur, mais\0\"The World\" va fermer ses\0portes ce mois-ci.\0" },
};

ccEvMsgData pcMsg19_04[1] = {
    { 0, 0, "On m'a dit qu'en passant par là,\0on peut trouver une porte secrète,\0hé hé hé.\0" },
};

ccEvMsgData pcMsg19_25[2] = {
    { 0x1, 0, "Tu sais où est l'entrée du donjon\0des champs de champignons ?" },
    { 0, 0, "En fait, cette chose est vivante\0et elle peut parfois te dévorer !\0Hé hé hé." },
};

ccEvMsgData pcMsg19_26[2] = {
    { 0x1, 0, "Juste entre toi et moi, je ne suis\0pas humain. Ce jeu me permet\0d'étudier les terriens." },
    { 0, 0, "C'est vrai ! Vous êtes tellement\0méfiants. Hé hé hé." },
};

ccEvMsgData pcMsg19_14[1] = {
    { 0, 0, "On m'a dit qu'en passant par là,\0on pouvait gagner de l'argent,\0hé hé hé." },
};

ccEvMsgData pcMsg19_27[2] = {
    { 0x1, 0, "Tu vois le champ avec le géant\0immergé ? Celui avec les doigts\0qui bougent." },
    { 0, 0, "Si tu t'en approches trop, il peut\0attraper ton Grunty et le manger !" },
};

ccEvMsgData pcMsg19_28[2] = {
    { 0x1, 0, "Rassemble toutes tes copines et va\0dans la zone \x83\xA6 Embarrassant\0Interdit Vierge !" },
    { 0, 0, "Là-bas, leurs vêtements deviennent\0transparents ! Hé hé hé." },
};

ccEvMsgData pcMsg19_24[1] = {
    { 0, 0, "On m'a dit qu'en passant par là,\0on perdait notre temps,\0hé hé hé." },
};

ccEvMsgData pcMsg19_29[1] = {
    { 0, 0, "Place le pointeur sur ton menu\0dons et entre D, U, R, L pendant\0le combat pour utiliser Sabbath !" },
};

ccEvMsgData pcMsg19_30[1] = {
    { 0, 0, "Le virus a corrompu les données,\0impossible de sauvegarder ! Je\0retourne au niveau 1 !" },
};

ccEvMsgData pcMsg19_05[1] = {
    { 0, 0, "On m'a dit qu'en passant par là,\0la défense augmentait,\0hé hé hé." },
};

ccEvMsgData pcMsg19_31[2] = {
    { 0x1, 0, "La \"Clé du Crépuscule\" est à\0\x83\xB6 Mauviette Décevant Paradis !" },
    { 0, 0, "Ne le répète pas ! Hé hé hé !\0\0\0" },
};

ccEvMsgData pcMsg19_32[2] = {
    { 0x1, 0, "\"The World\" est un faux jeu en\0réseau où tout le monde est un\0PNJ sauf toi." },
    { 0, 0, "Par exemple, je répète toujours\0la même chose, pas vrai ?\0Hé hé hé." },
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
    { 0x100, 0, "Hé hé hé, comment ça va ?" },
};

ccEvMsgData pcMsg20_10[1] = {
    { 0, 0, "Hé hé hé, tu me déranges.\0Tu ne peux pas attendre ?" },
};

ccEvMsgData pcMsg20_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg20_01[1] = {
    { 0, 0, "Hé hé hé, tu préfères quoi,\0le curry ou le ramen ?" },
};

ccEvMsgData pcMsg20_11[1] = {
    { 0, 0, "Hé hé hé, tu préfères quoi,\0le pain ou le riz ?\0" },
};

ccEvMsgData pcMsg20_21[2] = {
    { 0x1, 0, "Héhéhéhéhéhéhéhéhéhéhéhé\0Héhéhéhéhéhéhéhéhéhéhéhé\0Héhéhéhéhéhéhéhéhéhéhéhé" },
    { 0, 0, "Alors, combien de fois ai-je dit\0\"hé \"?" },
};

ccEvMsgData pcMsg20_02[1] = {
    { 0, 0, "Hé hé hé, tu as vu un objet\0étrange dans le ciel ?" },
};

ccEvMsgData pcMsg20_12[1] = {
    { 0, 0, "Hé hé hé ! Il n'y a pas un\0type fatigant qui te pose\0plein de questions ?" },
};

ccEvMsgData pcMsg20_22[1] = {
    { 0, 0, "Hé hé hé hé ! Tu m'aimes ou\0tu me détestes ?\0\0" },
};

ccEvMsgData pcMsg20_03[1] = {
    { 0, 0, "Hé hé hé, j'ai entendu un bruit\0étrange. Tu saurais quelque chose\0à ce sujet ?" },
};

ccEvMsgData pcMsg20_13[1] = {
    { 0, 0, "Hé hé hé hé ! Je te\0dérange ?" },
};

ccEvMsgData pcMsg20_23[1] = {
    { 0, 0, "Hé hé hé hé ! Ou yo, yo, yo, yo !\0tu préfères quoi ?" },
};

ccEvMsgData pcMsg20_04[1] = {
    { 0, 0, "Hé hé hé, je n'ai pas joué depuis\0des années, et on me rabroue\0parce que je joue trop." },
};

ccEvMsgData pcMsg20_14[2] = {
    { 1, 0, "Hé hé hé..." },
    { 0, 0, "...je voulais te demander quoi ?" },
};

ccEvMsgData pcMsg20_24[1] = {
    { 0, 0, "Hé hé hé, c'est vrai que les\0Japonais ne mangent que du sushi\0et les Américains que du steak ?" },
};

ccEvMsgData pcMsg20_05[1] = {
    { 0, 0, "Hé hé hé, quelqu'un t'a déjà\0écrasé tes données ?" },
};

ccEvMsgData pcMsg20_15[1] = {
    { 0, 0, "Hé hé hé, quelqu'un t'a déjà\0mangé les restes que tu\0voulais, dans ta famille ?\0" },
};

ccEvMsgData pcMsg20_25[1] = {
    { 0, 0, "Hé hé hé, c'est vrai que l'œil\0du cyclone a une vue parfaite ?\0\0" },
};

ccEvMsgData pcMsg20_06[1] = {
    { 0, 0, "Hé hé hé, tu savais que le\0serveur s'est planté ?" },
};

ccEvMsgData pcMsg20_16[2] = {
    { 1, 0, "Hé hé hé, donne-moi ça ! Ca !\0\0\0" },
    { 0, 0, "Oh, attends, j'ai oublié." },
};

ccEvMsgData pcMsg20_26[1] = {
    { 0, 0, "Hé hé hé, laisse tomber. Tu\0n'as pas l'air très fiable !" },
};

ccEvMsgData pcMsg20_07[1] = {
    { 0, 0, "Hé hé hé, tu mets de la sauce\0soja ou épicée sur les beignets ?\0" },
};

ccEvMsgData pcMsg20_17[1] = {
    { 0, 0, "Eh, que veux-tu ?\0\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg20_27[2] = {
    { 1, 0, "Trouve Waldo !\0\0" },
    { 0, 0, "Hé, hé, hé, hé, hé, hé, hé,\0Hé, hé, hé, hé, hé, hé, hé,\0Hé, hé, hé, hé, hé, hé, hé." },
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
    { 0x100, 0, "Euh, on se connaît ?" },
};

ccEvMsgData pcMsg21_10[1] = {
    { 0, 0, "Tu es qui, déjà ?\0J'ai ton nom sur le bout de\0la langue, ça va me revenir." },
};

ccEvMsgData pcMsg21_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg21_01[1] = {
    { 0, 0, "Ce n'est pas en tuant des ennemis\0faibles qu'on gagne de l'XP.\0\0" },
};

ccEvMsgData pcMsg21_11[2] = {
    { 0x1, 0, "Désolé, je suis très étourdi en ce\0moment. Mais ça va me revenir.\0\0" },
    { 0, 0, "On se connaît dans la vraie vie ?\0" },
};

ccEvMsgData pcMsg21_21[2] = {
    { 0x1, 0, "Mon cou me fait mal quand je\0joue trop au jeu. Ma mère\0veut que j'arrête." },
    { 0, 0, "Pas question.\0\0\0" },
};

ccEvMsgData pcMsg21_02[1] = {
    { 0, 0, "Il faut aller au Forum souvent.\0" },
};

ccEvMsgData pcMsg21_12[2] = {
    { 0x1, 0, "Eh, tu es Yoshida, hein ?\0Je suis toujours comme ça,\0ne le prends pas mal.\0" },
    { 0, 0, "Désolé de t'avoir laissé,\0la dernière fois... Euh, allô ?" },
};

ccEvMsgData pcMsg21_22[2] = {
    { 0x1, 0, "Attends un peu ! Oh non,\0je me suis redéplacé le dos !" },
    { 0, 0, "Oh, quelle poisse !" },
};

ccEvMsgData pcMsg21_03[1] = {
    { 0, 0, "Sois gentil avec les joueurs avec\0qui tu veux former un groupe.\0" },
};

ccEvMsgData pcMsg21_13[2] = {
    { 1, 0, "Mmh... ce n'est pas forcément bon\0d'avoir plein d'amis... je ne me\0rappelle plus des noms..." },
    { 0, 0, "Oh, désolé, on dirait que tu\0n'as pas beaucoup d'amis." },
};

ccEvMsgData pcMsg21_23[2] = {
    { 0x1, 0, "Mon dos me fait très mal en ce\0moment. J'espère que je ne suis\0pas malade, quand même..." },
    { 0, 0, "Je dois faire attention et ne pas\0trop faire d'efforts..." },
};

ccEvMsgData pcMsg21_04[1] = {
    { 0, 0, "Il paraît qu'on va ouvrir les\0serveurs en plus de \x83\xA9." },
};

ccEvMsgData pcMsg21_28[2] = {
    { 0x1, 0, "Eh, superbe timing ! Tu me dois\0toujours les 3000 PO que je\0t'ai prêtées la dernière fois!" },
    { 0, 0, "Quoi ? Ce n'est pas toi ? Mmh...\0Je n'aurais pas dû les prêter à un\0mec. J'oublie les prénoms de mec." },
};

ccEvMsgData pcMsg21_29[2] = {
    { 0x1, 0, "J'ai acheté une nouvelle voiture !\0C'est une européenne !" },
    { 0, 0, "Mais le volant est à droite.\0On est censé conduire à gauche,\0pas vrai ?" },
};

ccEvMsgData pcMsg21_14[1] = {
    { 0, 0, "Il paraît qu'on va ouvrir les\0serveurs en plus de \x83\xA9." },
};

ccEvMsgData pcMsg21_30[2] = {
    { 0x1, 0, "Les seuls persos homme dont je\0me souviens sont Balmung et Orca.\0\0" },
    { 0, 0, "Quoi ? Ce n'est pas son nom ? Et\0alors ? Peu importe." },
};

ccEvMsgData pcMsg21_31[2] = {
    { 0x1, 0, "Je conduisais sur les quais\0l'autre jour avec une fille que\0je venais de rencontrer." },
    { 0, 0, "Tout allait bien jusqu'à ce qu'on\0tombe en panne d'essence. Elle\0s'est mise à faire la tête." },
};

ccEvMsgData pcMsg21_06[1] = {
    { 0, 0, "Ce jeu est dangereux, il paraît." },
};

ccEvMsgData pcMsg21_16[2] = {
    { 1, 0, "Je sais, tu es Nishikawa !\0Tu collectionnes toujours ces\0images à la noix ?" },
    { 0, 0, "Quoi ? Tu n'es pas Nishikawa ?\0Je t'ai encore confondu avec\0quelqu'un d'autre ! Désolé, hein !" },
};

ccEvMsgData pcMsg21_26[2] = {
    { 1, 0, "Je suis vraiment nul !\0J'oublie toujours tout le monde !\0A la dernière réunion... mon" },
    { 0, 0, "prof est venu me voir, et je lui\0dit : \"Vous êtes qui, vous ?\"\0Le pauvre, il était triste." },
};

ccEvMsgData pcMsg21_07[1] = {
    { 0, 0, "Il paraît que le jeu continue\0même quand on l'a fini." },
};

ccEvMsgData pcMsg21_17[2] = {
    { 1, 0, "Je suis vraiment étourdi en ce\0moment. J'oublie même mon nom." },
    { 0, 0, "Non, je suis sérieux.\0Qui suis-je ?" },
};

ccEvMsgData pcMsg21_27[2] = {
    { 1, 0, "Je me souviens du nom des filles.\0Meg, Yuki, Shoko, Kana, Sayaka.\0Je me souviens de toutes !" },
    { 0, 0, "Tu es l'autre perso de Kaori,\0non ? Hein ? Vous avez la même\0façon de parler. Non ? Bon..." },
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
    { 0x100, 0, "Tu veux savoir un truc ?" },
};

ccEvMsgData pcMsg22_10[1] = {
    { 0, 0, "Alors, tu aimes la Gazette\0d'Hirami ? Tu en auras d'autres à\0notre prochaine rencontre. D'acc ?\0" },
};

ccEvMsgData pcMsg22_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg22_01[1] = {
    { 0, 0, "Le nombre d'objets que tu\0peux porter est limité,\0laisses-en à l'Abri Elfe." },
};

ccEvMsgData pcMsg22_11[1] = {
    { 0, 0, "Pour faire des économies,\0vends des objets." },
};

ccEvMsgData pcMsg22_21[1] = {
    { 0, 0, "Hirami dit de se méfier des\0étrangers sur le terrain...\0Attention aux alentours." },
};

ccEvMsgData pcMsg22_02[2] = {
    { 0x1, 0, "tes dons changent\0avec ton équipement." },
    { 0, 0, "Il faut faire attention aux\0dons et paramètres\0en choisissant l'équipement." },
};

ccEvMsgData pcMsg22_12[1] = {
    { 0, 0, "Il y aurait un objet appelé\0\"Hyakkidouran.\" C'est quelle\0langue ? Trop cool !" },
};

ccEvMsgData pcMsg22_22[2] = {
    { 0x1, 0, "Hirami pense que le joueur appelé\0Wing est bizarre. Pour elle, il\0vaut mieux rester à l'écart !\0" },
    { 0, 0, "Et j'ai parlé avec Cima... Elle\0était en transe. Bonjour les\0bêtes de cirque !\0" },
};

ccEvMsgData pcMsg22_03[1] = {
    { 0, 0, "Il paraît qu'on peut invoquer\0un gobelin géant par magie.\0" },
};

ccEvMsgData pcMsg22_13[2] = {
    { 0x1, 0, "Les Japonais sont encore à la\0version 2.75 de \"The World\"." },
    { 0, 0, "Les patches pour tous les pays,\0ça prend du temps." },
};

ccEvMsgData pcMsg22_23[2] = {
    { 0x1, 0, "D'après l'enquête d'Hirami,\0les ondes de poison étaient\0extraites de l'Henako !\0\0\0\0\0\0\0\0\0" },
    { 0, 0, "Va comprendre.\0\0" },
};

ccEvMsgData pcMsg22_04[1] = {
    { 0, 0, "Il y a des objets, des \"Livres\"\0qui augmentent en permanence\0ton statut." },
};

ccEvMsgData pcMsg22_28[2] = {
    { 0x1, 0, "Il y a une arme rare appelée\0\"Ame Gémeaux\" quelque part." },
    { 0, 0, "Ce doit être une Twin Blade\0à cause du \"Gémeaux.\"\0\0" },
};

ccEvMsgData pcMsg22_29[2] = {
    { 0x1, 0, "Je ne veux pas perdre contre\0TASK en tant qu'informateur !" },
    { 0, 0, "Il n'a que des cheats et des\0mensonges ! J'ai la vérité !" },
};

ccEvMsgData pcMsg22_30[1] = {
    { 0, 0, "Il y a des Grunties adultes avec\0de pauvres objets, et d'autres\0avec des objets rares." },
};

ccEvMsgData pcMsg22_31[2] = {
    { 0x1, 0, "Il paraît que l'objet légendaire,\0\"Grunty Or\", existe vraiment.\0" },
    { 0, 0, "Je veux garder le secret, mais\0en tant qu'informateur, il faut\0que j'en parle." },
};

ccEvMsgData pcMsg22_32[1] = {
    { 0, 0, "Bell est bizarre. Ce doit être\0une actrice, ou en tout cas\0quelqu'un de célèbre." },
};

// Unused
ccEvMsgData pcMsg22_05[1];
ccEvMsgData pcMsg22_15[1];
ccEvMsgData pcMsg22_25[1];

ccEvMsgData pcMsg22_06[1] = {
    { 0, 0, "Il paraît qu'il y a un objet\0appelé Tombeurs." },
};

ccEvMsgData pcMsg22_16[1] = {
    { 0, 0, "Il paraît que si on trouve un\0ensemble d'équipement, on peut\0invoquer quelque chose de mignon !\0" },
};

ccEvMsgData pcMsg22_26[2] = {
    { 1, 0, "Pour moi, M-78 est un saleà\0menteur." },
    { 0, 0, "J'ai failli croire qu'il venait\0d'une autre planète." },
};

ccEvMsgData pcMsg22_07[1] = {
    { 0, 0, "Les créateurs du jeu sont très\0contents que tu aies joué\0aussi longtemps." },
};

ccEvMsgData pcMsg22_17[1] = {
    { 0, 0, "Il paraît qu'on pourra bientôt\0prendre d'autres métiers !" },
};

ccEvMsgData pcMsg22_27[2] = {
    { 1, 0, "Il paraît qu'il y a une arme\0qui invoque un \"Guerrier blessé.\"\0\0" },
    { 0, 0, "Apparemment, il y a une grosse\0explosion. Effrayant, non ?\0" },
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
    { 0x100, 0, "Allez ! Allez ! Venez par là !\0\0" },
};

ccEvMsgData pcMsg23_10[1] = {
    { 0, 0, "Henako est fatiguée... Henako n'a\0plus d'énergie. Henako dormir.\0Bonne nuit, dit Henako." },
};

ccEvMsgData pcMsg23_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg23_01[1] = {
    { 0, 0, "Tu es un gentleman. Tu\0as branché tes hormones ?\0Je te trouve affolant !" },
};

ccEvMsgData pcMsg23_11[1] = {
    { 0, 0, "Je suis Henako, déesse de l'amour." },
};

ccEvMsgData pcMsg23_21[1] = {
    { 0, 0, "Lalalalalala Lalalalalala\0Lalalalalala" },
};

ccEvMsgData pcMsg23_02[1] = {
    { 0, 0, "Tu émets vraiment une\0aura très forte." },
};

ccEvMsgData pcMsg23_12[2] = {
    { 0x1, 0, "Laisse-moi lancer le rayon\0d'amour d'Henako sur ceux qui\0suivent ce chemin." },
    { 0, 0, "Alors ? Tu sens mon amour ?" },
};

ccEvMsgData pcMsg23_22[1] = {
    { 0, 0, "Toi ! Identifie-toi en 16\0caractères ou moins.\0\0" },
};

ccEvMsgData pcMsg23_03[1] = {
    { 0, 0, "Moi, je fais attention aux drôles\0de vibrations, tu sais. Mais\0toi, c'est autre chose." },
};

ccEvMsgData pcMsg23_13[2] = {
    { 0x1, 0, "Touche-moi et tu brûleras.\0Je suis si chaude ! Je SUIS\0Henako, la Bombe 2002 !" },
    { 0, 0, "Eh ? Tu vas bien ? Qui voudrait\0faire une chose pareille ?\0\0" },
};

ccEvMsgData pcMsg23_23[2] = {
    { 0x1, 0, "Je suis si heureuse. Voici le papa\0Henako ! \"Alors c'est vous le\0petit ami.\"" },
    { 0, 0, "Papa, on peut se marier ce soir ?\0\"OK.\" Cooool !!\0Merci papa !" },
};

ccEvMsgData pcMsg23_04[1] = {
    { 0, 0, "Eh, tu sais ce que \x83\xA9 veut dire ?\0Il me semble que c'est en\0rapport avec le cosmos !!" },
};

ccEvMsgData pcMsg23_28[2] = {
    { 0x1, 0, "C'est toi le patient ? tu as\0l'air mal en point, il va falloir\0t'emmener en chirurgie." },
    { 0, 0, "Ouvrez la poitrine ! Ton cœur est\0adorable ! Injectez l'Henamine C !\0Si tu aimes Henako, c'est bon !" },
};

ccEvMsgData pcMsg23_29[2] = {
    { 0x1, 0, "Un deux trois ? Oh non, mes pieds\0me lâchent ! Retiens-moi !" },
    { 0, 0, "Tu as mis quelque chose dans\0mes chaussures pour que je danse !\0" },
};

ccEvMsgData pcMsg23_30[1] = {
    { 0, 0, "Ce dernier crash serveur était dû\0à l'accumulation de mes ondes !\0Tu comprends ?" },
};

ccEvMsgData pcMsg23_31[2] = {
    { 0x1, 0, "Et voilà ! Une Henako toute neuve.\0Prends de l'essence d'amour !" },
    { 0, 0, "Les ingrédients sont excellents !\0Tu peux le manger tel quel." },
};

ccEvMsgData pcMsg23_32[2] = {
    { 0x1, 0, "Tchou thcou ! Henako Express\0au départ. Terminus, ton cœur !" },
    { 0, 0, "Rate-le et plusieurs personnes\0mourront. Bien sûr c'est un train,\0alors toi aussi tu mourras." },
};

// Unused
ccEvMsgData pcMsg23_05[1];
ccEvMsgData pcMsg23_15[1];
ccEvMsgData pcMsg23_25[1];

ccEvMsgData pcMsg23_06[1] = {
    { 0, 0, "Les Hackers, les Rockers...\0Ils vivent tous pour le fun !" },
};

ccEvMsgData pcMsg23_16[2] = {
    { 1, 0, "Festival Henako ! Eh, toi !\0Viens danser !" },
    { 0, 0, "Henako Song ! Hena~ Hena~ (bip !)\0Hena~ Song et Hena!" },
};

ccEvMsgData pcMsg23_26[2] = {
    { 1, 0, "Bienvenue au Grand Prix de\0Henako 1 ! Regarde le méchant\0virage Henako ! Une malédiction ?" },
    { 0, 0, "Oh non, réveille-toi ! Debout,\0avec un baiser d'Henako !" },
};

ccEvMsgData pcMsg23_07[2] = {
    { 0x1, 0, "Les ondes ont disparu, je ne suis\0plus qu'une fille normale." },
    { 0, 0, "Mais sans ça, l'aura du cosmos\0est affaiblie, et moi je te\0veux ! Un baiser, un baiser !" },
};

ccEvMsgData pcMsg23_17[2] = {
    { 0x1, 0, "Eh, viens te faire lire\0l'avenir par Henako !" },
    { 0, 0, "Tu le vois ? Moi oui ! C'était\0Henako et toi amoureux !" },
};

ccEvMsgData pcMsg23_27[2] = {
    { 0x1, 0, "Henamon ! Henapi (Niv. 5 mil.)\0Attaques : Ondes Hena, Prise Hena" },
    { 0, 0, "Je vais t'envoyer les ondes, et\0te faire la Prise Hena !" },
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
    { 0x100, 0, "qu'ils... ne... savent pas.......\0..DE5O1EE....\0J3 p3ns4i5 à 4u7R3 ch053..." },
};

ccEvMsgData pcMsg24_10[1] = {
    { 0, 0, "7u p0uRR4i5 M3 14i553R\0" "53u13 un M0M3n7 ? J3 n3 p3ux\0p45 M3 c0nc3n7R3R, 5in0n." },
};

ccEvMsgData pcMsg24_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg24_01[1] = {
    { 0, 0, "Depuis combien de temps\0tu joues à ce jeu ?" },
};

ccEvMsgData pcMsg24_11[1] = {
    { 0, 0, "Quoi ? Que veux-tu ?" },
};

ccEvMsgData pcMsg24_21[2] = {
    { 0x1, 0, "Euh, attends... euh... euh...\0Oh, j'ai oublié ce que\0j'allais dire !" },
    { 0, 0, "Ne me parle pas. Je vais\0m'en souvenir. Donne-moi\0juste un peu de temps." },
};

ccEvMsgData pcMsg24_02[1] = {
    { 0, 0, "J'ai entendu une sale rumeur\0sur le jeu, une fois. J'espère que\0ce n'était qu'une rumeur...\0" },
};

ccEvMsgData pcMsg24_12[1] = {
    { 0, 0, "Tu veux savoir comment\0prendre les objets ? Réfléchis." },
};

ccEvMsgData pcMsg24_22[2] = {
    { 0x1, 0, "Euh, attends... euh... J'ai\0oublié ce que j'allais dire." },
    { 0, 0, "Oh, ça me revient, c'est sur\0l'objet. Euh, je crois.\0\0" },
};

ccEvMsgData pcMsg24_03[1] = {
    { 0, 0, "Ce bruit. C'est..." },
};

ccEvMsgData pcMsg24_13[1] = {
    { 0, 0, "Oh, ça me revient... Pfiou, ce\0jeu est vraiment instable." },
};

ccEvMsgData pcMsg24_23[2] = {
    { 0x1, 0, "Oh, je comprends !..." },
    { 0, 0, "Mais... Non, impossible !\0\0" },
};

ccEvMsgData pcMsg24_04[1] = {
    { 0, 0, "Le serveur a rouvert.\0J'espère que ça vient de moi." },
};

ccEvMsgData pcMsg24_14[2] = {
    { 1, 0, "Le Serveur \x83\xA9 rouvre sans\0réponse au problème.\0\0" },
    { 0, 0, "J'ai l'impression qu'on cache\0quelque chose aux utilisateurs\0depuis que le serveur a planté." },
};

ccEvMsgData pcMsg24_24[2] = {
    { 1, 0, "J'ai écrit ma propre version des\0faits sur mon site. Tu devrais\0aller le lire.\0" },
    { 0, 0, "L'URL, c'est http://www.gros_c ...\0Hein ? Désolée, j'étais ailleurs.\0On verra ça plus tard." },
};

ccEvMsgData pcMsg24_05[1] = {
    { 0, 0, "Le net est plein de rumeurs.\0Mais ça m'ennuie quand même." },
};

ccEvMsgData pcMsg24_15[2] = {
    { 1, 0, "Hmm... Je me demande..." },
    { 0, 0, "J'ai l'impression qu'on ouvre de\0nouveaux serveurs pour\0cacher le problème." },
};

ccEvMsgData pcMsg24_25[2] = {
    { 1, 0, "Le site web dont je t'ai parlé\0l'autre jour a disparu." },
    { 0, 0, "J'avais un hébergeur gratuit\0mais il a disparu aussi. Ce sont\0des choses qui arrivent." },
};

ccEvMsgData pcMsg24_06[1] = {
    { 0, 0, "1'4nn0nc3 d3 cc... j3 c0Mpr3nd5...\0M4i5... c'374i7 un p3u 7R0p\0f4ci13." },
};

ccEvMsgData pcMsg24_16[2] = {
    { 1, 0, "cc c0Rp., h4Ck3R5, viRu5, 37\0\"7h3 W0R1d.\" i1 d0i7 y 4v0iR un\0prR081èM3 4v3c l3 j3u !" },
    { 0, 0, "M4i5 j3 n3 54i5 p45 c3 qu3 c'357 !" },
};

ccEvMsgData pcMsg24_26[2] = {
    { 1, 0, "H3in ? 80n 54n9, j'4i 0u81ié !\0" "4113z, i1 f4u7 53 R4pp313R !" },
    { 0, 0, "4h 0ui ! C'357 d3M4in qu3 135\0ph0705 de yuk4 50R73n7 !" },
};

ccEvMsgData pcMsg24_07[1] = {
    { 0, 0, "J3 p3n54i5 écRiR3 un R3p0R7493\0" "5uR c3 qui 357 4RRivé d4n5\0\"7h3 W0R1d.\"" },
};

ccEvMsgData pcMsg24_17[2] = {
    { 1, 0, "J'4i 7R0uvé un3 Rép0n53 p0uR\0" "135 COM45 37 135 8u95." },
    { 0, 0, "J3 n3 c0MpR3nd5 Ri3n à 70u5\0c35 dé74i15 !!!" },
};

ccEvMsgData pcMsg24_27[2] = {
    { 1, 0, "H3in ? 80n 54n9, j'4i 0u81ié !\0" "4113z, i1 f4u7 53 R4pp313R !" },
    { 0, 0, "4h 0ui ! C'357 1'4nniv3R54iR3\0d3 M4 f3MM3 ! 3113 v4 M3\0" "7u3R 5i j'0u81i3 !" },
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
    { 0x100, 0, "Oh, bonjour." },
};

ccEvMsgData pcMsg25_10[2] = {
    { 0x1, 0, "Tu pourrais ne pas me faire\0ces yeux de chien battu ?" },
    { 0, 0, "Si tu veux savoir, je pense\0que les génies sont un peu\0fous. Haha." },
};

ccEvMsgData pcMsg25_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg25_01[1] = {
    { 0, 0, "Ca fait longtemps que je joue à\0ce jeu, c'est un RPG normal.\0Il y a un vrai RPG ?" },
};

ccEvMsgData pcMsg25_11[2] = {
    { 0x1, 0, "Tout le monde aime la stabilité.\0Les RPG, la société, tout est\0toujours pareil.\0" },
    { 0, 0, "C'est ce qui plaît aux gens.\0\0" },
};

ccEvMsgData pcMsg25_21[1] = {
    { 0, 0, "C'est trop calme. Faut-il vivre\0ainsi ? Ou allons-nous créer nos\0propres règles ?" },
};

ccEvMsgData pcMsg25_02[1] = {
    { 0, 0, "S'il ne se passe rien d'autre dans\0le jeu, je vais arrêter un moment.\0C'est dommage..." },
};

ccEvMsgData pcMsg25_12[1] = {
    { 0, 0, "Pas besoin d'une révolution, mais\0si tu as peur du changement,\0comment évoluer ?" },
};

ccEvMsgData pcMsg25_22[1] = {
    { 0, 0, "En quoi crois-tu ? Pour moi,\0il faut suivre son instinct." },
};

ccEvMsgData pcMsg25_03[1] = {
    { 0, 0, "Je ne savais pas qu'il y avait une\0épreuve cachée comme ça. Le jeu\0est plus profond que je pensais." },
};

ccEvMsgData pcMsg25_13[1] = {
    { 0, 0, "Il va se passer quelque chose.\0Il va y avoir du sang. Crois-moi.\0On ne fait pas d'omelette..." },
};

ccEvMsgData pcMsg25_23[1] = {
    { 0, 0, "Je ne sais pas si ce sera ponctuel\0ou si c'est le commencement de\0grandes choses. Qui sait ?" },
};

ccEvMsgData pcMsg25_04[1] = {
    { 0, 0, "Je ne savais pas qu'ils ajoutaient\0des effets au cas où le serveur\0planterait. Ce jeu me plaît.\0" },
};

ccEvMsgData pcMsg25_14[2] = {
    { 1, 0, "Je pense que l'ouverture de ce\0nouveau serveur est due à notre\0victoire. J'ai tort ?" },
    { 0, 0, "Mais dans ce cas, qu'est-ce qui\0a causé le plantage serveur,\0avant toute chose ?" },
};

ccEvMsgData pcMsg25_24[2] = {
    { 1, 0, "Ces idiots bien rangés dénoncent\0à corps et à cris\0les événements récents." },
    { 0, 0, "Mais c'est la vraie forme d'un\0jeu en ligne. Le mythe ALTIMIT\0est en miettes !\0" },
};

ccEvMsgData pcMsg25_05[1] = {
    { 0, 0, "De mieux en mieux. Voilà un\0bon RPG !" },
};

ccEvMsgData pcMsg25_15[2] = {
    { 1, 0, "Les crash répétés du serveur\0sont très mauvais signe pour\0\"The World\"." },
    { 0, 0, "Le monde saturé efface et\0réinitialise tout !\0Ha ha ha, intéressant !" },
};

ccEvMsgData pcMsg25_25[2] = {
    { 1, 0, "Le prélude à la destruction !\0Jouez la sérénade de la\0destruction !" },
    { 0, 0, "Détruisez ! Détruisez tout !\0La destruction est la base\0de la création !" },
};

ccEvMsgData pcMsg25_06[1] = {
    { 0, 0, "J'attendais justement ce chaos.\0Je prends\0l'initiative !" },
};

ccEvMsgData pcMsg25_16[1] = {
    { 0, 0, "Ha ha ha ! Ce chaos est le\0prélude à la révolution ! Aux\0armes ! Entendez-moi !\0" },
};

ccEvMsgData pcMsg25_26[2] = {
    { 1, 0, "L'homme est pécheur ! Les dieux\0réinitialisent tout pour créer\0une nouvelle utopie !" },
    { 0, 0, "C'est une bonne chose !" },
};

ccEvMsgData pcMsg25_07[1] = {
    { 0, 0, "Rêves brisés, espoirs et ambitions\0perdus... Non... Je créerai à\0nouveau le chaos !" },
};

ccEvMsgData pcMsg25_17[2] = {
    { 1, 0, "Les gens me traitent de rebelle,\0et c'est sans doute vrai pour ceux\0qui baignent dans la paix." },
    { 0, 0, "Mais quoi que je dise, ce ne\0seront que les jappements d'un\0perdant. Je m'en vais." },
};

ccEvMsgData pcMsg25_27[1] = {
    { 0, 0, "Le monde est un rêve.\0Mais le temps passe, et\0l'histoire se répétera." },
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
    { 0x100, 0, "Tu as bien du chemin à\0faire avant de me parler !" },
};

ccEvMsgData pcMsg26_10[2] = {
    { 0x1, 0, "Tu es encore là ? Tu ne\0comprends rien ou quoi ?" },
    { 0, 0, "Si tu comprends, file." },
};

ccEvMsgData pcMsg26_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg26_01[1] = {
    { 0, 0, "Ces temps-ci, il n'y a que des\0minables. Les gens ne savent pas\0que ce jeu est trop dur pour eux ?" },
};

ccEvMsgData pcMsg26_11[1] = {
    { 0, 0, "Tout le monde pense à Balmung et\0Orca. \"The World\" ne tourne\0pas autour d'EUX." },
};

ccEvMsgData pcMsg26_21[1] = {
    { 0, 0, "Tu me prends pour qui ?\0Je sais que tu me connais.\0...N'est-ce pas ?" },
};

ccEvMsgData pcMsg26_02[1] = {
    { 0, 0, "Alors, je suis le plus fort ?\0Je n'ai pas vu cette peste d'Orca\0ces derniers temps." },
};

ccEvMsgData pcMsg26_12[1] = {
    { 0, 0, "Ha ha ha ! Nous sommes tous\0à égalité !" },
};

ccEvMsgData pcMsg26_22[2] = {
    { 0x1, 0, "Je joue depuis que Balmung\0est tout petit." },
    { 0, 0, "Eh, les joueurs ne \"grandissent\"\0pas dans le jeu. Tu devrais\0le savoir, maintenant.\0" },
};

ccEvMsgData pcMsg26_03[1] = {
    { 0, 0, "L'intérêt remonte, en ce moment.\0Les joueurs normaux commençaient\0à me fatiguer." },
};

ccEvMsgData pcMsg26_13[1] = {
    { 0, 0, "Alors, que se passe-t-il ?" },
};

ccEvMsgData pcMsg26_23[1] = {
    { 0, 0, "Wing n'est pas bon, mais mignon.\0L'instinct maternel monte en\0flèche autour de lui. J'ai envie" },
};

ccEvMsgData pcMsg26_04[1] = {
    { 0, 0, "Le serveur \x83\xA9 serait anormal ?\0Ca prouve comme je suis forte." },
};

ccEvMsgData pcMsg26_14[2] = {
    { 1, 0, "En ce moment, j'utilise Wing pour\0m'acheter des objets. Ca va.\0\0" },
    { 0, 0, "Je lui dis un mot gentil et il\0est content. Comme un chien." },
};

ccEvMsgData pcMsg26_24[2] = {
    { 1, 0, "Balmung a l'air très cool, mais\0son personnage est spécial.\0Il l'a eu à une épreuve." },
    { 0, 0, "Son vieux corps était nul !\0Franchement, il te ferait rire." },
};

ccEvMsgData pcMsg26_05[1] = {
    { 0, 0, "J'ai rencontré un de ces monstres,\0l'autre jour, incroyable. D'où\0pouvait-il venir ?" },
};

ccEvMsgData pcMsg26_15[2] = {
    { 1, 0, "Wing est un idiot ! Il lui faut\0" "15 minutes pour me rapporter\0une simple potion de soin !" },
    { 0, 0, "J'ai failli en mourir !\0Il est arrivé au dernier moment,\0alors il a couvert ma fuite !" },
};

ccEvMsgData pcMsg26_25[2] = {
    { 1, 0, "Il y a des monstres étranges, ici,\0et les serveurs plantent. Bizarre." },
    { 0, 0, "Mais d'une certaine façon, ça\0devient très intéressant.\0\0" },
};

ccEvMsgData pcMsg26_06[1] = {
    { 0, 0, "Mort, destruction ! Moi seul\0survivrai ! Oui, rien que moi !\0hahahaha..." },
};

ccEvMsgData pcMsg26_16[2] = {
    { 1, 0, "Chien ! A genoux devant moi !\0\0\0" },
    { 0, 0, "Le chaos et la destruction !\0Quelle incroyable extase !" },
};

ccEvMsgData pcMsg26_26[1] = {
    { 0, 0, "Désolé, je n'ai pas le temps de\0parler à un chien ! Hors de\0ma vue !" },
};

ccEvMsgData pcMsg26_07[1] = {
    { 0, 0, "Quel ennui... Les choses sont\0redevenues comme avant !\0\0" },
};

ccEvMsgData pcMsg26_17[1] = {
    { 0, 0, "Je m'ennuie ! On est revenus à\0la routine ! Je devrais aller me\0moquer de Wing !" },
};

ccEvMsgData pcMsg26_27[2] = {
    { 1, 0, "Quoi ? Tu veux quelque chose ?\0Je m'ennuie, pour l'instant, alors\0je t'écoute." },
    { 0, 0, "Mais si ça m'ennuie, ça te\0coûtera 50K ! Sinon, 3K !" },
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
    { 0x100, 0, "Je vais bien, merci." },
};

ccEvMsgData pcMsg27_10[1] = {
    { 0, 0, "Quoi ? Oui, qu'y a-t-il ?" },
};

ccEvMsgData pcMsg27_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg27_01[1] = {
    { 0, 0, "Je commence à peine de\0jouer, et je m'amuse déjà." },
};

ccEvMsgData pcMsg27_11[1] = {
    { 0, 0, "Exact. Certains ennemis\0font peur." },
};

ccEvMsgData pcMsg27_21[1] = {
    { 0, 0, "On me confond beaucoup\0avec un policier cosaque." },
};

ccEvMsgData pcMsg27_02[1] = {
    { 0, 0, "Je crois que j'ai enfin\0compris le jeu, merci.\0\0" },
};

ccEvMsgData pcMsg27_12[1] = {
    { 0, 0, "Exact. J'ai du mal à trouver\0de bonnes armes." },
};

ccEvMsgData pcMsg27_22[1] = {
    { 0, 0, "Exact, je suis un peu perdu,\0mais cela fait partie du plaisir,\0en même temps." },
};

ccEvMsgData pcMsg27_03[1] = {
    { 0, 0, "Le serveur est planté, mais je\0n'ai eu aucun problème, merci." },
};

ccEvMsgData pcMsg27_13[2] = {
    { 0x1, 0, "La chute du serveur, ça allait,\0mais la foudre a causé une\0coupure de courant chez nous." },
    { 0, 0, "Eh oui. J'ai perdu 6 heures\0de données de jeu..." },
};

ccEvMsgData pcMsg27_23[1] = {
    { 0, 0, "Je vais me débrancher. Je me\0lève tôt demain." },
};

ccEvMsgData pcMsg27_04[1] = {
    { 0, 0, "Il y a plus d'aventure maintenant\0que \x83\xA9 a ouvert, merci." },
};

ccEvMsgData pcMsg27_14[1] = {
    { 0, 0, "CC Corp. a toujours pris soin\0de ses utilisateurs, alors\0je les soutiens." },
};

ccEvMsgData pcMsg27_24[1] = {
    { 0, 0, "Je devrais moins utiliser certains\0mots. J'ai l'air idiot." },
};

ccEvMsgData pcMsg27_05[1] = {
    { 0, 0, "Il y a beaucoup de problèmes\0de serveur, mais on va les\0résoudre, merci." },
};

ccEvMsgData pcMsg27_15[1] = {
    { 0, 0, "J'étais vraiment accro au jeu de\0CC Corp où on attrape des chats." },
};

ccEvMsgData pcMsg27_25[2] = {
    { 1, 0, "C'est dur de décrocher..." },
    { 0, 0, "Et voilà que je recommence !" },
};

ccEvMsgData pcMsg27_06[1] = {
    { 0, 0, "Des hackers... Je m'inquiète...\0" },
};

ccEvMsgData pcMsg27_16[1] = {
    { 0, 0, "Comment les hackeurs savent-ils\0faire tout ça ? On ne l'apprend\0pas à l'école..." },
};

ccEvMsgData pcMsg27_26[1] = {
    { 0, 0, "Mon nom de famille est Okada ou\0Watanabe ou Jokura." },
};

ccEvMsgData pcMsg27_07[1] = {
    { 0, 0, "Tout est normal, mais on dirait\0que quelque chose a changé." },
};

ccEvMsgData pcMsg27_17[2] = {
    { 1, 0, "Faire du jogging le matin, c'est\0un très bon début de journée.\0\0" },
    { 0, 0, "L'autre jour, j'ai croisé la\0fille que j'aime !\0" },
};

ccEvMsgData pcMsg27_27[1] = {
    { 0, 0, "Je viens d'acheter une nouvelle\0carte vidéo. Quels graphismes !\0" },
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
    { 0x100, 0, "A/S/L ? ...Oh, salut, #0." },
};

ccEvMsgData pcMsg28_10[2] = {
    { 0x1, 0, "Après t'avoir parlé, j'ai envie\0de faire des recherches..." },
    { 0, 0, "Voilà, c'est ce que j'avais en\0tête. Tous les deux, on se verra\0plus tard." },
};

ccEvMsgData pcMsg28_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg28_01[1] = {
    { 0, 0, "C'est mon premier jeu en ligne,\0alors je ne comprends pas tout.\0" },
};

ccEvMsgData pcMsg28_11[1] = {
    { 0, 0, "Je fais des études de bio, alors\0je connais mal les ordinateurs." },
};

ccEvMsgData pcMsg28_21[1] = {
    { 0, 0, "Au fait, je me demandais.\0Pourquoi n'y a-t-il que cinq\0notes, de A à F ?" },
};

ccEvMsgData pcMsg28_02[1] = {
    { 0, 0, "Je n'utilise pas un clavier depuis\0très longtemps..." },
};

ccEvMsgData pcMsg28_12[2] = {
    { 0x1, 0, "Hmm... Je suis étonné par la\0structure évolutionnaire des\0organismes de ce monde.\0" },
    { 0, 0, "Comment les monstres font-ils pour\0se reproduire... Bonne thèse, ça." },
};

ccEvMsgData pcMsg28_22[2] = {
    { 0x1, 0, "Je n'ai jamais parlé à quelqu'un\0du sexe opposé, puisque je n'ai\0jamais fait que des études." },
    { 0, 0, "Je suis gêné, mais j'espère que\0cela pourra nous conduire à\0quelque chose plus tard." },
};

ccEvMsgData pcMsg28_03[1] = {
    { 0, 0, "J'ai été très choqué quand le\0serveur a planté.\0" },
};

ccEvMsgData pcMsg28_13[2] = {
    { 0x1, 0, "Comment un serveur plante-t-il ?\0Il y a quelqu'un qui le fait ?\0marcher. Comment ça se passe ?" },
    { 0, 0, "Hein ? Ce n'est pas ça ?\0Oh, que j'ai honte ! Je n'y\0connais vraiment rien !" },
};

ccEvMsgData pcMsg28_23[2] = {
    { 0x1, 0, "Ce qui m'a surpris, c'est que la\0fille a qui je parlais hier, c'est\0un mec, en fait !" },
    { 0, 0, "C'est trop bizarre ! Où va-t-on ?\0C'est pour ça que je fais\0de la recherche." },
};

ccEvMsgData pcMsg28_28[1] = {
    { 0, 0, "Je ne suis pas encore allé dans\0les zones du \x83\xA9. Il paraît\0que les ennemis sont plus forts." },
};

ccEvMsgData pcMsg28_29[2] = {
    { 0x1, 0, "Il doit y avoir beaucoup de gens\0sur le serveur \x83\xA9." },
    { 0, 0, "Amusant. Oh, je viens d'imaginer\0un exode en masse, comme\0dans les Dix Commandements." },
};

ccEvMsgData pcMsg28_30[1] = {
    { 0, 0, "Il paraît que les notes baissent\0quand on joue au jeu, mais\0ça n'est qu'un mensonge." },
};

ccEvMsgData pcMsg28_31[1] = {
    { 0, 0, "Je ne suis pas encore allé dans\0les zones du \x83\xA9. Il paraît\0que les ennemis sont plus forts." },
};

ccEvMsgData pcMsg28_32[2] = {
    { 0x1, 0, "J'ai vu un nouveau monstre l'autre\0jour, mais je suis mort avant\0de l'étudier ou d'expérimenter." },
    { 0, 0, "Très agressif. Mais je suis sûr\0que si je lui parle gentiment,\0il m'accueillera bien." },
};

ccEvMsgData pcMsg28_33[2] = {
    { 0x1, 0, "Les petites créatures ne montrent\0jamais leurs faiblesses,\0elles se feraient tuer." },
    { 0, 0, "Bruit et plantages de serveur.\0\"The World\" est très honnête.\0J'espère qu'on le réparera vite." },
};

ccEvMsgData pcMsg28_06[1] = {
    { 0, 0, "Un simple virus de hacker fait\0tout ça dans le jeu ?" },
};

ccEvMsgData pcMsg28_16[1] = {
    { 0, 0, "Je suis étudiant en bio. Pour un\0vrai virus, je saurai quoi faire,\0mais celui-ci est numérique.\0" },
};

ccEvMsgData pcMsg28_26[1] = {
    { 0, 0, "Henako a dit que les hackers\0qui dispensent le virus aiment\0aussi le football." },
};

ccEvMsgData pcMsg28_07[1] = {
    { 0, 0, "Je me demande ce qui se passe.\0\0" },
};

ccEvMsgData pcMsg28_17[2] = {
    { 1, 0, "Les travestis sur Internet, tu\0connais ? J'en ai rencontré un\0l'autre jour." },
    { 0, 0, "Je me demande s'ils sont poussés\0par des frustrations dans la vraie\0vie. Intéressant à étudier..." },
};

ccEvMsgData pcMsg28_27[2] = {
    { 1, 0, "Henako m'a prédit l'avenir, et\0elle a dit que je me marierais !\0" },
    { 0, 0, "Je ne crois pas en une chose\0aussi irrationnelle que la voyance\0mais j'espère que c'était vrai.\0" },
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
    { 0x100, 0, "Bonjour." },
};

ccEvMsgData pcMsg29_10[2] = {
    { 0x1, 0, "....................." },
    { 0, 0, "Désolé... Serveur... est... en...\0core... plan...té... On...se...re\0...parle... ra... plus... tard..." },
};

ccEvMsgData pcMsg29_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg29_01[1] = {
    { 0, 0, "J'ai l'impression de revenir\0toujours au même endroit.\0\0" },
};

ccEvMsgData pcMsg29_11[1] = {
    { 0, 0, "Quand j'ai dit à Yuckey que j'aime\0le curry, elle a répondu \"Oh\".\0Qu'est-ce que ça veut dire ?" },
};

ccEvMsgData pcMsg29_21[1] = {
    { 0, 0, "Quand j'ai dit à Yuckey que j'aime\0le pain, elle a répondu \"Oh\".\0Qu'est-ce que ça veut dire ?" },
};

ccEvMsgData pcMsg29_02[1] = {
    { 0, 0, "Vous connaissez la Statue Zeit\0sur le Forum ? En ce moment,\0ça me plait beaucoup." },
};

ccEvMsgData pcMsg29_12[1] = {
    { 0, 0, "J'ai un super objet ! Le pied !\0" },
};

ccEvMsgData pcMsg29_22[1] = {
    { 0, 0, "J'ai croisé Balmung. J'adorerais\0avoir les mêmes ailes que lui.\0" },
};

ccEvMsgData pcMsg29_03[1] = {
    { 0, 0, "Alors c'est un problème de serveur\0Je pensais que c'était mon ordi." },
};

ccEvMsgData pcMsg29_13[1] = {
    { 0, 0, "Ce problème de serveur, ça fait\0peur, mais mon ordi est bizarre.\0J'espère qu'il ne va pas planter." },
};

ccEvMsgData pcMsg29_23[2] = {
    { 0x1, 0, "Il paraît que Balmung peut voler\0avec ses ailes. C'est vrai ?" },
    { 0, 0, "Si c'est ça, j'e l'envie." },
};

ccEvMsgData pcMsg29_04[1] = {
    { 0, 0, "Ils ont rouvert le serveur \x83\xA9, il\0y aura peut-être plus de joueurs." },
};

ccEvMsgData pcMsg29_14[2] = {
    { 1, 0, "Il fait toujours nuit à la ville\0du serveur \x83\xA9. J'aime pas le noir." },
    { 0, 0, "Je fais demi-tour si je me trouve\0dans un champ la nuit." },
};

ccEvMsgData pcMsg29_24[1] = {
    { 0, 0, "J'ai eu un accident de voiture et\0mon assurance est périmée.\0Que faire ?" },
};

ccEvMsgData pcMsg29_05[1] = {
    { 0, 0, "Mon objet rare a disparu quand\0le serveur a planté. :-(" },
};

ccEvMsgData pcMsg29_15[1] = {
    { 0, 0, "C'est pas mauvais signe, que les\0serveurs plantent en permanence ?" },
};

ccEvMsgData pcMsg29_25[1] = {
    { 0, 0, "J'ai pu régler à l'amiable mon\0accident de l'autre jour. Je suis\0vraiment soulagé." },
};

ccEvMsgData pcMsg29_06[1] = {
    { 0, 0, "C'est peut-être une mauvaise\0idée de jouer pour l'instant..." },
};

ccEvMsgData pcMsg29_16[1] = {
    { 0, 0, "Le monde est assez mal en point,\0mais mon ordi aussi.\0Le dur fait des bruits." },
};

ccEvMsgData pcMsg29_26[1] = {
    { 0, 0, "J'ai nettoyé mon inventaire\0et j'ai viré 84 potions de soin\0par erreur." },
};

ccEvMsgData pcMsg29_07[1] = {
    { 0, 0, "Bon, je vais libérer tout ce que\0j'avais gardé pour l'instant,\0histoire de m'amuser !" },
};

ccEvMsgData pcMsg29_17[2] = {
    { 1, 0, "Mon dur fait de drôles de bruits,\0on dirait une chanson." },
    { 0, 0, "Tu penses qu'il y a quelque chose\0dedans ? J'ai peur d'ouvrir.\0\0" },
};

ccEvMsgData pcMsg29_27[2] = {
    { 1, 0, "J'ai jeté par erreur un objet\0reçu d'un ami à la Mare." },
    { 0, 0, "Je ne m'en servais presque pas. Je\0ne sais pas quoi dire à mon ami." },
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
    { 0x100, 0, "Comment ça va ?\0" },
};

ccEvMsgData pcMsg30_10[1] = {
    { 0, 0, "Alors, je peux te proposer un\0livre \"oreille de chat\" que j'ai\0fait moi-même ? Il te plaira." },
};

ccEvMsgData pcMsg30_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg30_01[1] = {
    { 0, 0, "Il paraît qu'il y a un mot-clé\0pour contrôler la difficulté de la\0zone... Je le savais." },
};

ccEvMsgData pcMsg30_11[1] = {
    { 0, 0, "Eh, je suis un pro sur les chats.\0J'espère qu'il y en a\0dans \"The World\"" },
};

ccEvMsgData pcMsg30_21[1] = {
    { 0, 0, "Un magazine de groupe ! Cool ! On\0rencontre plein de gens avec\0un truc comme ça." },
};

ccEvMsgData pcMsg30_02[1] = {
    { 0, 0, "Il paraît qu'il y a une mare qui\0améliore les objets. Je le savais." },
};

ccEvMsgData pcMsg30_12[1] = {
    { 0, 0, "Il y a un joueur chat, non ? Ce\0serait super... Comment on fait ?" },
};

ccEvMsgData pcMsg30_22[2] = {
    { 0x1, 0, "Je travaille pour le même magazine\0mais il écrit sur des choses très\0osées, hein ?\0" },
    { 0, 0, "Enfin, ça me va bien de dire ça,\0Ha ha ha !" },
};

ccEvMsgData pcMsg30_03[1] = {
    { 0, 0, "Il parait que les bons objets sont\0près de la statue... je le savais." },
};

ccEvMsgData pcMsg30_13[1] = {
    { 0, 0, "J'suis un chat, un pro. Pas vrai ?" },
};

ccEvMsgData pcMsg30_23[2] = {
    { 0x1, 0, "Le bouclage approche, pour le\0magazine. Il faudrait qu'il se\0dépêche avec son script." },
    { 0, 0, "Moi aussi, il faut que je le\0finisse, alors je devrais me\0taire et m'y mettre." },
};

ccEvMsgData pcMsg30_04[1] = {
    { 0, 0, "Il paraît qu'il y a de meilleurs\0objets dans les serveurs fermés.\0Je le savais.\0" },
};

ccEvMsgData pcMsg30_14[1] = {
    { 0, 0, "Teria et Alicia sont si mignonnes.\0Je les trouve bien à mon goût !" },
};

ccEvMsgData pcMsg30_24[2] = {
    { 1, 0, "J'écris une fiction, mais je ne\0trouve aucun bon scénario." },
    { 0, 0, "Le bouclage approche. Vous\0avez des idées intéressantes ?" },
};

ccEvMsgData pcMsg30_05[1] = {
    { 0, 0, "Il paraît qu'il y a des objets\0qu'on n'obtient que par échange.\0Je le savais." },
};

ccEvMsgData pcMsg30_15[1] = {
    { 0, 0, "Oboro est bizarre, en ce moment.\0Je me demande s'il s'intéresse\0à quelqu'un ?" },
};

ccEvMsgData pcMsg30_25[2] = {
    { 1, 0, "Flûte, je suis en retard. Mais\0Oboro n'a rien envoyé non plus.\0\0" },
    { 0, 0, "Je vais l'attendre, mais c'est\0toujours pareil quand j'essaie\0d'écrire une fiction.\0" },
};

ccEvMsgData pcMsg30_06[1] = {
    { 0, 0, "Certains dons ne s'obtiendraient\0que par des objets d'épreuves.\0Je le savais." },
};

ccEvMsgData pcMsg30_16[2] = {
    { 1, 0, "Il y a un type qui tourne autour\0de mon Alicia en ce moment." },
    { 0, 0, "Je crois l'avoir déjà vu...\0\0" },
};

ccEvMsgData pcMsg30_26[2] = {
    { 1, 0, "Zut, je n'ai plus de place. Où\0je vais mettre ça ?" },
    { 0, 0, "Bah, je vais le mettre au...\0(message effacé)" },
};

ccEvMsgData pcMsg30_07[1] = {
    { 0, 0, "...Vous savez... \"The World\"\0est OK, mais j'aime aussi le\0jeu où on attrape le chat." },
};

ccEvMsgData pcMsg30_17[2] = {
    { 1, 0, "Le type qui tournait autour\0d'Alicia, c'était Oboro. S'il peut\0faire ça, il devrait travailler !" },
    { 0, 0, "Pourvu que Teria aille bien.\0Je devrais aller voir. Eh, je ne\0la harcèle pas !" },
};

ccEvMsgData pcMsg30_27[2] = {
    { 1, 0, "Finalement, Oboro n'a rien fait,\0alors je le mets en ligne. Il\0faut qu'il lâche Alicia." },
    { 0, 0, "Je n'ai pas fini non plus,\0mais bon... Eh, au fait, à\0qui est ce site ?" },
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
    { 0x100, 0, "Mon rêve ! Conquérir 10 zones\0en une journée !\0\0" },
};

ccEvMsgData pcMsg31_10[2] = {
    { 0x1, 0, "Je vais m'excuser, car je suis en\0train d'écrire une lettre d'amour\0à mon adorée, Alicia." },
    { 0, 0, "Veuillez ne pas parler de mes\0sentiments pour elle. Cela\0me gêne beaucoup." },
};

ccEvMsgData pcMsg31_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg31_01[1] = {
    { 0, 0, "Je suis allé dans une zone de\0niveau un peu supérieur. Il\0me reste encore du chemin..." },
};

ccEvMsgData pcMsg31_11[1] = {
    { 0, 0, "Oh, j'adore vraiment visiter\0des sites sur les chats." },
};

ccEvMsgData pcMsg31_21[2] = {
    { 0x1, 0, "J'ai une commande pour l'article\0mais c'est devenu assez osé.\0Enfin, ce n'est pas grave," },
    { 0, 0, "mais si j'envoie ça, Mutsuki\0sera furieux. Je suis un ninja,\0je vais adoucir un peu le tout." },
};

ccEvMsgData pcMsg31_02[1] = {
    { 0, 0, "On m'a parlé d'un grand joueur,\0Orca. J'aimerais beaucoup\0jouer avec lui." },
};

ccEvMsgData pcMsg31_12[2] = {
    { 0x1, 0, "Oh, quand je rencontre Alicia\0et Stare, j'ai des papillons\0dans le ventre." },
    { 0, 0, "C'est l'amour, je pense." },
};

ccEvMsgData pcMsg31_22[1] = {
    { 0, 0, "Ah, mes BD avec oreilles de\0chat. Si le célèbre Orca\0pouvait les lire en entier...\0" },
};

ccEvMsgData pcMsg31_03[1] = {
    { 0, 0, "J'ai perdu mes données quand\0le serveur a planté." },
};

ccEvMsgData pcMsg31_13[2] = {
    { 0x1, 0, "Hmm, j'aimerais utiliser mes\0pouvoirs ninja pour...\0" },
    { 0, 0, "Oh, n'écoutez pas ça !\0" },
};

ccEvMsgData pcMsg31_23[2] = {
    { 0x1, 0, "Eh oui ! Je peux dire que je suis\0en retard à cause du serveur !\0" },
    { 0, 0, "Et là, Mutsuki ne pourra\0rien me dire." },
};

ccEvMsgData pcMsg31_04[1] = {
    { 0, 0, "Le serveur \x83\xA9 a ouvert, je vais\0jouer comme un fou.\0\0\0\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg31_14[1] = {
    { 0, 0, "Lady Alicia...\0\0" },
};

ccEvMsgData pcMsg31_24[2] = {
    { 1, 0, "J'avais oublié la fiction que\0Mutsuki m'a demandé !" },
    { 0, 0, "Bah, c'est déjà arrivé !\0Il faut penser positif !" },
};

ccEvMsgData pcMsg31_05[1] = {
    { 0, 0, "On dirait qu'il y a beaucoup de\0problèmes de serveur, là." },
};

ccEvMsgData pcMsg31_15[2] = {
    { 1, 0, "Je n'ai pas le courage de lui\0demander de sortir avec moi,\0alors je vais la regarder de loin." },
    { 0, 0, "Si j'utilise mes pouvoirs ninja,\0elle n'en saura rien, mais...\0\0" },
};

ccEvMsgData pcMsg31_25[2] = {
    { 1, 0, "Le bouclage de la fiction pour\0Mutsuki est franchement\0passé. Pas bon, ça." },
    { 0, 0, "Je devrais écrire quelque chose.\0Mais qu'écrire ?" },
};

ccEvMsgData pcMsg31_06[1] = {
    { 0, 0, "Ces hackers sont vraiment\0pénibles." },
};

ccEvMsgData pcMsg31_16[1] = {
    { 0, 0, "Je regarde Alicia en secret tous\0les jours. Mes pouvoirs de\0ninja me dissimulent !" },
};

ccEvMsgData pcMsg31_26[2] = {
    { 1, 0, "Mutsuki m'a demandé une\0fiction, mais c'est personnel." },
    { 0, 0, "C'est une histoire d'amour entre\0Lady Alicia et moi, mais c'est\0trop risqué de la faire lire." },
};

ccEvMsgData pcMsg31_07[1] = {
    { 0, 0, "Je vais jouer avec un\0entrain tout nouveau !" },
};

ccEvMsgData pcMsg31_17[2] = {
    { 1, 0, "Mutsuki a découvert que je\0suivais Alicia et lui a dit !" },
    { 0, 0, "Mais Alicia a ri et m'a pardonné.\0Lady Alicia est mon étoile !\0\0" },
};

ccEvMsgData pcMsg31_27[1] = {
    { 0, 0, "Je vais aller dîner, et après\0je penserai à écrire." },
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
    { 0x100, 0, "Bonne après-midi ! Je suis\0Bell, une Twin Blade !" },
};

ccEvMsgData pcMsg32_10[1] = {
    { 0, 0, "Cela ne vous dit rien, hein ?\0Quoi ? Euh, rien, je vais me\0taire, pour l'instant." },
};

ccEvMsgData pcMsg32_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg32_01[1] = {
    { 0, 0, "Toi aussi, tu débutes ?" },
};

ccEvMsgData pcMsg32_11[1] = {
    { 0, 0, "Tu regardes beaucoup la télé ?\0Que penses-tu de la TV réalité ?\0" },
};

ccEvMsgData pcMsg32_21[1] = {
    { 0, 0, "Je suis trop occupé pour monter\0de niveau. C'est nul !" },
};

ccEvMsgData pcMsg32_02[1] = {
    { 0, 0, "Tu connais Orca ? C'est un\0joueur très connu !\0\0" },
};

ccEvMsgData pcMsg32_12[2] = {
    { 0x1, 0, "Tu as regardé celui d'Australie ?\0C'était fort, ça !" },
    { 0, 0, "Je dois avouer que je suis\0accro à ces émissions." },
};

ccEvMsgData pcMsg32_22[2] = {
    { 0x1, 0, "Quand je n'ai pas le temps de\0jouer, quelqu'un d'autre prend\0mon personnage pour progresser." },
    { 0, 0, "Il est au chomage, il a tout le\0temps du monde.\0" },
};

ccEvMsgData pcMsg32_03[1] = {
    { 0, 0, "Il y a eu beaucoup de soucis\0quand le serveur a planté." },
};

ccEvMsgData pcMsg32_13[1] = {
    { 0, 0, "Le coup de la fusée, c'était\0super. Tu y étais ?\0" },
};

ccEvMsgData pcMsg32_23[1] = {
    { 0, 0, "Il paraît qu'il y a des cartes à\0collectionner sur ces émissions.\0Qui les achète ?" },
};

ccEvMsgData pcMsg32_04[1] = {
    { 0, 0, "Le serveur \x83\xA9 est enfin ouvert !\0Youpi ! Même si je n'y vais pas..." },
};

ccEvMsgData pcMsg32_14[2] = {
    { 1, 0, "Vous savez ce que c'est, une\0silhouette ? C'est comme une\0poupée, mais très détaillée." },
    { 0, 0, "Surtout les femmes. Je pense\0que c'est du harcèlement." },
};

ccEvMsgData pcMsg32_24[2] = {
    { 1, 0, "Carmina Gadelica me rappelle\0le décor de \"Heaven's Gate\" qui\0passe à la télé en ce moment." },
    { 0, 0, "Quand le héros apparaît en\0premier dans... quoi ? Tu ne\0connais pas ?" },
};

ccEvMsgData pcMsg32_05[1] = {
    { 0, 0, "Tous ces niveaux pris, et tout est\0gâché à cause des problèmes de\0serveur ! Je suis en colère !\0" },
};

ccEvMsgData pcMsg32_15[2] = {
    { 1, 0, "Je viens de finir de travailler,\0je peux jouer un peu." },
    { 0, 0, "Je ne sais pas quand il va\0planter, alors je sauvegarde\0" },
};

ccEvMsgData pcMsg32_25[2] = {
    { 1, 0, "Les stars ont beaucoup de\0courrier, pas toujours drôle." },
    { 0, 0, "Il y avait une longue mèche de\0cheveux, l'autre jour. Brr..." },
};

ccEvMsgData pcMsg32_06[1] = {
    { 0, 0, "Ces hackers devraient arrêter\0de semer la zizanie et jouer !" },
};

ccEvMsgData pcMsg32_16[2] = {
    { 1, 0, "Tu connais le groupe de Yuka ?\0\0" },
    { 0, 0, "Il paraît que leur manager aime\0les jeunettes ! Oh, c'est un\0secret, ne le dis à personne !" },
};

ccEvMsgData pcMsg32_26[2] = {
    { 1, 0, "J'ai passé la journée en studio.\0Euh, à regarder l'enregistrement\0du groupe !" },
    { 0, 0, "Enfin, tu vas acheter l'album solo\0de Yuka, pas vrai ?" },
};

ccEvMsgData pcMsg32_07[1] = {
    { 0, 0, "Et ça y est ! En piste !\0\0" },
};

ccEvMsgData pcMsg32_17[2] = {
    { 1, 0, "Il y a une nouvelle dans le\0groupe ! Yuka est plus mignonne." },
    { 0, 0, "Hein ?\0\0" },
};

ccEvMsgData pcMsg32_27[2] = {
    { 1, 0, "Eh, je n'ai rien dit, mais tu le\0savais, hein Yuka ? " },
    { 0, 0, "Euh... je... peu importe. Une\0fille a besoin de secrets. ;)" },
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
    { 0x100, 0, "Ah ! La patrouille est sensass !" },
};

ccEvMsgData pcMsg33_10[1] = {
    { 0, 0, "Oui ! Rien à signaler, chef !\0\0\0" },
};

ccEvMsgData pcMsg33_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg33_01[1] = {
    { 0, 0, "Ha ! J'ai décidé de patrouiller\0pour rendre le jeu plus sûr !" },
};

ccEvMsgData pcMsg33_11[1] = {
    { 0, 0, "Oh, je veux devenir comme les\0Chevaliers rouges !" },
};

ccEvMsgData pcMsg33_21[1] = {
    { 0, 0, "J'adore danser. Tu sais, comme\0la danse des Cosaques." },
};

ccEvMsgData pcMsg33_02[1] = {
    { 0, 0, "Ha ! Je veux devenir un joueur\0comme Orca !" },
};

ccEvMsgData pcMsg33_12[2] = {
    { 0x1, 0, "Il y a un joueur bizarre, là où\0je suis.... Je ne veux pas\0devenir comme ça\0" },
    { 0, 0, "Il devrait s'inspirer un peu\0d'Orca.\0\0\0\0\0\0" },
};

ccEvMsgData pcMsg33_22[2] = {
    { 0x1, 0, "Eh ! Qu'est-ce que ?!\0\0" },
    { 0, 0, "J'ai un caillou dans mon burger !\0\0\0" },
};

ccEvMsgData pcMsg33_03[1] = {
    { 0, 0, "Ha ! Même le plantage serveur ne\0m'empêche pas de patrouiller !\0" },
};

ccEvMsgData pcMsg33_13[1] = {
    { 0, 0, "Le serveur n'a pas planté dans la\0salle de réunion, mais dans\0\"The World\"." },
};

ccEvMsgData pcMsg33_23[2] = {
    { 0x1, 0, "Les câbles modem dépassent\0la vitesse légale. On peut être\0arrêté si on s'en sert." },
    { 0, 0, "J'ai encore une ligne classique." },
};

ccEvMsgData pcMsg33_04[1] = {
    { 0, 0, "Ha ! J'ai étendu la patrouille\0car le serveur \x83\xA9 est ouvert." },
};

ccEvMsgData pcMsg33_28[2] = {
    { 0x1, 0, "Ha. Carmina Gadelica est une ville\0nocturne, mieux vaut être prudent." },
    { 0, 0, "Les enfants ne doivent pas jouer\0la nuit ! Et les adultes\0ne doivent pas boire d'alcool !\0\0" },
};

ccEvMsgData pcMsg33_29[2] = {
    { 0x1, 0, "Ha ! Je cherche un individu en\0cours de procès pour harcèlement." },
    { 0, 0, "L'individue parle de nonnes\0à longueur de temps ! Si tu le\0trouves, dis-le moi !" },
};

ccEvMsgData pcMsg33_14[1] = {
    { 0, 0, "Ha ! Les problèmes de serveur\0sont une mise en garde ?" },
};

ccEvMsgData pcMsg33_30[2] = {
    { 0x1, 0, "Ha ! J'aimerais arrêter celui\0qui cause les problèmes de\0serveur, mais...\0" },
    { 0, 0, "Je n'ai rien trouvé après trois\0jours d'enquête. C'est une\0grosse déception." },
};

ccEvMsgData pcMsg33_31[2] = {
    { 0x1, 0, "Ha ! J'ai attrapé celui qui\0harcelait les autres, et j'ai\0annulé son compte !" },
    { 0, 0, "Le harcèlement est un crime\0grave ! Sois prudent aussi.\0" },
};

ccEvMsgData pcMsg33_24[1] = {
    { 0, 0, "Ha ! Incroyable ! Les Hackers\0manipulaient tout ça !\0\0" },
};

ccEvMsgData pcMsg33_32[1] = {
    { 0, 0, "A mon époque... Ha ! Je me\0rappelle le bon vieux temps\0où j'étais en patrouille !" },
};

ccEvMsgData pcMsg33_33[1] = {
    { 0, 0, "Ha ! Yasu devrait se reprendre\0en main ! Il a une famille !" },
};

ccEvMsgData pcMsg33_07[1] = {
    { 0, 0, "Bizarre ! Cette vieille ville\0paraît différente, je ne sais\0pas pourquoi." },
};

ccEvMsgData pcMsg33_17[2] = {
    { 1, 0, "Ha ! Impresionnant ! Je connais\0le karaté, le judo et le kenpo.\0" },
    { 0, 0, "Je suis un guerrier !\0\0" },
};

ccEvMsgData pcMsg33_27[2] = {
    { 1, 0, "Ha ! On s'ennuie quand il\0ne se passe rien." },
    { 0, 0, "Fais quelque chose. Pour\0que je puisse t'arrêter." },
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
    { 0x100, 0, "Yo ! Comment ça va ?" },
};

ccEvMsgData pcMsg34_10[2] = {
    { 0x1, 0, "Eh, si je vous parle encore, mes\0fans vont s'agiter. La règle,\0c'est 3 minutes chacun." },
    { 0, 0, "Je suis sûr que j'aurai du temps\0à l'avenir. Prenez rendez-vous\0avec ma secrétaire." },
};

ccEvMsgData pcMsg34_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg34_01[1] = {
    { 0, 0, "Si tu as des questions,\0demande-moi." },
};

ccEvMsgData pcMsg34_11[1] = {
    { 0, 0, "On dirait pas, mais je suis une\0idole dans \"The World\", hein." },
};

ccEvMsgData pcMsg34_21[1] = {
    { 0, 0, "Dis \"hein\" à la fin de tes\0phrases, et tu parleras comme moi,\0hein." },
};

ccEvMsgData pcMsg34_02[1] = {
    { 0, 0, "Yo, Orca est célèbre, mais\0pas autant que moi.\0\0" },
};

ccEvMsgData pcMsg34_12[1] = {
    { 0, 0, "Balmung est jaloux de moi, hein.\0Parce que tout le monde m'aime.\0" },
};

ccEvMsgData pcMsg34_22[1] = {
    { 0, 0, "Et ça va continuer, hein.\0Dans tout le pays, ça va\0se passer pareil, hein." },
};

ccEvMsgData pcMsg34_03[1] = {
    { 0, 0, "Les problèmes de serveur, c'est\0courant dans les jeux en ligne.\0Pas de souci !" },
};

ccEvMsgData pcMsg34_13[1] = {
    { 0, 0, "La semaine dernière, il y a eu\0une épreuve appelée \"Autour\0d'Alue.\" Je suis hyper connu." },
};

ccEvMsgData pcMsg34_23[1] = {
    { 0, 0, "Tu pourras dire que tu sais qui\0a provoqué tout ça, hein." },
};

ccEvMsgData pcMsg34_04[1] = {
    { 0, 0, "Yo, le serveur \x83\xA9 est ouvert ! Je\0vais l'explorer toute la journée !" },
};

ccEvMsgData pcMsg34_14[2] = {
    { 1, 0, "Alue est célèbre, il n'a rien à\0faire : ses fans lui apportent de\0l'argent et des objets." },
    { 0, 0, "Mais moi je parle, surtout,\0et j'ai un tout petit niveau.\0" },
};

ccEvMsgData pcMsg34_24[2] = {
    { 1, 0, "Je suis sûr que certains fans\0tentent d'écouter la conversation.\0" },
    { 0, 0, "Dis quelque chose de négatif, et\0ils te poursuivront dans la vraie\0vie. Alors attention." },
};

ccEvMsgData pcMsg34_05[1] = {
    { 0, 0, "Yo, il y a trop de problèmes de\0serveur. Je vais me faire\0discret." },
};

ccEvMsgData pcMsg34_15[1] = {
    { 0, 0, "Tout le monde veut m'accompagner,\0alors ce n'est pas très amusant." },
};

ccEvMsgData pcMsg34_25[1] = {
    { 0, 0, "Il y a des histoires sur moi.\0La plupart sont bonnes, sauf les\0gore. Bon sang, je n'aime pas ça." },
};

ccEvMsgData pcMsg34_06[1] = {
    { 0, 0, "Je déteste les hackers !" },
};

ccEvMsgData pcMsg34_16[1] = {
    { 0, 0, "Les hackers sont jaloux de moi,\0c'est pour ça qu'ils agissent.\0\0" },
};

ccEvMsgData pcMsg34_26[2] = {
    { 1, 0, "Game 2 m'a demandé d'écrire pour\0eux. C'est plutôt sympa d'avoir\0du succès." },
    { 0, 0, "Mais c'est Alue qui est populaire,\0pas le vrai moi. C'est un peu\0déprimant." },
};

ccEvMsgData pcMsg34_07[1] = {
    { 0, 0, "Yo, ça m'éclate de venir dans\0\"The World\" !" },
};

ccEvMsgData pcMsg34_17[2] = {
    { 1, 0, "J'ai eu un concert à Carmina\0Gadelica l'autre jour." },
    { 0, 0, "Depuis, mes fans ont arrêté de se\0réunir. Je me demande pourquoi." },
};

ccEvMsgData pcMsg34_27[2] = {
    { 1, 0, "Je commence à me prendre\0pour Alue dans la vraie vie." },
    { 0, 0, "C'est gênant. Je pense que je ne\0pourrai plus revenir à ce magasin." },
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
    { 0x100, 0, "Bonjour ! Je suis Alpha Ichigoro !\0\0\0" },
};

ccEvMsgData pcMsg35_10[2] = {
    { 0x1, 0, "Ah... Je ne comprends pas ce que\0tu dis. Je vais étudier." },
    { 0, 0, "Parle-moi plus tard. Maintenant\0je vais étudier. Au revoir." },
};

ccEvMsgData pcMsg35_20[1] = {
    { 0x100, 0, "" },
};

ccEvMsgData pcMsg35_01[1] = {
    { 0, 0, "Comment ça va ? Moi, fabuleux !\0" },
};

ccEvMsgData pcMsg35_11[1] = {
    { 0, 0, "En Italie, on mange des pâtes\0à tous les repas.\0Des pâtes et encore des pâtes." },
};

ccEvMsgData pcMsg35_21[2] = {
    { 0x1, 0, "Je suis né à Rome, mais je vis\0à Tokyo. Tu connais Sushi Co. ?\0\0" },
    { 0, 0, "Je préfère les maki, c'est bon.\0" },
};

ccEvMsgData pcMsg35_02[1] = {
    { 0, 0, "Oh, bravo ! Tu étais avec Orca,\0c'est bien ça ?\0" },
};

ccEvMsgData pcMsg35_12[1] = {
    { 0, 0, "La prochaine fois, Orca et toi,\0vous mangerez mes spaghettis ?\0\0" },
};

ccEvMsgData pcMsg35_22[1] = {
    { 0, 0, "Sushi, mangia mangia." },
};

ccEvMsgData pcMsg35_03[1] = {
    { 0, 0, "L'horreur ! Le serveur a planté.\0Je ne reste pas très longtemps." },
};

ccEvMsgData pcMsg35_13[2] = {
    { 0x1, 0, "J'ai un peu le mal du pays...\0Comment on dit ? Mais ça va.\0\0" },
    { 0, 0, "J'espère que mes parents aussi.\0" },
};

ccEvMsgData pcMsg35_23[1] = {
    { 0, 0, "Moi ça va, mais serveur pas. Je\0mange sushi pour être content.\0sushi gelée et beurre cacahuète.\0" },
};

ccEvMsgData pcMsg35_04[1] = {
    { 0, 0, "Bravo ! Bravissimo ! Serveur \x83\xA9\0ouvert encore ! Ma passion\0renaît toute neuve !\0" },
};

ccEvMsgData pcMsg35_14[2] = {
    { 1, 0, "Oh, tu aimes ma lambada ? Oh.\0C'est un jeu, tu ne la vois pas.\0\0" },
    { 0, 0, "Je bouge les hanches depuis que\0\x83\xA9 est ouvert, amigo. C'est good !" },
};

ccEvMsgData pcMsg35_24[2] = {
    { 1, 0, "J'ai eu une épiphanie ! Il faut\0des sushis doubles ou triples,\0comme les glaces, non ?" },
    { 0, 0, "Avocat et anguille sur thon !\0Délicieux !" },
};

ccEvMsgData pcMsg35_05[1] = {
    { 0, 0, "Je m'inquiète en ce moment,\0je me demande si on pourra\0revenir à l'ancien \"The World\"." },
};

ccEvMsgData pcMsg35_28[2] = {
    { 0x1, 0, "Je dansais la lambada et Chef\0cosaque m'a fait arrêter. Dommage." },
    { 0, 0, "Il m'a aussi demandé si j'avais un\0visa. Comment faire, dans un jeu ?" },
};

ccEvMsgData pcMsg35_29[2] = {
    { 0x1, 0, "Mamma mia ! J'ai mis sushi dans\0pasta. C'était good, amigo." },
    { 0, 0, "Diversité culturelle. Tu devrais\0essayer, mon ami !\0\0" },
};

ccEvMsgData pcMsg35_15[1] = {
    { 0, 0, "Je m'inquiète en ce moment,\0je me demande si on pourra\0revenir à l'ancien \"The World\"." },
};

ccEvMsgData pcMsg35_30[2] = {
    { 0x1, 0, "Moi, je deviens bon en argots.\0Ecoute, écoute !\0" },
    { 0, 0, "C'est à moi que tu parles ? Oui,\0toi. C'est à moi que tu parles ?\0" },
};

ccEvMsgData pcMsg35_31[2] = {
    { 0x1, 0, "Les Japonais aiment le thon ! Ils\0en mangent avec du cœur de koi." },
    { 0, 0, "Tu veux manger du thon ou du koi ?\0Japonais, très poisson !" },
};

ccEvMsgData pcMsg35_07[1] = {
    { 0, 0, "Grazie à vous !\0Grazie à vous TOUS !" },
};

ccEvMsgData pcMsg35_17[2] = {
    { 1, 0, "Personne appelée Alue chantait\0à Carmina Gadelica." },
    { 0, 0, "Il était très, très mauvais." },
};

ccEvMsgData pcMsg35_27[2] = {
    { 1, 0, "L'Italie est un super pays !\0On mange des tomates, on lance\0des tomates, et on danse avec !" },
    { 0, 0, "Oui ! Bon, c'était comment ?\0\0\0" },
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
    { 0x100, 0, "Tu veux échanger ?" },
};

ccEvMsgData* tpcMsg0[1] = { tpcMsg0_01 };

ccEvMsgData tpcMsg1_01[1] = {
    { 0x100, 0, "Tu veux échanger ?" },
};

ccEvMsgData* tpcMsg1[1] = { tpcMsg1_01 };

ccEvMsgData tpcMsg2_01[1] = {
    { 0x100, 0, "Tu veux échanger ?" },
};

ccEvMsgData* tpcMsg2[1] = { tpcMsg2_01 };

ccEvMsgData tpcMsg3_01[1] = {
    { 0x100, 0, "Tu veux échanger ?" },
};

ccEvMsgData* tpcMsg3[1] = { tpcMsg3_01 };

ccEvMsgData tpcMsg4_01[1] = {
    { 0x100, 0, "Tu veux échanger ?" },
};

ccEvMsgData* tpcMsg4[1] = { tpcMsg4_01 };

ccEvMsgData tpcMsg5_01[1] = {
    { 0x100, 0, "Tu veux échanger ?" },
};

ccEvMsgData* tpcMsg5[1] = { tpcMsg5_01 };

ccEvMsgData tpcMsg6_01[1] = {
    { 0x100, 0, "Tu veux échanger ?" },
};

ccEvMsgData* tpcMsg6[1] = { tpcMsg6_01 };

ccEvMsgData tpcMsg7_01[1] = {
    { 0x100, 0, "Tu veux échanger ?" },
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
    { 0x100, 0, "On ne s'ennuie jamais\0avec toi.\0" },
    { 0, 0, "J'ai hâte de voir le pouvoir\0du bracelet aujourdh'ui." },
};

ccEvMsgData spcMsg1_02[2] = {
    { 0x100, 0, "On ne s'ennuie chamais afec toi." },
    { 0, 0, "Ch'ai hâte de foir le pouvoir\0tu pracelet auchourt'hui." },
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
    { 0x100, 0, "Yo. Alors, tu t'es fait au jeu ?\0\0\0" },
    { 0, 0, "N'aie pas peur, je te protège.\0\0\0" },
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
    { 0x100, 0, "Quoi, t'as un blème ?" },
    { 0, 0, "Ne vas pas trop loin. Tu es\0faible, tu sais." },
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
    { 0x100, 0, "Eh, qu'y a-t-il ?" },
    { 0, 0, "Si tu as des épées, tu me les\0donnes, d'accord ?\0\0" },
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
    { 0x100, 0, "Salut. Tu veux mon autographe ?\0" },
    { 0, 0, "Ne me hais pas pour ma beauté.\0\0" },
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
    { 0x100, 0, "Tu t'en tires ?\0" },
    { 0, 0, "Fais attention, même contre\0les ennemis faibles.\0\0" },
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
    { 0, 0, "Je dois devenir... plus fort.\0\0\0" },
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
    { 0x100, 0, "Oh, Œil clair ! Tu veux que je te\0prête mon courage ?" },
    { 0, 0, "Donne-moi tes objets rares, et tu\0recevras ma gratitude !" },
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
    { 0x100, 0, "Alors, que puis-je pour toi ?\0\0\0" },
    { 0, 0, "On pourrait faire un échange...\0" },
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
    { 0x100, 0, "Oui, qu'y a-t-il ?" },
    { 0, 0, "Herbe aromatique... Tu en as\0trouvé ?" },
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
    { 0x100, 0, "Oui ? Que puis-je pour toi ?" },
    { 0, 0, "Pourvu qu'on devienne plus forts." },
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
    { 0x100, 0, "Oui, un problème ?" },
    { 0, 0, "Puisque nous sommes ici,\0j'accepterai un cadeau." },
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
    { 0x100, 0, "Quoi ?\0\0\0" },
    { 0, 0, "Je n'ai rien à dire." },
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
    { 0x100, 0, "Oui, que puis-je pour toi ?" },
    { 0, 0, "A cause de toi, je ne me\0perds plus." },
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
    { 0x100, 0, "Oui ? Qu'y a-t-il ?" },
    { 0, 0, "Quoi, tu veux faire un échange ?\0Ne me refile pas de la tôle !\0\0" },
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
    { 0x100, 0, "Ha ha ha :) C'est super ! ;D" },
    { 0, 0, "Quoi encore ? Echanger ?" },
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
    { 0x100, 0, "Je peux t'aider ?\0" },
    { 0, 0, "Le changement est agréable.\0\0" },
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
    { 0x100, 0, "Que veux-tu ?\0\0\0" },
    { 0, 0, "Il n'y a rien à dire.\0\0\0" },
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
    { 0x100, 0, "Qu'y a-t-il ?\0\0\0" },
    { 0, 0, "Il y a un chemin vers ce que\0tu désires. J'en suis sûr." },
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
    { 0x100, 0, "J3 73 53R4i u7i15." },
    { 0, 0, "4110n5 4u d0nj0n~\0\0\0\0\0\0\0" },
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

ccEvMsgData spcMsgPartyIn10_1 = { 0x100, 0, "Bon, allons-y.\0\0" };

ccEvMsgData spcMsgPartyIn10_2 = { 0x100, 0, "OK !" };

ccEvMsgData spcMsgPartyIn10_3 = { 0x100, 0, "Bon, ne t'énerve pas !" };

ccEvMsgData spcMsgPartyIn10_4 = { 0x100, 0, "Oh, c'est toi. Attends un peu.\0\0" };

ccEvMsgData spcMsgPartyIn10_5 = { 0x100, 0, "Tu veux jouer avec moi, hein ?\0Super, j'arrive tout de suite !\0\0" };

ccEvMsgData spcMsgPartyIn10_6 = { 0x100, 0, "Je m'en charge !\0\0\0\0\0\0\0\0\0" };

ccEvMsgData spcMsgPartyIn10_7 = { 0x100, 0, "...j'arrive.\0\0" };

ccEvMsgData spcMsgPartyIn10_8 = { 0x100, 0, "Eh ! Œil clair ! Laisse-nous\0venir à l'aventure avec toi !" };

ccEvMsgData spcMsgPartyIn10_9 = { 0x100, 0, "Eh, salut... Laisse-moi cinq\0secondes, j'arrive tout de suite.\0\0" };

ccEvMsgData spcMsgPartyIn10_10 = { 0x100, 0, "Euh... D'accord." };

ccEvMsgData spcMsgPartyIn10_11 = { 0x100, 0, "Merci de m'avoir choisi ! Je\0ferai de mon mieux !" };

ccEvMsgData spcMsgPartyIn10_12 = { 0x100, 0, "Merci de m'avoir invité ! Je vais\0gagner une fortune !" };

ccEvMsgData spcMsgPartyIn10_13 = { 0x100, 0, "C'est toi... J'arrive." };

ccEvMsgData spcMsgPartyIn10_14 = { 0x100, 0, "Merci beaucoup de m'avoir invité\0aujourd'hui." };

ccEvMsgData spcMsgPartyIn10_15 = { 0x100, 0, "Bon, j'arrive !\0" };

ccEvMsgData spcMsgPartyIn10_16 = { 0x100, 0, "D'accord, me voilà." };

ccEvMsgData spcMsgPartyIn10_17 = { 0x100, 0, "Allons nous amuser." };

ccEvMsgData spcMsgPartyIn10_18 = { 0x100, 0, "Oui, je peux y aller\0aujourd'hui... je pense...\0" };

ccEvMsgData spcMsgPartyIn10_19 = { 0x100, 0, "Alors... Je peux peut-être\0t'aider pour quelque chose ?\0" };

ccEvMsgData spcMsgPartyIn10_20 = { 0x100, 0, "3h ! J'4RRiv3 70u7 d3 5ui73 !\0" "4110n5 j0u3R !" };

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

ccEvMsgData spcMsgPartyIn11_1 = { 0x100, 0, "Pien, allons-y !" };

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

ccEvMsgData spcMsgPartyIn20_1 = { 0x100, 0, "Oh ?\0Tu as changé d'avis ?" };

ccEvMsgData spcMsgPartyIn20_2 = { 0x100, 0, "Je le savais.\0Tu es perdu, sans moi, hein ?" };

ccEvMsgData spcMsgPartyIn20_3 = { 0x100, 0, "Eh, décide-toi,\0tu veux ?" };

ccEvMsgData spcMsgPartyIn20_4 = { 0x100, 0, "Quoi ?\0Alors, on a besoin de moi ?" };

ccEvMsgData spcMsgPartyIn20_5 = { 0x100, 0, "Oui, oui !\0Je suis toujours prêt à jouer !\0\0" };

ccEvMsgData spcMsgPartyIn20_6 = { 0x100, 0, "Tu as changé d'avis ?\0Eh bien... je suis d'accord.\0\0" };

ccEvMsgData spcMsgPartyIn20_7 = { 0x100, 0, "...Encore ?" };

ccEvMsgData spcMsgPartyIn20_8 = { 0x100, 0, "Alors, tu as besoin de moi ?\0Oui, bien sûr !" };

ccEvMsgData spcMsgPartyIn20_9 = { 0x100, 0, "Changement de plans ?\0Sois un peu plus sûr de toi...\0\0" };

ccEvMsgData spcMsgPartyIn20_10 = { 0x100, 0, "Oh, on repart ?\0Moi, ça me va.\0\0" };

ccEvMsgData spcMsgPartyIn20_11 = { 0x100, 0, "Oui, je comprends !\0Faisons de notre mieux !" };

ccEvMsgData spcMsgPartyIn20_12 = { 0x100, 0, "Hein, on repart ?\0D'acco-d'acc.\0" };

ccEvMsgData spcMsgPartyIn20_13 = { 0x100, 0, "On repart ?\0...Très bien." };

ccEvMsgData spcMsgPartyIn20_14 = { 0x100, 0, "Alors c'est reparti ?\0Avec plaisir." };

ccEvMsgData spcMsgPartyIn20_15 = { 0x100, 0, "Quoi ?\0On a peur de partir sans moi ?" };

ccEvMsgData spcMsgPartyIn20_16 = { 0x100, 0, "Ah, une autre aventure ? Bien...\0Je voulais encore jouer !" };

ccEvMsgData spcMsgPartyIn20_17 = { 0x100, 0, "Oh ?\0Encore besoin de moi ?\0\0" };

ccEvMsgData spcMsgPartyIn20_18 = { 0x100, 0, "Mais quelle plaie !\0\0" };

ccEvMsgData spcMsgPartyIn20_19 = { 0x100, 0, "Alors on repart ? Compris." };

ccEvMsgData spcMsgPartyIn20_20 = { 0x100, 0, "0n n3 vi7 p45 10n973mp5\0qu4nd 0n 357 indéci45..." };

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

ccEvMsgData spcMsgPartyIn21_1 = { 0x100, 0, "Ach...\0Changé d'afis ?" };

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

ccEvMsgData spcMsgPartyOut10_1 = { 0x100, 0, "On s'est bien amusé.\0On se reverra, j'espère." };

ccEvMsgData spcMsgPartyOut10_2 = { 0x100, 0, "A bientôt. Pense à l'école !" };

ccEvMsgData spcMsgPartyOut10_3 = { 0x100, 0, "A bientôt. Je reviendrai sans\0doute jouer avec toi." };

ccEvMsgData spcMsgPartyOut10_4 = { 0x100, 0, "Merci pour tout. A bientôt !" };

ccEvMsgData spcMsgPartyOut10_5 = { 0x100, 0, "A plus ! On rejouera un peu." };

ccEvMsgData spcMsgPartyOut10_6 = { 0x100, 0, "Rappelle-moi si tu veux de l'aide.\0Bonne route !" };

ccEvMsgData spcMsgPartyOut10_7 = { 0x100, 0, "...Bonne route.\0" };

ccEvMsgData spcMsgPartyOut10_8 = { 0x100, 0, "Quelle belle aventure ! Adieu,\0Œil clair !" };

ccEvMsgData spcMsgPartyOut10_9 = { 0x100, 0, "Intéressante aventure. J'aimerais\0beaucoup t'accompagner à nouveau." };

ccEvMsgData spcMsgPartyOut10_10 = { 0x100, 0, "Merci pour cette journée. A plus." };

ccEvMsgData spcMsgPartyOut10_11 = { 0x100, 0, "Merci beaucoup. J'adorerais que tu\0me réinvites." };

ccEvMsgData spcMsgPartyOut10_12 = { 0x100, 0, "On n'a pas gagné beaucoup\0d'argent. Il faudra devenir riche." };

ccEvMsgData spcMsgPartyOut10_13 = { 0x100, 0, "Bon, pff... Ben au revoir." };

ccEvMsgData spcMsgPartyOut10_14 = { 0x100, 0, "Merci pour aujourd'hui. A bientôt.\0" };

ccEvMsgData spcMsgPartyOut10_15 = { 0x100, 0, "A bientôt. Appelle-moi dès que\0tu repars !" };

ccEvMsgData spcMsgPartyOut10_16 = { 0x100, 0, "Au revoir. Je me suis bien amusé." };

ccEvMsgData spcMsgPartyOut10_17 = { 0x100, 0, "Bon, ben à plus.\0\0\0\0\0" };

ccEvMsgData spcMsgPartyOut10_18 = { 0x100, 0, "Je peux y aller ?\0\0\0" };

ccEvMsgData spcMsgPartyOut10_19 = { 0x100, 0, "Journée bien fructueuse...\0J'aimerais qu'on se revoie." };

ccEvMsgData spcMsgPartyOut10_20 = { 0x100, 0, "4773nd5 m0n pRoch4in c0up\0d3 fi1, 0K ? 8y3-8y3 !" };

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

ccEvMsgData spcMsgPartyOut11_1 = { 0x100, 0, "Auchourd'hui, c'était pien.\0A la refoyure, ch'espère !" };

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
    { 0x100, 0, "Hmm. bon, c'est quoi, ça ?\0" },
    { 0x100, 0, "Merci, j'accepte avec joie." },
    { 0x100, 0, "Merci. Tu es gentil." },
    { 0x100, 0, "On dirait que tu sais ce\0dont j'ai besoin." },
    { 0x100, 0, "Merci. Je me sens un peu gêné\0de te remercier comme ça.\0" },
};

ccEvMsgData spcMsgPresent10_2[5] = {
    { 0x100, 0, "Eh bien... Oui, prends-le." },
    { 0x100, 0, "Merci, vieux ! Je le prends." },
    { 0x100, 0, "Sacrément généreux. C'est un\0objet super cool. Merci !" },
    { 0x100, 0, "Quelle chance ! C'est juste ce\0qu'il me fallait !" },
    { 0x100, 0, "Tu es sûr que je peux le prendre ?\0Bon sang, merci vieux !" },
};

ccEvMsgData spcMsgPresent10_3[5] = {
    { 0x100, 0, "Ouais, et je suis censé en\0faire quoi, de ça ?\0\0" },
    { 0x100, 0, "Si tu le donnes, je le prends.\0\0" },
    { 0x100, 0, "Vraiment, t'es sensass." },
    { 0x100, 0, "Pauvre fou ! Je ne pourrais\0jamais te rembourser pour ça !" },
    { 0x100, 0, "Bon sang, il va falloir que je\0le dise... M-merci." },
};

ccEvMsgData spcMsgPresent10_4[5] = {
    { 0x100, 0, "Ben, je vais le prendre. Mais\0c'est de la ferraille.\0\0" },
    { 0x100, 0, "Eh, merci." },
    { 0x100, 0, "Merci. Ce sera utile." },
    { 0x100, 0, "Alors ça, ce sera utile. Merci !" },
    { 0x100, 0, "J'aimerais pouvoir mieux montrer\0ma gratitude... Merci beaucoup...\0\0" },
};

ccEvMsgData spcMsgPresent10_5[5] = {
    { 0x100, 0, "Eh, attends un peu. A quoi ça\0va me servir, ce truc ?\0\0" },
    { 0x100, 0, "OK, je le prends !" },
    { 0x100, 0, "Eh, merci. Ce sera sacrément\0utile." },
    { 0x100, 0, "Génial ! C'est cher, ce truc, tu\0sais. Merci beaucoup." },
    { 0x100, 0, "Ooooh ! Génial ! Je le voulais, ce\0truc... Je... te revaudrai ça !" },
};

ccEvMsgData spcMsgPresent10_6[5] = {
    { 0x100, 0, "... D'accord, je le prends." },
    { 0x100, 0, "Mmh, merci.\0\0" },
    { 0x100, 0, "Merci ! J'accepte.\0\0" },
    { 0x100, 0, "Merci pour cet objet rare. Je\0l'utiliserai avec grand soin.\0\0" },
    { 0x100, 0, "Un objet aussi cher ? Merci, je\0l'accepte comme symbole\0de notre amitié." },
};

ccEvMsgData spcMsgPresent10_7[5] = {
    { 0x100, 0, "Mmm...\0\0" },
    { 0x100, 0, "Merci." },
    { 0x100, 0, "Tous mes remerciements." },
    { 0x100, 0, "Merci. Je suis reconnaissant.\0\0\0" },
    { 0x100, 0, "Merci. Je n'oublierai jamais\0cette journée." },
};

ccEvMsgData spcMsgPresent10_8[5] = {
    { 0x100, 0, "Je trouverai bien une utilité\0à cet objet, un jour." },
    { 0x100, 0, "Oh, merci, Œil clair !\0" },
    { 0x100, 0, "Ma gratitude, Œil clair ! Ta\0générosité me touche !" },
    { 0x100, 0, "Quelle beauté ! Merci. Tu es\0le meilleur des amis !" },
    { 0x100, 0, "Oh, quel objet délicieux ! Tu\0es vraiment le meilleur des amis !" },
};

ccEvMsgData spcMsgPresent10_9[5] = {
    { 0x100, 0, "Compris. Je le prends, alors.\0\0\0" },
    { 0x100, 0, "Merci. Je suis sûr que ce\0sera utile." },
    { 0x100, 0, "Bon objet, ça. Je m'en\0servirai efficacement.\0\0" },
    { 0x100, 0, "Sacré objet ! Ta générosité me\0laisse pantois d'admiration !" },
    { 0x100, 0, "C'est... un objet incroyable !\0Merci ! Je te revaudrai ça,\0tu as ma promesse." },
};

ccEvMsgData spcMsgPresent10_10[5] = {
    { 0x100, 0, "Je... euh... merci." },
    { 0x100, 0, "Euh... alors c'est pour moi ?\0Merci." },
    { 0x100, 0, "Tu me le donnes, gratuit ?\0Merci beaucoup." },
    { 0x100, 0, "Oh, quel bel objet... Merci\0beaucoup, vraiment.\0" },
    { 0x100, 0, "Merci... Je suis si heureux.\0Les gens ne me font jamais\0de cadeaux." },
};

ccEvMsgData spcMsgPresent10_11[5] = {
    { 0x100, 0, "Oh, merci beaucoup." },
    { 0x100, 0, "Merci beaucoup ! Je ferai\0de mon mieux !" },
    { 0x100, 0, "Comme c'est gentil !\0Merci beaucoup !" },
    { 0x100, 0, "Quel objet précieux... c'est\0vraiment pour moi ? Merci\0du fond du cœur." },
    { 0x100, 0, "Quel objet merveilleux ! Merci !\0Je l'aimerai toujours !" },
};

ccEvMsgData spcMsgPresent10_12[5] = {
    { 0x100, 0, "Bah... Si vous le donnez, je\0le prends." },
    { 0x100, 0, "Oh, merci. Je le prends." },
    { 0x100, 0, "Au bon moment ! Justement je\0cherchais un truc comme ça." },
    { 0x100, 0, "Oh, merci. Tu es sûr que je\0peux prendre un si bel objet ?" },
    { 0x100, 0, "Oh, c'est vraiment très beau !\0Merci énormément !" },
};

ccEvMsgData spcMsgPresent10_13[5] = {
    { 0x100, 0, "Pfff... bon, je le prends." },
    { 0x100, 0, "Compris ! Je m'en servirai !" },
    { 0x100, 0, "Bon objet, ça. Ce sera\0sacrément utile." },
    { 0x100, 0, "Un objet très cher. Merci.\0\0\0" },
    { 0x100, 0, "Oh, merveilleux objet. J'accepte\0ta sincérité avec ce présent.\0\0" },
};

ccEvMsgData spcMsgPresent10_14[5] = {
    { 0x100, 0, "Merci beaucoup.\0" },
    { 0x100, 0, "Merci beaucoup ! Ce sera\0toujours un trésor pour moi.\0" },
    { 0x100, 0, "Merci beaucoup. Je suis heureux." },
    { 0x100, 0, "Cadeau merveilleux ! Merci\0beaucoup, j'y tiens déjà !" },
    { 0x100, 0, "C'est un cadeau fabuleux ! Merci\0beaucoup, je suis content !" },
};

ccEvMsgData spcMsgPresent10_15[5] = {
    { 0x100, 0, "Hein ? C'est quel objet ?" },
    { 0x100, 0, "Oui, je le prends. Merci." },
    { 0x100, 0, "Eh, tu lis mes pensées. C'est\0exactement ce que je voulais." },
    { 0x100, 0, "Oh, quelle gentillesse. Celui-là,\0je vais le garder." },
    { 0x100, 0, "Tu es sûr, je peux le garder ?\0Je... euh... euh... merci." },
};

ccEvMsgData spcMsgPresent10_16[5] = {
    { 0x100, 0, "Hmmm. Je ne suis pas sûr de\0ce que c'est, mais je garde." },
    { 0x100, 0, "Merci ! Je le prends !" },
    { 0x100, 0, "Oh, merci ! Ouaouh !\0Quelle chance j'ai !" },
    { 0x100, 0, "Oh, je mourais d'envie d'avoir\0ça ! Merci beaucoup !" },
    { 0x100, 0, "Non ! Tu me le donnes ?\0Ouais ! :* Un de plus pour\0ma collection !" },
};

ccEvMsgData spcMsgPresent10_17[5] = {
    { 0x100, 0, "Tu pourrais faire un peu plus\0attention en faisant un cadeau.\0\0" },
    { 0x100, 0, "C'est un cadeau adorable." },
    { 0x100, 0, "Merci. J'accepte." },
    { 0x100, 0, "Oh ! Quel objet cher.\0Merci." },
    { 0x100, 0, "Tu attends quelque chose en\0échange de cet objet\0précieux ? Je me demande..." },
};

ccEvMsgData spcMsgPresent10_18[5] = {
    { 0x100, 0, "Je n'en veux pas." },
    { 0x100, 0, "Peu importe...\0\0\0\0" },
    { 0x100, 0, "Euh... merci.\0\0\0" },
    { 0x100, 0, "Je peux vraiment l'utiliser ?\0\0\0" },
    { 0x100, 0, "Je suis reconnaissant." },
};

ccEvMsgData spcMsgPresent10_19[5] = {
    { 0x100, 0, "Ne t'inquiète pas pour moi." },
    { 0x100, 0, "Je comprends, je l'utiliserai.\0\0" },
    { 0x100, 0, "Merci beaucoup. J'y tiens\0déjà.\0" },
    { 0x100, 0, "Un objet aussi beau...\0Je n'oublierai jamais ce jour." },
    { 0x100, 0, "Désolé... J'ignore comment\0exprimer ma gratitude." },
};

ccEvMsgData spcMsgPresent10_20[5] = {
    { 0x100, 0, "P45 7Rè5 ch3R, c0mm3 c4d34u.\0\0" },
    { 0x100, 0, "80n, j3 13 pR3nd5." },
    { 0x100, 0, "C'357 du 80n, ç4 !" },
    { 0x100, 0, "83n, ç4, ç4 m3 p14î7 8i3n." },
    { 0x100, 0, "0h ! 7u 35 vR4im3n7 9énéR3ux.\0\0\0" },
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
    { 0x100, 0, "Ohhh. Qu'est-ce gue c'est ?" },
    { 0x100, 0, "Merci ! Ch'accepte ce kadeau !\0\0" },
    { 0x100, 0, "Merci ! Tu es quelqu'un de pien." },
    { 0x100, 0, "Tu sais ce qu'il me faut ou quoi ?" },
    { 0x100, 0, "Merci. Z'est un peu chénant de\0te remerzier comme za." },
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
    { 0x100, 0, "Je suis Johnny, le Grunty errant." },
    { 0x1, 0, "Si je m'arrête, je meurs." },
    { 0, 0, "Arrête de me parler !" },
    { 0x1, 0, "Je ne t'ai jamais vu par ici\0auparavant." },
    { 0, 0, "Qui... es-tu ?\0\0" },
    { 0x1, 0, "Tu as entendu parler de Grunty\0rocher ?" },
    { 0x1, 0, "C'était le plus vif de la tribu." },
    { 0, 0, "Si tu le croises, dis-lui\0\"salut\" de ma part." },
};

ccEvMsgData inuMsg1[7] = {
    { 0x100, 0, "J'mappelle Sal, le Grunty errant,\0tu vois." },
    { 0x1, 0, "Tu élèves des petits\0dans c't'étable que v'là ?\0" },
    { 0, 0, "C'sont les miens, tu sais.\0Alors élève les bien !" },
    { 0x1, 0, "L'air de c'te ville est clair\0et pur.\0\0\0" },
    { 0, 0, "Tu crois pas ?\0\0" },
    { 0x1, 0, "Tu connais Grunty fer, hein ?\0\0\0" },
    { 0, 0, "Sinon c'pas grave, hein.\0Bah, laisse tomber.\0" },
};

ccEvMsgData inuMsg2[7] = {
    { 0x100, 0, "Et pis, j'mappelle Lottel, le\0Grunty errant." },
    { 0x1, 0, "Je m'amuse, je me promène..." },
    { 0, 0, "Alors laisse-moi tranquille.\0\0\0" },
    { 0x1, 0, "Les gens, ici, ils sont jamais\0calmes !!" },
    { 0, 0, "Ils devraient marcher moins\0vite, tu crois pas ?\0" },
    { 0x1, 0, "Tu as déjà entendu parler du\0Grunty maigre ?" },
    { 0, 0, "Vraiment ? Bon, ben, pas grave.\0" },
};

ccEvMsgData inuMsg3[7] = {
    { 0x100, 0, "Je suis Suzie, Grunty errante.\0\0" },
    { 0x1, 0, "J'adore cette ville. Pourquoi ?\0" },
    { 0, 0, "Hé hé hé. Mais ça ne vous\0regarde pas." },
    { 0x1, 0, "Eh, oh ! Qu'est-ce que vous\0regardez comme ça ?\0" },
    { 0, 0, "Regardez autant que vous voulez,\0pas d'échange entre nous." },
    { 0x1, 0, "Vous connaissez Grunty eau ?" },
    { 0, 0, "Non ? Bon, eh bien tant pis." },
};

ccEvMsgData chibiMsg[35] = {
    { 0x100, 0, "Papa ! J'ai faim, grouik !" },
    { 0, 0, "J'ai faim de n'importe quoi !\0\0\0" },
    { 0, 0, "J'ai faim, grouik ! Donnez-moi\0quelque chose à manger !\0" },
    { 0x1, 0, "Je veux de la menthe, grouik !\0\0" },
    { 0, 0, "Ils poussent près d'un grand\0visage chaud et carré, grouik !" },
    { 0x1, 0, "Je veux manger cru et\0épicé, grouik !" },
    { 0, 0, "Ils poussent près d'une\0drôle d'arme ancienne.\0\0" },
    { 0x1, 0, "Je veux manger juteux, grouik.\0\0" },
    { 0, 0, "Ils poussent près de côtes\0qui étaient un océan, grouik !" },
    { 0x1, 0, "Je veux manger rond et\0sucré, grouik !" },
    { 0, 0, "Ils poussent près d'un mollusque.\0\0" },
    { 0x1, 0, "Je veux manger froid et\0épicé, grouik !" },
    { 0, 0, "Ils poussent près d'une grande\0statue de Bouddha, grouik !" },
    { 0x1, 0, "Je veux manger froid et\0très sucré, grouik !" },
    { 0, 0, "Elles poussent près d'un pillier\0très froid, grouik !" },
    { 0x1, 0, "Je veux manger blanc et\0épicé, grouik !" },
    { 0, 0, "Ils poussent près d'un mur au\0bout d'un labyrinthe, grouik !\0" },
    { 0x1, 0, "Je veux manger très sucré,\0grouik !" },
    { 0, 0, "Elles poussent près d'un cocon !" },
    { 0x1, 0, "Je veux manger quelque chose\0qui me rendra très gros, grouik !\0\0" },
    { 0, 0, "Ils poussent dans l'ombre d'un\0rocher champignon, grouik !\0" },
    { 0x1, 0, "Je veux manger bruyant, grouik !" },
    { 0, 0, "Ca pousse près d'une tour pointue." },
    { 0x1, 0, "Je veux manger croustillant et\0sucré, grouik !\0\0" },
    { 0, 0, "Elles poussent loin dans la\0forêt verte, grouik !" },
    { 0x1, 0, "Je veux manger très\0amer, grouik." },
    { 0, 0, "Ils poussent dans un\0labyrinthe très sombre, grouik !" },
    { 0x1, 0, "Je veux manger très\0acide, grouik !" },
    { 0, 0, "Ils poussent loin dans une\0galerie très chic, grouik !\0" },
    { 0x1, 0, "Je veux manger quelque chose\0de très salé, grouik !" },
    { 0, 0, "Ils poussent dans une caverne\0très profonde, grouik !" },
    { 0x1, 0, "Je veux manger quelque chose\0au goût de sang, grouik !" },
    { 0, 0, "Ils poussent dans l'estomac\0d'un monstre très effrayant." },
    { 0x1, 0, "Je veux manger quelque chose\0de très cher, grouik !" },
    { 0, 0, "Il y en a qui poussent dans une\0histoire très importante, grouik !" },
};

ccEvMsgData chibiMsgB[35] = {
    { 0x100, 0, "Père, j'ai faim, grouik !" },
    { 0, 0, "J'ai faim, je mangerais tout.\0\0\0" },
    { 0, 0, "J'ai faim, grouik ! Donnez-moi\0quelque chose à manger !\0" },
    { 0x1, 0, "Je veux manger des Dragées grunt." },
    { 0, 0, "Elles poussent près d'un\0visage chaud et carré, grouik !" },
    { 0x1, 0, "Je veux manger des Oignons déclin." },
    { 0, 0, "Ils poussent près d'une\0drôle d'arme ancienne.\0\0" },
    { 0x1, 0, "J'veux du cactus perfide, grouik !" },
    { 0, 0, "Ils poussent près de côtes\0qui étaient un océan, grouik !" },
    { 0x1, 0, "Je veux du melon oh non.\0\0" },
    { 0, 0, "Ils poussent près d'un mollusque.\0\0" },
    { 0x1, 0, "Je veux des Cordyceps." },
    { 0, 0, "Ils poussent près d'une grande\0statue de Bouddha, grouik !" },
    { 0x1, 0, "Je veux des Cerises blanches !\0\0" },
    { 0, 0, "Elles poussent près d'un pillier\0très froid, grouik !" },
    { 0x1, 0, "Je veux des Légumineuses." },
    { 0, 0, "Ils poussent près d'un mur au\0bout d'un labyrinthe, grouik !\0" },
    { 0x1, 0, "Je veux de La Citrouille.\0\0" },
    { 0, 0, "Ca pousse près de gros cocons.\0\0" },
    { 0x1, 0, "Je veux des Champignons, grouik !" },
    { 0, 0, "Ils poussent dans l'ombre d'un\0rocher champignon, grouik !\0" },
    { 0x1, 0, "Je veux de la Mandragore !\0\0" },
    { 0, 0, "Ca pousse près de tours pointues." },
    { 0x1, 0, "Je veux des Pommes de Pin !\0" },
    { 0, 0, "Elles poussent loin dans la\0forêt verte, grouik !" },
    { 0x1, 0, "Je veux des œufs verts." },
    { 0, 0, "Ils poussent dans un\0labyrinthe très sombre, grouik !" },
    { 0x1, 0, "Je veux des œufs ours-chat." },
    { 0, 0, "Ils poussent loin dans une\0galerie très chic, grouik !\0" },
    { 0x1, 0, "Je veux des œufs invisibles." },
    { 0, 0, "Ils poussent dans une caverne\0très profonde, grouik !" },
    { 0x1, 0, "Je veux des œufs sang, grouik !\0\0" },
    { 0, 0, "Ils poussent dans l'estomac\0d'un monstre très effrayant." },
    { 0x1, 0, "Je veux des œufs or, grouik !\0\0\0" },
    { 0, 0, "Il y en a qui poussent dans une\0histoire très importante, grouik !" },
};

ccEvMsgData pgEvoMsg[2] = {
    { 0x100, 0, "Eh, il se passe quelque chose !\0" },
    { 0x100, 0, "Quelque chose change dans son\0corps. Il se transforme en\0adulte." },
};

ccEvMsgData kusoKizokuMsg[16] = {
    { 0x100, 0, "Oh mon ami, vous voulez mon aide ?" },
    { 0x1, 0, "Oh mon ami, merci ! Je suis\0devenu gentilhomme grâce à vous." },
    { 0x1, 0, "Pour vous remercier de vos soins,\0je veux vous donner ceci,\0mon ami." },
    { 0x1, 0, "Utilisez cela dans le champ pour\0m'appeler, mon ami." },
    { 0, 0, "Je vous réglerai ma dette,\0mon ami !" },
    { 0x1, 0, "Bien que je sois à présent un\0gentilhomme... Nul besoin de\0deux Grunties nobles en ville." },
    { 0, 0, "Adieu ! merci, mon ami !" },
    { 0x1, 0, "Oh, mon ami, vous voulez\0m'échanger mon trésor ?" },
    { 0, 0, "Si vous m'adorez, bien sûr,\0vous me donnerez un bel objet.\0" },
    { 0, 0, "Mon ami ! Mon ami ! Hahaha !" },
    { 0x1, 0, "Oh, désolé...\0\0\0" },
    { 0, 0, "...Je pensais à Felzen...\0Enfin, qui êtes-vous ?" },
    { 0x1, 0, "Vous n'êtes rien par rapport\0à Marie-Antoinette. Vous la\0servirez pour l'éternité." },
    { 0, 0, "Et moi aussi ! Ahahahahaha !" },
    { 0x1, 0, "Oh mon ami, merci ! Je suis\0devenu gentilhomme grâce à vous." },
    { 0, 0, "Je vous réglerai ma dette,\0mon ami !" },
};

ccEvMsgData kusoIronMsg[13] = {
    { 0x100, 0, "A votre service, Maître, clang.\0" },
    { 0x1, 0, "Maître ! Merci beaucoup ! Je\0suis à présent adulte,\0clang !" },
    { 0x1, 0, "Pour vous remercier de vos soins,\0veuillez accepter ceci, clang !" },
    { 0x1, 0, "Avec ceci, vous pourrez m'appeler,\0clang !" },
    { 0, 0, "Je dois rembourser ma dette." },
    { 0x1, 0, "Bien que je sois à présent un\0gentilhomme... Nul besoin de\0deux Grunties nobles en ville." },
    { 0, 0, "Merci clang ! Adieu, clang !" },
    { 0, 0, "Maître, vous m'avez manqué !\0Quelques échanges, clang ?" },
    { 0, 0, "Un jour, je veux repartir dans le\0champ avec vous, clang !\0" },
    { 0, 0, "Mon maître... Mon dos n'est pas\0un scarabée, clang !" },
    { 0, 0, "Oh maître... Mon armure me vient\0de mon ancien maître, clang !\0\0" },
    { 0x1, 0, "Maître ! Merci beaucoup ! Je\0suis à présent adulte,\0clang !" },
    { 0, 0, "Je dois rembourser ma dette." },
};

ccEvMsgData poisonGusoMsg[15] = {
    { 0x100, 0, "Maître ? Qu'y a-t-il, bibip ?\0\0\0" },
    { 0x1, 0, "Oh maître, merci, bibip !\0Grâce à vous, je suis\0adulte, bibip !\0" },
    { 0x1, 0, "Merci de m'avoir élevé, veuillez\0accepter ceci, bibip !" },
    { 0x1, 0, "Utilisez-le dans le champ pour\0m'appeler, bibip." },
    { 0, 0, "Je dois vous remercier, bibip !\0" },
    { 0, 0, "Bien que je sois à présent un\0adulte, nul besoin de deux\0Grunties poison en ville, bibip !" },
    { 0, 0, "Au revoir, bibip ! Merci, bibip !" },
    { 0, 0, "Maître ? Vous êtes super rouge\0aujourd'hui, bibip. Echange ?\0" },
    { 0x1, 0, "Je suis seul, bibip. Personne\0ne veut être mon ami, bibip !" },
    { 0, 0, "En quoi suis-je différent des\0autres, bibip ?\0\0" },
    { 0x1, 0, "Malgré moi, je vois beaucoup,\0beaucoup de choses, bibip." },
    { 0, 0, "Je vous regarde toujours,\0maître, bibip !" },
    { 0, 0, "Je veux vous parler encore,\0bibip. Maître, me haïssez-vous,\0bibip ?" },
    { 0x1, 0, "Oh, maître, merci, bibip !\0Grâce à vous, je suis\0adulte, bibip !" },
    { 0, 0, "Je dois vous remercier, bibip !\0" },
};

ccEvMsgData kusoBoneMsg[17] = {
    { 0x100, 0, "Maître, qu'y a-t-il, rrrr !?" },
    { 0x1, 0, "Maître ! merci, rrrr ! Grâce à\0vous, je suis adulte, rrrr." },
    { 0x1, 0, "Merci de m'avoir élevé, veuillez\0accepter ceci, rrrr." },
    { 0x1, 0, "Avec ceci, vous pourrez m'appeler,\0rrrr." },
    { 0, 0, "Je dois vous dédommager, rrrr.\0\0" },
    { 0x1, 0, "Bien que je sois à présent un\0adulte, rrrr, nul besoin de deux\0Grunties maigres en ville, rrrr.\0" },
    { 0, 0, "Merci, rrrr. Au revoir, rrrr.\0\0\0" },
    { 0, 0, "Je vous échange un bel objet\0contre ce miam-miam, rrrr !" },
    { 0, 0, "Mon corps d'os est plein de rêves,\0rrrr." },
    { 0, 0, "Même s'il ne reste que mes os,\0ils s'accompliront, rrrr ! rrrr ?" },
    { 0, 0, "Quoi qu'il arrive, il me restera\0mes os, rrrr.\0\0" },
    { 0, 0, "Maître ! merci, rrrr ! Grâce à\0vous, je suis adulte, rrrr." },
    { 0, 0, "Je dois vous dédommager, rrrr.\0\0" },
    { 0, 0, "Quelques échanges, rrrr ?" },
    { 0, 0, "Est-ce correct, rrrr ? OK,\0rrrr." },
    { 0, 0, "Encore des échanges, rrrr ?" },
    { 0, 0, "Faisons des échanges, rrrr." },
};

ccEvMsgData suneGusoMsg[18] = {
    { 0x100, 0, "Chef ? Qu'y a-t-il, ssss ?" },
    { 0x1, 0, "Chef ! Merci, ssss ! Grâce à\0vous, je suis adulte, ssss.\0\0" },
    { 1, 0, "Pour vous remercier de vos soins,\0je vous donne ceci, ssss." },
    { 0, 0, "Utilisez-le dans le champ pour\0m'appeler, ssss.\0" },
    { 0, 0, "Je travaille bien pour vous, ssss." },
    { 0x1, 0, "Bien que je sois à présent un\0adulte, nul besoin de deux\0Grunties perfides en ville, ssss." },
    { 0, 0, "Au revoir, ssss. Merci, ssss !\0\0" },
    { 0, 0, "Echangeons mes objets contre\0objets du Chef, ssss !" },
    { 0, 0, "Je suis... un petit diable, ssss !\0\0" },
    { 0, 0, "Par où ? Nous devrions y\0aller ensemble, ssss !\0" },
    { 0x1, 0, "Ssss...\0" },
    { 0, 0, "Trop de bruit, ssss ? C'est ma\0façon de parler, ssss." },
    { 0x1, 0, "Chef ! Merci, ssss ! Grâce à\0vous, je suis adulte, ssss.\0\0" },
    { 0, 0, "Je travaille bien pour vous, ssss." },
    { 0, 0, "Quelques échanges, ssss ?\0" },
    { 0, 0, "Tout va bien, ssss ? OK, ssss.\0\0" },
    { 0, 0, "Encore des échanges, ssss ?" },
    { 0, 0, "A bientôt, ssss." },
};

ccEvMsgData kusoAquaMsg[19] = {
    { 0, 0, "Roi Rouge ? Que voulez-vous,\0glouglou ?" },
    { 0x1, 0, "Roi rouge, merci, glouglou !\0Grâce à vous, j'ai mûri,\0glouglou !" },
    { 0x1, 0, "Pour vous remercier de vos soins,\0je veux vous donner ça, glouglou !\0" },
    { 0x1, 0, "Avec ceci, vous pourrez m'appeler,\0glouglou !" },
    { 0, 0, "Je dois vous payer ma dette.\0glouglou !" },
    { 0x1, 0, "Bien que je sois à présent mûr,\0nul besoin de deux Grunties\0Eau dans cette ville, glouglou !" },
    { 0, 0, "Au revoir, glouglou ! Merci,\0glouglou !" },
    { 0, 0, "Echangeons les objets du Roi\0rouge contre ceux de la mer,\0glouglou !" },
    { 0, 0, "Mon cœur est pur comme mon corps,\0glouglou !\0\0" },
    { 0, 0, "Ma vie ne sera pas une écume à la\0dérive, je vivrai dans la force,\0glouglou !" },
    { 0x1, 0, "Les vagues, je pousse, je tire,\0je pousse puis je tire, glouglou !" },
    { 0x1, 0, "...ce n'est pas ce que je fais.\0" },
    { 0, 0, "J'irai quand j'irai, glouglou !\0\0" },
    { 0x1, 0, "Roi rouge, merci, glouglou !\0Grâce à vous, j'ai mûri,\0glouglou !" },
    { 0, 0, "Je dois vous payer ma dette.\0glouglou !" },
    { 0, 0, "Que voulez-vous échanger ?" },
    { 0, 0, "C'est OK, glouglou ? Bien, glou." },
    { 0, 0, "Encore échanges, glouglou ?\0\0\0" },
    { 0, 0, "A très bientôt, glouglou !\0\0" },
};

ccEvMsgData kusoMilkMsg[17] = {
    { 0x100, 0, "Oh, qu'y a-t-il, %9%A chéri ?\0\0\0" },
    { 0x1, 0, "Oh amour ! Merci %9%A ! Grâce\0à vous je suis adulte %9%A !" },
    { 0x1, 0, "Je peux enfin répondre à l'amour\0de mon chéri %9%A. Tenez %9%A !" },
    { 0x1, 0, "Oh, utilisez ça dans le champ\0pour m'appeler %9%A !" },
    { 0, 0, "Oh, je paierai ma dette au\0centuple, %9%A !" },
    { 0x1, 0, "Bien que je sois adulte...\0nul besoin de deux Grunties\0lait ! Merci %9%A." },
    { 0, 0, "Nous nous reverrons %9%A" },
    { 0, 0, "Oh, vous voulez faire des\0échanges, %9%A chéri ?" },
    { 0, 0, "Chéri, je vous aime ! Hé hé hé\0hé... %9%A" },
    { 0, 0, "Chéri, si vous me trompez, je vous\0colle un smash super-ultra\0méga-atomique. Compris %9%A ?" },
    { 0, 0, "Chéri, sortons, voulez-vous ?\0Oh, j'irais n'importe où avec\0vous, %9%A mon amour !" },
    { 0x1, 0, "Oh amour ! Merci %9%A ! Grâce\0à vous je suis adulte %9%A !" },
    { 0, 0, "Oh, je paierai ma dette au\0centuple, %9%A !" },
    { 0, 0, "Alors, qu'échanger ?\0" },
    { 0, 0, "Si ça te va, %%A..." },
    { 0, 0, "Oh, encore des échanges, %9%A ?\0" },
    { 0, 0, "Eh bien, la prochaine fois, %9%A !" },
};

ccEvMsgData kusoRockerMsg[17] = {
    { 0, 0, "Eh mec, qu'est-ce qu'il te faut ?" },
    { 0x1, 0, "Merci, mec ! Grâce à toi,\0je suis grand, maintenant, mec !" },
    { 0x1, 0, "Je ne suis qu'un gosse de la rue,\0mais t'as été sympa, mec !\0Prends ça, mec !" },
    { 0x1, 0, "Dans le champ, ça te\0permettra de m'appeler, mec !" },
    { 0, 0, "Le samedi soir, quand je suis\0parti, je ne m'arrête plus, mec !\0" },
    { 0x1, 0, "Je suis devenu grand... mais mec,\0pas la place pour deux Grunties\0rocher, mec !\0" },
    { 0, 0, "Salut mec ! Mon p'tit mec !\0\0" },
    { 0, 0, "J'échange mon âme de rocker contre\0tout ce que tu swingues, mec !\0\0\0\0\0\0\0" },
    { 0, 0, "Chanmé, mec !\0\0\0" },
    { 0, 0, "J'ai le feu, mec..." },
    { 0, 0, "Je chauffe du feu de Dieu, mec.\0" },
    { 0x1, 0, "Merci, mec ! Grâce à toi,\0je suis grand, maintenant, mec !" },
    { 0, 0, "Le samedi soir, quand je suis\0parti, je ne m'arrête plus, mec !\0" },
    { 0, 0, "T'échanges quoi, mec ?" },
    { 0, 0, "Alors, ça te va, mec ? Cool !\0\0\0" },
    { 0, 0, "Encore des échanges, mec ?" },
    { 0, 0, "A la revoyure, mec !" },
};

ccEvMsgData kusoWoodMsg[22] = {
    { 0x100, 0, "Hé hé. J'peux t'aider ?" },
    { 0x1, 0, "Hé hé ! Merci ! Je me sens\0comme neuf !\0\0" },
    { 0x1, 0, "En échange de tes soins,\0accepteras-tu ceci ?" },
    { 0x1, 0, "Utilise ça dans le champ\0pour me contacter." },
    { 0, 0, "Ne t'inquiète pas. Mais à mon,\0âge, on paie ses dettes.\0" },
    { 0x1, 0, "C'est dommage, mais la ville aura\0assez d'un Grunty bois. Compris ?" },
    { 0, 0, "Salut ! Tu as ma gratitude !" },
    { 0, 0, "Même un tocard comme moi a\0un ou deux \"objets rares\". Tu\0veux en voir un ?" },
    { 0x1, 0, "Je sais..." },
    { 0, 0, "Je sais très bien toutes les\0aventures que tu as pu vivre." },
    { 0x1, 0, "Tu..." },
    { 0x1, 0, "Tu es le portrait craché\0de mon fils !\0\0\0" },
    { 0x1, 0, "Hé hé hé..." },
    { 0, 0, "J'ai menti. Pardon." },
    { 0x1, 0, "On aurait dit... que tu avais\0créé ce vieil homme." },
    { 0, 0, "Alors comment puis-je refuser\0ta demande ?" },
    { 0x1, 0, "Hé hé ! Merci ! Je me sens\0comme neuf !\0\0" },
    { 0, 0, "Ne t'inquiète pas. Mais à mon,\0âge, on paie ses dettes.\0" },
    { 0, 0, "Alors, que veux-tu échanger ?\0\0\0" },
    { 0, 0, "Celui-là ? D'accord !\0" },
    { 0, 0, "Tu veux encore échanger ?" },
    { 0, 0, "A la prochaine, alors !\0" },
};

ccEvMsgData kiteSelfTalk[2] = {
    { 0x100, "#0", "(Aucune raison d'être ici...)\0\0\0" },
    { 0x100, "#0", "(J'ai un mauvais pressentiment.\0Oublions, pour l'instant.)" },
};

ccEvMsgData bearMsg_00[1] = {
    { 0x100, 0, "Hmm ? Le vieil homme que je suis\0peut quelque chose pour toi ?\0\0" },
};

ccEvMsgData bearMsg_01[1] = {
    { 0, 0, "Désolé. Je suis vieux, je radote.\0Ne fais pas attention. Allez, à\0plus tard." },
};

ccEvMsgData bearMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData bearMsg_03[2] = {
    { 0x1, 0, "Depuis qu'on ne peut plus tuer\0les joueurs,ce monde est devenu\0 beaucoup plus paisible." },
    { 0, 0, "Avant, on pouvait... Le pire,\0ça a été quand les Chevaliers\0rouges se sont dispersés." },
};

ccEvMsgData bearMsg_04[2] = {
    { 0x1, 0, "Si tu es coincé, je t'aiderai.\0Non, ça doit être le vieux, là,\0qui est coincé..." },
    { 0, 0, "Désolé, c'est au sujet du monde\0réel. Mon bouclage approche." },
};

ccEvMsgData bearMsg_05[2] = {
    { 0x1, 0, "Je me demande ce que fait Tsukasa." },
    { 0, 0, "Oh, je connais ce joueur.\0Il s'est passé beaucoup\0de choses." },
};

ccEvMsgData bearMsg_06[2] = {
    { 0x1, 0, "Puisque tu es ici, pourquoi ne\0pas échanger des trucs avec moi.\0" },
    { 0, 0, "Je suis ici depuis un bout de\0temps, alors j'ai de bons trucs.\0\0" },
};

ccEvMsgData bearMsg_07[2] = {
    { 0x1, 0, "Dans ce monde, je suis escrimeur,\0et pas homme d'affaire coincé.\0" },
    { 0, 0, "C'est peut-être une évasion de la\0réalité, mais c'est pour ça\0que j'aime ce monde." },
};

ccEvMsgData bearMsg_08[2] = {
    { 0x1, 0, "Je repense à ce qui est\0arrivé. On aurait pu être avalés\0par une vague énorme..." },
    { 0, 0, "Oh, c'est le vieux qui parle tout\0seul. Ne faites pas attention." },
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
    { 0x100, 0, "Salut ! C'est Mimiru !" },
};

ccEvMsgData mimiruMsg_01[2] = {
    { 0x1, 0, "Oh, désolé, j'ai un mail,\0je te parlerai plus tard !" },
    { 0, 0, "Quoi ? On change encore de\0lieu de réunion ?\0\0" },
};

ccEvMsgData mimiruMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData mimiruMsg_03[1] = {
    { 0, 0, "Ton ami me ressemble. J'aurais\0peut-être dû choisir des couleurs\0vives en créant mon perso..." },
};

ccEvMsgData mimiruMsg_04[2] = {
    { 0x1, 0, "Oui. A-20 continue avec son plan\0de fou. Pourquoi ne pense-t-elle\0pas un peu à moi ?" },
    { 0, 0, "Tu ne crois pas ?" },
};

ccEvMsgData mimiruMsg_05[2] = {
    { 0x1, 0, "Rien ne va plus, depuis que la\0ville est sens dessus dessous.\0Oh, mais ça..." },
    { 0, 0, "...ça vient d'où ? Oh, désolé,\0ne fais pas attention." },
};

ccEvMsgData mimiruMsg_06[1] = {
    { 0, 0, "Il paraît qu'il y a un monstre en\0forme de cloche de bar.\0Ce n'est pas vrai, hein ?" },
};

ccEvMsgData mimiruMsg_07[1] = {
    { 0, 0, "Je joue depuis longtemps. Je\0sais que ça ne se voit pas.\0J'ai beaucoup attendu..." },
};

ccEvMsgData mimiruMsg_08[1] = {
    { 0, 0, "Si tu continues de jouer, tu ne\0pourras plus te déconnecter !" },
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
    { 0x100, 0, "Salut, je suis Crim, le Tonnerre\0rouge. Tu veux quelque chose ?\0" },
};

ccEvMsgData crimMsg_01[1] = {
    { 0, 0, "OK, on a fini ? Je suis un peu\0occupé en ce moment." },
};

ccEvMsgData crimMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData crimMsg_03[1] = {
    { 0, 0, "Je déteste ce que vous appelez\0des modes. Ton âme est chaude ?\0\0" },
};

ccEvMsgData crimMsg_04[2] = {
    { 0x1, 0, "Les gens ont beaucoup de problèmes\0d'angoisse... mais les réponses\0sont dans le cœur, tu sais." },
    { 0, 0, "Ecoute-toi, écoute ton cœur\0et ton âme et tu y trouveras\0les réponses !" },
};

ccEvMsgData crimMsg_05[2] = {
    { 0x1, 0, "\"Nashan. Si tu désires savoir la\0vérité, sache qu'il te faudra du\0courage pour l'accepter.\"" },
    { 0, 0, "...C'est mon sort personnel.\0Je vois de grandes choses\0dans tes yeux." },
};

ccEvMsgData crimMsg_06[1] = {
    { 0, 0, "Tu connais Grunty rocher ? Il a\0une âme comme la mienne !" },
};

ccEvMsgData crimMsg_07[2] = {
    { 0x1, 0, "J'imagine que vous êtes ceux\0que nous avons remis à..." },
    { 0, 0, "Alors tout est fini. Nous pouvons\0enfin apprécier ce jeu tel quel !" },
};

ccEvMsgData crimMsg_08[1] = {
    { 0, 0, "\"The World\" est un jeu ! Et dans\0ce cas, il faut y prendre plaisir." },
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
    { 0x100, 0, "Hé hé..." },
};

ccEvMsgData a20Msg_01[1] = {
    { 0, 0, "Eh bien, je dois voir quelqu'un,\0alors je pars. J'espère ne pas\0mourir, cette fois." },
};

ccEvMsgData a20Msg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData a20Msg_03[2] = {
    { 0x1, 0, "Je fuis tout le temps, alors\0mon niveau n'augmente pas." },
    { 0, 0, "Mais j'ai déjà fait tous les lieux\0de niveau inférieur, je m'ennuie." },
};

ccEvMsgData a20Msg_04[1] = {
    { 0, 0, "Je cherche des gens pour venir\0avec moi, mais ils refusent quand\0ils apprennent où je veux aller." },
};

ccEvMsgData a20Msg_05[1] = {
    { 0, 0, "A-3 cherche le Grunty or. Elle\0est sans doute jalouse du\0mien." },
};

ccEvMsgData a20Msg_06[1] = {
    { 0, 0, "J'ai dû grandir, mais c'est peut-\0être mon imagination." },
};

ccEvMsgData a20Msg_07[1] = {
    { 0, 0, "Tu veux faire des échanges ? Ok,\0mais je garde le Grunty or !" },
};

ccEvMsgData a20Msg_08[1] = {
    { 0, 0, "Les gens de la classe jouent\0avec moi, mais mon niveau n'a\0pas changé >_<" },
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
    { 0x100, 0, "Oh, tu est l'ami de ma sœur...\0euh... euh... salut." },
};

ccEvMsgData kazMsg_01[1] = {
    { 0, 0, "Ne répète pas ce que j'ai dit\0à ma sœur. Elle est impossible\0quand elle s'énerve." },
};

ccEvMsgData kazMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData kazMsg_03[2] = {
    { 0x1, 0, "Elle m'a pris mon terminal,\0alors maintenant je vais dans\0un cybercafé." },
    { 0, 0, "Elle crie, elle dit : \"Regarde ce\0qu'il y a eu la dernière fois!\"\0Mais elle, elle peut jouer !" },
};

ccEvMsgData kazMsg_04[2] = {
    { 0x1, 0, "Ma sœur ne parle que de toi, en\0ce moment. Où vous êtes allé, et\0bla bla bla et tout ça." },
    { 0, 0, "............\0............\0Veille sur ma sœur, hein... :)" },
};

ccEvMsgData kazMsg_05[2] = {
    { 0x1, 0, "Mais comment tu la supportes ?\0\0" },
    { 0, 0, "Si ce n'était pas ma sœur, je\0ne la fréquenterais pas du tout.\0\0" },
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
    { 0x100, 0, "Oh, c'est toi ! Merci beaucoup !" },
};

ccEvMsgData siegMsg_01[1] = {
    { 0, 0, "Sûr que Balmung change de niveau\0en ce moment. Je peux y aller ?" },
};

ccEvMsgData siegMsg_02[1] = {
    { 0, 0, "" },
};

ccEvMsgData siegMsg_03[2] = {
    { 0x1, 0, "Balmung est devenu plus fort\0pendant que je dormais." },
    { 0, 0, "Mais je le rattrapperai !\0C'est nul, si l'épée est meilleure\0que toi :-)" },
};

ccEvMsgData siegMsg_04[2] = {
    { 0x1, 0, "Je devrais m'excuser auprès de\0Mai... Elle n'a pas pu répéter\0pour sa compétition de violon." },
    { 0, 0, "Mais je suis sûr qu'elle va\0bien ! Quand elle aura fini,\0nous jouerons ensemble !" },
};

ccEvMsgData siegMsg_05[2] = {
    { 0x1, 0, "J'ai dit à Edajima que je\0présenterais ma copine, j'irai le\0voir à notre prochaine connexion." },
    { 0, 0, "En fait, il m'a aidé par-ci par-là\0avant que je lui demande." },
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
    { 0x100, 0, "Tu veux entrer dans le défi des\0Objets Complétés ?" },
    { 0x1, 0, "Tu peux t'inscrire ici pour les\0Objets Complétés.\0\0" },
    { 0x1, 0, "Quand vous ouvrez votre Liste\0d'Objets, tous les objets possédés\0ou rangés sont automatiquement\0" },
    { 0, 0, "notés. Vous pouvez vous inscrire\0dans n'importe quelle ville." },
};

ccEvMsgData* registMsg[5] = {
    registMsg_00,
    registMsg_00,
    registMsg_00,
    registMsg_00,
    registMsg_00,
};

ccEvMsgData registCompleteMsg[3] = {
    { 0x1, 0, "Félicitations ! Vous avez terminé\0le défi des Objets Complétés !" },
    { 0x1, 0, "La route était ardue. Merci de\0vos efforts ! Vous avez passé trop\0de temps à jouer à ce jeu. CC\0" },
    { 0, 0, "Corp. aimerait vous remercier\0avec ces objets\0spéciaux.\0" },
};
