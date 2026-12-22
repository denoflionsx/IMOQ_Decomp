#line 2 "include/source/msgtbl_text.inc"
// Field, item and character messages (mode, speaker, three lines)


ccEvMsgData weaponMsg_01[3] = {
    { 256, 0, "いらっしゃい\0ここは武器屋だ" },
    { 1, 0, "武器や防具を装備する事で、\0固有のスキルが使えるようになるんだ" },
    { 0, 0, "装備品を買うときは、パラメーターだけ\0じゃなくスキルにも気を配った方が良いぜ" },
};

ccEvMsgData* weaponMsg[5] = {
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
    weaponMsg_01,
};

ccEvMsgData fairyMsg_01[4] = {
    { 256, 0, "いらっしゃい\0すぐに使わないアイテムをあずかるよ\0" },
    { 1, 0, "ここではアイテムを最大９９種類まで\0あずけることが出来るよ" },
    { 1, 0, "１種類のアイテムは最大９９個まで\0あずけることが出来るよ" },
    { 0, 0, "あずけたアイテムはどの街のあずかり屋\0でもひきだせるんだよ" },
};

ccEvMsgData* fairyMsg[5] = {
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
    fairyMsg_01,
};

ccEvMsgData itemMsg_01[3] = {
    { 256, 0, "いざというときの備え！\0さまざまな効果の薬がありますよ！" },
    { 1, 0, "ＨＰの回復薬を常備しておくのは\0冒険者の常識！" },
    { 0, 0, "ＳＰの回復薬があれば、消耗を気にせず\0スキルを使いまくることができます" },
};

ccEvMsgData* itemMsg[5] = {
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
    itemMsg_01,
};

ccEvMsgData magicMsg_01[3] = {
    { 256, 0, "いらっしゃいませ！\0魔法の巻物はいりませんか？" },
    { 1, 0, "巻物は、一回限りの使い捨てアイテムだけど\0ＳＰを消費せずにスキルを使えるのが魅力！" },
    { 0, 0, "自分の使えない属性のスキルを、巻物で\0補うのもいいですね" },
};

ccEvMsgData* magicMsg[5] = {
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
    magicMsg_01,
};

ccEvMsgData recordMsg_01[2] = {
    { 256, 0, "いらっしゃいませ！\0冒険の記録はいかがですか？" },
    { 0, 0, "データのセーブを行います\0冒険の節目には必ずお立ち寄りください" },
};

ccEvMsgData* recordMsg[5] = {
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
    recordMsg_01,
};

ccEvMsgData breedMsg_01[5] = {
    { 256, 0, "ドゥナ・ロリヤックのプチグソ牧場\0へようこそ" },
    { 1, 0, "この牧場では伝説の生物プチグソの子供に\0えさをあげることができます。" },
    { 0, 0, "彼はいつもお腹をすかしているのでエリアで\0食べ物を入手してきてください。" },
    { 1, 0, "プチグソの笛はそのプチグソが育成された\0各タウンと同じサーバー内でしか呼び出す\0ことができませんので注意してください。" },
    { 0, 0, "つまり、Θサーバーで育成したプチグソは\0Θサーバーのフィールドでしか呼べません。\0" },
};

ccEvMsgData breedMsg_02[5] = {
    { 256, 0, "カルミナ・ガデリカのプチグソ牧場\0へようこそ" },
    { 1, 0, "この牧場では伝説の生物プチグソの子供に\0えさをあげることができます。" },
    { 0, 0, "彼はいつもお腹をすかしているのでエリアで\0食べ物を入手してきてください。" },
    { 1, 0, "プチグソの笛はそのプチグソが育成された\0各タウンと同じサーバー内でしか呼び出す\0ことができませんので注意してください。" },
    { 0, 0, "つまり、Λサーバーで育成したプチグソは\0Λサーバーのフィールドでしか呼べません。\0" },
};

ccEvMsgData breedMsg_03[5] = {
    { 256, 0, "フォート・アウフのプチグソ牧場\0へようこそ" },
    { 1, 0, "この牧場では伝説の生物プチグソの子供に\0えさをあげることができます。" },
    { 0, 0, "彼はいつもお腹をすかしているのでエリアで\0食べ物を入手してきてください。" },
    { 1, 0, "プチグソの笛はそのプチグソが育成された\0各タウンと同じサーバー内でしか呼び出す\0ことができませんので注意してください。" },
    { 0, 0, "つまり、Σサーバーで育成したプチグソは\0Σサーバーのフィールドでしか呼べません。\0" },
};

ccEvMsgData breedMsg_04[5] = {
    { 256, 0, "リア・ファイルのプチグソ牧場\0へようこそ" },
    { 1, 0, "この牧場では伝説の生物プチグソの子供に\0えさをあげることができます。" },
    { 0, 0, "彼はいつもお腹をすかしているのでエリアで\0食べ物を入手してきてください。" },
    { 1, 0, "プチグソの笛はそのプチグソが育成された\0各タウンと同じサーバー内でしか呼び出す\0ことができませんので注意してください。" },
    { 0, 0, "つまり、Ωサーバーで育成したプチグソは\0Ωサーバーのフィールドでしか呼べません。\0" },
};

ccEvMsgData* breedMsg[5] = {
    breedMsg_01,
    breedMsg_01,
    breedMsg_02,
    breedMsg_03,
    breedMsg_04,
};

ccEvMsgData breedTeachMsg0[6] = {
    { 1, 0, "彼らはこの世界の「胡座をかくモノ」と\0呼ばれ昔から神獣としてかわいがられて\0きた生き物なのです。" },
    { 1, 0, "最近では数も減りかなり貴重な存在と\0なっています。" },
    { 1, 0, "中でもプチグソの子供はかなりレアなので\0あなたはラッキーですよ。\0育成までできるんですから。" },
    { 1, 0, "ちなみにこの街にウロウロしている\0プチグソは野性のプチグソで、彼らは\0食べ物は食べません。" },
    { 1, 0, "大人ですから。\0\0" },
    { 0, 0, "取って来た食べ物はこの子供に与えて\0ください。" },
};

ccEvMsgData breedTeachMsg1[5] = {
    { 1, 0, "今までも色々なエリアで目にしてきたと\0思いますが、各エリアにはどこかに食べ物が\0生えています。" },
    { 1, 0, "それをエリアすなわちフィールドや\0ダンジョンで採取してきてそれを\0食べさせてあげてください。" },
    { 1, 0, "話し掛けると食べたい物のリクエストを\0言うので聞いてあげてください。" },
    { 1, 0, "リクエスト以外の食べ物でも食べますが、\0与えた食べ物によってどんな姿に成長\0するのかはわかりません。" },
    { 0, 0, "まあ色々食べさせてみるのもいいかも\0しれませんね。" },
};

ccEvMsgData breedTeachMsg2[5] = {
    { 1, 0, "プチグソは食べ物を与えることにより\0幼獣から成獣へと成長していきます。" },
    { 1, 0, "成長の過程で実際に大きくなりますし\0言葉使いも変わってきます。" },
    { 1, 0, "最初はリクエストも含めあいまいなこと\0ばかり言いますが大きく成長するにつれ\0より具体的な内容の会話になってきます。" },
    { 1, 0, "最初はとにかくなんでも食べさせて" },
    { 0, 0, "リクエストが具体的になってきたら\0その食べ物を探してきて与えてあげれば\0良いでしょう。" },
};

ccEvMsgData breedTeachMsg3[4] = {
    { 1, 0, "彼らはこの世界の「胡座をかくモノ」と\0呼ばれ昔から神獣としてかわいがられて\0きた生き物なのです。" },
    { 1, 0, "最近では数も減りかなり貴重な存在と\0なっています。" },
    { 1, 0, "中でもプチグソの子供はかなりレアなので\0あなたはラッキーですよ。\0育成までできるんですから。" },
    { 0, 0, "取って来た食べ物はこの子供に与えて\0ください。" },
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

ccEvMsgData breedRaceMsg0[6] = {
    { 1, 0, "フラッグレースのルールは簡単。\0プチグソに乗って、街にある３つの旗を\0全て取るまでの時間を競います。" },
    { 1, 0, "基本的にプチグソの操作は変わりません。\0×ボタンでいつでも終わることができます。\0" },
    { 1, 0, "旗を取る順番は決まっていませんので、\0何処から取っても構いません。" },
    { 1, 0, "プチグソは３種類の中から選べますが、\0それぞれ特徴がありますので、自分にあった\0プチグソを選んでください。" },
    { 1, 0, "レース中、\0歩いているＰＣには注意しましょう。" },
    { 0, 0, "彼等に迷惑をかけずに上手く避けることが\0最速への道でもあります。\0" },
};

ccEvMsgData breedRaceMsg1[2] = {
    { 1, 0, "フラッグレースに参加いただき\0ありがとうございます。" },
    { 0, 0, "１レース毎に参加費１００ＧＰが\0必要になります。\0" },
};

ccEvMsgData breedRaceRankMsg0[2] = {
    { 1, 0, "今回は力が及びませんでした。\0また、チャレンジしてください。" },
    { 0, 0, "参加賞をお受け取りください。" },
};

ccEvMsgData breedRaceRankMsg1_0[2] = {
    { 1, 0, "おめでとうございます！\0偉大な記録を更新しました！\0貴方がこの街の最速フラッガーです。" },
    { 0, 0, "初めて１位を取った方には\0特製壁紙データを差し上げています。" },
};

ccEvMsgData breedRaceRankMsg1_1[2] = {
    { 1, 0, "おめでとうございます！\0あなたが記録していた最速タイムを\0さらに上回るタイムが出ました！" },
    { 0, 0, "１位の賞品をお受け取りください。" },
};

ccEvMsgData breedRaceRankMsg2[2] = {
    { 1, 0, "あーっ！　惜しい！\0２位にランクインしました。\0もう１歩で最高記録です。" },
    { 0, 0, "２位の賞品をお受け取りください。" },
};

ccEvMsgData breedRaceRankMsg3[2] = {
    { 1, 0, "素晴らしい速さです。\0３位にランクインしました。\0記録は目前です" },
    { 0, 0, "３位の賞品をお受け取りください。" },
};

ccEvMsgData breedRaceRankMsg4[2] = {
    { 1, 0, "あぁ、なんとも惜しかった。\0もう少しでランキング内でした。" },
    { 0, 0, "残念賞をお受け取りください。" },
};

ccEvMsgData breedRaceRankMsg5[2] = {
    { 1, 0, "あらら、このランクの賞品が全て\0なくなってしまいました。" },
    { 0, 0, "かわりにこちらの賞品をお受け取り\0ください。" },
};

ccEvMsgData breedRaceRankMsg6[1] = {
    { 0, 0, "１位の賞品のこちらも\0お受け取りください。" },
};

ccEvMsgData breedRaceRankMsg7[2] = {
    { 1, 0, "なんと！！！！\0貴方は全ての街で最高記録を出しました。\0グランドスラム達成です！！" },
    { 0, 0, "この素晴らしい記録に敬意を表し\0貴方にこれを差し上げます。" },
};

ccEvMsgData* breedRaceRankMsg[9] = {
    breedRaceRankMsg0,
    breedRaceRankMsg1_1,
    breedRaceRankMsg2,
    breedRaceRankMsg3,
    breedRaceRankMsg4,
    breedRaceRankMsg5,
    breedRaceRankMsg6,
    breedRaceRankMsg7,
    breedRaceRankMsg1_0,
};

ccEvMsgData sysopeMsg[3] = {
    { 1, 0, "ザ・ワールドをプレイしていただき\0まことにありがとうございます。\0" },
    { 1, 0, "このエリアは、構成データ破損のため、\0大変不安定な状態となっており、\0正常なプレイが出来なくなっています。" },
    { 0, 0, "直ちにフィールドに戻り、\0ゲートアウトでタウンへお帰り下さい" },
};

ccEvMsgData pcMsg0_00[1] = {
    { 256, 0, "あ、えと…\0こんにちは" },
};

ccEvMsgData pcMsg0_10[1] = {
    { 0, 0, "あの…\0ボク、おしゃべり苦手なんで\0そんなに話すことないんですけど…" },
};

ccEvMsgData pcMsg0_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg0_01[1] = {
    { 0, 0, "ど、どうも…\0まだ慣れてないもんで…" },
};

ccEvMsgData pcMsg0_11[1] = {
    { 0, 0, "な、なんだか…\0初めてのことばかりで新鮮です…" },
};

ccEvMsgData pcMsg0_21[1] = {
    { 0, 0, "ぼ、ぼくって…\0ドンくさくて、トロいからよくいじめられ\0ちゃうんですよね…" },
};

ccEvMsgData pcMsg0_02[2] = {
    { 1, 0, "始めて間もない頃、カオスゲートの\0使い方が解らなくて困ってたら" },
    { 0, 0, "オルカってＰＣが親切に\0教えてくれたんですよ…\0今度会えたらお礼が言いたいな" },
};

ccEvMsgData pcMsg0_12[2] = {
    { 1, 0, "う…うう…。武器の装備がわからなくて\0シーマさんって人に聞いたら、「そんな\0こともわからないならやめちまいな！」" },
    { 0, 0, "って言われました…%F\0ネットゲームっていい人もいれば、そうで\0ない人もいるんですね…" },
};

ccEvMsgData pcMsg0_22[2] = {
    { 1, 0, "給食でキライな食べ物が食べれなくって、\0放課後まで残されたりしませんでした？" },
    { 0, 0, "ぼく、ピーマンがどうしても苦手で…\0先生がよそ見してるスキにランドセルに\0入れちゃいました…" },
};

ccEvMsgData pcMsg0_03[1] = {
    { 0, 0, "この前サーバが落ちましたよね\0そんなこともあるんですね" },
};

ccEvMsgData pcMsg0_13[2] = {
    { 1, 0, "シーマ様…\0……………\0ハッ！" },
    { 0, 0, "や、やだなぁ。あんなひどい人のことなんて\0ボク、全然考えてないですよ。ははは…" },
};

ccEvMsgData pcMsg0_23[1] = {
    { 0, 0, "突然サーバーが落ちるから驚いて\0チビっちゃいました…。でも、ネットだと、\0チビってもわからないから安心です！" },
};

ccEvMsgData pcMsg0_04[1] = {
    { 0, 0, "サーバーがダウンしたりして\0心配したけどだいぶ復旧したみたいですね\0Λサーバーに行けるようになったし" },
};

ccEvMsgData pcMsg0_14[1] = {
    { 0, 0, "Seems like things are returning\0normal. I can get back to\0Λ server now." },
};

ccEvMsgData pcMsg0_24[1] = {
    { 0, 0, "Seems like things are returning\0normal. I can get back to\0Λ server now." },
};

ccEvMsgData pcMsg0_05[1] = {
    { 0, 0, "なんだか最近\0サーバートラブルが多いですね…\0前から？" },
};

ccEvMsgData pcMsg0_15[1] = {
    { 0, 0, "There has been a lot of server\0problems lately....\0Is it always like this?" },
};

ccEvMsgData pcMsg0_25[1] = {
    { 0, 0, "There has been a lot of server\0problems lately....\0Is it always like this?" },
};

ccEvMsgData pcMsg0_06[1] = {
    { 0, 0, "ハッカーの仕業だなんて…\0本当に大丈夫なんでしょうか？" },
};

ccEvMsgData pcMsg0_16[2] = {
    { 1, 0, "最近、シーマさんご機嫌でボクを罵倒する\0ことが少なくなったんですよ%5" },
    { 0, 0, "…さみしい%N\0シーマさまぁぁ！！\0もっとボクをいじめてくださいぃぃ！！" },
};

ccEvMsgData pcMsg0_26[1] = {
    { 0, 0, "ハッカーも小さい頃はいじめられッ子\0だったんじゃないかな…\0ボク、なんとなく気持ちがわかるんです…" },
};

ccEvMsgData pcMsg0_07[1] = {
    { 0, 0, "最近、このゲームをやってると\0なぜかわくわくしてくるんです" },
};

ccEvMsgData pcMsg0_17[2] = {
    { 1, 0, "「ＴＨＥ　ＷＯＲＬＤ」も元通り！\0シーマ様も元通り！\0いじめられる毎日も…元通り…" },
    { 0, 0, "シ、シーマおねえたま～%H\0ハァハァ" },
};

ccEvMsgData pcMsg0_27[2] = {
    { 1, 0, "カルシウム摂ってますか？\0カルシウムが足りないと怒りっぽく\0なっちゃうんですよ" },
    { 0, 0, "いじめっ子はカルシウムが\0足りてないのかなぁ…" },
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
    { 256, 0, "こんちは！\0キミのＰＣってレベルいくつ？" },
};

ccEvMsgData pcMsg1_10[1] = {
    { 0, 0, "なんだよ？\0まだ俺の筋肉講座を聞きたいのか？\0…またあとで聞かせてやるよ！" },
};

ccEvMsgData pcMsg1_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg1_01[1] = {
    { 0, 0, "レベルがなかなか上がらなくてサ…\0要領悪ィのかなぁ…？" },
};

ccEvMsgData pcMsg1_11[1] = {
    { 0, 0, "I'm drinking protein to become\0buff, but it's so gross. Any\0suggestions to make it go down easier?" },
};

ccEvMsgData pcMsg1_21[1] = {
    { 0, 0, "I always fail when it counts most.\0I just can't cut it..." },
};

ccEvMsgData pcMsg1_02[1] = {
    { 0, 0, "ちょっと前にサ、無理してレベル上げして\0死にそうだったとこを\0オルカってＰＣに助けられたんだよな…" },
};

ccEvMsgData pcMsg1_12[1] = {
    { 0, 0, "ちょっと前にサ、無理して筋トレして\0死にそうだったとこを\0救急車で運ばれたんだよな…" },
};

ccEvMsgData pcMsg1_22[1] = {
    { 0, 0, "ちょっと前にサ、無理して演劇の舞台に出て\0緊張して何もしゃべれなかったとこを\0マヤって人に助けられたんだよな…" },
};

ccEvMsgData pcMsg1_03[1] = {
    { 0, 0, "レベル上げの途中でサーバーダウン。\0で、それまでの苦労が水の泡サ…" },
};

ccEvMsgData pcMsg1_13[1] = {
    { 0, 0, "ムキムキになってきたんだけど、これって\0ウソ筋肉らしいね…\0さっき知ったヨ…" },
};

ccEvMsgData pcMsg1_23[1] = {
    { 0, 0, "サーバーダウンするし…\0レベルは上がらないし…\0ムキムキマンにもなれないし…%F" },
};

ccEvMsgData pcMsg1_04[1] = {
    { 0, 0, "Λサーバーが通行可能になったので\0今度こそレベル上げに本腰を入れるぞ" },
};

ccEvMsgData pcMsg1_14[1] = {
    { 0, 0, "Λ opened again, so I'm going\0to level up like crazy." },
};

ccEvMsgData pcMsg1_24[1] = {
    { 0, 0, "Λ opened again, so I'm going\0to level up like crazy." },
};

ccEvMsgData pcMsg1_05[1] = {
    { 0, 0, "こんなにトラブルが多いとサ\0おちおちレベル上げも\0してらんないよなぁ" },
};

ccEvMsgData pcMsg1_15[1] = {
    { 0, 0, "With all these problems, I don't \0have the luxury to level up..." },
};

ccEvMsgData pcMsg1_25[1] = {
    { 0, 0, "With all these problems, I don't \0have the luxury to level up..." },
};

ccEvMsgData pcMsg1_06[1] = {
    { 0, 0, "俺のレベルがなかなか上がらないのも\0ハッカーどものせいか！？" },
};

ccEvMsgData pcMsg1_16[1] = {
    { 0, 0, "俺の身体がムキムキからブヨブヨになって\0きてるのもハッカーどものせいか！？" },
};

ccEvMsgData pcMsg1_26[2] = {
    { 1, 0, "最近、ぜい肉がついてきててサ…\0女っ気ない野郎共が「おっぱい～」って\0俺の胸もんでくるんだよな…" },
    { 0, 0, "気持ちいいじゃねェか！！" },
};

ccEvMsgData pcMsg1_07[2] = {
    { 1, 0, "なんかレベルがどーのとかって\0どーでもよくなっちゃったよ（笑）" },
    { 0, 0, "気の合う仲間と冒険をする。\0それだけで十分だよ%5\0" },
};

ccEvMsgData pcMsg1_17[2] = {
    { 1, 0, "俺のリアルの身体は激しくレベルが\0下がったよ…。自慢のムキムキ筋肉\0が見るも無残なブヨブヨに…" },
    { 0, 0, "で、この際だから相撲始めてみたよ\0四股名は「元筋肉」\0目指すは横綱！　ごっつぁんです！" },
};

ccEvMsgData pcMsg1_27[2] = {
    { 1, 0, "先輩力士に吊り上げられると、気持ちよく\0なって思わずあっさり土俵を割ってしまうん\0だよな…" },
    { 0, 0, "テ、テクニシャン…（ポッ）" },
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
    { 256, 0, "よっ、がんばってる？" },
};

ccEvMsgData pcMsg2_10[2] = {
    { 1, 0, "なぁなぁ、それよりちょっとオレの英語の\0発音聞いてくれない？" },
    { 0, 0, "ヂスイヅアペェン\0どうだい、これ？！\0ここだけの話、コツは巻き舌だぜ！" },
};

ccEvMsgData pcMsg2_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg2_01[1] = {
    { 0, 0, "まだ初心者だろ？\0ＰＣの動きでわかるよ" },
};

ccEvMsgData pcMsg2_11[1] = {
    { 0, 0, "今週の「宇宙戦艦スーパーノヴァ」\0見たかい？　たまんねぇよなぁ！\0艦長の声！　塩鮫金人だっけ？" },
};

ccEvMsgData pcMsg2_21[1] = {
    { 0, 0, "ネットゲーは外国の人とやる機会もあるから\0英語を勉強しようと思うんだ" },
};

ccEvMsgData pcMsg2_02[1] = {
    { 0, 0, "まだ初心者だろ？\0ＰＣの動きでわかるよ" },
};

ccEvMsgData pcMsg2_12[2] = {
    { 1, 0, "今週の「魔法の国のノヴァ子ちゃん」\0見たかい？　たまんねぇよなぁ！\0ピップルパップルパピプペポ～" },
    { 0, 0, "も、萌え～！" },
};

ccEvMsgData pcMsg2_22[1] = {
    { 0, 0, "アムアイアフラワー？\0イエスアイアム\0む、難しいな…英語は…" },
};

ccEvMsgData pcMsg2_03[1] = {
    { 0, 0, "この前サーバー落ちたろ？\0ああいうときは焦ってリセットとか\0しない方がいいんだ" },
};

ccEvMsgData pcMsg2_13[1] = {
    { 0, 0, "サーバー落ちたとき、「ノヴァえもん」\0見てたから平気だったよ" },
};

ccEvMsgData pcMsg2_23[1] = {
    { 0, 0, "やっぱり留学とかした方が早く英語が\0話せるようになるんだろうなぁ…" },
};

ccEvMsgData pcMsg2_04[1] = {
    { 0, 0, "なーんか顔色が良くないなあ\0…なーんてね\0ゲームキャラだっけ（笑）" },
};

ccEvMsgData pcMsg2_14[1] = {
    { 0, 0, "Hey, you look kinda pale...\0...just kidding, it's the game.\0=)" },
};

ccEvMsgData pcMsg2_24[1] = {
    { 0, 0, "Hey, you look kinda pale...\0...just kidding, it's the game.\0=)" },
};

ccEvMsgData pcMsg2_05[1] = {
    { 0, 0, "なんかやばいね最近\0君もそろそろやめといた方が\0良くない？" },
};

ccEvMsgData pcMsg2_15[1] = {
    { 0, 0, "It's been getting crazy lately.\0Maybe it's time for you to quit\0too." },
};

ccEvMsgData pcMsg2_25[1] = {
    { 0, 0, "It's been getting crazy lately.\0Maybe it's time for you to quit\0too." },
};

ccEvMsgData pcMsg2_06[1] = {
    { 0, 0, "知ってる？\0今回のトラブル、ハッカーの仕業\0だったらしいぜ" },
};

ccEvMsgData pcMsg2_16[2] = {
    { 1, 0, "聞いた？" },
    { 0, 0, "ヤバいよ、「宇宙戦艦スーパーノヴァ」…\0塩鮫さん亡くなって、誰が代わりに艦長の声\0やるってんだよ…なぁ？" },
};

ccEvMsgData pcMsg2_26[2] = {
    { 1, 0, "この前、英語の勉強がてら\0「アイアムハッカー！」って叫んでたら\0アカウント剥奪されそうになったよ…" },
    { 0, 0, "巷で噂だから使ってみたんだけど\0そもそもハッカーってどういう意味なんだ？" },
};

ccEvMsgData pcMsg2_07[2] = {
    { 1, 0, "あれ？　なんかさっぱりした顔してるな\0いいことあった？" },
    { 0, 0, "…なーんてね\0ゲームキャラだっけ（笑）" },
};

ccEvMsgData pcMsg2_17[2] = {
    { 1, 0, "「宇宙戦艦スーパーノヴァ」の艦長の声…\0亡くなった塩鮫さんの音声データを\0コンピュータで分析して作るらしいよ…" },
    { 0, 0, "確かに塩鮫さん以外に\0艦長の声はありえないと思うけど…\0すごい世の中になったもんだよね…" },
};

ccEvMsgData pcMsg2_27[2] = {
    { 1, 0, "アメリカのメル友ができたんだ！\0これで英語が上達するぞ～！" },
    { 0, 0, "まあ、話してる内容はジャパニメーション\0のことばかりなんだけどさ（笑）\0日米オタク交流ってヤツ？" },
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
    { 256, 0, "いいアイテム、\0なかなか出ないですねぇ…" },
};

ccEvMsgData pcMsg3_10[1] = {
    { 0, 0, "人の不幸話を聞くと、なんとなく自分が\0幸せであるような気がしてきませんか？\0…あなたにもわけてあげたい…" },
};

ccEvMsgData pcMsg3_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg3_01[1] = {
    { 0, 0, "昔からくじ運がなくって…\0エリア運もないみたい…\0" },
};

ccEvMsgData pcMsg3_11[1] = {
    { 0, 0, "この前、黒猫の親子に前を横切られました…\0親猫２匹と子猫５０匹…\0も・もう終わりだわ…" },
};

ccEvMsgData pcMsg3_21[2] = {
    { 1, 0, "な、なにも見てないですよ…\0屈強な戦士の霊なんて全然見えないです！" },
    { 0, 0, "あ、でもあの戦士どこかで見たことが…\0…！\0いや見てない見てない！　何も見てない！" },
};

ccEvMsgData pcMsg3_02[2] = {
    { 1, 0, "アイテム運のない私が持っている\0唯一のレアアイテム" },
    { 0, 0, "これはオルカさんにもらった物なんです\0最近見かけないけどどうしたんだろう？" },
};

ccEvMsgData pcMsg3_12[2] = {
    { 1, 0, "ここまで不幸が続くってことは…\0私、もしかして薄幸の美少女ってヤツ\0なのかしら…？" },
    { 0, 0, "きっとそうよ…！\0そう思うとなんだか不幸が待ち遠しいわ…" },
};

ccEvMsgData pcMsg3_22[2] = {
    { 1, 0, "い、イヤだなぁ…\0いくら私が不幸の申し子だからって、白い\0少女の霊なんて見えないですよ…" },
    { 0, 0, "多分、プラズマだと思います\0教授も言ってましたし…" },
};

ccEvMsgData pcMsg3_03[1] = {
    { 0, 0, "サーバが落ちたせいで、せっかくの\0レアアイテムがなくなってしまいました…\0つくづく運のない私……" },
};

ccEvMsgData pcMsg3_13[1] = {
    { 0, 0, "ま、まさかサーバーが落ちたのって私の不幸\0のせいじゃないですよねぇ…？\0な、なんで目をそらすの！　なんで？！" },
};

ccEvMsgData pcMsg3_23[1] = {
    { 0, 0, "なんだか…まがまがしい何かが…！\0…ううっ！！\0こ、これ以上はもうダメです！！" },
};

ccEvMsgData pcMsg3_04[1] = {
    { 0, 0, "Λサーバーのエリアなら\0新しいアイテムが見つかるかも…\0でもダメなんだろうなぁ…" },
};

ccEvMsgData pcMsg3_14[1] = {
    { 0, 0, "Maybe I'll find some new stuff\0in Λ server...\0Huh, yeah right..." },
};

ccEvMsgData pcMsg3_24[1] = {
    { 0, 0, "Maybe I'll find some new stuff\0in Λ server...\0Huh, yeah right..." },
};

ccEvMsgData pcMsg3_05[1] = {
    { 0, 0, "「運のない女」人は私をそう呼びます…\0でも、当たったことだってあるんですよ。\0食中毒ですけど…" },
};

ccEvMsgData pcMsg3_15[1] = {
    { 0, 0, "They call me \"Lady Luckless\".\0But I've only been lucky at...\0getting food poisoning..." },
};

ccEvMsgData pcMsg3_25[1] = {
    { 0, 0, "They call me \"Lady Luckless\".\0But I've only been lucky at...\0getting food poisoning..." },
};

ccEvMsgData pcMsg3_06[1] = {
    { 0, 0, "ウィルス怖い…\0\0" },
};

ccEvMsgData pcMsg3_16[2] = {
    { 1, 0, "毎日１０通ほどメールが届くんですけど\0その内、４通は怪しい添付ファイル付きで\0残り６通はチェインメールかＨサイト…" },
    { 0, 0, "こんな私だからウィルス対策は万全\0のはず…なんですけど…" },
};

ccEvMsgData pcMsg3_26[2] = {
    { 1, 0, "…ここだけの話なんですけど…\0この前、うっかり「ＴＨＥ　ＷＯＲＬＤ」\0しながら寝落ちしちゃったんです…" },
    { 0, 0, "ハッと目覚めて友達に謝ったら、その友達\0「え？　さっきまで普通に遊んでたじゃん」\0って…さすがに背筋がゾクリとしました…" },
};

ccEvMsgData pcMsg3_07[2] = {
    { 1, 0, "うふふふ…なぁんてね…実はこんな私でも\0レアじゃないですけど、なかなか見ない\0アイテムを手に入れたんですよ…" },
    { 0, 0, "“ぴろしの自伝”って言うんですけどね…\0このゲーム、本って貴重じゃないですか？\0いよいよ私にも運がめぐってきたのかしら" },
};

ccEvMsgData pcMsg3_17[2] = {
    { 1, 0, "そういえば、今までウィルス付きメールや\0チェインメールしか来なかったのに、最近\0当選メールが届くようになったんですよ！" },
    { 0, 0, "たった２万円で新機種のパソコンが手に\0入っちゃうんですよ！\0こんな幸せがあってもいいのかしら！" },
};

ccEvMsgData pcMsg3_27[2] = {
    { 1, 0, "…あ、私にも友達ができたんですよ！\0いつも窓の外からこっちを見つめてる\0赤いスカートの女の子%5" },
    { 0, 0, "…え？　…幽霊？\0あはは、そんなのいるわけないですよ！\0…あれ？　…そういえばここ３階だ…" },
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
    { 256, 0, "やあやあ！\0楽しんでるかい？" },
};

ccEvMsgData pcMsg4_10[1] = {
    { 0, 0, "て、ゆうかキミ、ミコさんじゃないじゃん！\0赤いからだまされちゃったよ…\0悪いけどオレ、ミコさんとしか話しないから" },
};

ccEvMsgData pcMsg4_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg4_01[1] = {
    { 0, 0, "このゲームおっもしれぇぇぇっ\0え？　開発関係者じゃないっすよ（笑）" },
};

ccEvMsgData pcMsg4_11[1] = {
    { 0, 0, "このゲームたっまんねぇぇぇっ\0特に企画がいいよな！　最高だよ！" },
};

ccEvMsgData pcMsg4_21[1] = {
    { 0, 0, "ぴろしくんに会ったらよろしく言っといて！" },
};

ccEvMsgData pcMsg4_02[1] = {
    { 0, 0, "ランダムエリア機能っ\0おっもしれぇぇぇっ\0ドッキドキだぁ" },
};

ccEvMsgData pcMsg4_12[2] = {
    { 1, 0, "この前、女の子と一緒に冒険したんだ\0けどさ～、どうもリアルではミコさんら\0しいんだよね～" },
    { 0, 0, "オレ、運命の出会いを感じちゃったよ！" },
};

ccEvMsgData pcMsg4_22[2] = {
    { 1, 0, "この前、変なデキモノが出来ちゃってさぁ…\0何かと思って病院に行ったら、チャドクガ\0って虫のせいだったんだよー" },
    { 0, 0, "キミも気をつけた方がいいよ" },
};

ccEvMsgData pcMsg4_03[1] = {
    { 0, 0, "サーバーが落ちたって？\0そんなの関係ないね\0おもしろいものはおもしろいんだ" },
};

ccEvMsgData pcMsg4_13[1] = {
    { 0, 0, "なにいってんだよ！\0サーバーは落ちてこそサーバーだよ！\0そこがまたおもしろいんジャン！" },
};

ccEvMsgData pcMsg4_23[1] = {
    { 0, 0, "やっべぇぇぇっ\0読んでない本がたまっちゃってるよ…\0「ＴＨＥ　ＷＯＲＬＤ」がおもしろすぎて！" },
};

ccEvMsgData pcMsg4_04[1] = {
    { 0, 0, "うっひょーっΛサーバー解禁！\0さらにおもしろくなりそうだぜぃ！" },
};

ccEvMsgData pcMsg4_14[1] = {
    { 0, 0, "Whoohoo! Λ server is open!\0Things are going to get\0interesting!" },
};

ccEvMsgData pcMsg4_24[1] = {
    { 0, 0, "Whoohoo! Λ server is open!\0Things are going to get\0interesting!" },
};

ccEvMsgData pcMsg4_05[1] = {
    { 0, 0, "エライことになってるらしいけど\0それはそれでおもしれぇじゃん！" },
};

ccEvMsgData pcMsg4_15[1] = {
    { 0, 0, "Yeah, sounds like things are bad.\0But hey, it's part of the fun!" },
};

ccEvMsgData pcMsg4_25[1] = {
    { 0, 0, "Yeah, sounds like things are bad.\0But hey, it's part of the fun!" },
};

ccEvMsgData pcMsg4_06[1] = {
    { 0, 0, "ウィルス？　ハッカー？\0そんなの関係ないよ！\0スリルがあっておもしろいじゃん！" },
};

ccEvMsgData pcMsg4_16[1] = {
    { 0, 0, "オレ、ハッカーでもミコさんだったら\0許せちゃうよ！　て、ゆうかむしろ\0ハッカーのミコさんなんて最高じゃん！" },
};

ccEvMsgData pcMsg4_26[1] = {
    { 0, 0, "こんなのバグってる内に入らないよ！\0模様だよ、模様！" },
};

ccEvMsgData pcMsg4_07[1] = {
    { 0, 0, "人が増えると\0ますますおもしろくなるぞぉぉっ！" },
};

ccEvMsgData pcMsg4_17[2] = {
    { 1, 0, "この間、リアルでミコさんだって子と\0オフ会したんだよ…" },
    { 0, 0, "ごめん、オレが間違ってた！" },
};

ccEvMsgData pcMsg4_27[1] = {
    { 0, 0, "お願いだからオレに「もじゃ」って言うの\0だけはやめてくれよ！\0オレだって気にしてるんだからさ！" },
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
    { 256, 0, "………………………" },
};

ccEvMsgData pcMsg5_10[1] = {
    { 0, 0, "…………………あ……また……………………\0すごく…重くなって…………きま…し…た…\0………また…………あとで……ね……………" },
};

ccEvMsgData pcMsg5_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg5_01[3] = {
    { 1, 0, "………………………" },
    { 1, 0, "………………………" },
    { 0, 0, "……すみません……回線が重くて\0\0" },
};

ccEvMsgData pcMsg5_11[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "……おかしいなぁ……ブロードバンドなのに" },
};

ccEvMsgData pcMsg5_21[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "……なに…か……御用…です…か…？\0…あ…ごめんな…さい……落ちそう…\0………また…今度……%N%O" },
};

ccEvMsgData pcMsg5_02[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "……わたし……回線重いので……\0……あまり……話しかけない……\0ほうが……いいですよ" },
};

ccEvMsgData pcMsg5_12[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "……えっと……あれ……？\0……私、見えて…ます……？\0……重くて……処理が…追いつか…ない" },
};

ccEvMsgData pcMsg5_22[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "………PING……３０００……って……\0……どういう……こと……%F" },
};

ccEvMsgData pcMsg5_03[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "……サーバーダウン？……\0わたしなんか………毎日ですよ…\0……ははははは（弱笑）" },
};

ccEvMsgData pcMsg5_13[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "……あ……すみ…ません……\0……フリーズ…して…再起動…\0…してま…した…%7" },
};

ccEvMsgData pcMsg5_23[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "…普通…に…歩いている……ように…\0見えます…か？……私には…ワープ……\0…してる……ように…しか…見えません…" },
};

ccEvMsgData pcMsg5_04[3] = {
    { 1, 0, "………………………" },
    { 1, 0, "………………………" },
    { 0, 0, "…Λサーバが……開きました\0………そのメール受信するのに\0……２０分……かかりました…" },
};

ccEvMsgData pcMsg5_14[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "...Λ server...is open...\0...took me...20 mins...\0......to get that...mail..." },
};

ccEvMsgData pcMsg5_24[3] = {
    { 1, 0, "........." },
    { 1, 0, "........." },
    { 0, 0, "...Λ server...is open...\0...took me...20 mins...\0......to get that...mail..." },
};

ccEvMsgData pcMsg5_05[1] = {
    { 0, 0, "…なんか………大変ですね" },
};

ccEvMsgData pcMsg5_15[1] = {
    { 0, 0, "...kind of...crazy..." },
};

ccEvMsgData pcMsg5_25[1] = {
    { 0, 0, "...kind of...crazy..." },
};

ccEvMsgData pcMsg5_06[1] = {
    { 0, 0, "……ハッカーは………怖いです" },
};

ccEvMsgData pcMsg5_16[1] = {
    { 0, 0, "……ウチ…ただでさえ……重いから…\0…ウィルス……ダウンロード…する前に…\0…回線…切れちゃうん…じゃ…ないかな…" },
};

ccEvMsgData pcMsg5_26[1] = {
    { 0, 0, "……ハッカーは……いい回線…\0…使ってるんだ…ろうなぁ……" },
};

ccEvMsgData pcMsg5_07[1] = {
    { 0, 0, "今まで会話もまともにできなかったのに\0なんだか、もう、重くないんです！\0ホントはこんなに快適だったんですねーっ" },
};

ccEvMsgData pcMsg5_17[1] = {
    { 0, 0, "ゲームばかりしてたら体力落ちてきたので\0鉄アレイ買ってきたんですけど…\0１０ｋｇはちょっと重すぎたかなぁ%6" },
};

ccEvMsgData pcMsg5_27[2] = {
    { 1, 0, "………………………" },
    { 0, 0, "…あ、直った\0んー、たまに重くなるときがあるけど\0それでも前に比べたらスイスイです%5" },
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
    { 256, 0, "おはよう！\0調子はどう？" },
};

ccEvMsgData pcMsg6_10[1] = {
    { 0, 0, "…っと！\0牛若からのメールだ%5\0そういうわけでまたな！" },
};

ccEvMsgData pcMsg6_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg6_01[1] = {
    { 0, 0, "重斧使いって動き鈍いよなぁ！\0俺、双剣士にすれば良かったなー" },
};

ccEvMsgData pcMsg6_11[1] = {
    { 0, 0, "考えてみれば弁慶って斧じゃなくて槍使い\0だよな…。　キャラクター作り直しちゃおう\0かなぁ…" },
};

ccEvMsgData pcMsg6_21[1] = {
    { 0, 0, "その武器、俺にくれ…ないよな%M\0ほら、一応弁慶だからさ\0武器集めてるんだよな（笑）" },
};

ccEvMsgData pcMsg6_02[1] = {
    { 0, 0, "重斧使いって動き鈍いよなぁ！\0俺、双剣士にすれば良かったなー" },
};

ccEvMsgData pcMsg6_12[1] = {
    { 0, 0, "あー、俺も牛若のように華麗に舞いたい！" },
};

ccEvMsgData pcMsg6_22[1] = {
    { 0, 0, "色んな人が面白がって武器をくれるんだ\0けどさ、どれも二束三文にしかならない\0武器ばっかりなんだよナ…" },
};

ccEvMsgData pcMsg6_03[2] = {
    { 1, 0, "物理系のスキルってゴースト系に\0全然効かねーんだもんなー" },
    { 0, 0, "魔法系スキルを揃えておけば良かったよ" },
};

ccEvMsgData pcMsg6_13[1] = {
    { 0, 0, "さっきハヤテさんと話してたんだけどさー\0重斧使いがよかったなんて言うから驚い\0ちゃったよ。確かに力はあるけどさ…" },
};

ccEvMsgData pcMsg6_23[1] = {
    { 0, 0, "宝箱からいい武器でたんだけど、武器の\0持ちすぎで泣く泣くあきらめたよ…\0妖精のあずかり屋に預けとくんだった…" },
};

ccEvMsgData pcMsg6_04[2] = {
    { 1, 0, "いくら『体』の耐性が高くっても\0チャームやスリープは防げないもんなあ" },
    { 0, 0, "もっと『心』の耐性が上がるといいなあ" },
};

ccEvMsgData pcMsg6_14[2] = {
    { 1, 0, "High \"Body\" tolerance can't\0defend against sleep and charm..." },
    { 0, 0, "Just wish my \"Spirit\" tolerance\0will go up..." },
};

ccEvMsgData pcMsg6_24[2] = {
    { 1, 0, "High \"Body\" tolerance can't\0defend against sleep and charm..." },
    { 0, 0, "Just wish my \"Spirit\" tolerance\0will go up..." },
};

ccEvMsgData pcMsg6_05[2] = {
    { 1, 0, "せっかく『火』の属性の装備を\0固めたっていうのに、" },
    { 0, 0, "ダライゴンには\0まるで効かなかったなあ…\0今度は『水』の属性上げてみるかな？" },
};

ccEvMsgData pcMsg6_15[2] = {
    { 1, 0, "I got all \"Fire\" Element armor,\0" },
    { 0, 0, "but it was useless against the\0Dalaigon...maybe I'll increase\0\"Water\" Element this time..." },
};

ccEvMsgData pcMsg6_25[2] = {
    { 1, 0, "I got all \"Fire\" Element armor,\0" },
    { 0, 0, "but it was useless against the\0Dalaigon...maybe I'll increase\0\"Water\" Element this time..." },
};

ccEvMsgData pcMsg6_06[2] = {
    { 1, 0, "攻撃系のスキルを揃えて冒険に出たら\0仲間の回復もできなくて結局リタイア…" },
    { 0, 0, "やっぱり回復スキルは重要だよな\0\0" },
};

ccEvMsgData pcMsg6_16[2] = {
    { 1, 0, "…しかし、牛若のヤツ遅いなぁ\0待ち合わせしてるんだけどなかなか\0来なくってさ…何やってんだか…" },
    { 0, 0, "まさか、この光景にビビってんじゃねぇ\0だろうな…？　これくらいでビビってちゃ\0この弁慶のライバルはつとまらねぇぞ！" },
};

ccEvMsgData pcMsg6_26[2] = {
    { 1, 0, "本物の弁慶さながら武器集めてるんだけど\0街がヤバい感じになってから随分色んな人が\0気前よく武器をくれるようになったよ" },
    { 0, 0, "変な噂も流れてるし、みんなこれを機に引退\0すんのかなぁ…　ま、それはともかく\0あと少しで１００本なんだ！　へへへ…" },
};

ccEvMsgData pcMsg6_07[1] = {
    { 0, 0, "重剣士って動き鈍いけど\0そこが頼もしくていいんだよなあ" },
};

ccEvMsgData pcMsg6_17[1] = {
    { 0, 0, "ふふ…力の弁慶、技の牛若！\0お前さんのところの蒼天、蒼海にだって\0引けは取らねぇぜ！" },
};

ccEvMsgData pcMsg6_27[1] = {
    { 0, 0, "そうそう、ようやく武器集め１００本達成！\0…したのはいいんだけど、荷物も預かり所も\0いっぱいで…どうしたもんかな、これ？" },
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
    { 256, 0, "こんばんは\0調子はどうですか？" },
};

ccEvMsgData pcMsg7_10[1] = {
    { 0, 0, "…ん？　…どこかで助けを呼ぶ声が…！\0美少女剣士ハヤテ、今行くわよ～！\0あ、話はまたあとで～%5" },
};

ccEvMsgData pcMsg7_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg7_01[1] = {
    { 0, 0, "双剣士って非力だと思いません？\0あーぁ、重斧使いにすれば良かった…" },
};

ccEvMsgData pcMsg7_11[1] = {
    { 0, 0, "カッコよく登場するにはもっともっと強く\0ならなきゃなぁ…" },
};

ccEvMsgData pcMsg7_21[1] = {
    { 0, 0, "…と思ったら持ってたわ（笑）\0お互いもっと強い武器欲しいよねぇ…\0" },
};

ccEvMsgData pcMsg7_02[1] = {
    { 0, 0, "双剣士って非力だと思いません？\0あーぁ、重斧使いにすれば良かった…" },
};

ccEvMsgData pcMsg7_12[1] = {
    { 0, 0, "このゲームにビームはないですよね…\0ハヤテスラッシュにするべきかな？\0あ、わりとカッコイイかも！" },
};

ccEvMsgData pcMsg7_22[1] = {
    { 0, 0, "その双剣、どこにあったの？\0私も行ってくるわ（笑）" },
};

ccEvMsgData pcMsg7_03[2] = {
    { 1, 0, "魔法系のスキルってゴーレム系に効き\0にくいんですよねえ…" },
    { 0, 0, "物理系スキルを揃えれば良かった\0\0" },
};

ccEvMsgData pcMsg7_13[1] = {
    { 0, 0, "さっき弁慶さんと話してたら、お互いの職業\0をうらやましく思ってて笑っちゃいました\0%5　確かに双剣士、素早いけど…" },
};

ccEvMsgData pcMsg7_23[1] = {
    { 0, 0, "ええーっ！\0どうしたら短期間でそんなにたくさんの武器\0手に入れられるのよぉ～？" },
};

ccEvMsgData pcMsg7_04[2] = {
    { 1, 0, "『心』の耐性が高いとはいえ\0毒や麻痺を防ぐ事はできないんですね" },
    { 0, 0, "ああ『体』の耐性を上げるには\0どうすればいいんでしょ…？" },
};

ccEvMsgData pcMsg7_14[2] = {
    { 1, 0, "Even with high spirit tolerance,\0I'm still wide open to poison and\0paralysis." },
    { 0, 0, "Argh! What should I do to\0increase body tolerance?" },
};

ccEvMsgData pcMsg7_24[2] = {
    { 1, 0, "Even with high spirit tolerance,\0I'm still wide open to poison and\0paralysis." },
    { 0, 0, "Argh! What should I do to\0increase body tolerance?" },
};

ccEvMsgData pcMsg7_05[2] = {
    { 1, 0, "なんてことだ！\0『水』の属性の装備で固めた私の攻撃が" },
    { 0, 0, "ハイドロサウルスには\0まるで効かないじゃないですか…\0『火』属性を上げてリベンジしてみます" },
};

ccEvMsgData pcMsg7_15[2] = {
    { 1, 0, "Damn!!\0Attacks with skills from \"Water\"\0Element armors were useless..." },
    { 0, 0, "...against the Hydrosaurus!\0I'm going back with \"Fire\"\0Element for revenge." },
};

ccEvMsgData pcMsg7_25[2] = {
    { 1, 0, "Damn!!\0Attacks with skills from \"Water\"\0Element armors were useless..." },
    { 0, 0, "...against the Hydrosaurus!\0I'm going back with \"Fire\"\0Element for revenge." },
};

ccEvMsgData pcMsg7_06[2] = {
    { 1, 0, "回復スキルは充実していたんですけど、\0ザコ敵に取り囲まれて全滅させられ\0ちゃいました…%N" },
    { 0, 0, "やっぱり敵を一気に吹き飛ばす\0攻撃スキルも大事ですねぇ…" },
};

ccEvMsgData pcMsg7_16[1] = {
    { 0, 0, "うなる双剣～必殺～ハヤテジャスティス～\0とってもキュートな美少女剣士ハヤテ～\0「正義の為なら悪もなす☆」" },
};

ccEvMsgData pcMsg7_26[2] = {
    { 1, 0, "ちょっと待って！\0その双剣、はじめて見た！" },
    { 0, 0, "キミって本当に色んな双剣\0手に入れてくるよね～！　感心するわ…\0おさがりでいいからちょうだいよ（笑）" },
};

ccEvMsgData pcMsg7_07[1] = {
    { 0, 0, "双剣士って非力ですけど\0素早くてかっこいいですよね" },
};

ccEvMsgData pcMsg7_17[2] = {
    { 1, 0, "そういえば、最近結構正義の味方っぷり\0が板についてきたんですよ！\0美少女剣士ハヤテ見参！　…って%5" },
    { 0, 0, "ソロはもう十分やったから…\0次は戦隊モノ…かな？　当然、私が赤！\0熱血正義ハヤテンジャー！" },
};

ccEvMsgData pcMsg7_27[2] = {
    { 1, 0, "ねえねえ、それってもしかして\0最強クラスの双剣なんじゃないの？\0ホンット、キミってスゴいね～！" },
    { 0, 0, "…あっ、ごめんなさい！\0私、興奮するとタメ口になっちゃうんです\0よ%6　てへへ" },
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
    { 256, 0, "おっはー" },
};

ccEvMsgData pcMsg8_10[1] = {
    { 0, 0, "キミも好きだな、業界まる秘話（笑）\0またギガネット経由でチーホイから仕入れ\0とくからまっててよ！　もち、マブネタ" },
};

ccEvMsgData pcMsg8_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg8_01[2] = {
    { 1, 0, "ヤッパＷ３が、トバシてるとチガウ\0もんだね？　パッチ当てても、\0その辺直らねーと思ったんだけど" },
    { 0, 0, "割と何とかなるもんだ、やるじゃんＣＣ。" },
};

ccEvMsgData pcMsg8_11[1] = {
    { 0, 0, "つうか、あれマジ本気キター！\0「きらめきダイアリー」のしらみチャン\0オレ的１００ＨＩＴコンボ" },
};

ccEvMsgData pcMsg8_21[1] = {
    { 0, 0, "次の大臣、総理がかなりフューチャーしてた\0から間違いなく葱間だろうけど、ヤツに\0ＧＤＣ問題がどうにかできるかは疑問だね" },
};

ccEvMsgData pcMsg8_02[2] = {
    { 1, 0, "蒼天と蒼海\0ホラΣのオカマが張り合ってた奴" },
    { 0, 0, "なんかテンパってるって話。\0いや、マル帝経由だから当てにならんけど" },
};

ccEvMsgData pcMsg8_12[2] = {
    { 1, 0, "ゲー通見た？　あれマジ本気ヤバいよ\0だからＢＱ世代は嫌いなんだよ\0" },
    { 0, 0, "チョーシこいて光放ちまくってるから、\0こういうことになんだよ" },
};

ccEvMsgData pcMsg8_22[1] = {
    { 0, 0, "上等電器の雅社長、また狙われたぽいよ\0そりゃそうだよ、ＳＰついてるとはいっても\0常に一億持って出歩きゃ、猫でも襲うっての" },
};

ccEvMsgData pcMsg8_03[1] = {
    { 0, 0, "この前のアレ。\0メンテの連中バックれたって話よ" },
};

ccEvMsgData pcMsg8_13[1] = {
    { 0, 0, "しらみチャン抱き枕マジ本気萌える\0つうか、オクパラが手がけたヤツだから\0ハロオクでもかなりの金額いってるし" },
};

ccEvMsgData pcMsg8_23[1] = {
    { 0, 0, "コボルトおばちゃま、当年きって９５歳\0だっていうけどマジ見えねぇ…。ヤッパ\0マーブル製薬との癒着ってマジくさいね" },
};

ccEvMsgData pcMsg8_04[2] = {
    { 1, 0, "Λが開いたって事は、ＮＥＬ諦めたのかな？\0だって、発売まで２ヶ月あるじゃん" },
    { 0, 0, "いくらＰＡと仲がいいったって、Ｊオンリー\0でフライングはねえよなあ？" },
};

ccEvMsgData pcMsg8_14[2] = {
    { 1, 0, "If Λ is open, that must mean they\0tightened up on the NEL. Hey, it\0goes on sale in 2 months." },
    { 0, 0, "No matter how well you know PA,\0they wouldn't start early with a\0J Only, would they?" },
};

ccEvMsgData pcMsg8_24[2] = {
    { 1, 0, "If Λ is open, that must mean they\0tightened up on the NEL. Hey, it\0goes on sale in 2 months." },
    { 0, 0, "No matter how well you know PA,\0they wouldn't start early with a\0J Only, would they?" },
};

ccEvMsgData pcMsg8_05[2] = {
    { 1, 0, "なんか、ＣＣ社の背広連中ヤバイらしいよ\0まあ、半分以上Ｗ側のアレだろ？" },
    { 0, 0, "白バッジと相性悪いんだよね。\0２・３人飛ばされるねコリャ…" },
};

ccEvMsgData pcMsg8_15[2] = {
    { 1, 0, "It's like, there's some spooky\0folks behind CC Corp., but aren't\0more than half with W anyway?" },
    { 0, 0, "They don't mix very good with\0'white badges'. I bet 2 or 3 got\0the hook..." },
};

ccEvMsgData pcMsg8_25[2] = {
    { 1, 0, "It's like, there's some spooky\0folks behind CC Corp., but aren't\0more than half with W anyway?" },
    { 0, 0, "They don't mix very good with\0'white badges'. I bet 2 or 3 got\0the hook..." },
};

ccEvMsgData pcMsg8_06[2] = {
    { 1, 0, "セキュリティ連中、泣いてるよな？\0ＰＤもアイスも全滅じゃねぇ…？\0" },
    { 0, 0, "ファイヤーウォールとか言ってた頃を\0懐かしがってたりして…" },
};

ccEvMsgData pcMsg8_16[1] = {
    { 0, 0, "「きらめきダイアリー」とりあえず全クリ\0しらみチャン攻略するにはメグのイベントの\0あと、１７時に学校でサンバすればＯＫ！" },
};

ccEvMsgData pcMsg8_26[1] = {
    { 0, 0, "椎茸林檎のほくろ、マジ本気娘に移植\0したらしいよ…。さすが歌舞伎座の女帝！\0蜜柑ちゃん、超ハゲシク萌え！　ほくろ！" },
};

ccEvMsgData pcMsg8_07[1] = {
    { 0, 0, "結局、フラクト合併しちゃったな？\0そう思ってたんよ…" },
};

ccEvMsgData pcMsg8_17[2] = {
    { 1, 0, "ゲー通見た？　マジ本気キタ！！\0「きらめきダイアリー２」！\0新キャラのひじきチャン萌え～！" },
    { 0, 0, "ハロオクでしらみチャン抱き枕も２０万\0いったらしいし、今年もきらめきイン\0マイハート決定？" },
};

ccEvMsgData pcMsg8_27[1] = {
    { 0, 0, "猫柳徹子、最近ますますタマネギ頭が\0大きくなっていってると思ったら、どうも\0本当のタマネギを移植したらしい" },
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
    { 256, 0, "調子はいかがですか？" },
};

ccEvMsgData pcMsg9_10[1] = {
    { 0, 0, "…わわっ！　お話してる間に簡易メールが\0たくさんたまっちゃってる！！\0ごめんなさい、ちょっと片付けますね%M" },
};

ccEvMsgData pcMsg9_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg9_01[1] = {
    { 0, 0, "少し前にこのゲーム始めて\0ようやく慣れてきたところです" },
};

ccEvMsgData pcMsg9_11[1] = {
    { 0, 0, "友達１００人できるといいな%H" },
};

ccEvMsgData pcMsg9_21[1] = {
    { 0, 0, "なんだかウチの親族間で争いが\0絶えないんですよねー\0みんな仲良くしたらいいのに…" },
};

ccEvMsgData pcMsg9_02[2] = {
    { 1, 0, "前にオルカと歩いてませんでしたか？" },
    { 0, 0, "すごいですね、あんな有名人と\0知り合いなんて" },
};

ccEvMsgData pcMsg9_12[2] = {
    { 1, 0, "あ、あの…オルカさんとお知り合いって\0ことはもしかしてバルムンク様とも\0お知り合いなんでしょうか？" },
    { 0, 0, "だとしたら、紹介していただきたいなー\0…なーんて%G" },
};

ccEvMsgData pcMsg9_22[2] = {
    { 1, 0, "私、なんだかイトコの子に嫌われてる\0みたいなんです…悲しいな%N" },
    { 0, 0, "でも私は自分の信念を曲げません！\0絶対仲良くなってやるー！" },
};

ccEvMsgData pcMsg9_03[1] = {
    { 0, 0, "この間は、突然ゲームが落ちましたね\0大丈夫でしたか？" },
};

ccEvMsgData pcMsg9_13[1] = {
    { 0, 0, "今のとこフレンドリスト、３８人です！\0あと６２人！　ガンバるぞ～！" },
};

ccEvMsgData pcMsg9_23[1] = {
    { 0, 0, "ゲームが落ちたのって、あとで知りました\0その時ってちょうど友達と電話してたから…\0友達に感謝っ！　エヘヘ%H" },
};

ccEvMsgData pcMsg9_04[1] = {
    { 0, 0, "Λサーバーが復帰して\0本当に良かったですね" },
};

ccEvMsgData pcMsg9_14[1] = {
    { 0, 0, "Isn't is great that Λ server\0is back online?" },
};

ccEvMsgData pcMsg9_24[1] = {
    { 0, 0, "Isn't is great that Λ server\0is back online?" },
};

ccEvMsgData pcMsg9_05[1] = {
    { 0, 0, "一応来ましたけど\0サーバーの様子が悪いし\0冒険は止めておこうかな…" },
};

ccEvMsgData pcMsg9_15[1] = {
    { 0, 0, "I came, but the server's messed\0up so I don't think I’ll go to\0any areas..." },
};

ccEvMsgData pcMsg9_25[1] = {
    { 0, 0, "I came, but the server's messed\0up so I don't think I’ll go to\0any areas..." },
};

ccEvMsgData pcMsg9_06[1] = {
    { 0, 0, "ハッカーもひどい事しますね。\0ウィルスをばらまくなんて…" },
};

ccEvMsgData pcMsg9_16[2] = {
    { 1, 0, "友達１００人計画～！\0フレンドリスト７０人突破しました！\0あと３０人で１００人！" },
    { 0, 0, "プレイヤー減ってきたけどできるかな…" },
};

ccEvMsgData pcMsg9_26[2] = {
    { 1, 0, "イトコのパソコンがウィルスに感染した\0らしいんです…。嫌われてると思ってた\0から頼ってくれるのはうれしいんだけど…" },
    { 0, 0, "私、パソコンって「ＴＨＥ　ＷＯＲＬＤ」\0しか触ったことないんです！\0ど、どうしよう～…？！" },
};

ccEvMsgData pcMsg9_07[1] = {
    { 0, 0, "最近はサーバーの調子もいいみたいで\0なんだかホッとしますね" },
};

ccEvMsgData pcMsg9_17[2] = {
    { 1, 0, "友達１００人計画～！\0とうとう友達１００人できました！\0やったぁ～！！" },
    { 0, 0, "でも１００人もいると、その分\0簡易メールもたくさん来るわけで…\0返信だけで１日終わっちゃいます…%M" },
};

ccEvMsgData pcMsg9_27[2] = {
    { 1, 0, "相方にパソコン教えてもらって、壊れてた\0いとこのパソコン、なんとか直すことが\0できました！" },
    { 0, 0, "いとこに嫌われてると思ってたんですけど、\0そう思ってたのは私だけみたい…%M\0よかったぁ%5\0\0" },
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
    { 256, 0, "おはよっス！" },
};

ccEvMsgData pcMsg10_10[1] = {
    { 0, 0, "おっと…これ以上の会話はマッポに聴かれ\0かねませんや…すいやせんがオレっちは\0失礼いたしやす！　また連絡するッス！" },
};

ccEvMsgData pcMsg10_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg10_01[1] = {
    { 0, 0, "あなたのＰＣってカッコイイっスね！" },
};

ccEvMsgData pcMsg10_11[1] = {
    { 0, 0, "ゲームといえど、シャバの世界は気持ち\0いいっスね～。いやぁ、うっかりヘタ打っ\0ちまって…%6" },
};

ccEvMsgData pcMsg10_21[1] = {
    { 0, 0, "オレっちにとって、カッコイイ人はみ～んな\0おやビンなんス。おやビン！" },
};

ccEvMsgData pcMsg10_02[2] = {
    { 1, 0, "前にイカス２人組みのＰＣを見たっス\0たしか『フィアナの末裔』って\0呼ばれてるんスよね…" },
    { 0, 0, "また会いたいっス" },
};

ccEvMsgData pcMsg10_12[1] = {
    { 0, 0, "音声入力はありがたいっズね～\0えんこ飛ばしちまったもんで、キーボード\0だと打ちにくくていけねぇっス！" },
};

ccEvMsgData pcMsg10_22[1] = {
    { 0, 0, "おやビン、殺って殺られてケジメをつける\0…それが命の裏盃っス！　それがワシらの\0“任気の絆”っス%F" },
};

ccEvMsgData pcMsg10_03[1] = {
    { 0, 0, "なんか大変な事があったみたいっスね" },
};

ccEvMsgData pcMsg10_13[1] = {
    { 0, 0, "何か金になるいいシノギはないですかね～" },
};

ccEvMsgData pcMsg10_23[1] = {
    { 0, 0, "おやビン、「ＴＨＥ　ＷＯＲＬＤ」にはドスや\0ハジキはないんっスかねー？" },
};

ccEvMsgData pcMsg10_04[1] = {
    { 0, 0, "さっき全滅したっス\0Λサーバーで冒険するのは、\0まだ早すぎたみたいっスぅぅぅ（涙）" },
};

ccEvMsgData pcMsg10_14[1] = {
    { 0, 0, "I just got obliterated.\0Λ server is a little too strong\0for me... (TT) " },
};

ccEvMsgData pcMsg10_24[1] = {
    { 0, 0, "I just got obliterated.\0Λ server is a little too strong\0for me... (TT) " },
};

ccEvMsgData pcMsg10_05[1] = {
    { 0, 0, "こんなにトラブルが続くなんて\0なんだか裏切られた気持ちっス…\0このゲーム好きだったのに" },
};

ccEvMsgData pcMsg10_15[1] = {
    { 0, 0, "I feel kind of betrayed with\0all these problems....\0I used to like this game." },
};

ccEvMsgData pcMsg10_25[1] = {
    { 0, 0, "I feel kind of betrayed with\0all these problems....\0I used to like this game." },
};

ccEvMsgData pcMsg10_06[1] = {
    { 0, 0, "Ωサーバーなんて復旧のめども\0たってないらしいっスよ\0なんでこんな事に…" },
};

ccEvMsgData pcMsg10_16[1] = {
    { 0, 0, "しかし、こんなにおかしくなっちまったのが\0ウィルスのせいだってぇのはマブネタなんス\0かねぇ？" },
};

ccEvMsgData pcMsg10_26[1] = {
    { 0, 0, "チキショウ、ハッカーの野郎ども！！\0おやビンが一言いってくだされば、このＡ吉\0命に替えてもヤツらのタマ取ってきまさぁ！" },
};

ccEvMsgData pcMsg10_07[1] = {
    { 0, 0, "あなたのＰＣって、カッコイイっスね！\0…あっデジャヴュっ……" },
};

ccEvMsgData pcMsg10_17[2] = {
    { 1, 0, "今、リアルの外ではマッポが\0手ぐすねひいてオレっちを待ってやす…\0へっ、またヘタ打っちまった…" },
    { 0, 0, "次は７年後か…\0その頃は「ＴＨＥ　ＷＯＲＬＤ」は\0どうなってんスかねぇ…？" },
};

ccEvMsgData pcMsg10_27[1] = {
    { 0, 0, "今度、シャバに戻れたときにはオレっちと\0オフで会ってくださいよ、おやビン！" },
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
    { 256, 0, "なんかなー" },
};

ccEvMsgData pcMsg11_10[1] = {
    { 0, 0, "なぁによ～…あんたちょっとしつこくない？\0アタシ、こう見えても忙しいんだから！\0またあとでね！" },
};

ccEvMsgData pcMsg11_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg11_01[1] = {
    { 0, 0, "ここのタウンって品揃えがいまいちだよね" },
};

ccEvMsgData pcMsg11_11[1] = {
    { 0, 0, "超ウザいヤツいなくない？\0確かユッキーとかいうヤツ\0なにアイツ？　オニムカつく%B" },
};

ccEvMsgData pcMsg11_21[1] = {
    { 0, 0, "学校で超ムカつく先生がいるわけ\0何かと正座させたがるヤツ\0そんなにしたいなら自分でしろっての" },
};

ccEvMsgData pcMsg11_02[1] = {
    { 0, 0, "ここのタウンって品揃えがいまいちだよね" },
};

ccEvMsgData pcMsg11_12[1] = {
    { 0, 0, "Ａ吉っての、ヤクザっぽいこと言ってる\0けど、なんかウソっぽくない？\0絶対、中坊だよ。あれ。" },
};

ccEvMsgData pcMsg11_22[1] = {
    { 0, 0, "何か知らないヤツから告白されたんだ\0けど、かなりヤバい顔してるわけ！\0あれだけは勘弁して！" },
};

ccEvMsgData pcMsg11_03[1] = {
    { 0, 0, "このザ・ワールドって、すぐサーバーが\0落ちるんだよね" },
};

ccEvMsgData pcMsg11_13[1] = {
    { 0, 0, "幸子、マジヤバいって…。\0多分、サーバー落ちたのもアイツのせいだよ\0絶対何か憑いてるって…" },
};

ccEvMsgData pcMsg11_23[1] = {
    { 0, 0, "なんか楽しいことないかなー" },
};

ccEvMsgData pcMsg11_04[1] = {
    { 0, 0, "Λサーバーだけじゃなくって、\0他のサーバーもサクサク解放しろっつーの" },
};

ccEvMsgData pcMsg11_14[1] = {
    { 0, 0, "They should just open all of\0them and not just Λ..." },
};

ccEvMsgData pcMsg11_24[1] = {
    { 0, 0, "They should just open all of\0them and not just Λ..." },
};

ccEvMsgData pcMsg11_05[1] = {
    { 0, 0, "こんなにトラブルばっかならさぁ\0お詫びに、使用料をタダにするとか\0考えないのかねぇ…まったく" },
};

ccEvMsgData pcMsg11_15[1] = {
    { 0, 0, "I mean, you'd think they would\0hook us up with free service or\0something...really...." },
};

ccEvMsgData pcMsg11_25[1] = {
    { 0, 0, "I mean, you'd think they would\0hook us up with free service or\0something...really...." },
};

ccEvMsgData pcMsg11_06[1] = {
    { 0, 0, "ウィルスなんかまかれる前に\0セキュリティーを徹底すればいいのよ" },
};

ccEvMsgData pcMsg11_16[1] = {
    { 0, 0, "憂士ってヤツ、なんか超アヤしくねぇ？\0アイツ、マジ話してることイっちゃってる\0し、ウィルスくらい絶対作ってるよ！" },
};

ccEvMsgData pcMsg11_26[1] = {
    { 0, 0, "マジ枝毛多くてイヤんなる～！！\0アタシ、ストレートあててるからどうしても\0なっちゃうのよね。天パーつれぇー…" },
};

ccEvMsgData pcMsg11_07[1] = {
    { 0, 0, "なんだかんだ言っても\0けっこう好きなんだよね、\0このゲーム（笑）" },
};

ccEvMsgData pcMsg11_17[1] = {
    { 0, 0, "みんな話してみたらわりといいヤツだし？\0誰よ、あることないこと言いふらしてたの？\0…っつうか、アタシか（笑）" },
};

ccEvMsgData pcMsg11_27[2] = {
    { 1, 0, "この前、コクってきたヤツ、あまりに\0しつこいから遊びでつき合ってやって\0んだけど、案外いいヤツなんだよね" },
    { 0, 0, "なに？　これって“男は顔じゃない”って\0ヤツ？　うわ、ダッセぇー！\0アタシ、超ヤバイかも！" },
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
    { 256, 0, "ひまだなー" },
};

ccEvMsgData pcMsg12_10[1] = {
    { 0, 0, "…ふぅ…\0…つーことで疲れたから帰る\0じゃあね～、バイビー" },
};

ccEvMsgData pcMsg12_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg12_01[1] = {
    { 0, 0, "眠みぃ…、そろそろ帰ろっかなぁ……" },
};

ccEvMsgData pcMsg12_11[1] = {
    { 0, 0, "「すみすみナイト」ってラジオ知ってる…？\0す～み～す～み～！" },
};

ccEvMsgData pcMsg12_21[1] = {
    { 0, 0, "あああ…\0あの曲が頭に染み付いて離れねぇ…" },
};

ccEvMsgData pcMsg12_02[1] = {
    { 0, 0, "眠みぃ…、そろそろ帰ろっかなぁ……" },
};

ccEvMsgData pcMsg12_12[2] = {
    { 1, 0, "この前、ラジオで初めて\0俺のハガキが読まれたんだ…\0ますみんのカワイイ声で…！！" },
    { 0, 0, "す～み～す～み～！！　いヤッホー！" },
};

ccEvMsgData pcMsg12_22[1] = {
    { 0, 0, "ホラ、何だっけ…この曲？\0アレだよ、アレ\0ここまで出かかってるのになぁ…" },
};

ccEvMsgData pcMsg12_03[1] = {
    { 0, 0, "おなかすいたなー\0ぼちぼち帰ろっかなぁ…" },
};

ccEvMsgData pcMsg12_13[1] = {
    { 0, 0, "ラジオがもうじき始まるので私はそろそろ\0失敬させていただくよ…？\0す～み～す～み～！" },
};

ccEvMsgData pcMsg12_23[1] = {
    { 0, 0, "あー、思い出した！　この曲！\0ホラ、円楽とか出てくる…\0ああ…タイトルが思い出せない…" },
};

ccEvMsgData pcMsg12_04[1] = {
    { 0, 0, "だりぃ……\0そろそろ帰ろっかなぁ…" },
};

ccEvMsgData pcMsg12_14[1] = {
    { 0, 0, "Damn...\0Think it's time to log off..." },
};

ccEvMsgData pcMsg12_24[1] = {
    { 0, 0, "Damn...\0Think it's time to log off..." },
};

ccEvMsgData pcMsg12_05[1] = {
    { 0, 0, "なーんかサーバ不安定だし…\0そろそろ帰ろっかなぁ…" },
};

ccEvMsgData pcMsg12_15[1] = {
    { 0, 0, "Servers are flaky...\0Thinking about logging out..." },
};

ccEvMsgData pcMsg12_25[1] = {
    { 0, 0, "Servers are flaky...\0Thinking about logging out..." },
};

ccEvMsgData pcMsg12_06[1] = {
    { 0, 0, "トラブルの原因がわかって\0ほっとしたよ\0つーことで帰ろっかなぁ" },
};

ccEvMsgData pcMsg12_16[2] = {
    { 1, 0, "そうだ、こんなときはラジオに投稿すべく\0ハガキでも書こうかな？　これでも月産\0５０枚ペースで出してるんだよ…" },
    { 0, 0, "ほとんど読まれないけど…" },
};

ccEvMsgData pcMsg12_26[2] = {
    { 1, 0, "…てゆーか、そろそろバイトでもしないと\0お金が底つきそうだよ…" },
    { 0, 0, "毎日カップメンってのも飽きてきたし…\0アカウント料も払わなきゃいけないしなー…" },
};

ccEvMsgData pcMsg12_07[1] = {
    { 0, 0, "そろそろ帰ろっかな…\0あ～でも、なんかやめらんない…" },
};

ccEvMsgData pcMsg12_17[2] = {
    { 1, 0, "…そもそもなんでこう、ひまなんだろう…\0理由を考えて打開策を編み出さねば…\0…え～と…まずは…" },
    { 0, 0, "仕事がない…だから、お金がない…\0オマケに彼女に逃げられ、友達もいない…\0うう…なんだか悲しくなってきた…" },
};

ccEvMsgData pcMsg12_27[2] = {
    { 1, 0, "…はらへった…\0バイト決まらないからお金も入らなくて…\0アカウント料どころか食費もないよ…" },
    { 0, 0, "「ＴＨＥ　ＷＯＲＬＤ」で稼いだＧＰが\0リアルマネーになったらなぁ…" },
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
    { 256, 0, "うーん、気になるなあ…" },
};

ccEvMsgData pcMsg13_10[1] = {
    { 0, 0, "世の中わかんないことだらけ！\0なんでだなんでだろう♪" },
};

ccEvMsgData pcMsg13_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg13_01[1] = {
    { 0, 0, "何時に来ても人がいる…\0みんな何してる人だろ？" },
};

ccEvMsgData pcMsg13_11[1] = {
    { 0, 0, "たくさん敵と戦ってるのに\0レベル上がらないのなんでだろう？" },
};

ccEvMsgData pcMsg13_21[1] = {
    { 0, 0, "この街の川、昔は船が行き来してたのに\0今はしないのってなんでだろう？" },
};

ccEvMsgData pcMsg13_02[1] = {
    { 0, 0, "蒼海のオルカ…\0最近見かけないけど、\0どうしたんだろう？" },
};

ccEvMsgData pcMsg13_12[1] = {
    { 0, 0, "朝の８時にゲームをはじめて\0気がついたらまた朝の８時だったの\0なんでだろう？" },
};

ccEvMsgData pcMsg13_22[1] = {
    { 0, 0, "蒼天のバルムンクの腕のビラビラは\0やっぱりエルメス＝プレズリーがモデル\0なんだろうか？" },
};

ccEvMsgData pcMsg13_03[1] = {
    { 0, 0, "サーバー落ちて間もないってのに\0なんでこんなに人がいるんだろう…？" },
};

ccEvMsgData pcMsg13_13[1] = {
    { 0, 0, "サーバーがトラブった日に、\0人間関係もトラブったのなんでだろう？\0" },
};

ccEvMsgData pcMsg13_23[1] = {
    { 0, 0, "プチグソはプチグソ野菜を生きたまま\0食べてるんだろうか？\0ひ、ひぃぃっ…！！" },
};

ccEvMsgData pcMsg13_04[1] = {
    { 0, 0, "Λサーバーが開通したけど\0ΣやΩサーバーはいつになることやら…" },
};

ccEvMsgData pcMsg13_14[1] = {
    { 0, 0, "They opened up Λ server, but\0when are they opening Σ and Ω?\0\0" },
};

ccEvMsgData pcMsg13_24[1] = {
    { 0, 0, "They opened up Λ server, but\0when are they opening Σ and Ω?\0\0" },
};

ccEvMsgData pcMsg13_05[1] = {
    { 0, 0, "なんでこんなにサーバートラブルが\0続くんだろ…？\0" },
};

ccEvMsgData pcMsg13_15[1] = {
    { 0, 0, "Why do they keep having server\0problems...?" },
};

ccEvMsgData pcMsg13_25[1] = {
    { 0, 0, "Why do they keep having server\0problems...?" },
};

ccEvMsgData pcMsg13_06[1] = {
    { 0, 0, "ウィルスが残ってるかもなのに…\0何でこんなに人が多いんだろ…？" },
};

ccEvMsgData pcMsg13_16[1] = {
    { 0, 0, "どうみても危険そうなのにサーバー停止\0しないのなんでだろう？" },
};

ccEvMsgData pcMsg13_26[1] = {
    { 0, 0, "背景は大変なことになってるのに、\0キャラクターはどうしてガビガビに\0ならないんだろう…？" },
};

ccEvMsgData pcMsg13_07[1] = {
    { 0, 0, "ここ最近、何かが変わったような気がする\0ザ・ワールドの中で何が起こったんだ…？" },
};

ccEvMsgData pcMsg13_17[1] = {
    { 0, 0, "なんだかモヤが晴れたように\0清々しい気分なの、なんでだろう？" },
};

ccEvMsgData pcMsg13_27[1] = {
    { 0, 0, "意識不明の原因って\0結局なんだったんだろう…？" },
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
    { 256, 0, "ねこってカワイイよね？" },
};

ccEvMsgData pcMsg14_10[1] = {
    { 0, 0, "はにゃ！　うちの食いしん坊ニャンコたちが\0お呼びだよ（笑）\0それじゃあ、またにゃ！" },
};

ccEvMsgData pcMsg14_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg14_01[1] = {
    { 0, 0, "ねこの肉球って気持ちィィィっ" },
};

ccEvMsgData pcMsg14_11[2] = {
    { 1, 0, "おいらが考えたんだ、この挨拶\0こんニャー！" },
    { 0, 0, "どうだい？\0ねこっぽくていい響きだろ…？" },
};

ccEvMsgData pcMsg14_21[1] = {
    { 0, 0, "うちの猫を紹介するよ\0トラ猫のトラ、三毛猫のミケ、ぶち猫のブチ\0そのまんまだって？　だから、いいのさ！" },
};

ccEvMsgData pcMsg14_02[1] = {
    { 0, 0, "ひなたぼっこしてる猫って\0幸せそうでいいよにゃぁ\0" },
};

ccEvMsgData pcMsg14_12[2] = {
    { 1, 0, "へなこちゃんにおいらの考案した\0猫好きたちの挨拶「こんニャー」\0を教えたら喜んで使ってくれてるよ%5" },
    { 0, 0, "変わった人だけど、ねこ好きなのかな？" },
};

ccEvMsgData pcMsg14_22[1] = {
    { 0, 0, "夜中鳴いてる猫の声って赤ん坊の泣き声\0みたいだよね。え？　気味が悪いって？\0何言ってるの、かわいいじゃない！" },
};

ccEvMsgData pcMsg14_03[1] = {
    { 0, 0, "うちの猫ねぇ、\0晩酌に付き合ってくれるんだよ。\0つまみが目当てだろうけど、なんか嬉しい" },
};

ccEvMsgData pcMsg14_13[1] = {
    { 0, 0, "最高級の猫じゃらしを買ってきたよ\0もちろん素材は猫毛１００％！\0どこまでも猫が好きさー！" },
};

ccEvMsgData pcMsg14_23[1] = {
    { 0, 0, "ネコミミって男がしちゃダメなのかなぁ？\0ネコミミして街を歩いてみたいにゃぁ" },
};

ccEvMsgData pcMsg14_04[1] = {
    { 0, 0, "飼い猫に手をかまれる…\0なんて日常茶飯事さ（笑）\0" },
};

ccEvMsgData pcMsg14_14[1] = {
    { 0, 0, "My cat always bites me...\0=)" },
};

ccEvMsgData pcMsg14_24[1] = {
    { 0, 0, "My cat always bites me...\0=)" },
};

ccEvMsgData pcMsg14_05[1] = {
    { 0, 0, "猫にネギとかタマネギ、\0食べさせちゃ駄目だよ" },
};

ccEvMsgData pcMsg14_15[1] = {
    { 0, 0, "猫好きのせいか、めちゃくちゃ猫舌なんだ…\0熱々のステーキも冷めなきゃ食べれないし…\0いくら猫好きでも猫舌はちょっとなぁ%6" },
};

ccEvMsgData pcMsg14_25[1] = {
    { 0, 0, "この間、意を決してネコミミをつけて街を\0歩いてみたんだ。カ…カ・イ・カ・ン！\0今度は尻尾もつけてやってみるにゃぁ" },
};

ccEvMsgData pcMsg14_07[1] = {
    { 0, 0, "最近、猫の言葉がなんとなく\0わかる気がする…" },
};

ccEvMsgData pcMsg14_17[2] = {
    { 1, 0, "実はこんな猫好きのおいらにも\0気になる女の子ができたんだ…%H" },
    { 0, 0, "えへへ…\0彼女とは猫の話ですごく気が合うんだ…\0誰なのかは恥ずかしいから秘密さ！" },
};

ccEvMsgData pcMsg14_27[2] = {
    { 1, 0, "ファッションリーダーの華咲あゆみの\0ネコミミファッションで、ずいぶんと\0ネコミミが一般的になってきたにゃ" },
    { 0, 0, "ネコミミ革命にゃ！\0日本全国ネコミミで溢れるがいいにゃ！！\0にゃにゃにゃにゃにゃ！" },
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
    pcMsg14_15,
    pcMsg14_25,
    pcMsg14_05,
    pcMsg14_15,
    pcMsg14_25,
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
    { 256, 0, "こんちわ！\0トレードでもしてみるかい？" },
};

ccEvMsgData pcMsg15_10[2] = {
    { 1, 0, "…て、ゲゲ！　原稿、白紙？！\0昨日、書いたつもりでいたのは\0夢の中のことだったのか～！！" },
    { 0, 0, "マズい、さすがにマズいよ！\0せめてプロットだけでも作っとかなきゃ…\0申し訳ないけど私はここらで失礼するよ！" },
};

ccEvMsgData pcMsg15_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg15_01[2] = {
    { 1, 0, "会社勤めをしている頃は、\0晩ご飯のメニューに悩んだりもしたけど、\0自宅勤務になったらなったで、" },
    { 0, 0, "昼ご飯のメニューも\0悩み事の一つになっちまった" },
};

ccEvMsgData pcMsg15_11[2] = {
    { 1, 0, "締め切りが間近に迫ってるんだよ～…\0だから本当はこんなことしてる場合じゃない\0んだけど…ないんだけど…" },
    { 0, 0, "やっちゃうんだよな\0まあ、なるようになるか…" },
};

ccEvMsgData pcMsg15_21[2] = {
    { 1, 0, "チャーハン…はこの前食ったし…\0カレーも昨日食ったしなぁ…" },
    { 0, 0, "待てよ？\0カレーチャーハンてのはどうだ？\0ヤバい、俺って天才…？" },
};

ccEvMsgData pcMsg15_02[2] = {
    { 1, 0, "在宅で仕事してんだけどさぁ\0家の前で工事はじまっちゃって\0昼は仕事になんないんだよなぁ…" },
    { 0, 0, "で、夜仕事するんだけど、\0いつ寝ればいいの？" },
};

ccEvMsgData pcMsg15_12[2] = {
    { 1, 0, "今度のクライアント、態度がデカくてさ～…\0細かいことをネチネチネチネチ…\0何様だって感じだよ" },
    { 0, 0, "いや、クライアント様なんだけどね…" },
};

ccEvMsgData pcMsg15_22[2] = {
    { 1, 0, "あ～あ…\0彼女がいればメシの心配なんかしなくても\0いいのになぁ…" },
    { 0, 0, "「玉露くん。ハイ、ア～ン♪」\0なんつったりしちゃってさあ！！\0くーッ！　ひとりもんは悲しいねぇ…%N" },
};

ccEvMsgData pcMsg15_03[1] = {
    { 0, 0, "モノモライできちゃったよぉ～" },
};

ccEvMsgData pcMsg15_13[1] = {
    { 0, 0, "よ～し\0あと１、レベルが上がったら仕事しよう…" },
};

ccEvMsgData pcMsg15_23[1] = {
    { 0, 0, "この前のカレーチャーハン、マジうまかった\0俺ってもしかしてそういう才能が…？" },
};

ccEvMsgData pcMsg15_04[1] = {
    { 0, 0, "おいしいラーメンの店教えてぇっ\0\0" },
};

ccEvMsgData pcMsg15_14[1] = {
    { 0, 0, "You know a good ramen place?" },
};

ccEvMsgData pcMsg15_24[1] = {
    { 0, 0, "You know a good ramen place?" },
};

ccEvMsgData pcMsg15_05[1] = {
    { 0, 0, "この前、とっても立派な鼻毛が抜けたんだ\0記念に取っといたんだけど、\0どっかいっちゃった……どうしよう" },
};

ccEvMsgData pcMsg15_15[1] = {
    { 0, 0, "I had this great nose-hair that\0I kept, but I lost it...\0What am I supposed to do?" },
};

ccEvMsgData pcMsg15_25[1] = {
    { 0, 0, "I had this great nose-hair that\0I kept, but I lost it...\0What am I supposed to do?" },
};

ccEvMsgData pcMsg15_06[1] = {
    { 0, 0, "出先で耳がかゆくなったときって\0めっちゃ困るよね\0" },
};

ccEvMsgData pcMsg15_16[1] = {
    { 0, 0, "「ＴＨＥ　ＷＯＲＬＤ」で遊ぶことが仕事\0だったらどんなにかいいだろうなぁ…" },
};

ccEvMsgData pcMsg15_26[1] = {
    { 0, 0, "普通の料理に飽きたから、色々混ぜ合わせて\0新メニュー作ってるんだけど結構うまいよ！\0うなぎラーメンとか最高！" },
};

ccEvMsgData pcMsg15_07[1] = {
    { 0, 0, "へへへっ、\0彼女ができましたぁ\0ここで知り合ったんだぁ" },
};

ccEvMsgData pcMsg15_17[2] = {
    { 1, 0, "…え？\0遊んでる場合じゃないんじゃないかって？\0…ああ、仕事ね" },
    { 0, 0, "…ふっふっふ！　なんと今回の仕事は\0「ＴＨＥ　ＷＯＲＬＤ」のレビューなんだ！\0いや～、仕事は忙しいなぁ！" },
};

ccEvMsgData pcMsg15_27[2] = {
    { 1, 0, "彼女がいるってシャーワセ！\0今日の晩飯どうしようか…なぁ～んて\0心配も、もうしなくていいんだよ！" },
    { 0, 0, "まだリアルで会ったことないけど…\0すごくいい子なんだよ\0いや、ホント…きっと…多分…" },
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
    { 256, 0, "おはよう！\0…いや、こんにちは、かな？" },
};

ccEvMsgData pcMsg16_10[1] = {
    { 0, 0, "…なんだか話している内に自分が\0情けなくなってきたよ…本当\0これ以上、ボロ出させないで…%N" },
};

ccEvMsgData pcMsg16_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg16_01[2] = {
    { 1, 0, "夏になると、冬のキンとした\0寒さが恋しくなり、" },
    { 0, 0, "冬になるとギランと\0照りつける太陽が恋しくなる\0ぼくってわがままかなぁ…" },
};

ccEvMsgData pcMsg16_11[2] = {
    { 1, 0, "確か大金を持ってたはずなのに\0財布の中にはいくらも残ってない…" },
    { 0, 0, "よく考えたら夢の中の話だった\0…ってことない？" },
};

ccEvMsgData pcMsg16_21[2] = {
    { 1, 0, "昼寝をして起きたら一日たってた…\0てことはあっても、\0起きたら昨日だったってことは…" },
    { 0, 0, "…ないよね" },
};

ccEvMsgData pcMsg16_02[2] = {
    { 1, 0, "冬、暖房のきいた部屋で\0こたつに入りながらアイスクリームを食べ、\0" },
    { 0, 0, "夏、冷房をガンガンかけながら\0水炊きをほおばる…\0それって贅沢かなぁ？…" },
};

ccEvMsgData pcMsg16_12[1] = {
    { 0, 0, "探しものを探していて\0部屋の中をさんざん探した挙句\0しっかり手に持ってたぼくって…" },
};

ccEvMsgData pcMsg16_22[1] = {
    { 0, 0, "先日、買い物に出かけたんだけど\0左右逆に靴はいてたよ…\0なんとかなるもんだね…" },
};

ccEvMsgData pcMsg16_03[1] = {
    { 0, 0, "ファミレスでなにを食べようか\0さんざん悩んだあげく、注文して、\0結局、何を頼んだのか忘れちゃうぼくって…" },
};

ccEvMsgData pcMsg16_13[1] = {
    { 0, 0, "朝食を食べ忘れて、昼に食べればいいや\0と思っていながら結局、一日何も食べな\0かったってことあるよね…" },
};

ccEvMsgData pcMsg16_23[2] = {
    { 1, 0, "蒸し暑い夏の夜に打ち上げられる花火\0を見上げ、凍てつく冬の日の縁側で\0舞い落ちる雪に心を馳せる…" },
    { 0, 0, "ぼくって風流だなぁ…" },
};

ccEvMsgData pcMsg16_04[1] = {
    { 0, 0, "どうしても思い出せないことがあって、\0夜も眠れなくて、昼寝しちゃう\0ことってない？" },
};

ccEvMsgData pcMsg16_14[1] = {
    { 0, 0, "You ever lost sleep trying to\0remember something and then\0slept all day?" },
};

ccEvMsgData pcMsg16_24[1] = {
    { 0, 0, "You ever lost sleep trying to\0remember something and then\0slept all day?" },
};

ccEvMsgData pcMsg16_05[1] = {
    { 0, 0, "コンタクトレンズのもう片方が\0見あたらないと思ってたら、\0片目に二枚つけてたってことってない？" },
};

ccEvMsgData pcMsg16_15[1] = {
    { 0, 0, "You ever thought you lost one\0of your contacts and then found\0you had both in one eye?" },
};

ccEvMsgData pcMsg16_25[1] = {
    { 0, 0, "You ever thought you lost one\0of your contacts and then found\0you had both in one eye?" },
};

ccEvMsgData pcMsg16_06[1] = {
    { 0, 0, "こないだ自販機であたたか～い\0オレンジジュースが出てきたよ…" },
};

ccEvMsgData pcMsg16_16[1] = {
    { 0, 0, "こないだコンビニで弁当とアイス買ったら\0２つともチンされちゃったよ…" },
};

ccEvMsgData pcMsg16_26[1] = {
    { 0, 0, "寝ぼけて歯磨きしようとして、歯ブラシを\0鼻につっこんじゃったことってない？\0いや、今すごい鼻血出てるんだけど…" },
};

ccEvMsgData pcMsg16_07[1] = {
    { 0, 0, "クリームシチューを作ろうとして、\0気づいたらカレーが出来上がってしまう事\0ってよくあるよね……ねっ、ねっ！" },
};

ccEvMsgData pcMsg16_17[1] = {
    { 0, 0, "タクシーを止めようとして手を上げたら\0道の向こう側の見知らぬオジサンから\0手を振り返されちゃったよ…" },
};

ccEvMsgData pcMsg16_27[2] = {
    { 1, 0, "キミは寝癖とかつかない方？\0いや寝起きで髪型、スゴイことになってて…\0何やらすごくうずまいてるんだけど…" },
    { 0, 0, "後頭部あたりに髪の存在を感じないのは…\0き、気のせいだよな…？" },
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
    { 256, 0, "こんにちは！\0このゲームには慣れた？" },
};

ccEvMsgData pcMsg17_10[1] = {
    { 0, 0, "…うっ\0ご、ごめん！　トイレ！\0えっと、またあとでね！" },
};

ccEvMsgData pcMsg17_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg17_01[2] = {
    { 1, 0, "ワードのランダム入力って便利だけど\0気をつけないと、ものすごくレベルの高い\0エリアに行ってしまう" },
    { 0, 0, "最初のうちはエリアレベルが指定できる\0ワードを使った方がいいかもね" },
};

ccEvMsgData pcMsg17_11[2] = {
    { 1, 0, "わたし、猫飼ってるんだけど\0もうめちゃめちゃかわいくって%5" },
    { 0, 0, "あ、ゴハンあげるの忘れてた…！\0ヒャ～！\0は、早くあげなきゃ…" },
};

ccEvMsgData pcMsg17_21[1] = {
    { 0, 0, "徹夜でプレイしてるせいか\0なんだかハイテンション！　ウヒッ\0ＡＣＥＲＯＬＡ、逝きマ～ス！" },
};

ccEvMsgData pcMsg17_02[2] = {
    { 1, 0, "ワードのランダム入力って便利だけど\0気をつけないと、ものすごくレベルの高い\0エリアに行ってしまう" },
    { 0, 0, "最初のうちはエリアレベルが指定できる\0ワードを使った方がいいかもね" },
};

ccEvMsgData pcMsg17_12[1] = {
    { 0, 0, "この前、ネコスキーさんと\0猫の話で盛り上がっちゃって…\0彼の猫好きにはかなわないです%6" },
};

ccEvMsgData pcMsg17_22[1] = {
    { 0, 0, "連続稼働時間自己ベスト更新！\0現在48時間プレイしてます！\0エヘエヘ…でももう限界かも…" },
};

ccEvMsgData pcMsg17_03[1] = {
    { 0, 0, "たまぁにさ、空に変なもん浮かんでるけど、\0アレってなんなんだろう？" },
};

ccEvMsgData pcMsg17_13[1] = {
    { 0, 0, "サーバーダウンは大丈夫だったんだけど\0その後、猫リセット食らって最悪ゥ～！\0でも、カワイーから許しちゃう！" },
};

ccEvMsgData pcMsg17_23[1] = {
    { 0, 0, "前に徹夜でプレイしたときは\0その後、ちょっとツラかったです…\0でも、「ＴＨＥ　ＷＯＲＬＤ」おもしろくって%5" },
};

ccEvMsgData pcMsg17_04[1] = {
    { 0, 0, "強い武器を使いこなしたかったら\0まずはレベルを上げないとだね" },
};

ccEvMsgData pcMsg17_14[1] = {
    { 0, 0, "If you want to use powerful\0weapons, you need to raise\0your level." },
};

ccEvMsgData pcMsg17_24[1] = {
    { 0, 0, "If you want to use powerful\0weapons, you need to raise\0your level." },
};

ccEvMsgData pcMsg17_05[1] = {
    { 0, 0, "猫リセットの被害を最小限にするには、\0こまめなセーブが一番だよ" },
};

ccEvMsgData pcMsg17_15[2] = {
    { 1, 0, "わたしんちの猫の名前教えたっけ？\0ボン＝ソワール＝フランソワちゃん%5\0エレガントな名前でしょ？" },
    { 0, 0, "生粋の日本猫なんだけど…" },
};

ccEvMsgData pcMsg17_25[1] = {
    { 0, 0, "最近、ロケット回線に切り替えたから\0すっごい快適～！\0さっすが１ＧＢ／秒！" },
};

ccEvMsgData pcMsg17_07[1] = {
    { 0, 0, "ゲームは１日１時間！\0明日からね（笑）" },
};

ccEvMsgData pcMsg17_17[2] = {
    { 1, 0, "ネコスキーさんとよく猫の話で盛り上がる\0んだけど、最近の彼なんだか変でおもしろい\0のよ～（笑）" },
    { 0, 0, "「猫が好きなら、おいらも好き？」\0とか真顔で聞くのよ（笑）\0あはは、もうおっかしい～%5" },
};

ccEvMsgData pcMsg17_27[2] = {
    { 1, 0, "噂のキャットイレ、買ってみたの！\0水洗だからすっごく衛生的！\0…って思ってたんだけど…" },
    { 0, 0, "猫って水が苦手じゃない？\0全然、使ってくれないよ～%N" },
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
    pcMsg17_15,
    pcMsg17_25,
    pcMsg17_05,
    pcMsg17_15,
    pcMsg17_25,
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
    { 256, 0, "どうも、こんにちは" },
};

ccEvMsgData pcMsg18_10[1] = {
    { 0, 0, "…うーん、新曲の詞どうしようかな～？\0なかなか韻が踏めなくってサ…\0ちっと考えるから、またな" },
};

ccEvMsgData pcMsg18_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg18_01[1] = {
    { 0, 0, "スキルの少ない序盤は特に\0魔法屋に売ってるスクロールを\0買っておくといいよ" },
};

ccEvMsgData pcMsg18_11[1] = {
    { 0, 0, "最近、ラップを始めたんだ\0君も韻とビートの嵐に身を任せてみない？\0そ・れ・が・男・の・生・き・様！　ＹＯ！" },
};

ccEvMsgData pcMsg18_21[1] = {
    { 0, 0, "１年間、ロシアにいたことがあってね\0ちょっとしたロシア語は使えるんだ%5\0今度、教えてあげるよ" },
};

ccEvMsgData pcMsg18_02[1] = {
    { 0, 0, "記録屋でこまめにセーブ\0基本だね。\0げっ、宿題やんなきゃぁぁぁっ" },
};

ccEvMsgData pcMsg18_12[2] = {
    { 1, 0, "まだラップ初心者だからターンテーブル\0回させてもらえないんだよね\0" },
    { 0, 0, "え？！\0ラッパーとＤＪは違うのかＹＯ！" },
};

ccEvMsgData pcMsg18_22[2] = {
    { 1, 0, "今日のロシア語レッスンはこれ！\0ペレストロイカ！\0…響きがいいよねぇ～" },
    { 0, 0, "意味は謎" },
};

ccEvMsgData pcMsg18_03[2] = {
    { 1, 0, "こないだ友達になったキクリンってＰＣ\0よくよく話してみたら\0学校でも友達だったんだぁ（笑）" },
    { 0, 0, "なんか面白いよねー" },
};

ccEvMsgData pcMsg18_13[1] = {
    { 0, 0, "サーバー落ちてたから挨拶の練習してたＹＯ\0ＹＡ！　ボ・ル・シ・チ・だＹＯ！\0どうどう？　結構キテただろ？！" },
};

ccEvMsgData pcMsg18_23[2] = {
    { 1, 0, "今日のロシア語レッスンはこれ！\0ゴルバチョフ！\0…響きがいいよねぇ～" },
    { 0, 0, "意味は頭に地図…かな…？" },
};

ccEvMsgData pcMsg18_04[1] = {
    { 0, 0, "好きだったバンドが解散しちゃうんだ…\0そっとしといてね……" },
};

ccEvMsgData pcMsg18_14[1] = {
    { 0, 0, "My favorite band is going to\0break up...\0Leave me alone...." },
};

ccEvMsgData pcMsg18_24[1] = {
    { 0, 0, "My favorite band is going to\0break up...\0Leave me alone...." },
};

ccEvMsgData pcMsg18_06[2] = {
    { 1, 0, "友達が転校しちゃうんだ…\0せっかく仲良くなったのに…" },
    { 0, 0, "ピロシキの奴とは一緒にクラブで\0キメまくったなぁ…アイツが転校\0しちゃったら張り合いねぇＹＯ…" },
};

ccEvMsgData pcMsg18_16[2] = {
    { 1, 0, "ラップ仲間が「練習見にこないか？」って\0言うから行ってみたんだけど、なんでか\0電気もつけない暗い部屋でやってるんだよ…" },
    { 0, 0, "不思議に思いながらも部屋に入ってみると\0何もないはずの空間からバシッという音が…\0「そりゃラップ音じゃねえかＹＯ！」" },
};

ccEvMsgData pcMsg18_26[2] = {
    { 1, 0, "ＯｒｅｇｏｎＡｓｈの振矢さんみたいな帽子\0欲しいんだけど、お金ないしな～…" },
    { 0, 0, "子供の頃、買ってもらったジャイアンズの\0帽子じゃ、さすがにカッコ悪いよな？（笑）\0" },
};

ccEvMsgData pcMsg18_07[1] = {
    { 0, 0, "ネットっていいよね！\0どこに住んでたってここに来れば\0遠くの友達にも会えるんだもん" },
};

ccEvMsgData pcMsg18_17[2] = {
    { 1, 0, "この間なんと、あのＯｒｅｇｏｎＡｓｈの\0振矢レンジから「一緒にやらないか？」って\0声かけられたんだＹＯ！" },
    { 0, 0, "もう最高！　きっと成功？　そして流行！\0みんな無礼講！　ＹＡ！" },
};

ccEvMsgData pcMsg18_27[2] = {
    { 1, 0, "やっぱりラッパーはヒゲだろうと思って\0ヒゲ伸ばし始めたんだけど、どこからが\0ヒゲと鼻毛の分け目なのかな？" },
    { 0, 0, "あ！　さてはあごヒゲだけ伸ばしてるヤツ\0はみんなそこでつまづいたヤツなのか？" },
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
    pcMsg18_14,
    pcMsg18_24,
    pcMsg18_04,
    pcMsg18_14,
    pcMsg18_24,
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
    { 256, 0, "ふっふっふっ" },
};

ccEvMsgData pcMsg19_10[2] = {
    { 1, 0, "くふふ…次はどんなウソで\0ヤツらをだましてやるかな…" },
    { 0, 0, "ム！\0盗み聞きするな！！\0まだ考え中だ！" },
};

ccEvMsgData pcMsg19_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg19_01[1] = {
    { 0, 0, "この辺をうろうろしていると\0防御力が上がるらしいぞ\0ふっふっふっ" },
};

ccEvMsgData pcMsg19_11[1] = {
    { 0, 0, "マク・アヌの橋って年代物だから、たまに\0底が抜けて川に落ちることがあるらしいぜ！\0オー、ジーザス！" },
};

ccEvMsgData pcMsg19_21[2] = {
    { 1, 0, "もしかしてあれって有名な蒼天のバルムンク\0なんじゃねーの？！" },
    { 0, 0, "バカが見ーるー\0ブタのけーつー\0ひゃはははは！！" },
};

ccEvMsgData pcMsg19_02[1] = {
    { 0, 0, "この辺をうろうろしていると\0攻撃力が上がるらしいぞ\0へっへっへっ" },
};

ccEvMsgData pcMsg19_12[2] = {
    { 1, 0, "最近、嘘を平気でつくヤツが多くて困る\0よな。初心者は本当だと思ってすぐ騙さ\0れるらしいぜ" },
    { 0, 0, "キミも気をつけた方がいいぞ\0ふへっへっへへ" },
};

ccEvMsgData pcMsg19_22[1] = {
    { 0, 0, "路地裏に１００００ＧＰ落ちてたぜ？！\0いや、マジマジ！\0だまされたと思って行ってみろよ！" },
};

ccEvMsgData pcMsg19_03[1] = {
    { 0, 0, "この辺をうろうろしていると\0最大ＨＰが上がるらしいぞ\0けっけっけっ" },
};

ccEvMsgData pcMsg19_13[1] = {
    { 0, 0, "フィールドで敵に全滅させられたら、記念\0にそのフィールドの土を持って帰る慣例が\0あるって知ってた？　ふひょひょひょ" },
};

ccEvMsgData pcMsg19_23[1] = {
    { 0, 0, "裏情報だけど、「ＴＨＥ　ＷＯＲＬＤ」\0今月でサービス打ち切りらしいぜ！\0うきゃきゃきゃ" },
};

ccEvMsgData pcMsg19_04[1] = {
    { 0, 0, "この辺をうろうろしていると\0隠し扉が見つかるらしいぞ\0ほっほっほっ" },
};

ccEvMsgData pcMsg19_14[1] = {
    { 0, 0, "I heard that if you wander\0around here you'll find a\0secret door, heh heh heh." },
};

ccEvMsgData pcMsg19_24[1] = {
    { 0, 0, "I heard that if you wander\0around here you'll find a\0secret door, heh heh heh." },
};

ccEvMsgData pcMsg19_05[1] = {
    { 0, 0, "この辺をうろうろしていると\0ＧＰが増えるらしいぞ\0ひっひっひっ" },
};

ccEvMsgData pcMsg19_15[1] = {
    { 0, 0, "I heard that if you wander\0around here your get more\0money, heh heh heh." },
};

ccEvMsgData pcMsg19_25[1] = {
    { 0, 0, "I heard that if you wander\0around here your get more\0money, heh heh heh." },
};

ccEvMsgData pcMsg19_06[1] = {
    { 0, 0, "この辺をうろうろしていると\0時間の無駄らしいぞ\0はっはっはっ" },
};

ccEvMsgData pcMsg19_16[1] = {
    { 0, 0, "戦闘中、メニューをスキルに合わせて\0「下・上・右・○・△・□」と入力すれば\0古の禁呪紋サバトが使えるらしいぞ…ひひ…" },
};

ccEvMsgData pcMsg19_26[1] = {
    { 0, 0, "どうもウィルスのせいで、セーブしても\0ちゃんとセーブされないらしいぜ！\0オレなんてデータ消えてまたレベル１だよ…" },
};

ccEvMsgData pcMsg19_07[1] = {
    { 0, 0, "この辺をうろうろしていると\0物理防御が上がるらしいぞ\0きょっきょっきょっ" },
};

ccEvMsgData pcMsg19_17[2] = {
    { 1, 0, "Ω　へたれの　ガッカリする　楽園\0に、あの幻のアイテム「キー・オブ・ザ・\0トワイライト」があるらしいぜ" },
    { 0, 0, "誰にも言うなよ！\0ひゃっひゃっひゃっ" },
};

ccEvMsgData pcMsg19_27[2] = {
    { 1, 0, "実は「ＴＨＥ　ＷＯＲＬＤ」ってお前以外は\0全員ＮＰＣのエセオンラインゲームらしい\0ぜ…" },
    { 0, 0, "その証拠に俺に話しかけても\0同じことしか言わねぇだろ？\0ひっひっひっ" },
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
    pcMsg19_14,
    pcMsg19_24,
    pcMsg19_05,
    pcMsg19_15,
    pcMsg19_25,
    pcMsg19_06,
    pcMsg19_16,
    pcMsg19_26,
    pcMsg19_07,
    pcMsg19_17,
    pcMsg19_27,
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
    { 256, 0, "ねえねえねえねえ\0元気？" },
};

ccEvMsgData pcMsg20_10[1] = {
    { 0, 0, "ねえねえねえねえ\0もう、うっさいからボクに\0話しかけないでくれる？" },
};

ccEvMsgData pcMsg20_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg20_01[1] = {
    { 0, 0, "ねえねえねえねえ\0カレーとラーメンどっちが好き？\0" },
};

ccEvMsgData pcMsg20_11[1] = {
    { 0, 0, "ねえねえねえねえ\0ごはんとパンどっちが好き？" },
};

ccEvMsgData pcMsg20_21[2] = {
    { 1, 0, "ねえねえねえねえねえねえねえねえねえねえ\0ねえねえねえねえねえねえねえねえねえねえ\0ねえねえねえねえねえねえねえねえねえねえ" },
    { 0, 0, "さて、何回「ねえ」って言ったでしょう？" },
};

ccEvMsgData pcMsg20_02[1] = {
    { 0, 0, "ねえねえねえねえ\0空に妙な物体が飛んでたりしない？" },
};

ccEvMsgData pcMsg20_12[1] = {
    { 0, 0, "ねえねえねえねえ\0最近、街にやたらしつこく聞いてくる\0うるさいヤツいない？" },
};

ccEvMsgData pcMsg20_22[1] = {
    { 0, 0, "ねえねえねえねえ\0キミはボクのことがキライ？" },
};

ccEvMsgData pcMsg20_03[1] = {
    { 0, 0, "ねえねえねえねえ\0変な音聞こえたんだけど\0なんか知らない？" },
};

ccEvMsgData pcMsg20_13[1] = {
    { 0, 0, "ねえねえねえねえ\0ボクってうるさい？" },
};

ccEvMsgData pcMsg20_23[1] = {
    { 0, 0, "ねえねえねえねえと\0あへあへあへあへ\0どっちがいい？" },
};

ccEvMsgData pcMsg20_04[1] = {
    { 0, 0, "ねえねえねえねえ\0久しぶりにゲームやってるのに\0「ゲームばっかりしてぇ」って怒られない？" },
};

ccEvMsgData pcMsg20_14[1] = {
    { 0, 0, "Hey, hey, hey, I haven't touched\0this game in ages and then got\0scolded for playing too much." },
};

ccEvMsgData pcMsg20_24[1] = {
    { 0, 0, "Hey, hey, hey, I haven't touched\0this game in ages and then got\0scolded for playing too much." },
};

ccEvMsgData pcMsg20_05[1] = {
    { 0, 0, "ねえねえねえねえ\0家族の人にデータ上書きされたことある？" },
};

ccEvMsgData pcMsg20_15[1] = {
    { 0, 0, "Hey, hey, hey, have you ever had\0someone save over your data?" },
};

ccEvMsgData pcMsg20_25[1] = {
    { 0, 0, "Hey, hey, hey, have you ever had\0someone save over your data?" },
};

ccEvMsgData pcMsg20_06[1] = {
    { 0, 0, "ねえねえねえねえ\0サーバーダウンについてなんか知らない？" },
};

ccEvMsgData pcMsg20_16[2] = {
    { 1, 0, "ねえねえねえねえ\0アレ、ちょうだい！　アレ！" },
    { 0, 0, "何だったか忘れた！" },
};

ccEvMsgData pcMsg20_26[1] = {
    { 0, 0, "ねえねえねえねえ\0やっぱり頼りなさそうだからいい！" },
};

ccEvMsgData pcMsg20_07[1] = {
    { 0, 0, "ねえねえねえねえ\0コロッケには醤油？　ソース？" },
};

ccEvMsgData pcMsg20_17[1] = {
    { 0, 0, "ねえねえねえねえ\0あのさ…\0何か用？" },
};

ccEvMsgData pcMsg20_27[2] = {
    { 1, 0, "ワーリィを探せ！" },
    { 0, 0, "ねえねえねえねえねえねえねえねえねえねえ\0ねえねえねえねえねえねえねえねえねえねえ\0ねえねえねえわえねえねえねえねえねえねえ" },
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
    { 256, 0, "えーと…\0前に会ったっけ？" },
};

ccEvMsgData pcMsg21_10[1] = {
    { 0, 0, "…で、キミ誰だったっけ？\0いや、ここまで出かかってるんだよ！\0今度会うときまでには思い出しとくから！" },
};

ccEvMsgData pcMsg21_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg21_01[1] = {
    { 0, 0, "自分よりも弱い敵を倒しても\0もらえる経験値少ないらしいぜ" },
};

ccEvMsgData pcMsg21_11[2] = {
    { 1, 0, "ごめん、ごめん…\0最近、物覚えが悪くってさー…\0待って。思い出すから" },
    { 0, 0, "てゆうかリアルで会ったことあったっけ？" },
};

ccEvMsgData pcMsg21_21[2] = {
    { 1, 0, "肩いてぇ～！！\0おふくろに「ゲームのやりすぎ」だって散々\0言われてるんだけどさ…" },
    { 0, 0, "やめられないんだよね（笑）" },
};

ccEvMsgData pcMsg21_02[1] = {
    { 0, 0, "ＢＢＳはマメにチェックしたほうが\0いいらしいぜ" },
};

ccEvMsgData pcMsg21_12[2] = {
    { 1, 0, "わかった、吉田だろ\0いやー、オレっていっつもこんな感じで…\0そういえばこの間はスマン！" },
    { 0, 0, "置き去りにして帰っちゃって…\0って、あれ？　吉田じゃない？\0なんだよー、早く言ってよ！" },
};

ccEvMsgData pcMsg21_22[1] = {
    { 0, 0, "腰にきた！かなりきた！\0いたたたた……\0このままじゃ二十腰だよ…%N" },
};

ccEvMsgData pcMsg21_03[1] = {
    { 0, 0, "パーティーを組むＰＣとは\0仲良くしといたほうがいいらしいぜ" },
};

ccEvMsgData pcMsg21_13[1] = {
    { 0, 0, "友達がいすぎるのも困りもんだな%6\0あ、ゴメン\0いや、キミって友達いなさそうだから…" },
};

ccEvMsgData pcMsg21_23[2] = {
    { 1, 0, "肩と腰がズーンと重いよ…\0これってもしかして何かが\0憑いてるんだったりして…" },
    { 0, 0, "ああ～！\0何かロクロ回したくなってきた！" },
};

ccEvMsgData pcMsg21_04[1] = {
    { 0, 0, "Λ以外のサーバーも、\0もうすぐ解放されるらしいぜ\0" },
};

ccEvMsgData pcMsg21_14[1] = {
    { 0, 0, "I heard they're going to open\0the servers besides Λ." },
};

ccEvMsgData pcMsg21_24[1] = {
    { 0, 0, "I heard they're going to open\0the servers besides Λ." },
};

ccEvMsgData pcMsg21_06[1] = {
    { 0, 0, "まあ、それはそうと……\0なんかこのゲーム……\0危ないらしいぜ……" },
};

ccEvMsgData pcMsg21_16[2] = {
    { 1, 0, "…あ、わかった！　西川だろ？\0わかってたっつーの！\0相変わらずドッキリチョコ買ってんの？" },
    { 0, 0, "え？　西川じゃない？\0そういえばこの間も間違えたよな%6\0メンゴメンゴ！" },
};

ccEvMsgData pcMsg21_26[2] = {
    { 1, 0, "ごめんな\0俺の忘れ癖も筋金入りでさ～\0この前も同窓会でやっちゃったよ…" },
    { 0, 0, "「久しぶりだなぁ！」と肩を叩く先生に\0「誰だ、おっさん？」って…\0…先生、泣いてたよ…" },
};

ccEvMsgData pcMsg21_07[1] = {
    { 0, 0, "クリアしてもゲームは\0永遠に続くらしいぜ" },
};

ccEvMsgData pcMsg21_17[2] = {
    { 1, 0, "最近、忘れ癖に拍車がかかってさ…\0リアルの自分の名前まで\0忘れちゃったよ%6" },
    { 0, 0, "…いや…これはマジ笑えねぇ…\0…誰なんだ、オレは？" },
};

ccEvMsgData pcMsg21_27[2] = {
    { 1, 0, "女の子の名前は覚えてるんだけどな～\0メグ、ユキ、ショーコ、カナ、サヤカ…\0一度見たら忘れない自信があるよ" },
    { 0, 0, "あ！　何かイントネーション似てると思った\0ら…さてはキミ、カオリの別キャラだろ？\0だまそうったって…え？　違う？" },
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
    pcMsg21_14,
    pcMsg21_24,
    pcMsg21_04,
    pcMsg21_14,
    pcMsg21_24,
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
    { 256, 0, "やあ、いい事教えてあげようか？\0\0" },
};

ccEvMsgData pcMsg22_10[1] = {
    { 0, 0, "どう？　ヒラミの最速情報！\0また今度会うときまでに\0新しい情報仕入れておくわね！" },
};

ccEvMsgData pcMsg22_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg22_01[1] = {
    { 0, 0, "一度に持てるアイテムの数には\0制限があるから、すぐに使わないものは\0妖精屋に預けたほうがいいよ" },
};

ccEvMsgData pcMsg22_11[1] = {
    { 0, 0, "お金を貯めるんだったら、地道にアイテムを\0売ってお金にするしかないみたいよ。" },
};

ccEvMsgData pcMsg22_21[1] = {
    { 0, 0, "ヒラミチェックによると…\0誰とは言わないけど、ニージャさんから\0腐れ外道の雰囲気を感じるわ…" },
};

ccEvMsgData pcMsg22_02[2] = {
    { 1, 0, "装備を変更するとスキルも\0変わってしまう" },
    { 0, 0, "新しい武器を装備するときは、パラメーター\0よりスキルを優先したほうがいいよ" },
};

ccEvMsgData pcMsg22_12[1] = {
    { 0, 0, "どこかに“百花繚乱”ってレア武器が\0あるらしいわ…\0名前からいって、ステキそうよね～！" },
};

ccEvMsgData pcMsg22_22[2] = {
    { 1, 0, "ヒラミチェックによると…\0ウィングってＰＣ、どうもマゾっ気がある\0っぽいよ…。ひゃー、鳥肌立ってきた！" },
    { 0, 0, "シーマって有名なわがままＰＣと話して\0たんだけど、なーんか顔が恍惚なの！\0ちょっとマジ信じらんない！" },
};

ccEvMsgData pcMsg22_03[1] = {
    { 0, 0, "大きなゴブリンを召喚する魔法スキルが\0どっかにあるって聞いたよ" },
};

ccEvMsgData pcMsg22_13[1] = {
    { 0, 0, "次のバージョンアップで「ＴＨＥ　ＷＯＲＬＤ」\0結構変わるみたいよ\0楽しみだね！" },
};

ccEvMsgData pcMsg22_23[2] = {
    { 1, 0, "ヒラミチェックによると…\0へなこちゃんからスゴイ質量の\0毒電波が検出されたわ！" },
    { 0, 0, "って、言うまでもないか（笑）" },
};

ccEvMsgData pcMsg22_04[1] = {
    { 0, 0, "アイテムの中には能力値を永久的に\0上昇させる「本」という種類が\0あるらしいよ" },
};

ccEvMsgData pcMsg22_14[1] = {
    { 0, 0, "There are items called \"Books\"\0that can permanently raise your\0status." },
};

ccEvMsgData pcMsg22_24[1] = {
    { 0, 0, "There are items called \"Books\"\0that can permanently raise your\0status." },
};

ccEvMsgData pcMsg22_06[1] = {
    { 0, 0, "マダムキラーってアイテムが\0あるらしいよ" },
};

ccEvMsgData pcMsg22_16[1] = {
    { 0, 0, "なんかあるシリーズの装備を揃えると\0特殊な召喚ができるようになるらしいわよ\0しかも、なにやらカワイイらしいわ！" },
};

ccEvMsgData pcMsg22_26[2] = {
    { 1, 0, "ヒラミチェックによると…\0どうもＭ－７８さんはとんでもない\0大ウソつきらしいわね…" },
    { 0, 0, "私も「宇宙から来た」って言う彼の言葉を\0あやうく信じそうになったわ…" },
};

ccEvMsgData pcMsg22_07[1] = {
    { 0, 0, "ここまで遊んでもらって、\0開発者はそうとう感謝してる\0らしいよ" },
};

ccEvMsgData pcMsg22_17[1] = {
    { 0, 0, "何でも上級職にジョブチェンジできるように\0開発してるらしいよ" },
};

ccEvMsgData pcMsg22_27[2] = {
    { 1, 0, "誰かが“傷付いた戦士”を召喚できる\0武器を持ってるって噂よ" },
    { 0, 0, "何か大爆発を起こすらしいわ…\0くわばらくわばら…\0" },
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
    pcMsg22_14,
    pcMsg22_24,
    pcMsg22_04,
    pcMsg22_14,
    pcMsg22_24,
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
    { 256, 0, "ハッピーうれぴーよろぴくねー！\0\0" },
};

ccEvMsgData pcMsg23_10[1] = {
    { 0, 0, "寒冷前線の影響でへなこの電波が弱まって\0きたので、へなこ、おやむーの時間じゃよ？\0またね～！　ぽよんちゃん！" },
};

ccEvMsgData pcMsg23_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg23_01[1] = {
    { 0, 0, "ステキな殿方ね！\0さてはフェロモン全開なのくわ～？！\0せつねぇ気分にさせやがってー%B" },
};

ccEvMsgData pcMsg23_11[1] = {
    { 0, 0, "アイアム大和撫子、恋せよ乙女！\0サムライハラキリゲイシャモンゼツ！" },
};

ccEvMsgData pcMsg23_21[1] = {
    { 0, 0, "へなルンルンルン\0へなルンルンルン\0へなルンルンルンルンル～ン" },
};

ccEvMsgData pcMsg23_02[1] = {
    { 0, 0, "なんだかあなたからは\0並々ならぬ波平がわりとスゴいオーラを\0発していた気がしたっ" },
};

ccEvMsgData pcMsg23_12[2] = {
    { 1, 0, "艦長、６時の方向にラブ反応！\0へ、へなこビームしかないっぽい！\0電波充填６５％！　足りないけど発射！" },
    { 0, 0, "ビー！\0これでそちもへなこにラブってきましたよ？\0じゃろ～？" },
};

ccEvMsgData pcMsg23_22[1] = {
    { 0, 0, "あなた！　誰なの、あの小娘は！！\0そしてわらわも誰なのですか？\0１６文字以内で簡潔に答えなさい" },
};

ccEvMsgData pcMsg23_03[1] = {
    { 0, 0, "てゆうか？　へなこ的には\0電波に気をつけるケド、そちは出っ歯に\0気をつけると何かとお得ですよ？" },
};

ccEvMsgData pcMsg23_13[2] = {
    { 1, 0, "へなこに触ると火傷するぜ？\0震えるぞハート！　燃え尽きるほどラブ！\0へなこラブボンバー２００２！！" },
    { 0, 0, "アハーン！\0あっ、大丈夫ですか？！\0ひ、ひどい…誰がこんなことを…！" },
};

ccEvMsgData pcMsg23_23[2] = {
    { 1, 0, "超ルンルンしてまいりました！！\0へなこのお父さんに会ってください！\0「むう、キミか。へなこの彼氏というのは」" },
    { 0, 0, "パパ！　認めて！　彼との愛を！\0「いいよ」\0やった？　１００メガルンルン！！" },
};

ccEvMsgData pcMsg23_04[1] = {
    { 0, 0, "Λって何て読むか知ってルー？\0答え、ボヨーン\0なんだかわくわくするさー！" },
};

ccEvMsgData pcMsg23_14[1] = {
    { 0, 0, "Hey, you know what Λ means?\0I think it has something to do\0with the cosmos!!" },
};

ccEvMsgData pcMsg23_24[1] = {
    { 0, 0, "Hey, you know what Λ means?\0I think it has something to do\0with the cosmos!!" },
};

ccEvMsgData pcMsg23_06[1] = {
    { 0, 0, "ハッカー・サッカー・ロッカーの順番\0でいくと、ライブをするにもハッキングだし\0シュートじゃよね～。しかもドライブ" },
};

ccEvMsgData pcMsg23_16[2] = {
    { 1, 0, "へなこ祭だ、わっしょいわっしょい！\0チョットそこ行くお兄さん？\0踊っていきなよ、わっしょいわっしょい！" },
    { 0, 0, "へな音頭斉唱！！\0へーなへなってへなへなぷー（ぷー）\0へなへな音頭でへ～なへな（へな！）" },
};

ccEvMsgData pcMsg23_26[2] = {
    { 0, 0, "やってきました、へな１グランプリ！！\0おーっと、これは急激なへなぴんカーブ！！\0アイルトン＝ヘナの呪縛なのかぁ～ッ？！" },
    { 0, 0, "クラッシュマリガン！！\0かっこいいので、しっかりしてください！\0へなこのチューで目覚めてたもれ！！" },
};

ccEvMsgData pcMsg23_07[2] = {
    { 1, 0, "なんだか電波が途切れて\0普通のオンナノコに戻れたみたい☆" },
    { 0, 0, "でも電波がないと大宇宙のオーラが薄れて\0そなたが激マブいのでそなたが欲しい\0私がいた！　ラブチュー" },
};

ccEvMsgData pcMsg23_17[2] = {
    { 1, 0, "そこのお兄さん、占いをやっていきんさい！\0へなこ占いではへなこの振るサイの目で\0そなたの運命が大決定！！" },
    { 0, 0, "参りますか？　参りました！　丁か半か！！\0キャわーん！　そなたとへなこがラブまって\0る未来が見えたのでラブまるが吉っぽい！" },
};

ccEvMsgData pcMsg23_27[2] = {
    { 1, 0, "ヘナモン、ゲットだゼー！\0ヘナピュウ（ＬＶ．５億）\0必殺技…へな電波、へな固め" },
    { 0, 0, "へな電波でそなたをへなへなにして\0へな固めでそなたにルンルンしていきたい！\0さすれば、そなたもゲットですか？" },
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
    pcMsg23_14,
    pcMsg23_24,
    pcMsg23_04,
    pcMsg23_14,
    pcMsg23_24,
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
    { 256, 0, "………\0……すまない\0考え事をしていたもので……" },
};

ccEvMsgData pcMsg24_10[1] = {
    { 0, 0, "………うーむ……\0…しばらく一人にさせてくれないか？\0人がいると、どうにも考えに集中できん…" },
};

ccEvMsgData pcMsg24_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg24_01[1] = {
    { 0, 0, "君は、このゲームを始めて\0どれぐらいになるんだい？" },
};

ccEvMsgData pcMsg24_11[1] = {
    { 0, 0, "…え？\0話しかけてみただけ…？\0困るなー、君ィ…\0\0" },
};

ccEvMsgData pcMsg24_21[1] = {
    { 0, 0, "しばらく話しかけないでくれ！\0思い出すから！" },
};

ccEvMsgData pcMsg24_02[1] = {
    { 0, 0, "このゲームについて、\0あまりよろしくない噂を聞いたことがある\0気のせいならいいんだが…" },
};

ccEvMsgData pcMsg24_12[1] = {
    { 0, 0, "…アイテム入手のコツ？\0…それは自分で考えてみたまえ" },
};

ccEvMsgData pcMsg24_22[1] = {
    { 0, 0, "…ハッ！　そうか！\0あのアイテムのことだ…\0…ったかな？" },
};

ccEvMsgData pcMsg24_03[1] = {
    { 0, 0, "あのノイズ……\0やはり………" },
};

ccEvMsgData pcMsg24_13[1] = {
    { 0, 0, "なるほど…今のでわかった\0ザ・ワールド…\0このゲーム、さては不安定だな…？" },
};

ccEvMsgData pcMsg24_23[1] = {
    { 0, 0, "…そうか…！\0そういうことだったのか…！\0いや…待てよ…\013…違うな、それじゃダメだ…" },
};

ccEvMsgData pcMsg24_04[1] = {
    { 0, 0, "閉鎖されていたサーバーが解放…\0思い過ごしだろうか……" },
};

ccEvMsgData pcMsg24_14[1] = {
    { 0, 0, "The server shutdown reopened....\0Hope it's only me..." },
};

ccEvMsgData pcMsg24_24[1] = {
    { 0, 0, "The server shutdown reopened....\0Hope it's only me..." },
};

ccEvMsgData pcMsg24_05[1] = {
    { 0, 0, "ネットにデマはつきものだが…\0やはり気になる…" },
};

ccEvMsgData pcMsg24_15[1] = {
    { 0, 0, "The net is filled with rumors...\0But it still bothers me..." },
};

ccEvMsgData pcMsg24_25[1] = {
    { 0, 0, "The net is filled with rumors...\0But it still bothers me..." },
};

ccEvMsgData pcMsg24_06[1] = {
    { 0, 0, "ＣＣ社の発表……なるほど合点がいく\0しかし…出来過ぎなのが気になるな…" },
};

ccEvMsgData pcMsg24_16[2] = {
    { 1, 0, "ＣＣ社…ハッカー…ウィルス…\0そして、「ＴＨＥ　ＷＯＲＬＤ」…\0このゲーム、必ず何かが…ある！" },
    { 0, 0, "が、それが何かはわからん！！" },
};

ccEvMsgData pcMsg24_26[2] = {
    { 1, 0, "…あれ？　…何だったっけ？\0あーもう！　忘れてしまったじゃないか！\0…なんだったかなぁ～…" },
    { 0, 0, "えーと…確か…そうそう！\0明日は鈴木遊夏ちゃんの写真集の\0発売日なんだった！　デヘヘヘ…" },
};

ccEvMsgData pcMsg24_07[1] = {
    { 0, 0, "ザ・ワールドで起こった出来事を\0ドキュメント小説にしてみようかと思う" },
};

ccEvMsgData pcMsg24_17[2] = {
    { 1, 0, "一連のバグと意識不明事件…\0色々考えて、ようやくひとつの答えに\0到達したよ…" },
    { 0, 0, "結局、事の顛末は\0私にはわからん…ってな" },
};

ccEvMsgData pcMsg24_27[2] = {
    { 1, 0, "…あれ？　…何だったっけ？\0あーもう！　忘れてしまったじゃないか！\0…なんだったかなぁ～…" },
    { 0, 0, "えーと…あ！　思い出した！\0今日はかみさんの誕生日なんだった\0忘れてたら命がないところだよ…" },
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
    { 256, 0, "やあ、こんにちは" },
};

ccEvMsgData pcMsg25_10[2] = {
    { 1, 0, "…おいおい、そんな哀れむような目で\0私を見るのはやめてくれたまえよ？" },
    { 0, 0, "まあ所詮、凡人には天才の考えることは\0異質にしか感じられないのだろうが…くふふ" },
};

ccEvMsgData pcMsg25_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg25_01[1] = {
    { 0, 0, "長い事このゲームをプレイしてきたが、\0結局数多くあるＲＰＧと大差ない気がする…\0真のＲＰＧとは一体なんだ…ああ" },
};

ccEvMsgData pcMsg25_11[1] = {
    { 0, 0, "くふふ…結局大衆は安定を求めたがるもの…\0このＲＰＧにしても社会にしても不変が\0すなわち正義らしい…" },
};

ccEvMsgData pcMsg25_21[1] = {
    { 0, 0, "平和だねぇ…\0しかし、この安寧に身を委ねていていいのか\0君は自分の意思を持って生きていますか？" },
};

ccEvMsgData pcMsg25_02[1] = {
    { 0, 0, "これ以上プレイしても、特に変化が見受け\0られないようだったら、しばらくログイン\0することは無いと思う。哀しい事だが…" },
};

ccEvMsgData pcMsg25_12[1] = {
    { 0, 0, "所詮、革命なくして混沌は打破できない\0何かを捨てることに恐怖していれば前に\0進むことは出来ぬ…。フフ、ここまでかな…" },
};

ccEvMsgData pcMsg25_22[1] = {
    { 0, 0, "君は神の御子というのを信じますか？\0世の革命児は皆、そう呼ばれました…\0革命が成功すればの話ですがね…" },
};

ccEvMsgData pcMsg25_03[1] = {
    { 0, 0, "ああいったイベントが隠されているとは\0知らなかった\0まだ実は奥深いゲームなのか？" },
};

ccEvMsgData pcMsg25_13[1] = {
    { 0, 0, "何かが起きようとしているらしいな…\0流血のニオイもする…くふふ、その通りだ…\0痛みなくして革命はありえぬ…" },
};

ccEvMsgData pcMsg25_23[1] = {
    { 0, 0, "ただのイベントなのか…\0もしくは何かの胎動であるのか…\0見定める必要がありそうですねぇ…" },
};

ccEvMsgData pcMsg25_04[1] = {
    { 0, 0, "サーバーのダウンを想定しての仕様が\0盛り込まれているとは、このゲームを\0再評価せねばなるまい" },
};

ccEvMsgData pcMsg25_14[1] = {
    { 0, 0, "Didn't know they've added effects\0in case the server went down. I\0must reevaluate this game." },
};

ccEvMsgData pcMsg25_24[1] = {
    { 0, 0, "Didn't know they've added effects\0in case the server went down. I\0must reevaluate this game." },
};

ccEvMsgData pcMsg25_05[1] = {
    { 0, 0, "俄然面白くなってきた\0骨のあるＲＰＧとは正にこのこと！" },
};

ccEvMsgData pcMsg25_15[1] = {
    { 0, 0, "This is getting good.\0This is what an RPG should be!" },
};

ccEvMsgData pcMsg25_25[1] = {
    { 0, 0, "This is getting good.\0This is what an RPG should be!" },
};

ccEvMsgData pcMsg25_06[1] = {
    { 0, 0, "この混沌とした世界こそ、私の待ち望んだ\0状況と言うべきか\0イニシアチブは私が取る！" },
};

ccEvMsgData pcMsg25_16[1] = {
    { 0, 0, "フハハハハハハハハ！！\0この混沌こそ革命への序曲！\0大衆よ、武器を取れ！　私の声を聞けぇ！！" },
};

ccEvMsgData pcMsg25_26[2] = {
    { 0, 0, "人は罪深き生き物…\0神は全てを零に帰すことで、その清算をし0新たなユートピアを築こうというのか…" },
    { 0, 0, "それも…おもしろい！！" },
};

ccEvMsgData pcMsg25_07[1] = {
    { 0, 0, "…夢破れて山河在り\0胸に潜めし野望は潰えたか…いや、もう一度\0あの混沌を自らの手で！　ふふふ" },
};

ccEvMsgData pcMsg25_17[2] = {
    { 1, 0, "人は私を反乱分子と言うが、確かに平和\0という名のぬるま湯に浸かっているキミたち\0から見るとそう見えるのかもしれん…" },
    { 0, 0, "しかし…！\0…いや、今は何を言っても負け犬の遠吠え\0…憂士はクールに去るぜ…" },
};

ccEvMsgData pcMsg25_27[1] = {
    { 0, 0, "人の世は泡沫の夢…\0されど時代は流れ、また繰り返す\0それが人の世の性…くふふふ" },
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
    { 256, 0, "あたしに声をかけるなんざ\0１０年早いんだよ！" },
};

ccEvMsgData pcMsg26_10[2] = {
    { 1, 0, "…何？　まだいたの、アンタ？\0覚えときな！\0しつこいオトコは嫌われるんだよ！" },
    { 0, 0, "わかったらとっととあたしの前から消えな！" },
};

ccEvMsgData pcMsg26_20[1] = {
    { 256, 0, "\0\0" },
};

ccEvMsgData pcMsg26_01[1] = {
    { 0, 0, "最近パッとしないやつばかりが\0入ってくるねぇ。ヘタレたやつには\0このゲームは荷が重いんだよ！" },
};

ccEvMsgData pcMsg26_11[1] = {
    { 0, 0, "あははは！\0みんな、どんぐりの背比べだねぇ…\0年季が違うんだよ、年季が！" },
};

ccEvMsgData pcMsg26_21[2] = {
    { 1, 0, "あたしはバルムンクがまだこんなに小さい\0頃からの古参プレイヤーなのよ" },
    { 0, 0, "…な～んて、ゲームキャラに小さいも何も\0あるわけないじゃない（笑）\0あンたフツー、信じないわよ" },
};

ccEvMsgData pcMsg26_02[1] = {
    { 0, 0, "なんだい、もしかしたら今あたしが\0最強かい？　わずらわしいオルカってのも、\0最近見ないしねぇ" },
};

ccEvMsgData pcMsg26_12[1] = {
    { 0, 0, "なによ、今の\0新しいパッチでもあたったのかしら？\0つまんなかったら荒らしてやるわ" },
};

ccEvMsgData pcMsg26_22[1] = {
    { 0, 0, "ウィングってヘタレだけど、何かカワイイ\0のよね。母性本能をくすぐるってヤツかし\0ら？　思わずいじめたくなっちゃうわ…" },
};

ccEvMsgData pcMsg26_03[1] = {
    { 0, 0, "はっはっは、楽しくなってきたよ、最近\0ただのユーザー相手はつまんないからねぇ" },
};

ccEvMsgData pcMsg26_13[1] = {
    { 0, 0, "So what's the deal?" },
};

ccEvMsgData pcMsg26_23[1] = {
    { 0, 0, "Wing is no good, but really cute...\0Maternal instincts kick into high gear\0around him. I wanna smother him." },
};

ccEvMsgData pcMsg26_04[1] = {
    { 0, 0, "どうも尋常じゃないみたいだねぇ\0Λサーバーは。それでこそあたしの強さが\0引き立つってもんさ" },
};

ccEvMsgData pcMsg26_14[1] = {
    { 0, 0, "Seems like Λ server isn't normal.\0Well it just shows how strong I\0am." },
};

ccEvMsgData pcMsg26_24[1] = {
    { 0, 0, "Seems like Λ server isn't normal.\0Well it just shows how strong I\0am." },
};

ccEvMsgData pcMsg26_05[1] = {
    { 0, 0, "冗談じゃないよ、この前のモンスターは！\0なんであんなのが出てくんのさ！" },
};

ccEvMsgData pcMsg26_15[1] = {
    { 0, 0, "You wouldn't believe the monster\0I met the other day!\0Where did it come from?!" },
};

ccEvMsgData pcMsg26_25[1] = {
    { 0, 0, "You wouldn't believe the monster\0I met the other day!\0Where did it come from?!" },
};

ccEvMsgData pcMsg26_06[1] = {
    { 0, 0, "壊れな、壊れちまいな！\0そしてあたしだけが生き残る！　そうよ、\0あたしだけが…はははははははははは" },
};

ccEvMsgData pcMsg26_16[2] = {
    { 1, 0, "フン、犬が…\0あたしの前にひざまずきな！！" },
    { 0, 0, "うふふ…\0混沌が、破壊があたしを突き抜けていく…\0こんなエクスタシーはじめて…！" },
};

ccEvMsgData pcMsg26_26[1] = {
    { 0, 0, "悪いけど、あたしは犬と話す口は\0持ちあわせてないんだよ！\0目障りだ！　とっとと消えな！！" },
};

ccEvMsgData pcMsg26_07[1] = {
    { 0, 0, "張り合いが無いねぇ、最近は\0また前みたいなヌルい感じに戻っちまった\0ハァ…" },
};

ccEvMsgData pcMsg26_17[1] = {
    { 0, 0, "あ～あ！　つまらないつまらない！\0またいつもの毎日に逆戻りさね…\0ウィングでもいじめて気を晴らそうかね…" },
};

ccEvMsgData pcMsg26_27[2] = {
    { 1, 0, "なぁによ？　あたしに何の用？\0ヒマつぶしに聞いてあげてもよくってよ" },
    { 0, 0, "ただし…\0つまんなかったら５万ＧＰよ！\0面白かったら３万ＧＰにまけといてあげる！" },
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
    { 256, 0, "とても快調です、はい" },
};

ccEvMsgData pcMsg27_10[1] = {
    { 0, 0, "…え？\0まだ何か御用ですか…はい？" },
};

ccEvMsgData pcMsg27_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg27_01[1] = {
    { 0, 0, "まだ、はじめたばかりですが\0いい感じです、はい" },
};

ccEvMsgData pcMsg27_11[1] = {
    { 0, 0, "アイテムがなかなか\0集まらないんです、はい" },
};

ccEvMsgData pcMsg27_21[1] = {
    { 0, 0, "方向音痴なのですぐ迷子になって\0しまいます、はい\0" },
};

ccEvMsgData pcMsg27_02[1] = {
    { 0, 0, "ようやく、遊びのテンポが\0わかってきました、はい\0" },
};

ccEvMsgData pcMsg27_12[1] = {
    { 0, 0, "サーバーが落ちたのは平気だったんですが\0敵にやられてしまって６時間のプレイが\0無駄になりました、はい%F" },
};

ccEvMsgData pcMsg27_22[1] = {
    { 0, 0, "…そろそろ落ちよーかと思ってます、はい\0明日、早いんです、はい" },
};

ccEvMsgData pcMsg27_03[1] = {
    { 0, 0, "この前、サーバーが落ちましたが\0問題ありませんでした、はい" },
};

ccEvMsgData pcMsg27_13[1] = {
    { 0, 0, "The server crashing wasn't a problem.\0An enemy got me and 6 hours of play\0went down the drain." },
};

ccEvMsgData pcMsg27_23[1] = {
    { 0, 0, "I'm logging off soon.\0Gotta get up early." },
};

ccEvMsgData pcMsg27_04[1] = {
    { 0, 0, "Λサーバ解禁でさらに冒険の幅が\0広がりました！　はい" },
};

ccEvMsgData pcMsg27_14[1] = {
    { 0, 0, "Theirs more adventure now that Λ\0has opened, thanks" },
};

ccEvMsgData pcMsg27_24[1] = {
    { 0, 0, "Theirs more adventure now that Λ\0has opened, thanks" },
};

ccEvMsgData pcMsg27_05[1] = {
    { 0, 0, "最近、サーバトラブルが多いけど\0すぐ改善されるって信じてます、はい！" },
};

ccEvMsgData pcMsg27_15[1] = {
    { 0, 0, "There's a lot of server problems,\0but I know it will get fixed,\0thanks." },
};

ccEvMsgData pcMsg27_25[1] = {
    { 0, 0, "There's a lot of server problems,\0but I know it will get fixed,\0thanks." },
};

ccEvMsgData pcMsg27_06[1] = {
    { 0, 0, "ハッカーのしわざなんて…\0心配です…はい" },
};

ccEvMsgData pcMsg27_16[1] = {
    { 0, 0, "ハッカーはどこであんな技術を身に付ける\0んでしょうか？　学校…じゃ教えてくれない\0ですよね…はい" },
};

ccEvMsgData pcMsg27_26[1] = {
    { 0, 0, "苗字は渡辺ではないです…はい\0岡田でもないです…はい\0城倉でもないです…はい" },
};

ccEvMsgData pcMsg27_07[1] = {
    { 0, 0, "元通りになったはずなのに、\0なんだか違う気もします、はい！" },
};

ccEvMsgData pcMsg27_17[2] = {
    { 1, 0, "快調の秘訣は毎朝のランニングです、はい！\0朝のキリッとした空気の中のランニングは\0気持ちいいものですよ！" },
    { 0, 0, "この前なんか憧れの子にバッタリ\0会っちゃったりしましたし…%H\0早起きは三文の得です、はい！" },
};

ccEvMsgData pcMsg27_27[1] = {
    { 0, 0, "奮発して新しいビデオカードを買ったので\0すごく描画がスムーズで快適です、はい！" },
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
    { 256, 0, "どうも、こんにちは" },
};

ccEvMsgData pcMsg28_10[1] = {
    { 0, 0, "…いや、あなたと話すことで色々と研究欲が\0沸いてきました！　今はちょっとそのことで\0頭がいっぱいですから他の話はまた後日" },
};

ccEvMsgData pcMsg28_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg28_01[1] = {
    { 0, 0, "ネットゲーム初めてなんで\0まだよくわからなくて…\0" },
};

ccEvMsgData pcMsg28_11[1] = {
    { 0, 0, "私、生物学を専攻していますので、こと\0コンピュータについては全く無知でして…" },
};

ccEvMsgData pcMsg28_21[1] = {
    { 0, 0, "学生時代に謎に思っていたことがあったの\0ですが、成績表は５以外の点数がつくこと\0はないのでしょうか？" },
};

ccEvMsgData pcMsg28_02[1] = {
    { 0, 0, "最近までワード生成とか\0一度も使った事ありませんでした" },
};

ccEvMsgData pcMsg28_12[2] = {
    { 1, 0, "うーむ…しかしこの世界の生態系はどの\0ようにして構築されてるんでしょうか？" },
    { 0, 0, "モンスターはどのように生まれ死んでいく\0のか、フツフツと研究欲が湧いてきます！" },
};

ccEvMsgData pcMsg28_22[2] = {
    { 1, 0, "私、これまで勉強しか頭に入らなかったもの\0で、ゲーム内とはいえはじめて異性と会話を\0させていただいたのですが…" },
    { 0, 0, "はは…年甲斐もなくときめいてしまいました\0お恥ずかしい…\0しかし、この想いが種の繁栄に何らかの…" },
};

ccEvMsgData pcMsg28_03[1] = {
    { 0, 0, "サーバーが落ちたときは\0本当に驚きました" },
};

ccEvMsgData pcMsg28_13[2] = {
    { 1, 0, "サーバーが落ちるということは、どこか高い\0とこにでも吊るされているのでしょうか？\0" },
    { 0, 0, "え？　なんですって？\0そういう意味じゃないですって！\0ま、まだまだ勉強不足だったか…！" },
};

ccEvMsgData pcMsg28_23[2] = {
    { 1, 0, "…驚いたことに…先日お話をした女性は\0現実では男だと言うのです…！" },
    { 0, 0, "これでは先日の理論が全否定だ…！\0むう、世界はなんと謎に満ちているのか…\0いや、しかしだからこそ研究し甲斐がある" },
};

ccEvMsgData pcMsg28_04[1] = {
    { 0, 0, "まだ、Λサーバのエリアを\0冒険したことないんですよ。\0なんか敵が強そうだし" },
};

ccEvMsgData pcMsg28_14[1] = {
    { 0, 0, "I've never even gone into Λ area\0yet. The enemies sounds stronger\0over there." },
};

ccEvMsgData pcMsg28_24[1] = {
    { 0, 0, "I've never even gone into Λ area\0yet. The enemies sounds stronger\0over there." },
};

ccEvMsgData pcMsg28_06[1] = {
    { 0, 0, "ハッカーがウィルスをまいただけで\0ゲームがこんなになってしまうもの\0なのですか？" },
};

ccEvMsgData pcMsg28_16[1] = {
    { 0, 0, "うーむ…私、生物学を専攻しておりますので\0実際のウィルスだったら私の領分なのですが\0こと電子の世界の話になるとお手上げです…" },
};

ccEvMsgData pcMsg28_26[1] = {
    { 0, 0, "へなこさんにお聞きしたんですが、\0ウィルスをまいているというハッカーとやら\0はサッカーにも精通しているそうですね…" },
};

ccEvMsgData pcMsg28_07[1] = {
    { 0, 0, "結局…\0何が起きていたんでしょう？" },
};

ccEvMsgData pcMsg28_17[2] = {
    { 1, 0, "あなたはネカマというのをご存知ですか？\0この間、お会いした方はどうもそうらしい\0のですが…" },
    { 0, 0, "現実世界での性同一性障害によるフラスト\0レーションがこれに起因しているのでしょう\0か？　ふ～む…これは面白い研究課題だ…" },
};

ccEvMsgData pcMsg28_27[2] = {
    { 1, 0, "へなこさんに占いをしていただいたら\0なんと２人が結ばれるビジョンが見えた\0そうなのです…！" },
    { 0, 0, "う～む…私、占いなどという非科学的な\0ものはあまり信じない方なのですが…\0我が世にも春が訪れたということでしょうか\0\0\0\0\0\0\0\0" },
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
    pcMsg28_04,
    pcMsg28_14,
    pcMsg28_24,
    pcMsg28_04,
    pcMsg28_14,
    pcMsg28_24,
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
    { 256, 0, "こんちわぁ～" },
};

ccEvMsgData pcMsg29_10[2] = {
    { 1, 0, "…………………\0\0" },
    { 0, 0, "…ご、ごめん…落ちてました…\0パソコンの調子悪いよ～%N\0またあとでね…" },
};

ccEvMsgData pcMsg29_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg29_01[1] = {
    { 0, 0, "なんだかさっきから\0同じ場所をグルグル回ってる\0気がします…" },
};

ccEvMsgData pcMsg29_11[1] = {
    { 0, 0, "ユッキーさんにカレーが好きって答えたら\0ふーんって言われました0ふーんって…" },
};

ccEvMsgData pcMsg29_21[1] = {
    { 0, 0, "ユッキーさんにパンが好きって答えたら\0ふーんって言われました\0ふーんって…" },
};

ccEvMsgData pcMsg29_02[1] = {
    { 0, 0, "ＢＢＳに載っている\0時の神像って知ってますか？\0最近ちょっとハマってます" },
};

ccEvMsgData pcMsg29_12[1] = {
    { 0, 0, "けっこういいアイテムを\0入手できたんです\0ちょっとうれしーです！" },
};

ccEvMsgData pcMsg29_22[1] = {
    { 0, 0, "この前、蒼天のバルムンクを\0見かけたんです、ちらっと…\0あの羽、ほしーと思いました" },
};

ccEvMsgData pcMsg29_03[1] = {
    { 0, 0, "あれがサーバートラブルですか…\0ウチのマシンが故障したのかって\0思いましたよ" },
};

ccEvMsgData pcMsg29_13[1] = {
    { 0, 0, "サーバートラブルも怖いですけど\0ウチのマシン調子悪くて…\0いつ壊れるかってのも心配で…" },
};

ccEvMsgData pcMsg29_23[2] = {
    { 1, 0, "バルムンクさんって\0あの羽で飛べるって聞いたんですけど\0ホントですか？" },
    { 0, 0, "だとしたら\0うらやましーですね" },
};

ccEvMsgData pcMsg29_04[1] = {
    { 0, 0, "Λサーバーが解放になったので\0新しいＰＣがどっと増えるかも\0しれないね" },
};

ccEvMsgData pcMsg29_14[1] = {
    { 0, 0, "Since they reopened the Λ server,\0we might get more players." },
};

ccEvMsgData pcMsg29_24[1] = {
    { 0, 0, "Since they reopened the Λ server,\0we might get more players." },
};

ccEvMsgData pcMsg29_05[1] = {
    { 0, 0, "この前のサーバーダウンで\0せっかく手に入れたレアアイテムが\0無効になりました（泣）" },
};

ccEvMsgData pcMsg29_15[1] = {
    { 0, 0, "The rare item I got went bye bye\0when the server crashed :-(" },
};

ccEvMsgData pcMsg29_25[1] = {
    { 0, 0, "The rare item I got went bye bye\0when the server crashed :-(" },
};

ccEvMsgData pcMsg29_06[1] = {
    { 0, 0, "今の時期\0プレイしない方がいいのかなあ…" },
};

ccEvMsgData pcMsg29_16[1] = {
    { 0, 0, "この世界もずいぶん壊れてるみたいです\0けど、ウチのマシンもかなり危ないです…\0ハードディスクから変な音がしてる…" },
};

ccEvMsgData pcMsg29_26[1] = {
    { 0, 0, "いらないアイテムを捨てようとしたら\0間違って治癒の水、８４個捨てて\0しまいました…%7" },
};

ccEvMsgData pcMsg29_07[1] = {
    { 0, 0, "よーし\0今までセーブしてた分\0思う存分冒険するぞ～！！" },
};

ccEvMsgData pcMsg29_17[2] = {
    { 1, 0, "何かウチのハードディスクから怪音がしてた\0んですが、最近どうもその音がメロディーに\0聞こえるんです…" },
    { 0, 0, "な、何かいるのかなぁ…？\0恐くて、マシンの中身も見れないです…" },
};

ccEvMsgData pcMsg29_27[2] = {
    { 1, 0, "友達にもらった大事なアイテム、大事に\0持ってたんですけど、この前間違って泉に\0放り込んでしまいました…" },
    { 0, 0, "…当然、しょぼいアイテムになっちゃって…\0と、友達に合わせる顔がないです…%N" },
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
    { 256, 0, "調子はどうやろ？" },
};

ccEvMsgData pcMsg30_10[1] = {
    { 0, 0, "…まぁ、それはそれとしてや…\0わいが前に作ったネコミミ本買わへんか？\0ごっつう勉強させてもらいまっせー" },
};

ccEvMsgData pcMsg30_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg30_01[1] = {
    { 0, 0, "エリアの難易度を決めるワードが\0あるんやて\0…やっぱりなあ" },
};

ccEvMsgData pcMsg30_11[1] = {
    { 0, 0, "こう見えてもネコミミに関してはプロ級\0なんや。「ＴＨＥ　ＷＯＲＬＤ」にも\0ネコミミあるといいんやけどな～" },
};

ccEvMsgData pcMsg30_21[1] = {
    { 0, 0, "わい、同人誌やってんねん\0同人誌はええぞ～！\0同じ趣味の仲間ができるさかいな！" },
};

ccEvMsgData pcMsg30_02[1] = {
    { 0, 0, "アイテムをパワーアップする泉が\0どこかにあるんやて\0…やっぱりなあ" },
};

ccEvMsgData pcMsg30_12[1] = {
    { 0, 0, "なんぞネコみたいなＰＣがおるんやて！\0なんや、そない出来るんやったら\0わいもやりたいがな～" },
};

ccEvMsgData pcMsg30_22[1] = {
    { 0, 0, "朧の原稿はいっつも危ないネタばっかり\0やねん。まあ、わいも他人のこと言えへん\0けどな（笑）" },
};

ccEvMsgData pcMsg30_03[1] = {
    { 0, 0, "いいアイテムは、アイテム神像の\0宝箱にあるんやて\0…やっぱりなあ" },
};

ccEvMsgData pcMsg30_13[1] = {
    { 0, 0, "わいはネコや！\0プロネコ師睦月や！！\0なぁ、紅鉢はん？" },
};

ccEvMsgData pcMsg30_23[1] = {
    { 0, 0, "他人のこと気にしてる場合やなかったわ！\0わいも原稿、間に合わへん！！" },
};

ccEvMsgData pcMsg30_04[1] = {
    { 0, 0, "まだ解放されてないサーバーには\0もっといいアイテムがあるんやて\0…やっぱりなあ" },
};

ccEvMsgData pcMsg30_14[1] = {
    { 0, 0, "They say there are better items\0in the un-opened servers...\0...I knew that." },
};

ccEvMsgData pcMsg30_24[1] = {
    { 0, 0, "They say there are better items\0in the un-opened servers...\0...I knew that." },
};

ccEvMsgData pcMsg30_05[1] = {
    { 0, 0, "ＰＣとトレードしなければ手に入らない\0アイテムとかもあるんやて\0…やっぱりなあ" },
};

ccEvMsgData pcMsg30_15[1] = {
    { 0, 0, "They say there are items you \0can only get by trading..\0...I knew that." },
};

ccEvMsgData pcMsg30_25[1] = {
    { 0, 0, "They say there are items you \0can only get by trading..\0...I knew that." },
};

ccEvMsgData pcMsg30_06[1] = {
    { 0, 0, "イベント入手の装備でしか使えへん\0隠しスキルがあるんやて\0…やっぱりなあ" },
};

ccEvMsgData pcMsg30_16[2] = {
    { 1, 0, "なんや最近、わいのアリシアはんに\0悪い虫がついとる気がする…" },
    { 0, 0, "あの身のこなし…\0どこぞで見た覚えがあるんやが…\0" },
};

ccEvMsgData pcMsg30_26[2] = {
    { 1, 0, "あかんわ…どないしよ…\0コミケの抽選外れてもうたわ…\0本が出来てもどこで売れいうんや…" },
    { 0, 0, "…まあ、ええわ\0とりあえずトラの…（以下検閲削除）" },
};

ccEvMsgData pcMsg30_07[1] = {
    { 0, 0, "「ＴＨＥ　ＷＯＲＬＤ」もええけど、\0ネコを捕まえるゲームもええなぁ…" },
};

ccEvMsgData pcMsg30_17[2] = {
    { 1, 0, "アリシアはんについてた悪い虫、どこかで\0見たことあると思ったら朧やったわ…\0ストーキングしてる暇あったら原稿描けや！" },
    { 0, 0, "…テリアはんにも悪い虫がついてへんやろ\0な…？　ちょっと見にいこかな…あ、わいの\0はストーキングちゃうさかいな！" },
};

ccEvMsgData pcMsg30_27[2] = {
    { 1, 0, "朧の原稿、もう来いへんから印刷に送って\0もうたわ…。アリシアはんのケツばっかり\0追っとるからこないなことになるんや…" },
    { 0, 0, "まあ、わいも原稿できてへんねんけどな…\0って、誰の本や…これ？" },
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
    { 256, 0, "目標！\0１日１０エリア攻略！" },
};

ccEvMsgData pcMsg31_10[2] = {
    { 1, 0, "それでは拙者、アリシア殿に恋文なぞを\0綴っている最中でしたので失礼するで\0ござる！" },
    { 0, 0, "…あ、くれぐれもアリシア殿には拙者の\0この秘めし想いはご内密に…\0だって照れるでござるよ、ニンとも！" },
};

ccEvMsgData pcMsg31_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg31_01[1] = {
    { 0, 0, "ちょっとレベルの高い\0エリアに行ったら全滅してしまった…\0まだまだでござる" },
};

ccEvMsgData pcMsg31_11[1] = {
    { 0, 0, "ちょっとネコミミ度の高い\0サイトに行ったらドキドキしたでござる…\0まだまだでござる" },
};

ccEvMsgData pcMsg31_21[1] = {
    { 0, 0, "これで送ったら、きっと睦月殿怒るでござ\0ろうなぁ…。しからば忍法でなんとかマイ\0ルドなネタにするでござる" },
};

ccEvMsgData pcMsg31_02[1] = {
    { 0, 0, "オルカという有名なＰＣの話を聞いた\0一緒に冒険してみたいものでござる" },
};

ccEvMsgData pcMsg31_12[2] = {
    { 1, 0, "せ、拙者ここだけの話、街でたまに会う\0アリシア殿やステア殿を見ると、なぜか\0胸がキュンとなるでござる" },
    { 0, 0, "これがもしかして恋ってヤツなんでござ\0ろうか？" },
};

ccEvMsgData pcMsg31_22[2] = {
    { 1, 0, "かの有名なオルカ殿にもぜひこの原稿\0を読んでもらいたいでござるなぁ…" },
    { 0, 0, "やはりオルカ殿にも濃いと\0言われるのでござろうか…%F" },
};

ccEvMsgData pcMsg31_03[1] = {
    { 0, 0, "サーバーが落ちたせいで、途中\0までの冒険の記録が無駄になった\0でござる" },
};

ccEvMsgData pcMsg31_13[2] = {
    { 1, 0, "うーむ…忍法でアリシア殿やステア殿\0に色んなことを……" },
    { 0, 0, "ハッ！\0忍の秘密を聞いちゃダメでござる！！" },
};

ccEvMsgData pcMsg31_23[1] = {
    { 0, 0, "そ、そうでござる！\0原稿が遅れたのはサーバーが落ちたせい\0にしてしまえばいいでござるよ！" },
};

ccEvMsgData pcMsg31_04[1] = {
    { 0, 0, "Λサーバーが解放になったし\0今日は冒険しまくりでござる" },
};

ccEvMsgData pcMsg31_14[1] = {
    { 0, 0, "Λ server opened so I'm going to\0play like there's no tomorrow.\0" },
};

ccEvMsgData pcMsg31_24[1] = {
    { 0, 0, "Λ server opened so I'm going to\0play like there's no tomorrow.\0" },
};

ccEvMsgData pcMsg31_05[1] = {
    { 0, 0, "なんだか最近、\0サーバートラブルが多い\0でござるな…" },
};

ccEvMsgData pcMsg31_15[1] = {
    { 0, 0, "There seems to be quite a lot\0of server problems lately..." },
};

ccEvMsgData pcMsg31_25[1] = {
    { 0, 0, "There seems to be quite a lot\0of server problems lately..." },
};

ccEvMsgData pcMsg31_06[1] = {
    { 0, 0, "ハッカー達には本当に\0困ったモンでござるな…" },
};

ccEvMsgData pcMsg31_16[1] = {
    { 0, 0, "アリシア殿をコッソリ見つめるのが最近の\0日課でござる。なぁに、忍法隠れ身の術を\0使ってるのでバレないでござるよ！" },
};

ccEvMsgData pcMsg31_26[2] = {
    { 1, 0, "睦月殿の同人誌に原稿を描いてくれと\0言われてるのでござるが、とんでもなく\0危険なネタになってしまったでござる…" },
    { 0, 0, "拙者とアリシア殿とのラブロマンスなんで\0ござるが…やはり勝手に他人のプレイヤーを\0同人誌に出してはマズいでござろうか…" },
};

ccEvMsgData pcMsg31_07[1] = {
    { 0, 0, "さあ、気分を一新して\0さらなる冒険に挑むでござる！" },
};

ccEvMsgData pcMsg31_17[2] = {
    { 1, 0, "隠れ身の術でアリシア殿をこっそり見つめて\0いたのでござるが、睦月殿に見つかって\0アリシア殿にバラされてしまったでござる…" },
    { 0, 0, "しかし、そんな拙者をアリシア殿は笑って\0許してくれたでござるよ…%7\0アリシア殿は拙者の太陽でござる！" },
};

ccEvMsgData pcMsg31_27[1] = {
    { 0, 0, "まあ…\0とりあえずカレーでも食べて、原稿のことは\0あとで考えるでござる…" },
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
    { 256, 0, "こんにちわー！\0双剣士の鈴だヨ！\0" },
};

ccEvMsgData pcMsg32_10[1] = {
    { 0, 0, "…私が誰だかバレてないよネ？\0え、あーいや～…何でもないの！（笑）\0ボロ出さない内に口チャック！！" },
};

ccEvMsgData pcMsg32_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg32_01[1] = {
    { 0, 0, "キミもこのゲームはじめたばかり？\0実はアタシもだヨ！" },
};

ccEvMsgData pcMsg32_11[1] = {
    { 0, 0, "キミ、テレビとかって見るほう？\0ツーリング娘。って知ってル？？\0鈴木遊夏ちゃんなんてかわいいよネ！" },
};

ccEvMsgData pcMsg32_21[1] = {
    { 0, 0, "なンだか忙しくってあんまりやれないから\0なかなかレベルが上がんないヨ！" },
};

ccEvMsgData pcMsg32_02[1] = {
    { 0, 0, "オルカってＰＣ知ってる？\0なんかすごく有名人なんだヨ！" },
};

ccEvMsgData pcMsg32_12[2] = {
    { 1, 0, "この間の遊夏ちゃんオーストラリア横断\0１５０００ｋｍツーリング見た？\0ンもう、あれ大変だったんだから！" },
    { 0, 0, "じゃなかった。\0スゴク大変そうだったよネ！" },
};

ccEvMsgData pcMsg32_22[2] = {
    { 1, 0, "たまに私と違う人がこのキャラやってる\0こともあるから～。私が仕事で忙しいと\0き、レベル上げてもらってンの%5" },
    { 0, 0, "でもどんな顔してやってるンだろ、マネー\0…！　え、えっと…ホラ！\0マ、マネキン作ってる人なんだっ！" },
};

ccEvMsgData pcMsg32_03[1] = {
    { 0, 0, "この間、サーバー落ちたときは\0いろいろ大変だったヨ…" },
};

ccEvMsgData pcMsg32_13[1] = {
    { 0, 0, "さすがに今回のロケは疲れたナ～！\0え？　…あ～…ホラ…ロケットよ！\0いやぁ…もースゴイ打ち上げだったなぁ！" },
};

ccEvMsgData pcMsg32_23[1] = {
    { 0, 0, "ツーリング娘。のトレカ出たの知ってる？\0遊夏ちゃん、写真うつりが気にいらなかった\0みたいだヨ…ハァ～…" },
};

ccEvMsgData pcMsg32_04[1] = {
    { 0, 0, "Λサーバーがやっと解禁！\0別に用事がなくてもなんか\0ワクワクしてくるヨ！" },
};

ccEvMsgData pcMsg32_14[1] = {
    { 0, 0, "Λ server is finally open!\0Even if I don't have to go,\0it's exciting!" },
};

ccEvMsgData pcMsg32_24[1] = {
    { 0, 0, "Λ server is finally open!\0Even if I don't have to go,\0it's exciting!" },
};

ccEvMsgData pcMsg32_05[1] = {
    { 0, 0, "せっかくレベルが上がってきたのに\0サーバートラブルには腹が立つヨ！" },
};

ccEvMsgData pcMsg32_15[1] = {
    { 0, 0, "After all that work leveling up\0it's all wasted because of server\0problems!! I'm pissed off!!" },
};

ccEvMsgData pcMsg32_25[1] = {
    { 0, 0, "After all that work leveling up\0it's all wasted because of server\0problems!! I'm pissed off!!" },
};

ccEvMsgData pcMsg32_06[1] = {
    { 0, 0, "ハッカーさん達も、\0イタズラしないであたしと一緒に\0冒険すればいいんだヨ！" },
};

ccEvMsgData pcMsg32_16[2] = {
    { 1, 0, "鈴木遊夏ちゃんのいるツーリング娘。って\0アイドルグループ知ってる？\0あのプロデューサーのつんつくさんってさ…" },
    { 0, 0, "…ここだけの話…\0かなりのロリコンだヨ…%B\0秘密だヨ！　口チャックだヨ！" },
};

ccEvMsgData pcMsg32_26[2] = {
    { 1, 0, "いやぁ、ここんとこずっとレコーディング\0してて…あっ、インディーズのね！\0えーと…バンドやってるのヨ、うん" },
    { 0, 0, "まあ、それはそれとしてキミはもちろん\0今度出る鈴木遊夏ちゃんのソロシングル\0買うよね？！" },
};

ccEvMsgData pcMsg32_07[1] = {
    { 0, 0, "これからが本番！\0もっともっとやりこむヨ！" },
};

ccEvMsgData pcMsg32_17[2] = {
    { 1, 0, "またツーリング娘。のメンバー増えたけど\0あんなのお子ちゃまだよネ～！\0鈴木遊夏ちゃんの方が断然かわいいよ！" },
    { 0, 0, "…ね？%N" },
};

ccEvMsgData pcMsg32_27[2] = {
    { 1, 0, "実はサ～…今まで黙ってたんだけど…\0…内緒だヨ？\0ツーリング娘。っているじゃない？" },
    { 0, 0, "私さ…\0ん…\0やっぱいいや、ヒ・ミ・ツ（笑）" },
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
    { 256, 0, "ハッ！\0今日もパトロールは気持ちがいい！" },
};

ccEvMsgData pcMsg33_10[1] = {
    { 0, 0, "ハッ！\0報告は以上であります！！\0" },
};

ccEvMsgData pcMsg33_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg33_01[1] = {
    { 0, 0, "ハッ！\0私はこのゲームの秩序を守るために\0自発的にパトロールを行なっている" },
};

ccEvMsgData pcMsg33_11[1] = {
    { 0, 0, "ハッ！\0私も紅衣の騎士団のように他のプレイヤー\0にとって心強い存在にならなくては！" },
};

ccEvMsgData pcMsg33_21[2] = {
    { 0, 0, "ハッ！\0本官はダンスが得意なのである！\0何のダンスかって…？" },
    { 0, 0, "そりゃコザックだけに…（以下検閲削除）" },
};

ccEvMsgData pcMsg33_02[1] = {
    { 0, 0, "ハッ！\0私が目標とするのは\0オルカというＰＣだ！" },
};

ccEvMsgData pcMsg33_12[2] = {
    { 1, 0, "ハッ！\0本官の駐屯する交番にはオタクなゴリラ\0がいるが、ああはなりたくないものだ…" },
    { 0, 0, "ゴリも少しはオルカというＰＣを\0見習って欲しいのである" },
};

ccEvMsgData pcMsg33_22[2] = {
    { 1, 0, "ハッ！\0な…\0な…" },
    { 0, 0, "なんじゃこりゃあああ！！！！\0買ってきたハンバーガーに石が入って\013いたのである%F\0\0" },
};

ccEvMsgData pcMsg33_03[1] = {
    { 0, 0, "ハッ！\0サーバーが落ちるのだけは\0私のパトロールでは防げん…" },
};

ccEvMsgData pcMsg33_13[1] = {
    { 0, 0, "ハッ！\0サーバーは会議室で落ちたのではない！\0「ＴＨＥ　ＷＯＲＬＤ」で落ちたのだ！" },
};

ccEvMsgData pcMsg33_23[2] = {
    { 1, 0, "ハッ！\0回線が速すぎるものはスピード違反で\0逮捕である！" },
    { 0, 0, "本官は…まだアナログなのである…" },
};

ccEvMsgData pcMsg33_04[1] = {
    { 0, 0, "ハッ！\0Λサーバーが解禁したせいで\0パトロール範囲が広くなってしまった" },
};

ccEvMsgData pcMsg33_14[1] = {
    { 0, 0, "Hah!\0I've expanded the patrol now that\0Λ server is open." },
};

ccEvMsgData pcMsg33_24[1] = {
    { 0, 0, "Hah!\0I've expanded the patrol now that\0Λ server is open." },
};

ccEvMsgData pcMsg33_05[1] = {
    { 0, 0, "ハッ！\0この不自然なサーバートラブルは\0何かの事件の前兆なのか？" },
};

ccEvMsgData pcMsg33_15[1] = {
    { 0, 0, "Hah!\0Is all the server problems a\0warning?" },
};

ccEvMsgData pcMsg33_25[1] = {
    { 0, 0, "Hah!\0Is all the server problems a\0warning?" },
};

ccEvMsgData pcMsg33_06[1] = {
    { 0, 0, "ハッ！\0ハッカーどもが絡んでいたとは\0まったく許せん連中だ！" },
};

ccEvMsgData pcMsg33_16[1] = {
    { 0, 0, "あの頃は…ハッ！\0交番勤務の頃を思い出していたのである\0決してモノマネではないのである！" },
};

ccEvMsgData pcMsg33_26[1] = {
    { 0, 0, "ハッ！\0安さんにも困り者だよ…娘がいるのに\0カフェバーのママにベタぼれで…" },
};

ccEvMsgData pcMsg33_07[1] = {
    { 0, 0, "ハッ！　不思議だ！\0いつもと同じ町並みが、\0なぜか違って見える気がする" },
};

ccEvMsgData pcMsg33_17[2] = {
    { 1, 0, "ハッ！　どうだ、この気合！\0私は空手、柔道、拳法、日本舞踊、書道…\0もろもろ合わせて５６段の…" },
    { 0, 0, "ファイターだ！！" },
};

ccEvMsgData pcMsg33_27[2] = {
    { 1, 0, "ハッ！\0何も事件が起こらないのもヒマだな…" },
    { 0, 0, "キミ、何かやってみたまえ\0本官が捕まえてあげるから" },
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
    pcMsg33_14,
    pcMsg33_24,
    pcMsg33_05,
    pcMsg33_15,
    pcMsg33_25,
    pcMsg33_06,
    pcMsg33_16,
    pcMsg33_26,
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
    { 256, 0, "やあ！\0調子はどうフー？" },
};

ccEvMsgData pcMsg34_10[2] = {
    { 1, 0, "おっと、こんなにキミばかりと話していたら\0ファンの子がヤキモチやくフー\0フッ、人気者はつらいフー…" },
    { 0, 0, "また今度お話してあげるフー" },
};

ccEvMsgData pcMsg34_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg34_01[1] = {
    { 0, 0, "わからないことがあったら\0ボクに聞くフー" },
};

ccEvMsgData pcMsg34_11[1] = {
    { 0, 0, "こう見えても「ＴＨＥ　ＷＯＲＬＤ」内では\0アイドル的存在なんだフー" },
};

ccEvMsgData pcMsg34_21[1] = {
    { 0, 0, "このフーっていう語尾はアリュー語って\0言って一部で流行ってるんだフー！" },
};

ccEvMsgData pcMsg34_02[1] = {
    { 0, 0, "オルカってＰＣちょっと有名！\0けど、ボクほどじゃないフー" },
};

ccEvMsgData pcMsg34_12[1] = {
    { 0, 0, "バルムンクも可哀想なヤツだフー\0ボクにアイドルの座を取られたもんで\0何かとすぐスネるようになったフー" },
};

ccEvMsgData pcMsg34_22[1] = {
    { 0, 0, "他のアリュー語をレクチャーするフー\0“ファーストやっフー！”\0おはようの代わりに使うフー%J" },
};

ccEvMsgData pcMsg34_03[1] = {
    { 0, 0, "ネットゲームでサーバートラブルは\0つきものフー\0気にしない気にしない！" },
};

ccEvMsgData pcMsg34_13[1] = {
    { 0, 0, "この前、“アリューたんを囲む会”って\0集まりをやったフー。もうモテてモテて\0たまらなかったフー！" },
};

ccEvMsgData pcMsg34_23[1] = {
    { 0, 0, "アリュー語は留まることを知らないフー！\0“マンモスやっフー”\0すごく嬉しいときの表現だフー%J" },
};

ccEvMsgData pcMsg34_04[1] = {
    { 0, 0, "Λサーバー解禁！\0今日もたっぷり冒険して\0満足フー！" },
};

ccEvMsgData pcMsg34_14[1] = {
    { 0, 0, "Yo, Λ server is open!\0I'm gonna explore all day long!" },
};

ccEvMsgData pcMsg34_24[1] = {
    { 0, 0, "Yo, Λ server is open!\0I'm gonna explore all day long!" },
};

ccEvMsgData pcMsg34_05[1] = {
    { 0, 0, "サーバートラブルが多くて\0困ったフー\0しばらく来るのやめようかなあ" },
};

ccEvMsgData pcMsg34_15[1] = {
    { 0, 0, "Yo, there's too many server\0problems.\0Think I'm gonna stay low..." },
};

ccEvMsgData pcMsg34_25[1] = {
    { 0, 0, "Yo, there's too many server\0problems.\0Think I'm gonna stay low..." },
};

ccEvMsgData pcMsg34_06[1] = {
    { 0, 0, "ボクはハッカーのこと\0大っ嫌いだフー！" },
};

ccEvMsgData pcMsg34_16[1] = {
    { 0, 0, "きっとボクの人気をねたんでハッカーが\0ひどいことをしてるんだフー！\0…アイドルはつらいフー…" },
};

ccEvMsgData pcMsg34_26[2] = {
    { 1, 0, "この前「ワー通」からコラムを書いてほしい\0と依頼があったフー…\0モテすぎるのも困り者フーね…" },
    { 0, 0, "でも、モテてるのはアリューたんであって\0リアルのボクは普通の人フー…\0時々、そう考えてはさみしくなるフー…" },
};

ccEvMsgData pcMsg34_07[1] = {
    { 0, 0, "なんだか最近\0ザ・ワールドに来ると\0不思議にワクワクしてくるフー" },
};

ccEvMsgData pcMsg34_17[2] = {
    { 1, 0, "この前、カルミナ・ガデリカの広場で\0アリューたんのリサイタルを開いたフー！\0ファンがいっぱい集まったフー！" },
    { 0, 0, "でも、なんだかリサイタル以来、ファンの\0集まりが悪いフーけど、どうかしたのか\0フー？" },
};

ccEvMsgData pcMsg34_27[2] = {
    { 1, 0, "この前、うっかりリアルで語尾に\0フーってつけちゃったフー…" },
    { 0, 0, "「すみませんフー、これくださいフー」\0「…は？」\0…もうあの店にはいけないフー%N" },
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
    { 256, 0, "ボンジョルノ！\0ワタシはアルファ市五郎デース！" },
};

ccEvMsgData pcMsg35_10[2] = {
    { 1, 0, "アー…\0チョトソノ日本語ワカラナイデース…\0チョト日本語勉強シテキマース…" },
    { 0, 0, "マタアトデお話シテクサーイ" },
};

ccEvMsgData pcMsg35_20[1] = {
    { 256, 0, "" },
};

ccEvMsgData pcMsg35_01[1] = {
    { 0, 0, "お元気デスカー？\0ワタシは絶好調デース！" },
};

ccEvMsgData pcMsg35_11[1] = {
    { 0, 0, "イターリアでは毎日スパゲッティねー！\0ペペロンチーノナッポーリターン！" },
};

ccEvMsgData pcMsg35_21[2] = {
    { 1, 0, "ワタシ、産まれはフィレンツェ、育ちは\0葛飾ネー。バリバリの江戸ッ子ヨー！\0江戸前寿司知ってルー？" },
    { 0, 0, "ワタシ一番好き、アボガド巻きネー！" },
};

ccEvMsgData pcMsg35_02[1] = {
    { 0, 0, "ＯＨ！　ブラーボォ！\0あなたオルカと一緒にいた人デスネ？" },
};

ccEvMsgData pcMsg35_12[1] = {
    { 0, 0, "オルカとアナタにワタシのスパゲッティ\0食べさせたいネー！\0市五郎エキスたっぷりヨー！！" },
};

ccEvMsgData pcMsg35_22[1] = {
    { 0, 0, "スシクイネー！\0てやんデェ！　ブラボーめ！！" },
};

ccEvMsgData pcMsg35_03[1] = {
    { 0, 0, "サーバーが落ちるなんて最悪デース\0今日は早く帰りマース" },
};

ccEvMsgData pcMsg35_13[2] = {
    { 1, 0, "オー…ブラボー…\0リトルホームシックね…\0ダイジョブ、全然平気ヨー%N" },
    { 0, 0, "オヤジとオフクロの奴…\0元気にしてるかなぁ…\0おっと、素になちゃったネー！" },
};

ccEvMsgData pcMsg35_23[1] = {
    { 0, 0, "ワタシ、元気でもサーバー元気ないネ…\0ワタシの寿司食べて元気出すヨー！\0ヘイ、お待ち！　特製ジャム巻きネ！" },
};

ccEvMsgData pcMsg35_04[1] = {
    { 0, 0, "ブラーボォ！\0Λサーバーが解禁デース！\0ワタシのやる気も急上昇中ー！" },
};

ccEvMsgData pcMsg35_14[1] = {
    { 0, 0, "Bravo! Bravissimo!\0Λ server is open for business!\0My passion is burning new!" },
};

ccEvMsgData pcMsg35_24[1] = {
    { 0, 0, "Bravo! Bravissimo!\0Λ server is open for business!\0My passion is burning new!" },
};

ccEvMsgData pcMsg35_05[1] = {
    { 0, 0, "なんだか、最近不安デース\0昔の明るいザ・ワールドに\0戻れるんでショウカ？" },
};

ccEvMsgData pcMsg35_15[1] = {
    { 0, 0, "Lately, I am worried.\0I wonder if we can return to the\0good old days of The World..." },
};

ccEvMsgData pcMsg35_25[1] = {
    { 0, 0, "Lately, I am worried.\0I wonder if we can return to the\0good old days of The World..." },
};

ccEvMsgData pcMsg35_06[1] = {
    { 0, 0, "なんだか、最近不安デース\0昔の明るいザ・ワールドに\0戻れるんでショウカ？" },
};

ccEvMsgData pcMsg35_16[2] = {
    { 1, 0, "ミー、粋な言い回しスゴクなたヨ！\0スゴイ、マジで聞いて聞いて！" },
    { 0, 0, "てやんでぇ、ブラボーめ！\0なんデェ、なんデェ！\0紳士くさい顔しやガッテ！！" },
};

ccEvMsgData pcMsg35_26[2] = {
    { 1, 0, "ニポンジン、ほんとトロ好きネー！\0コトワザあるの、ミー知ってるヨ！\0「トロは食べても心は錦鯉」" },
    { 0, 0, "トロと錦鯉、\0どっちが食べたいデスカー？！\0ニポンジン、サカナねー！" },
};

ccEvMsgData pcMsg35_07[1] = {
    { 0, 0, "あなたにグラッチェ！\0すべてのＰＣにもグラッチェ！" },
};

ccEvMsgData pcMsg35_17[2] = {
    { 1, 0, "この前、カルミィナ・ガデーリカの広場で\0アリューって人が歌っテータデスケド\0「ボエ～」言ってターヨ！" },
    { 0, 0, "ミー、耳がちぎれとブかと思っターヨ！\0バグってたのはアノ歌のせいじゃ\0ないデースカ？！" },
};

ccEvMsgData pcMsg35_27[2] = {
    { 1, 0, "ミーの祖国、イターリアは愉快な国ネ！\0トマトを投げたり、トマトを食べたり、\0トマトと踊ったりするーヨ！" },
    { 0, 0, "ナンデヤネン！！\0…どーデスか、今のツッコーミ？！" },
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
    pcMsg35_15,
    pcMsg35_25,
    pcMsg35_06,
    pcMsg35_16,
    pcMsg35_26,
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

ccEvMsgData tpcMsg0_01[1] = {
    { 256, 0, "トレードしませんか？" },
};

ccEvMsgData* tpcMsg0[1] = { tpcMsg0_01 };

ccEvMsgData tpcMsg1_01[1] = {
    { 256, 0, "トレードしませんか？" },
};

ccEvMsgData* tpcMsg1[1] = { tpcMsg1_01 };

ccEvMsgData tpcMsg2_01[1] = {
    { 256, 0, "トレードしませんか？" },
};

ccEvMsgData* tpcMsg2[1] = { tpcMsg2_01 };

ccEvMsgData tpcMsg3_01[1] = {
    { 256, 0, "トレードしませんか？" },
};

ccEvMsgData* tpcMsg3[1] = { tpcMsg3_01 };

ccEvMsgData tpcMsg4_01[1] = {
    { 256, 0, "トレードしませんか？" },
};

ccEvMsgData* tpcMsg4[1] = { tpcMsg4_01 };

ccEvMsgData tpcMsg5_01[1] = {
    { 256, 0, "トレードしませんか？" },
};

ccEvMsgData* tpcMsg5[1] = { tpcMsg5_01 };

ccEvMsgData tpcMsg6_01[1] = {
    { 256, 0, "トレードしませんか？" },
};

ccEvMsgData* tpcMsg6[1] = { tpcMsg6_01 };

ccEvMsgData tpcMsg7_01[1] = {
    { 256, 0, "トレードしませんか？" },
};

ccEvMsgData* tpcMsg7[1] = { tpcMsg7_01 };

ccEvMsgData spcMsg1_01[2] = {
    { 256, 0, "キミと一緒だと\0タイクツしないなぁ" },
    { 0, 0, "君の腕輪の力\0今日も楽しみにしてるよ" },
};

ccEvMsgData spcMsg1_02[2] = {
    { 256, 0, "キミ戸一緒だと\0隊クツ竹刀なぁ" },
    { 0, 0, "キミの腕輪の力\0凶モ楽しみにし照るヨ" },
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
    { 256, 0, "よお！\0このゲームには慣れたか？\0" },
    { 0, 0, "戦闘中はオレが援護するから\0安心しな！" },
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
    { 256, 0, "何だよ、文句あるのか？" },
    { 0, 0, "あんまり１人で前に出るなよ！\0お前は弱ぇーんだから…" },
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
    { 256, 0, "おう、どうした？" },
    { 0, 0, "刀を持ってたら、\0俺にゆずってくれねえか？" },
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
    { 256, 0, "よお！\0サインが欲しいのか？" },
    { 0, 0, "俺がかっこいいからって\0そんなに見つめるなよ" },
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
    { 256, 0, "調子はどうだ？\0\0" },
    { 0, 0, "レベルの低い敵にも\0油断するなよ\0" },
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
    { 256, 0, "………\0\0" },
    { 0, 0, "もっと…強くなりたい！" },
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
    { 256, 0, "おお！　いい目をした人よ！\0私に勇気付けて欲しいのか！？" },
    { 0, 0, "ユニークなアイテムがあったらくれ！\0もれなく私の感謝をプレゼントだ！" },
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
    { 256, 0, "さて、\0君は何をして欲しいのかな？" },
    { 0, 0, "もし、良かったら\0トレードでもしてみるかね？" },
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
    { 256, 0, "ん？　なあに？\0\0" },
    { 0, 0, "エノコロ草…どこかに落ちてないかな？" },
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
    { 256, 0, "はい！\0なんですか？" },
    { 0, 0, "もっともっと\0いっぱい強くなれるといいですね！" },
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
    { 256, 0, "ん、どうしたん？" },
    { 0, 0, "せっかくやし、\0何かプレゼントもらったるわ" },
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
    { 256, 0, "なんだ？" },
    { 0, 0, "話すことは別にない！" },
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
    { 256, 0, "はい、何かご用ですか？" },
    { 0, 0, "あなた様のおかげで\0道に迷わなくなりました" },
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
    { 256, 0, "ん？\0何か用？" },
    { 0, 0, "何よ？　トレードしたいの？\0つまらないもの出したら承知しないわよ！" },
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
    { 256, 0, "えへへ～\0なんかワクワクするよね%5" },
    { 0, 0, "なになに？\0トレードするぅ？" },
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
    { 256, 0, "何か用？" },
    { 0, 0, "フフフ…\0たまには「普通のプレイ」も\0悪くないわね" },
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
    { 256, 0, "好きにすれば…\0\0" },
    { 0, 0, "…話す事はないよ" },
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
    { 256, 0, "なんでしょう？\0\0" },
    { 0, 0, "あなたの望む方向に、道はあります。\0――きっと" },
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
    { 256, 0, "俺、お得だよ" },
    { 0, 0, "ダンジョン、行こうよ～\0\0" },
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

ccEvMsgData spcMsgPartyIn10_1 = { 256, 0, "よし、行こう" };

ccEvMsgData spcMsgPartyIn10_2 = { 256, 0, "オッケー！" };

ccEvMsgData spcMsgPartyIn10_3 = { 256, 0, "しかたねえな…\0行ってやるよ！" };

ccEvMsgData spcMsgPartyIn10_4 = { 256, 0, "よお、お前さんか\0ちょっと待ってな" };

ccEvMsgData spcMsgPartyIn10_5 = { 256, 0, "オレと遊びたいんだな？\0よっしゃ！　すぐ行くぜ" };

ccEvMsgData spcMsgPartyIn10_6 = { 256, 0, "まかせろ！" };

ccEvMsgData spcMsgPartyIn10_7 = { 256, 0, "……すぐ行く" };

ccEvMsgData spcMsgPartyIn10_8 = { 256, 0, "おお！　いい目をした人よ！\0果てなき冒険にいざ行かん！" };

ccEvMsgData spcMsgPartyIn10_9 = { 256, 0, "やあ、君か\0今そちらに向かうので\0しばらく待ってくれ" };

ccEvMsgData spcMsgPartyIn10_10 = { 256, 0, "あの…よろしく\0\0" };

ccEvMsgData spcMsgPartyIn10_11 = { 256, 0, "ご連絡ありがとうございます！\0今日はがんばります！" };

ccEvMsgData spcMsgPartyIn10_12 = { 256, 0, "呼んでくれてありがとぉな\0今日はガンガン稼ぐでぇ～！" };

ccEvMsgData spcMsgPartyIn10_13 = { 256, 0, "オマエか！\0…すぐ行く！" };

ccEvMsgData spcMsgPartyIn10_14 = { 256, 0, "本日は、よろしくお願い\0いたします" };

ccEvMsgData spcMsgPartyIn10_15 = { 256, 0, "よーし、行くわよ！" };

ccEvMsgData spcMsgPartyIn10_16 = { 256, 0, "よーし、行こう！" };

ccEvMsgData spcMsgPartyIn10_17 = { 256, 0, "ウフフ…\0今日はよろしくね" };

ccEvMsgData spcMsgPartyIn10_18 = { 256, 0, "…遅いよ" };

ccEvMsgData spcMsgPartyIn10_19 = { 256, 0, "…そうですね\0…私に手伝える事ありますか？" };

ccEvMsgData spcMsgPartyIn10_20 = { 256, 0, "つー事で、よろしく" };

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

ccEvMsgData spcMsgPartyIn11_1 = { 256, 0, "よし、逝ＫＯＵ\0\0" };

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

ccEvMsgData spcMsgPartyIn20_1 = { 256, 0, "おや？\0気が変わったの" };

ccEvMsgData spcMsgPartyIn20_2 = { 256, 0, "そーだろそーだろ？\0オレがいないと心細いか" };

ccEvMsgData spcMsgPartyIn20_3 = { 256, 0, "おいおい！　コロコロ変えんなよ！\0ホントにしょうがねえな" };

ccEvMsgData spcMsgPartyIn20_4 = { 256, 0, "どうした？\0やっぱり俺が必要か？\0" };

ccEvMsgData spcMsgPartyIn20_5 = { 256, 0, "へいへい！\0いつでもお供しますぜ\0" };

ccEvMsgData spcMsgPartyIn20_6 = { 256, 0, "気が変わったのか？\0まあ、俺はかまわんが…" };

ccEvMsgData spcMsgPartyIn20_7 = { 256, 0, "…また？" };

ccEvMsgData spcMsgPartyIn20_8 = { 256, 0, "やはりこの私が必要か！？\0うむうむ！" };

ccEvMsgData spcMsgPartyIn20_9 = { 256, 0, "予定変更か？\0計画は明確にな" };

ccEvMsgData spcMsgPartyIn20_10 = { 256, 0, "え…また行くの？\0べつにいいけど…" };

ccEvMsgData spcMsgPartyIn20_11 = { 256, 0, "はい！　わかりました\0がんばりましょうね！" };

ccEvMsgData spcMsgPartyIn20_12 = { 256, 0, "ん、また行くん？\0別にいいけどね\0" };

ccEvMsgData spcMsgPartyIn20_13 = { 256, 0, "また行くのか\0…わかった" };

ccEvMsgData spcMsgPartyIn20_14 = { 256, 0, "はい、もう一度ですね\0よろこんでお供させていただきます" };

ccEvMsgData spcMsgPartyIn20_15 = { 256, 0, "なーに？\0あたしがいないと心細いんでしょ？" };

ccEvMsgData spcMsgPartyIn20_16 = { 256, 0, "ん？　まだ冒険するんだ？\0よかったぁ、まだ物足りなかったんだ" };

ccEvMsgData spcMsgPartyIn20_17 = { 256, 0, "あら？\0まだ私に用事があるのかしら" };

ccEvMsgData spcMsgPartyIn20_18 = { 256, 0, "ウザイよ、も～\0\0" };

ccEvMsgData spcMsgPartyIn20_19 = { 256, 0, "参ります。\0少しはレベルアップもしましたし" };

ccEvMsgData spcMsgPartyIn20_20 = { 256, 0, "おや～、またお会いしましたね" };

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

ccEvMsgData spcMsgPartyIn21_1 = { 256, 0, "ＯＹＡ？\0気が変割ったノ\0000" };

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

ccEvMsgData spcMsgPartyOut10_1 = { 256, 0, "今日は楽しかったよ\0また会おう…気が向いたらね" };

ccEvMsgData spcMsgPartyOut10_2 = { 256, 0, "じゃあな！\0明日の学校、寝坊するなよ！" };

ccEvMsgData spcMsgPartyOut10_3 = { 256, 0, "じゃあな！\0気が向けばまた付き合ってやるよ" };

ccEvMsgData spcMsgPartyOut10_4 = { 256, 0, "世話になったな\0また会おうぜ！" };

ccEvMsgData spcMsgPartyOut10_5 = { 256, 0, "じゃーな！\0また冒険しようぜ" };

ccEvMsgData spcMsgPartyOut10_6 = { 256, 0, "俺の力が必要なときは、また呼んでくれ！\0じゃあな！" };

ccEvMsgData spcMsgPartyOut10_7 = { 256, 0, "…さらば" };

ccEvMsgData spcMsgPartyOut10_8 = { 256, 0, "すばらしき冒険であった\0さらばだ、いい目をした人！" };

ccEvMsgData spcMsgPartyOut10_9 = { 256, 0, "なかなか実りのある冒険だったよ\0また呼んでくれ" };

ccEvMsgData spcMsgPartyOut10_10 = { 256, 0, "今日はありがとう\0それじゃ、バイバイ…" };

ccEvMsgData spcMsgPartyOut10_11 = { 256, 0, "どうもありがとうございました！\0また、よろしくお願いします！" };

ccEvMsgData spcMsgPartyOut10_12 = { 256, 0, "ん～イマイチ儲からんかったなぁ…\0次はガッポリかせごうな！" };

ccEvMsgData spcMsgPartyOut10_13 = { 256, 0, "うむ、わかった\0さらばだ！" };

ccEvMsgData spcMsgPartyOut10_14 = { 256, 0, "今日はお世話になりました\0ごきげんよう" };

ccEvMsgData spcMsgPartyOut10_15 = { 256, 0, "じゃーね！\0次に冒険するときはすぐ呼びなさい！" };

ccEvMsgData spcMsgPartyOut10_16 = { 256, 0, "バイバーイ%5%C\0今日は楽しかったよー\0\0\0\0\0" };

ccEvMsgData spcMsgPartyOut10_17 = { 256, 0, "じゃ、またね" };

ccEvMsgData spcMsgPartyOut10_18 = { 256, 0, "もう、行っていい？" };

ccEvMsgData spcMsgPartyOut10_19 = { 256, 0, "…おやすみなさい" };

ccEvMsgData spcMsgPartyOut10_20 = { 256, 0, "次の連絡を待て！\0じゃ、バイバ～イ" };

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

ccEvMsgData spcMsgPartyOut11_1 = { 256, 0, "今日ハ楽し買った予\0また会王…機我ムい鱈ネ" };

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
    { 256, 0, "フーン…\0で、なんに使うのコレ？\0" },
    { 256, 0, "サンキュー！\0ありがたくもらっておくよ" },
    { 256, 0, "サンキュー！\0キミって本当に\0気前がいいんだね" },
    { 256, 0, "キミってまるで\0ボクの欲しいものが\0わかってるみたいだね？" },
    { 256, 0, "アリガトウ…\0なんか照れくさいね\0本気でお礼を言うのって" },
};

ccEvMsgData spcMsgPresent10_2[5] = {
    { 256, 0, "ああ…\0せっかくだからもらっとくか" },
    { 256, 0, "サンキュー\0もらっとくよ！" },
    { 256, 0, "お、ずいぶん太っ腹だな？\0これ、けっこういいアイテムだぜ\0ありがとな！" },
    { 256, 0, "おおっ！　ラッキー！\0ちょうど欲しかったんだ" },
    { 256, 0, "本当にもらっていいのか？\0スゲエ！　ありがとうな\0" },
};

ccEvMsgData spcMsgPresent10_3[5] = {
    { 256, 0, "ちっ、こんなもん\0人に押し付けやがって！" },
    { 256, 0, "ああ、くれるってんなら\0使ってやるぜ" },
    { 256, 0, "まったく…\0気前のいい奴だな、お前は" },
    { 256, 0, "ば、馬鹿野郎！\0こんな高いもんプレゼントされても\0礼なんかできねえぞ" },
    { 256, 0, "くそ、こんなものもらったら\0言うしかねえじゃねえか…\0…あ、ありがとう" },
};

ccEvMsgData spcMsgPresent10_4[5] = {
    { 256, 0, "一応もらっとくが…\0クズアイテムだな" },
    { 256, 0, "お、わりいな！\0\0" },
    { 256, 0, "わりいな\0ありがたく使わせてもらうぜ" },
    { 256, 0, "おお、コイツは使えるぜ\0ありがとよ！" },
    { 256, 0, "こんなときはもっと感謝の言葉を\0知っていたらと思うぜ…\0ありがとよ" },
};

ccEvMsgData spcMsgPresent10_5[5] = {
    { 256, 0, "おいおい！\0こんなモン、いつ使うんだ？" },
    { 256, 0, "ＯＫ！\0もらっとくぜ" },
    { 256, 0, "お、サンキュー\0けっこう使えるんだよな、コレ" },
    { 256, 0, "スゲーぜ！\0けっこう高いアイテムだろ？\0サンキューな！" },
    { 256, 0, "わぉ～！　スゲエな！\0これ欲しかったんだよ！\0お礼は…出世払いって事で勘弁な！" },
};

ccEvMsgData spcMsgPresent10_6[5] = {
    { 256, 0, "…わかった\0もらっておこう" },
    { 256, 0, "うむ、ありがとう" },
    { 256, 0, "ありがとう！\0もらっておくぞ" },
    { 256, 0, "貴重なアイテムをすまないな\0大切に使わせてもらう！" },
    { 256, 0, "こんな高価なものを！\0…わかった、ありがたく使わせてもらう\0お前との友情の証として！" },
};

ccEvMsgData spcMsgPresent10_7[5] = {
    { 256, 0, "……ふう" },
    { 256, 0, "…ありがとう\0\0\0" },
    { 256, 0, "…どうも、ありがとう" },
    { 256, 0, "…どうも、ありがとう\0すごく、うれしい" },
    { 256, 0, "ありがとう…\0今日のことは一生忘れない！" },
};

ccEvMsgData spcMsgPresent10_8[5] = {
    { 256, 0, "…このアイテムも\0いつの日か役に立つ日が\0来るであろう…" },
    { 256, 0, "おお、すまんな！\0いい目をした人よ！" },
    { 256, 0, "ありがとう！\0いい目をした人よ！\0君の親切、心に染みるぞ！" },
    { 256, 0, "おお、すばらしいぞ！\0ありがとう\0私のベストフレンドよ！！" },
    { 256, 0, "おおっ！　こんなデリーシャスなものを！！\0やはり君は私の\0アルティメットフレンドだぁぁぁ～！！" },
};

ccEvMsgData spcMsgPresent10_9[5] = {
    { 256, 0, "了解だ\0…とりあえずもらっておこう" },
    { 256, 0, "ありがとう\0きっと役に立つだろう\0" },
    { 256, 0, "なかなかいい品だな\0有効に活用させてもらうよ" },
    { 256, 0, "かなり良い品だ！\0これを無償で差し出す、君の\0気前の良さには敬服するしかないな" },
    { 256, 0, "これは…すばらしい品だ！！\0ありがとう！\0このお礼は必ずさせてもらうよ" },
};

ccEvMsgData spcMsgPresent10_10[5] = {
    { 256, 0, "えっと…うん\0ありがと…" },
    { 256, 0, "え、もらっていいの？\0…ありがとう" },
    { 256, 0, "こんないいもの\0タダでもらっていいのかな？\0…どうもありがとう" },
    { 256, 0, "すごいや！\0こんな高価なもの…\0本当にありがとう" },
    { 256, 0, "ありがとう…すごくうれしいや\0僕…人からプレゼントされた事\0ほとんどなかったから…" },
};

ccEvMsgData spcMsgPresent10_11[5] = {
    { 256, 0, "あ、ありがとうございます" },
    { 256, 0, "ありがとうございます！\0これからもがんばります！\0" },
    { 256, 0, "なんか感激です！\0ありがとうございました！" },
    { 256, 0, "こんな高価なもの…\0もらっちゃっていいんですか？\0本当にありがとうございます！" },
    { 256, 0, "こ…こんなすごい物！！\0ありがとうございます！\0一生大切にします！！" },
};

ccEvMsgData spcMsgPresent10_12[5] = {
    { 256, 0, "ん～？\0くれるんならもらっとくわ\0" },
    { 256, 0, "お、サンキューな\0もらっとくー" },
    { 256, 0, "ん～グッドタイミング！\0こういうアイテムが\0ちょうど欲しかったんや" },
    { 256, 0, "すまんなあ\0こんないいアイテム\0本当にもらってええんか？" },
    { 256, 0, "うひゃー！\0ごっつう高価なアイテムやんか！？\0ホンマ、ありがとな" },
};

ccEvMsgData spcMsgPresent10_13[5] = {
    { 256, 0, "うむ、もらっておく！" },
    { 256, 0, "わかった！\0使わせてもらう！" },
    { 256, 0, "いいアイテムだな\0これは役に立ちそうだ！" },
    { 256, 0, "高価なアイテムだな\0感謝する" },
    { 256, 0, "うむ、すばらしいアイテムだ！\0この品と共に、お前の真心\0確かに受け取った！" },
};

ccEvMsgData spcMsgPresent10_14[5] = {
    { 256, 0, "どうもありがとうございます" },
    { 256, 0, "ありがとうございます\0大切に保管しておきます" },
    { 256, 0, "どうもありがとうございます\0とってもうれしいです！" },
    { 256, 0, "ステキなプレゼント\0ありがとうございます\0大切にしますね！" },
    { 256, 0, "すばらしいプレゼント\0本当にありがとうございます\0良子は幸せ者です！" },
};

ccEvMsgData spcMsgPresent10_15[5] = {
    { 256, 0, "ん？\0何、このアイテム？" },
    { 256, 0, "うん、もらっとくよ！\0どうもね" },
    { 256, 0, "なかなか気が利くじゃない\0これ、ちょうど欲しかったのよ" },
    { 256, 0, "へ～気前いいじゃん\0本当にもらっちゃうわよ？" },
    { 256, 0, "これ、本当にもらっていいの？\0あ、あの…えーと…\0…ありがとう" },
};

ccEvMsgData spcMsgPresent10_16[5] = {
    { 256, 0, "ん～%B\0よくわかんないけど\0とりあえずもらっとく～" },
    { 256, 0, "サンキュー！\0もらっとくね%5" },
    { 256, 0, "わーい、ありがとうね！\0えへへ、儲けちゃった%H" },
    { 256, 0, "すごーい%L\0これ欲しかったんだぁ～\0どうもアリガトね～！" },
    { 256, 0, "うっそー！　コレくれるの！？\0やったぁ～%I\0またまたコレクションが増えたよ" },
};

ccEvMsgData spcMsgPresent10_17[5] = {
    { 256, 0, "人に渡すプレゼントは\0もう少し吟味したほうが\0いいわよ" },
    { 256, 0, "フフ…\0かわいいプレゼントね" },
    { 256, 0, "ありがとう\0もらっておくわ" },
    { 256, 0, "あら？\0ずいぶん高価なアイテムね\0どうもありがとう" },
    { 256, 0, "こんな高価な物を女性に渡すなんて\0何か見返りを期待しているのかしら？\0フフ…悪い気はしないけど" },
};

ccEvMsgData spcMsgPresent10_18[5] = {
    { 256, 0, "いらない" },
    { 256, 0, "…別にどうでもいいけど…" },
    { 256, 0, "え？　そうなの？" },
    { 256, 0, "…僕が使ってもいい？" },
    { 256, 0, "あのね…\0僕はあんたに感謝してるよ" },
};

ccEvMsgData spcMsgPresent10_19[5] = {
    { 256, 0, "気遣いは無用に\0\0" },
    { 256, 0, "……そなたに、任せます" },
    { 256, 0, "ありがとうございます" },
    { 256, 0, "私の鼓動が判りますか？" },
    { 256, 0, "ごめんなさい、言葉にすると大事な事が\0こぼれ落ちてしまいそうで…\0" },
};

ccEvMsgData spcMsgPresent10_20[5] = {
    { 256, 0, "ケチ" },
    { 256, 0, "おんやぁ？" },
    { 256, 0, "えらいえらい" },
    { 256, 0, "嫌いじゃないよ。\0そーゆーの" },
    { 256, 0, "…ほんと、芸風変わったなぁ" },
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
    { 256, 0, "フーン・・・\0出、南に使うのコレ？" },
    { 256, 0, "３級ー！\0蟻が炊くもらっておくよ\0" },
    { 256, 0, "参休ー！\0黄身っテ本当に\0気前がイ印だね" },
    { 256, 0, "キミって丸出\0ボクの欲しい者画\0ＷＡＫＡってる未体だね？" },
    { 256, 0, "アリガトウ・・・\0南火照れくさいね\0本キデ汚霊を言うのって" },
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
    { 256, 0, "俺は野良プチグソのジョニーってんだ" },
    { 1, 0, "俺は止まると死ぬんだ" },
    { 0, 0, "話し掛けてんじゃねえよ" },
    { 1, 0, "お前みたいなヤツははじめて見るな" },
    { 0, 0, "お前…何者だ？\0\0" },
    { 1, 0, "ロッカーグソって聞いた事ないか？" },
    { 1, 0, "ヤツは俺達一族の中でも最速だった…" },
    { 0, 0, "ヤツに会うことがあったら\0よろしく伝えてくれ" },
};

ccEvMsgData inuMsg1[7] = {
    { 256, 0, "わしは野良プチグソのサルマタ\0ゆうんじゃけどのー\0" },
    { 1, 0, "奥の牧場で育成やっとんかいのー\0\0" },
    { 0, 0, "わしらの子供たちなんじゃけー\0大事に育ててくれーやのー" },
    { 1, 0, "この街は空気がぶちうまいけーのー" },
    { 0, 0, "そー思わんかいのー" },
    { 1, 0, "アイアングソって知らんかいねー\0\0" },
    { 0, 0, "いや、知らんかったらえーけー\0忘れてくれやのー" },
};

ccEvMsgData inuMsg2[7] = {
    { 256, 0, "あたいは野良プチグソのロッテルさんよ" },
    { 1, 0, "この場所をウロウロするのが好きなの" },
    { 0, 0, "だからほっといてちょうだい" },
    { 1, 0, "なんかこの街の人間って落ち着きないわね" },
    { 0, 0, "もっとゆっくり歩けばいいのに\0そう思わない？" },
    { 1, 0, "クソ　ザ　ボーンって聞いたことが\0なくって？" },
    { 0, 0, "そう、ならいいのよ" },
};

ccEvMsgData inuMsg3[7] = {
    { 256, 0, "あちしは野良プチグソのスッシーちゃんよ" },
    { 1, 0, "あちしはこの街が大好きなのよ\0なぜかって？" },
    { 0, 0, "うふふ\0あちしの勝手でしょ" },
    { 1, 0, "やあねぇ\0なにジロジロ見てんのよ\0" },
    { 0, 0, "そんなに見られてもあちしは\0トレードなんかはできないのよ" },
    { 1, 0, "クソ　ザ　アクアちゃんってさ" },
    { 0, 0, "え？　知らない？\0だったらいーわよ！" },
};

ccEvMsgData chibiMsg[35] = {
    { 256, 0, "パパー！！　おなかすいたブヒー！" },
    { 0, 0, "なんでもいいからたべたいブヒー！" },
    { 0, 0, "オナカへったブヒー！\0なんかくわせろブヒー！" },
    { 1, 0, "スーっとするものがたべたいブヒー！" },
    { 0, 0, "あついあついシカクいかおのちかくに\0よくはえてるブヒー" },
    { 1, 0, "なまでたべるとからいものが\0たべたいブヒー！" },
    { 0, 0, "むかしむかしのへんなブキのちかくに\0よくはえてるブヒー" },
    { 1, 0, "みずけたっぷりのものがたべたいブヒー！" },
    { 0, 0, "かつてうみだったあばらボネのちかくに\0よくはえてるブヒー" },
    { 1, 0, "まーるくてあまーいものがたべたいブヒー！" },
    { 0, 0, "フジツボのちかくによくはえてるブヒー" },
    { 1, 0, "つめたくてからいものがたべたいブヒー！" },
    { 0, 0, "おおきなおじぞうさんのちかくに\0よくはえてるブヒー" },
    { 1, 0, "つめたくてあまーいものがたべたいブヒー！" },
    { 0, 0, "さむいさむいはしらのちかくに\0よくはえてるブヒー\0" },
    { 1, 0, "しろくてからいものがたべたいブヒー！" },
    { 0, 0, "めいろをぬけたカベのちかくに\0よくはえてるブヒー\0" },
    { 1, 0, "ほくほくあまーいものがたべたいブヒー！" },
    { 0, 0, "おおきなマユのちかくに\0よくはえてるブヒー" },
    { 1, 0, "おおきくなれるものがたべたいブヒー！" },
    { 0, 0, "キノコたちのいわばのカゲに\0よくはえてるブヒー" },
    { 1, 0, "うるさいものがたべたいブヒー！\0\0" },
    { 0, 0, "とんがりとうのちかくに\0よくはえてるブヒー" },
    { 1, 0, "シャクシャクあまーいものが\0たべたいブヒー！" },
    { 0, 0, "みどりのもりのそのおくに\0よくはえてるんだブヒー\0" },
    { 1, 0, "にがーいものがたべたいブヒー！\0\0" },
    { 0, 0, "くらいくらーいめいきゅうのおくに\0よくはえてるブヒー" },
    { 1, 0, "すっぱーいものがたべたいブヒー！" },
    { 0, 0, "コウキなコウキなカイロウのおくに\0よくはえてるブヒー" },
    { 1, 0, "しょっぱーいものがたべたいブヒー！" },
    { 0, 0, "ふかいふかーいほらあなのおくに\0よくはえてるブヒー" },
    { 1, 0, "ちのあじがするものがたべたいブヒー！" },
    { 0, 0, "こわいこわーいカイブツのおなかの\0なかによくはえてるブヒー" },
    { 1, 0, "こうかなものがたべたいブヒー！\0\0" },
    { 0, 0, "たいせつなおはなしのどうちゅうにいろんな\0ところにちょっとだけはえてるんだブヒー\0" },
};

ccEvMsgData chibiMsgB[35] = {
    { 256, 0, "父上！！　お腹すいたブヒー！" },
    { 0, 0, "何でもいいから食べたいブヒー！\0\0" },
    { 0, 0, "お腹減ったブヒー！\0なんか食わせろブヒー！" },
    { 1, 0, "ヘビグソミントが食べたいブヒー！" },
    { 0, 0, "熱い熱い四角い顔の近くに\0よく生えてるんだブヒー\0" },
    { 1, 0, "オニオンナイツが食べたいブヒー！" },
    { 0, 0, "昔々の変な武器の近くに\0よく生えてるんだブヒー" },
    { 1, 0, "サボヘビテンが食べたいブヒー！\0\0" },
    { 0, 0, "かつて海だったあばら骨の近くに\0よく生えてるんだブヒー" },
    { 1, 0, "モウダメロンが食べたいブヒー！\0\0" },
    { 0, 0, "フジツボの近くによく生えてるんだブヒー" },
    { 1, 0, "トーチューカソーが食べたいブヒー！" },
    { 0, 0, "大きなお地蔵さんの近くによく\0生えてるんだブヒー\0" },
    { 1, 0, "ホワイトチェリーが食べたいブヒー！" },
    { 0, 0, "寒い寒い柱の近くに\0よく生えてるんだブヒー" },
    { 1, 0, "カブカブが食べたいブヒー！" },
    { 0, 0, "迷路を抜けた壁の近くに\0よく生えてるんだブヒー" },
    { 1, 0, "ラ・パンプキンが食べたいブヒー！" },
    { 0, 0, "大きな繭の近くに\0よく生えてるんだブヒー" },
    { 1, 0, "マジックキノコが食べたいブヒー！" },
    { 0, 0, "キノコ達の岩場の影に\0よく生えてるんだブヒー" },
    { 1, 0, "マンドラゴルァが食べたいブヒー！" },
    { 0, 0, "とんがり塔の近くに\0よく生えてるんだブヒー" },
    { 1, 0, "ナップルアップルが食べたいブヒー！" },
    { 0, 0, "緑の森のその奥に\0よく生えてるんだブヒー" },
    { 1, 0, "未完の卵が食べたいブヒー！" },
    { 0, 0, "暗い暗ーい迷宮の奥に\0よく生えてるんだブヒー" },
    { 1, 0, "熊猫の卵が食べたいブヒー！" },
    { 0, 0, "高貴な高貴な回廊の奥に\0よく生えてるんだブヒー" },
    { 1, 0, "未だ見ぬ卵が食べたいブヒー！" },
    { 0, 0, "深い深いほらあなの奥に\0よく生えてるんだブヒー" },
    { 1, 0, "血染めの卵が食べたいブヒー！" },
    { 0, 0, "怖い怖ーい怪物のお腹の中に\0よく生えてるんだブヒー" },
    { 1, 0, "金の卵が食べたいブヒー！" },
    { 0, 0, "大切なお話の道中にいろんなところに\0ちょっとだけ生えてるんだブヒー" },
};

ccEvMsgData pgEvoMsg[2] = {
    { 256, 0, "……！？\0様子が変です！" },
    { 256, 0, "全身から何かが立ち込めている\0いよいよ成獣になります" },
};

ccEvMsgData kusoKizokuMsg[16] = {
    { 256, 0, "おお…アンドレ？\0このボクに何か用かい！" },
    { 1, 0, "おお…アンドレ！　ありがとうアモーレ！\0おかげでボクはこんな立派な紳士に！" },
    { 1, 0, "これまでの情愛に感謝を込めて\0これを受け取って欲しい！　ＯＫアモーレ！" },
    { 1, 0, "それをフィールドで吹いてボクを\0呼んでくれないか…アモーレ！！" },
    { 0, 0, "今までの恩返しをさせてもらうよアモーレ！" },
    { 1, 0, "せっかく紳士になれたけど…アモーレ\0この街に２人のクソキゾクは必要ないよ…" },
    { 0, 0, "アデュー！　ありがとうアモーレ！" },
    { 1, 0, "おお…アンドレ\0ボクの宝物とトレードしないかい？\0" },
    { 0, 0, "ボクをあいしているのなら当然いい物を\0出してくれるよね？" },
    { 0, 0, "アモーレ！　ア・モーレ！！\0アハハハハ！！" },
    { 1, 0, "…済まない" },
    { 0, 0, "…フェルゼンのことを考えていた…\0…それはそうとキミは誰だ？" },
    { 1, 0, "マリーアントワネット様に比べたらお前\0なんて虫以下だ。\0死んでもマリー様に尽くすんだよ！" },
    { 0, 0, "このボクにもね！　アハハハハ！！" },
    { 1, 0, "おお…アンドレ！　ありがとうアモーレ！\0おかげでボクはこんな立派な紳士に！" },
    { 0, 0, "今までの恩返しをさせてもらうよアモーレ！" },
};

ccEvMsgData kusoIronMsg[13] = {
    { 256, 0, "我が主よ！　何の用だガキーン！\0\0" },
    { 1, 0, "我が主よ！　感謝するガキーン！\0おかげで成人になれたでガキーン！\0" },
    { 1, 0, "これまでの情愛に感謝を込めて\0これを受け取って欲しいガキーン！" },
    { 1, 0, "それをフィールドで吹いて私を\0呼んでほしいガキーン！" },
    { 0, 0, "今までの恩返しをさせていただくガキーン！" },
    { 1, 0, "せっかく成人になれたガキーンけど…\0この街に２匹のクソアイアンは必要ない\0ガキーン！" },
    { 0, 0, "さらばでガキーン！　感謝だガキーン！" },
    { 0, 0, "我が主よ…\0ちょっとさびしかったガキーン！\0トレードでもするガキーン？" },
    { 0, 0, "またいつか…\0大草原を主と走りたいガキーン！" },
    { 0, 0, "我が主よ…\0私の背中はダンゴ虫ではないガキーン！\0" },
    { 0, 0, "我が主よ…\0私のこの甲冑は、先代の主からいただいた\0ものだガキーン！" },
    { 1, 0, "我が主よ！　感謝するガキーン！\0おかげで成人になれたでガキーン！\0" },
    { 0, 0, "今までの恩返しをさせていただくガキーン！" },
};

ccEvMsgData poisonGusoMsg[15] = {
    { 256, 0, "ご主人様？\0何の用だゲロ！" },
    { 1, 0, "おお！　ご主人様！　ありがとうゲロ！\0おかげで大人になれたゲロ！\0" },
    { 1, 0, "今まで育ててくれたお礼に\0これをあげるゲロ！" },
    { 1, 0, "それをフィールドで吹いておいらを\0呼んでほしいゲロ！" },
    { 0, 0, "今までの恩返しをさせてもらうゲロ！" },
    { 0, 0, "せっかく大人になれたけど…ゲロゲロ\0この街に２匹のポイズングソは必要ないゲロ" },
    { 0, 0, "さようならゲロ！　ありがとうゲロ！" },
    { 0, 0, "ご主人様？\0今日は一段と赤いんだゲロ！\0トレードでもするゲロか？" },
    { 1, 0, "おいらはひとりぼっちゲロ…\0誰も仲良くしてくれないゲロ" },
    { 0, 0, "おいらってみんなとどこか違うゲロ？" },
    { 1, 0, "これでもおいらは色々なものが\0見えてるゲロ！" },
    { 0, 0, "ご主人様のこともずっと見てるゲロ！" },
    { 0, 0, "もっと声をかけて欲しいゲロよ…\0…ご主人様\0おいらが嫌いなのゲロ？" },
    { 1, 0, "おお！　ご主人様！　ありがとうゲロ！\0おかげで大人になれたゲロ！\0" },
    { 0, 0, "今までの恩返しをさせてもらうゲロ！" },
};

ccEvMsgData kusoBoneMsg[17] = {
    { 256, 0, "マスター？　何の用だホネェー！\0\0" },
    { 1, 0, "マスター！　ありがとうホネェー！\0おかげで大人になれたホネェー！\0" },
    { 1, 0, "今までボーンを育ててくれたお礼に\0これをあげるホネェー！" },
    { 1, 0, "それをフィールドで吹いてボーンを\0呼んでほしいホネェー！" },
    { 0, 0, "今までの恩返しをさせてもらうホネェー！" },
    { 1, 0, "せっかく大人になれたけど…ホネェー\0この街に２匹のクソ　ザ　ボーンは必要ない\0ホネェー！！" },
    { 0, 0, "さよならホネェー！\0ありがとうホネェー！" },
    { 0, 0, "ボーンのコクまろアイテムとマスターの\0濃いウマアイテムをトレードするホネェー！" },
    { 0, 0, "ボーンのスカスカなボディには夢が\0イッパイつまってるホネェー！" },
    { 0, 0, "たとえホネだけになっても信念をつらぬく\0ホネェー！　…ホネェ？" },
    { 0, 0, "ボーンはとってもホネのあるヤツだホネェ！" },
    { 0, 0, "マスター！　ありがとうホネェー！\0おかげで大人になれたホネェー！\0" },
    { 0, 0, "今までの恩返しをさせてもらうホネェー！" },
    { 0, 0, "どれをトレードするホネェー？" },
    { 0, 0, "それでいいホネェー？\0ＯＫホネェー！" },
    { 0, 0, "まだトレードするホネェー？" },
    { 0, 0, "また今度するホネェー！！" },
};

ccEvMsgData suneGusoMsg[18] = {
    { 256, 0, "部長？　何の用だニョロ！" },
    { 1, 0, "部長！　ありがとうニョロ！\0おかげで大人になれたニョロよ！" },
    { 0, 0, "今まで本官を育ててくれたお礼に\0これをあげるニョロよー！" },
    { 0, 0, "それをフィールドで吹いて本官を\0呼んでほしいニョロよー！" },
    { 0, 0, "本官はいい仕事をするニョロよー！" },
    { 1, 0, "せっかく大人になれたけど…ニョロ\0この街に２匹のスネーグソは\0必要ないニョロ！！" },
    { 0, 0, "さよならニョロよ！\0ありがとうニョロよー！" },
    { 0, 0, "本官のナイスブツと部長のナイスブツを\0トレードするニョロよー！" },
    { 0, 0, "本官は…\0子悪魔ニョロよー！" },
    { 0, 0, "どこ行くニョロ？\0連れて行くニョロよー！" },
    { 1, 0, "ニョロニョロニョロニョロ…" },
    { 0, 0, "うるさいニョロか？\0本官はこういう話し方しかできない\0ニョロよー！" },
    { 1, 0, "部長！　ありがとうニョロ！\0おかげで大人になれたニョロよ！" },
    { 0, 0, "本官はいい仕事をするニョロよー！" },
    { 0, 0, "どれをトレードするニョロ？" },
    { 0, 0, "それでいいニョロ？\0ＯＫニョロよ！" },
    { 0, 0, "まだトレードするニョロ？" },
    { 0, 0, "また今度するニョロ！！" },
};

ccEvMsgData kusoAquaMsg[19] = {
    { 0, 0, "赤い王様？　何の用だブクブク！\0\0" },
    { 1, 0, "赤い王様！　ありがとうブクブク！\0おかげで大人になれたブクブク！\0" },
    { 1, 0, "今までプックンを育ててくれたお礼に\0これをあげるブクブク！" },
    { 1, 0, "それをフィールドで吹いてプックンを\0呼んでほしいブクブク！" },
    { 0, 0, "今までの恩返しをさせてもらうブクブク！" },
    { 1, 0, "せっかく大人になれたけど…　ブクブク\0この街に２匹のクソ　ザ　アクアは必要ない\0ブクブク！！" },
    { 0, 0, "さよならブクブク！　ありがとうブクブク！" },
    { 0, 0, "赤い王様のアイテムとプックンの\0波のしじまに漂っていたアイテムと\0トレードするブクブク！" },
    { 0, 0, "プックンの心はこのカラダのように透き\0とおっているブクブク…" },
    { 0, 0, "プックンの人生は泡のようにはかなく生きず\0ずぶとく生きるブクブク！" },
    { 1, 0, "プックンは押しては引いて、引いては押す\0さざなみ…" },
    { 1, 0, "…なんてことはしない" },
    { 0, 0, "行く時はイクタイプだブクブク！\0\0" },
    { 1, 0, "赤い王様！　ありがとうブクブク！\0おかげで大人になれたブクブク！\0" },
    { 0, 0, "今までの恩返しをさせてもらうブクブク！" },
    { 0, 0, "どれをトレードするブクブク？" },
    { 0, 0, "それでいいブクブク？　ＯＫブクブク！" },
    { 0, 0, "まだトレードするブクブク？" },
    { 0, 0, "また今度するブクブク！！" },
};

ccEvMsgData kusoMilkMsg[17] = {
    { 256, 0, "ダーリン、何の用ね★？" },
    { 1, 0, "ダーリン！　ありがとう★！\0おかげで大人になれたばい★！" },
    { 1, 0, "ダーリンの愛にあたしも応えるばい★！\0これば受け取って★！" },
    { 1, 0, "そればフィールドで吹いてあたしを\0呼んでほしかとばい★！" },
    { 0, 0, "たっぷり今までの恩返しばするけんね★！" },
    { 1, 0, "せっかく大人になれたっちゃケド…★\0この街に２匹のミルキーグソはいらんごたー\0ありがとね★！" },
    { 0, 0, "でも、\0さよならは言わんけんね★\0" },
    { 0, 0, "エヘ★\0ダーリン、あたしとトレードするとね★？" },
    { 0, 0, "ダーリン！　好きばい！！\0うふふふふ…★" },
    { 0, 0, "ダーリン、浮気したらミルキースーパー\0ウルトラグレートデリシャスボンバーば\0喰らわすけんね★！" },
    { 0, 0, "どこかに連れてってくれんね！　ダーリン★\0ダーリンとだったらどこだってよかばい★\0" },
    { 1, 0, "ダーリン！　ありがとう★！\0おかげで大人になれたばい★！" },
    { 0, 0, "たっぷり今までの恩返しばするけんね★！" },
    { 0, 0, "どればトレードするとね★？" },
    { 0, 0, "それでいいとね★？\0よかばい★！\0" },
    { 0, 0, "まだトレードするとね★？" },
    { 0, 0, "また今度たい★！！" },
};

ccEvMsgData kusoRockerMsg[17] = {
    { 0, 0, "ベイビー？　何の用だい！" },
    { 1, 0, "サンキュー！　ベイビー！\0おかげでビッグになれたぜ！　ベイビー！\0" },
    { 1, 0, "スラム育ちのこの俺にも…\0ベイビー…あんたはやさしかった！\0こいつを受け取ってくれベイビー！" },
    { 1, 0, "そいつをフィールドで吹いて俺を\0いつでも呼んでくれベイビー！" },
    { 0, 0, "土曜の夜は走り出したら止まらないぜ！" },
    { 1, 0, "せっかくビッグになれたが…ベイビー\0この街に２匹のクソロッカーは必要ないぜ\0ベイビー！！" },
    { 0, 0, "グッバイベイビー！　オーマイハニー！" },
    { 0, 0, "あんたの持ってる熱いモノと\0この俺のバーニングソウル…\0トレードするかいベイビー？" },
    { 0, 0, "熱いぜベイビー…" },
    { 0, 0, "燃えるぜベイビー…" },
    { 0, 0, "焼けるぜベイビー…" },
    { 1, 0, "サンキュー！　ベイビー！\0おかげでビッグになれたぜ！　ベイビー！\0" },
    { 0, 0, "土曜の夜は走り出したら止まらないぜ！" },
    { 0, 0, "どれをトレードするベイビー？" },
    { 0, 0, "それでいいのかベイビー？\0ＯＫベイビー！" },
    { 0, 0, "まだトレードするのかベイビー？\0\0" },
    { 0, 0, "また今度だベイビー！！" },
};

ccEvMsgData kusoWoodMsg[22] = {
    { 256, 0, "グフフフ？　何の用じゃ！" },
    { 1, 0, "グフフフ！　スマンのう！\0おかげで生き返った気分じゃわい！" },
    { 1, 0, "これまでのおぬしの情愛に感謝を込めて\0これを受け取ってくれんか…\0" },
    { 1, 0, "それをフィールドで吹いてわしを\0呼ぶといい…" },
    { 0, 0, "なあに…\0こんなわしでも恩返しぐらいさせてくれ…\0" },
    { 1, 0, "せっかくじゃが…\0この街に２匹のクソ　ザ　ウッドは\0必要ないじゃろう…グフ！！" },
    { 0, 0, "さらばじゃ！　感謝しとるよ…！\0\0" },
    { 0, 0, "こんなわしでもなかなか「れあ」な\0『あいてむ』をもっとるんじゃがな…\0どうじゃひとつ『とれーど』でも？" },
    { 1, 0, "わかっとるよ…\0\0" },
    { 0, 0, "おぬしがどれだけ冒険してきたか…\0…わしにはわかっとる" },
    { 1, 0, "おぬしは…" },
    { 1, 0, "わしの息子にそっくりじゃ！" },
    { 1, 0, "グフフフ…" },
    { 0, 0, "スマン…うそじゃ…" },
    { 1, 0, "グフフフ…わしはおぬしに\0作られたようなもんじゃ…" },
    { 0, 0, "そんなわしがどうしておぬしの頼みを\0断ることができよう" },
    { 1, 0, "グフフフ！　スマンのう！\0おかげで生き返った気分じゃわい！" },
    { 0, 0, "なあに…\0こんなわしでも恩返しぐらいさせてくれ…\0" },
    { 0, 0, "さて…どれをトレードするんじゃ？" },
    { 0, 0, "それでよいのか？\0いいんじゃな！\0" },
    { 0, 0, "まだトレードするのかな？" },
    { 0, 0, "また今度じゃな！！" },
};

ccEvMsgData kiteSelfTalk[2] = {
    { 256, "#0", "（ここには用はないな…）" },
    { 256, "#0", "（なんかいやな予感がする\0今はやめておこう…）" },
};

ccEvMsgData pcMsg40_00[1] = {
    { 256, 0, "ん？\0オジサンに何か用かな？" },
};

ccEvMsgData pcMsg40_10[1] = {
    { 0, 0, "…いや、スマン。オジサンの戯言だな（笑）\0適当に聞き流してくれ\0それじゃあ、またな" },
};

ccEvMsgData pcMsg40_20[1] = {
    { 0, 0, "" },
};

ccEvMsgData pcMsg40_06[2] = {
    { 1, 0, "この世界もＰＫができなくなってからと\0いうもの、ずいぶん平和になったもんだ…" },
    { 0, 0, "昔はＰＫが許されていてな…\0特に紅衣の騎士団が解散してからの\0荒れようは凄まじいものがあった" },
};

ccEvMsgData pcMsg40_16[2] = {
    { 1, 0, "煮詰まってるんなら手を貸すぜ\0…いや、煮詰まってるのは\0オジサンの方か…" },
    { 0, 0, "すまん、リアルの話だ（笑）\0締め切りも近いし、どうしたもんかなぁ…" },
};

ccEvMsgData pcMsg40_26[2] = {
    { 1, 0, "司の奴、今頃どうしてるかな…" },
    { 0, 0, "ああ…\0俺の知り合いに昔、そういう奴が\0いてな…色々と大変だったわけだ…" },
};

ccEvMsgData pcMsg40_07[2] = {
    { 1, 0, "なぁ\0せっかくだからトレードしていかないか？" },
    { 0, 0, "こう見えてもベテランプレイヤーだからな\0結構いいもの揃えてるぞ" },
};

ccEvMsgData pcMsg40_17[2] = {
    { 1, 0, "この世界では俺はひ弱な都会人じゃない\0剣士として生きている…" },
    { 0, 0, "まあ、現実逃避と言えばそれまでなのかも\0しれないがな（笑）。しかし、俺はそんな\0この世界が結構気に入っている" },
};

ccEvMsgData pcMsg40_27[2] = {
    { 1, 0, "時々、あの頃のことを思い出すことがある…\0今思えば俺たちは何か大きな波のような\0ものに飲み込まれていたのかもしれないな…" },
    { 0, 0, "…あ、いや\0おじさんのひとりごとだ\0気にしないでくれ（笑）" },
};

ccEvMsgData* pcMsgExt40[48] = {
    pcMsg40_00,
    pcMsg40_10,
    pcMsg40_20,
    pcMsg40_00,
    pcMsg40_10,
    pcMsg40_20,
    pcMsg40_00,
    pcMsg40_10,
    pcMsg40_20,
    pcMsg40_00,
    pcMsg40_10,
    pcMsg40_20,
    pcMsg40_00,
    pcMsg40_10,
    pcMsg40_20,
    pcMsg40_00,
    pcMsg40_10,
    pcMsg40_20,
    pcMsg40_06,
    pcMsg40_16,
    pcMsg40_26,
    pcMsg40_07,
    pcMsg40_17,
    pcMsg40_27,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
    pcMsg40_00,
};

ccEvMsgData pcMsg41_00[1] = {
    { 256, 0, "こんにちは！\0ミミルでっす" },
};

ccEvMsgData pcMsg41_10[2] = {
    { 1, 0, "…あ、ごめ～ん\0メール来たからまたあとでねー！" },
    { 0, 0, "…なぁんだと～？\0また待ち合わせ場所変更～？！" },
};

ccEvMsgData pcMsg41_20[1] = {
    { 0, 0, "" },
};

ccEvMsgData pcMsg41_06[1] = {
    { 0, 0, "あんたの連れって、私と似てるよね～\0私もキャラメイキングのとき、もうちょっと\0派手な色にすればよかったかなぁ？" },
};

ccEvMsgData pcMsg41_16[2] = {
    { 1, 0, "うん、そうなの\0Ａ－２０ったら相変わらず無茶ばっかりで…\0付き合ってる私の身にもなってほしいわ" },
    { 0, 0, "あんたもそう思うっしょ？" },
};

ccEvMsgData pcMsg41_26[2] = {
    { 1, 0, "街がこんなになってるんだから\0大丈夫なわけないかぁ…\0あ、でももしかしてこれって…" },
    { 0, 0, "…アイツの仕業…\0…じゃ、ない…よね？\0アハハ、ごめん。気にしないで" },
};

ccEvMsgData pcMsg41_07[1] = {
    { 0, 0, "最近、鉄アレイみたいなモンスターを\0見たっていう噂を聞いたんだけど…\0…まさか…そんなことないよね…" },
};

ccEvMsgData pcMsg41_17[1] = {
    { 0, 0, "私もこれで結構長いことやってるんだぁ～\0あはは…あまりそうは見えないだろうけど…\0待ってるばっかだったからなぁ…（笑）" },
};

ccEvMsgData pcMsg41_27[1] = {
    { 0, 0, "あんまりゲームばっかりしてるとログオフ\0できないようになっちゃうかもよ！" },
};

ccEvMsgData* pcMsgExt41[48] = {
    pcMsg41_00,
    pcMsg41_10,
    pcMsg41_20,
    pcMsg41_00,
    pcMsg41_10,
    pcMsg41_20,
    pcMsg41_00,
    pcMsg41_10,
    pcMsg41_20,
    pcMsg41_00,
    pcMsg41_10,
    pcMsg41_20,
    pcMsg41_00,
    pcMsg41_10,
    pcMsg41_20,
    pcMsg41_00,
    pcMsg41_10,
    pcMsg41_20,
    pcMsg41_06,
    pcMsg41_16,
    pcMsg41_26,
    pcMsg41_07,
    pcMsg41_17,
    pcMsg41_27,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
    pcMsg41_00,
};

ccEvMsgData pcMsg42_00[1] = {
    { 256, 0, "よう！\0俺は紅い稲妻クリム！\0何か用か？" },
};

ccEvMsgData pcMsg42_10[1] = {
    { 0, 0, "さて！\0それじゃそろそろいいか？\0俺も忙しくってな…" },
};

ccEvMsgData pcMsg42_20[1] = {
    { 0, 0, "" },
};

ccEvMsgData pcMsg42_06[1] = {
    { 0, 0, "俺は時代の流れとかに迎合するのが\0大っきらいだ！\0おまえは心に熱いものを持っているか？！" },
};

ccEvMsgData pcMsg42_16[2] = {
    { 1, 0, "人間、いろんな悩みや不安を抱えて\0生きている…だが、その答えが実は\0心の中にあるって知っているか？" },
    { 0, 0, "誰でもない…\0おまえの心に訊け！　魂に訊け！\0その答えを探せ！" },
};

ccEvMsgData pcMsg42_26[2] = {
    { 1, 0, "「ナシャン…真実を知ろうとするならば\0それを受け止めるだけの勇気も必要だ\0ということ判っておろうな？」" },
    { 0, 0, "…俺がここぞというときに口にする呪文\0みたいなもんだ。おまえたちの目に熱い\0決意を感じた！　受け取れ！" },
};

ccEvMsgData pcMsg42_07[1] = {
    { 0, 0, "クソロッカーって知ってるか？\0あいつは熱いぜ！\0俺と同じ魂の持ち主だ！" },
};

ccEvMsgData pcMsg42_17[2] = {
    { 1, 0, "どうやら俺たちが渡したバトンを受け取った\0のはおまえらだったみたいだな…" },
    { 0, 0, "いい顔してやがる…全てが終わったんだな…\0へへっ、これでまた素直にこのゲームが\0楽しめるってもんだ！" },
};

ccEvMsgData pcMsg42_27[1] = {
    { 0, 0, "「ＴＨＥ　ＷＯＲＬＤ」はゲームだ\0ゲームならとことん楽しまなきゃな！" },
};

ccEvMsgData* pcMsgExt42[48] = {
    pcMsg42_00,
    pcMsg42_10,
    pcMsg42_20,
    pcMsg42_00,
    pcMsg42_10,
    pcMsg42_20,
    pcMsg42_00,
    pcMsg42_10,
    pcMsg42_20,
    pcMsg42_00,
    pcMsg42_10,
    pcMsg42_20,
    pcMsg42_00,
    pcMsg42_10,
    pcMsg42_20,
    pcMsg42_00,
    pcMsg42_10,
    pcMsg42_20,
    pcMsg42_06,
    pcMsg42_16,
    pcMsg42_26,
    pcMsg42_07,
    pcMsg42_17,
    pcMsg42_27,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
    pcMsg42_00,
};

ccEvMsgData pcMsg43_00[1] = {
    { 256, 0, "…えへっ" },
};

ccEvMsgData pcMsg43_10[1] = {
    { 0, 0, "それじゃあ、そろそろ待ち合わせしてるッス\0から行くでし\0今度は死ななきゃいいんスケド…" },
};

ccEvMsgData pcMsg43_20[1] = {
    { 0, 0, "" },
};

ccEvMsgData pcMsg43_06[2] = {
    { 1, 0, "いつも逃げてばかりいるから、なかなか\0レベルが上がらないッス…" },
    { 0, 0, "でも、レベルが低い所はみんな行ってる\0からつまんなーいでし" },
};

ccEvMsgData pcMsg43_16[1] = {
    { 0, 0, "一緒にやってくれる人を探してるッスけど\0みんなどこ行くか聞いたら恐がって\0一緒にやってくれないんでし" },
};

ccEvMsgData pcMsg43_26[1] = {
    { 0, 0, "Ａ－３、今だに金のプチグソ探しに必死でし\0私が手に入れたことがそんなに悔しかった\0ッスかねぇ～？" },
};

ccEvMsgData pcMsg43_07[1] = {
    { 0, 0, "昔に比べて背が高くなったような気が\0するッスけど、気のせいッスかね～？" },
};

ccEvMsgData pcMsg43_17[1] = {
    { 0, 0, "私とトレードしないでしか？\0あ、金のプチグソはダメッスよ！" },
};

ccEvMsgData pcMsg43_27[1] = {
    { 0, 0, "クラスのみんなも結構、私と一緒に\0遊んでくれるようになったでし\0レベルは相変わらずッスけど（笑）" },
};

ccEvMsgData* pcMsgExt43[48] = {
    pcMsg43_00,
    pcMsg43_10,
    pcMsg43_20,
    pcMsg43_00,
    pcMsg43_10,
    pcMsg43_20,
    pcMsg43_00,
    pcMsg43_10,
    pcMsg43_20,
    pcMsg43_00,
    pcMsg43_10,
    pcMsg43_20,
    pcMsg43_00,
    pcMsg43_10,
    pcMsg43_20,
    pcMsg43_00,
    pcMsg43_10,
    pcMsg43_20,
    pcMsg43_06,
    pcMsg43_16,
    pcMsg43_26,
    pcMsg43_07,
    pcMsg43_17,
    pcMsg43_27,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
    pcMsg43_00,
};

ccEvMsgData pcMsg44_00[1] = {
    { 256, 0, "あっ、ねぇちゃんの友達の…\0ど、ども…こんにちは\0" },
};

ccEvMsgData pcMsg44_10[1] = {
    { 0, 0, "あっ、今の話全部ねぇちゃんには内緒\0だからね！　ねぇちゃん、本気で怒ると\0手がつけられないからさ～…（笑）" },
};

ccEvMsgData pcMsg44_20[1] = {
    { 0, 0, "" },
};

ccEvMsgData pcMsg44_07[2] = {
    { 1, 0, "あれ以来、ねぇちゃんに端末取り上げられ\0ちゃってさ…仕方ないからネットカフェ\0から繋げてるんだ…" },
    { 0, 0, "何か言おうものなら「あんた、まだ懲りて\0ないの？！」って凄い形相でさぁ…\0…自分は楽しんでるくせに%F" },
};

ccEvMsgData pcMsg44_17[2] = {
    { 1, 0, "最近のねぇちゃんの話ときたら、あなた\0と○○に行ったとか、○○で遊んだとか\0あなたのことばっかりですよ…" },
    { 0, 0, "…………\0…………\0…ねぇちゃんのことよろしくね（笑）" },
};

ccEvMsgData pcMsg44_27[2] = {
    { 1, 0, "でもさあ、よくねぇちゃんみたいのと\0付き合ってられるよなぁ…" },
    { 0, 0, "オレ、姉弟じゃなかったら\0付き合いきれないよ…（笑）" },
};

ccEvMsgData* pcMsgExt44[48] = {
    pcMsg44_00,
    pcMsg44_10,
    pcMsg44_20,
    pcMsg44_00,
    pcMsg44_10,
    pcMsg44_20,
    pcMsg44_00,
    pcMsg44_10,
    pcMsg44_20,
    pcMsg44_00,
    pcMsg44_10,
    pcMsg44_20,
    pcMsg44_00,
    pcMsg44_10,
    pcMsg44_20,
    pcMsg44_00,
    pcMsg44_10,
    pcMsg44_20,
    pcMsg44_00,
    pcMsg44_10,
    pcMsg44_20,
    pcMsg44_07,
    pcMsg44_17,
    pcMsg44_27,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
    pcMsg44_00,
};

ccEvMsgData pcMsg45_00[1] = {
    { 256, 0, "やあ、キミか\0キミのおかげで助かったよ！" },
};

ccEvMsgData pcMsg45_10[1] = {
    { 0, 0, "おっと…こうしている間にもバルムンク\0との差が広がってしまう！\0なぁ…もういいかな？" },
};

ccEvMsgData pcMsg45_20[1] = {
    { 0, 0, "" },
};

ccEvMsgData pcMsg45_07[2] = {
    { 1, 0, "あ～あ…\0意識を失ってる間にまたバルムンクのやつ\0に差、つけられちゃったな…" },
    { 0, 0, "でもすぐに追いついてみせるさ！\0剣の所有者が剣に振り回されてちゃ\0かっこつかないもんな（笑）" },
};

ccEvMsgData pcMsg45_17[2] = {
    { 1, 0, "でも、水無瀬には迷惑かけちゃったなぁ…\0バイオリンの発表会が間近に迫ってたのに\0ろくに練習もできなかったみたいだし…" },
    { 0, 0, "でも、あいつだったらきっと大丈夫！\0発表会が終わったら、今度こそ水無瀬と\0一緒にこのゲーム、プレイするんだ！" },
};

ccEvMsgData pcMsg45_27[2] = {
    { 1, 0, "エダジマに俺の彼女紹介するって約束して\0そのまんまだったから、次に水無瀬と\0ログインするときは紹介してやらなきゃな…" },
    { 0, 0, "実はさ…へへ\0エダジマには水無瀬に告白する前に結構\0相談に乗ってもらってたんだ" },
};

ccEvMsgData* pcMsgExt45[48] = {
    pcMsg45_00,
    pcMsg45_10,
    pcMsg45_20,
    pcMsg45_00,
    pcMsg45_10,
    pcMsg45_20,
    pcMsg45_00,
    pcMsg45_10,
    pcMsg45_20,
    pcMsg45_00,
    pcMsg45_10,
    pcMsg45_20,
    pcMsg45_00,
    pcMsg45_10,
    pcMsg45_20,
    pcMsg45_00,
    pcMsg45_10,
    pcMsg45_20,
    pcMsg45_00,
    pcMsg45_10,
    pcMsg45_20,
    pcMsg45_07,
    pcMsg45_17,
    pcMsg45_27,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
    pcMsg45_00,
};

ccEvMsgData itemCompleteMsg_01[4] = {
    { 256, 0, "アイテムコンプリートに挑戦される\0プレイヤーですね" },
    { 1, 0, "ここでアイテムコンプリートの登録が\0できます" },
    { 1, 0, "アイテムリストを開くと現在の持ち物と\0あずかり屋にあるアイテムを自動的に登録\0します" },
    { 0, 0, "全サーバーの各タウンでいつでも登録\0できます" },
};

ccEvMsgData* itemCompleteMsg[5] = {
    itemCompleteMsg_01,
    itemCompleteMsg_01,
    itemCompleteMsg_01,
    itemCompleteMsg_01,
    itemCompleteMsg_01,
};

ccEvMsgData itemCompleteAllCompleteMsg[3] = {
    { 1, 0, "おめでとうございます！\0アイテムコンプリート完了です！！" },
    { 1, 0, "つらく………長い道のりでしたね。\0本当にお疲れ様でした。" },
    { 0, 0, "ＣＣ社より、心をこめて特典アイテムを\0プレゼントさせていただきます" },
};
