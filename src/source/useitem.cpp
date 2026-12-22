#line 2 "D:\\usr\\RpgUS\\prog\\source\\useitem.cpp"
#ifdef VERSION_PAL
#include "stdio.h"
#endif
#include "string.h"
#ifdef VERSION_JP
#include "stdlib.h"
#include "source/mother.h"
#include "source/pgbreed.h"
#endif
#include "source/personal.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/ccSaveData.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/enemy.h"
#include "source/entctrl.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/message.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/skillparam.h"
#include "source/sndlib.h"
#include "source/spcchar.h"
#ifndef VERSION_JP
#include "source/uprollstr.h"
#endif
#include "source/world_man.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/system.h"
#include "system/thread.h"
#include "source/book.h"
#include "source/evmng.h"
#include "source/menumsg.h"

#ifdef VERSION_JP
// Each page holds up to three NUL-separated lines. Outbreak blanks the "p" pages and translates
// 02-04; some of those pages carry extra empty lines, which retail literal sizes require.
char* epitaphStr00[2] = { "#R“波”に蹂躙されし麦畑に背を向けて\0#R影持つ娘のつぶやける\0#R“きっと、きっと帰るゆえ”\0", "#Rされど、娘は知らざるなり。\0#R旅路の果てに待つ真実を。\0#R彼女らの地の常しえに喪われしを\0" };
char* epitaphStr00p[2] = { "#Rみるみる頭がよくなる！\0#R驚異のパワー！！\0#RＮＡＳΔ開発の新素材使用！\0", "#Rこれで友だちに差をつけよう！\0#Rクラスの人気者になること絶対確実！\0#R分割あり\0" };
char* epitaphStr01[1] = { "#R指が月を示しとき\0#R愚かなる者\0#R指先を見ん\0" };
char* epitaphStr01p[1] = { "#R指が月を示しとき\0#R愚かなる者\0#R指先を見ん\0" };
char* epitaphStr02[3] = { "#R系の改変、能（あた）わず\0#R我ら、その機会をすでに失してあり\0\0", "#R残されし刻の、あまりに少なきゆえに\0#R我ら道を過てり\0#R今にして思う\0", "#R我らが成すべきは、系の変更にあらず\0#R個の変化なりしかと\0\0" };
char* epitaphStr02p[3] = { "#R系の改変、能（あた）わず\0#R我ら、その機会をすでに失してあり\0\0", "#R残されし刻の、あまりに少なきゆえに\0#R我ら道を過てり\0#R今にして思う\0", "#R我らが成すべきは、系の変更にあらず\0#R個の変化なりしかと\0\0" };
char* epitaphStr03[2] = { "#R天を摩す“波”視界を覆いて余りあり。\0#R遍在する力に抗すべくもなく、\0#R影なきものたち、ただ嘆息す。\0", "#Rなにゆえに“波”なるか。\0#Rせめて波涛のひとつともあれば\0#R一矢報いんものを\0" };
char* epitaphStr03p[2] = { "#R天を摩す“波”視界を覆いて余りあり。\0#R遍在する力に抗すべくもなく、\0#R影なきものたち、ただ嘆息す。\0", "#Rなにゆえに“波”なるか。\0#Rせめて波涛のひとつともあれば\0#R一矢報いんものを\0" };
char* epitaphStr04[3] = {
    "#R竜骨山脈を越えしおり\0#R一同、人語を解する猿に出会う。\0#Rその猿の問うていわく、\0",
    "#R“汝につきまとうものあり？\0#Rそのもの、およそ汝には耐えがたく\0#R受け入れがたきものなり。\0",
    "#Rされど、汝とは不可分の\0#Rそのものの名を唱（とな）えよ”\0#Rと\0",
};
char* epitaphStr04p[3] = {
    "#R竜骨山脈を越えしおり\0#R一同、人語を解する猿に出会う。\0#Rその猿の問うていわく、\0",
    "#R“汝につきまとうものあり？\0#Rそのもの、およそ汝には耐えがたく\0#R受け入れがたきものなり。\0",
    "#Rされど、汝とは不可分の\0#Rそのものの名を唱（とな）えよ”\0#Rと\0",
};
char* epitaphStr10[3] = { "#Rだから私は、彼女をアウラと名付けよう。#W\0#R君なしに、この子はありえなかった。#W\0#R光り輝く子、アウラ。#W\0", "#R彼女に私たちの意志を託そう#W\0\0\0", "#R彼女に私たちの未来を託そう#W\0#R彼女こそ私たちの…#W\0\0" };
char* epitaphStr10p[3] = { "#R白い、大きな大きな\0#R小さい黒い犬が\0#Rマサカリかついで\0", "#Rどんぶらこぉ　どんぶらこぉ\0\0\0", "\0#Rおぼれました\0\0" };
#elif defined(VERSION_KR)
// Up to three NUL-separated lines per page.
char* epitaphStr00[2] = {
    "#R“파도”에 밟힌 보리밭에 등을 돌리고#W\0#R그림자를 지닌 소녀가 중얼거리네#W\0#R“반드시, 반드시 돌아가리니”#W\0",
    "#R그러나, 소녀는 알지 못하네#W\0#R여로의 끝에서 기다리는 진실을#W\0#R그녀들의 땅의 영원함에 조의를#W\0",
};
char* epitaphStr01[1] = {
    "#RWhen the finger points to the\0#Ryonder moon,\0#RThe fool will not look at the fingertip.\0",
};
char* epitaphStr02[3] = {
    "#RThe whole cannot be changed.\0#RWe have already lost that chance.\0\0",
    "#RBecause the time left to us was short,\0#RWe were mistaken in our path.\0\0",
    "#RBut now do we realize,\0#RWe should change not the whole,\0#RBut the parts.\0",
};
char* epitaphStr03[2] = {
    "#RWave soars and shrouds the eyes.\0#RNo means to fight an omnipresent force,\0#RThe shadowless ones just grieve.\0",
    "#RWhy must it be a Wave?\0#RDivide, if it would just...\0#RThen retaliate, we may.\0",
};
char* epitaphStr04[3] = {
    "#ROver the Keel Mountains,\0#RMeets an ape with human speech.\0#RThe ape asks,\0",
    "#R\"What clings to you?\0#RBear it - you cannot.\0#RAccept it - you cannot.\0",
    "#RBut hidden - it is from you.\0#RRecite its name.\"\0\0",
};
char* epitaphStr10[3] = {
    "#R그래서, 나는 그녀를 아우라라 이름짓는다#W\0#R그대 없이 이 아이는 있을 수 없었으니#W\0#R눈부시게 빛나는 아이, 아우라.#W\0",
    "#R그녀에게 우리의 의지를 맡기세#W\0\0\0",
    "#R그녀에게 우리의 미래를 맡기세#W\0#R그녀야 말로 우리들의…#W\0\0",
};
char* epitaphStr11[4] = {
    "#RI must...\0#Rspeak with Morganna.\0\0",
    "#RTo go where she is...\0#Rthe living flesh poses a hindrance.\0\0",
    "#RBut I must...\0#RI must go. For our Aura.\0\0",
    "#REmma, please give me a little more\0#Rcourage.\0\0",
};
char* epitaphStrM0[3] = {
    "#RInstead of dwelling on the fact that\0#RI can't log out, just think that I\0#Rdon't have to.\0",
    "#RAfter all, now I don't have to\0#Rreturn to that ludicrous world.\0#R\0",
    "#RI like it this way... it's not so bad.\0\0\0",
};
char* epitaphStrM1[3] = {
    "#RThe Key of the Twilight...\0#RYou want that, am I correct?\0\0",
    "#RI just want to find it before\0#Ranyone else.\0#RI have no interest in the item itself.\0",
    "#RSo, I'll give it to you.\0#RBut...\0\0",
};
char* epitaphStrM2[3] = {
    "#R...We don't even have an idea of where\0#Rthis large flow is coming from or why.\0\0",
    "#RBut there are many who have noticed it...\0\0\0",
    "#RI'm afraid that the Descendants of Fianna -\0#RBalmung of the Azure Sky and\0#ROrca of the Azure Sea have...\0",
};
char* epitaphStrM3[2] = {
    "#RThe key to overturning everything,\0#Ra god that tries to reset this world...\0\0",
    "#RI don't like it.\0#RI have no intention of being the right-hand\0#Rman for such a god!\0",
};
#elif defined(VERSION_PAL)
#include "source/useitem_text.inc"
#else
// Each page holds up to three NUL-separated lines
char* epitaphStr00[2] = {
    "#RShunning the field broken by Wave,#W\0"
    "#RThe shadowed girl whispers, #W\0"
    "#R\"Surely, I will return.\"#W\0",
    "#RAlas, the truth unbeknownst,#W\0"
    "#RAwaiting her at journey's end;#W\0"
    "#REternal mourning for her land.#W\0",
};
char* epitaphStr00p[2] = {
    "#R\x82\xDD\x82\xE9\x82\xDD\x82\xE9\x93\xAA\x82\xAA\x82\xE6\x82\xAD\x82\xC8\x82\xE9\x81I\0"
    "#R\x8B\xC1\x88\xD9\x82\xCC\x83p\x83\x8F\x81[\x81I\x81I\0"
    "#R\x82m\x82`\x82r\x83\xA2\x8AJ\x94\xAD\x82\xCC\x90V\x91"
    "f\x8D\xDE\x8Eg\x97p\x81I\0",
    "#R\x82\xB1\x82\xEA\x82\xC5\x97"
    "F\x82\xBE\x82\xBF\x82\xC9\x8D\xB7\x82\xF0\x82\xC2\x82\xAF\x82\xE6\x82\xA4\x81I\0"
    "#R\x83N\x83\x89\x83X\x82\xCC\x90l\x8B"
    "C\x8E\xD2\x82\xC9\x82\xC8\x82\xE9\x82\xB1\x82\xC6\x90\xE2\x91\xCE\x8Am\x8E\xC0\x81I\0"
    "#R\x95\xAA\x8A\x84\x82\xA0\x82\xE8\0",
};
char* epitaphStr01[1] = {
    "#R\x8Ew\x82\xAA\x8C\x8E\x82\xF0\x8E\xA6\x82\xB5\x82\xC6\x82\xAB\0"
    "#R\x8B\xF0\x82\xA9\x82\xC8\x82\xE9\x8E\xD2\0"
    "#R\x8Ew\x90\xE6\x82\xF0\x8C\xA9\x82\xF1\0",
};
char* epitaphStr01p[1] = {
    "#R\x8Ew\x82\xAA\x8C\x8E\x82\xF0\x8E\xA6\x82\xB5\x82\xC6\x82\xAB\0"
    "#R\x8B\xF0\x82\xA9\x82\xC8\x82\xE9\x8E\xD2\0"
    "#R\x8Ew\x90\xE6\x82\xF0\x8C\xA9\x82\xF1\0",
};
char* epitaphStr02[3] = {
    "#R\x8Cn\x82\xCC\x89\xFC\x95\xCF\x81"
    "A\x94\\\x81i\x82\xA0\x82\xBD\x81j\x82\xED\x82\xB8\0"
    "#R\x89\xE4\x82\xE7\x81"
    "A\x82\xBB\x82\xCC\x8B@\x89\xEF\x82\xF0\x82\xB7\x82\xC5\x82\xC9\x8E\xB8\x82\xB5\x82\xC4\x82\xA0\x82\xE8\0"
    "\0",
    "#R\x8E"
    "c\x82\xB3\x82\xEA\x82\xB5\x8D\x8F\x82\xCC\x81"
    "A\x82\xA0\x82\xDC\x82\xE8\x82\xC9\x8F\xAD\x82\xC8\x82\xAB\x82\xE4\x82\xA6\x82\xC9\0"
    "#R\x89\xE4\x82\xE7\x93\xB9\x82\xF0\x89\xDF\x82\xC4\x82\xE8\0"
    "#R\x8D\xA1\x82\xC9\x82\xB5\x82\xC4\x8Ev\x82\xA4\0",
    "#R\x89\xE4\x82\xE7\x82\xAA\x90\xAC\x82\xB7\x82\xD7\x82\xAB\x82\xCD\x81"
    "A\x8Cn\x82\xCC\x95\xCF\x8DX\x82\xC9\x82\xA0\x82\xE7\x82\xB8\0"
    "#R\x8C\xC2\x82\xCC\x95\xCF\x89\xBB\x82\xC8\x82\xE8\x82\xB5\x82\xA9\x82\xC6\0"
    "\0",
};
char* epitaphStr02p[3] = {
    "#R\x8Cn\x82\xCC\x89\xFC\x95\xCF\x81"
    "A\x94\\\x81i\x82\xA0\x82\xBD\x81j\x82\xED\x82\xB8\0"
    "#R\x89\xE4\x82\xE7\x81"
    "A\x82\xBB\x82\xCC\x8B@\x89\xEF\x82\xF0\x82\xB7\x82\xC5\x82\xC9\x8E\xB8\x82\xB5\x82\xC4\x82\xA0\x82\xE8\0"
    "\0",
    "#R\x8E"
    "c\x82\xB3\x82\xEA\x82\xB5\x8D\x8F\x82\xCC\x81"
    "A\x82\xA0\x82\xDC\x82\xE8\x82\xC9\x8F\xAD\x82\xC8\x82\xAB\x82\xE4\x82\xA6\x82\xC9\0"
    "#R\x89\xE4\x82\xE7\x93\xB9\x82\xF0\x89\xDF\x82\xC4\x82\xE8\0"
    "#R\x8D\xA1\x82\xC9\x82\xB5\x82\xC4\x8Ev\x82\xA4\0",
    "#R\x89\xE4\x82\xE7\x82\xAA\x90\xAC\x82\xB7\x82\xD7\x82\xAB\x82\xCD\x81"
    "A\x8Cn\x82\xCC\x95\xCF\x8DX\x82\xC9\x82\xA0\x82\xE7\x82\xB8\0"
    "#R\x8C\xC2\x82\xCC\x95\xCF\x89\xBB\x82\xC8\x82\xE8\x82\xB5\x82\xA9\x82\xC6\0"
    "\0",
};
char* epitaphStr03[2] = {
    "#R\x93V\x82\xF0\x96\x80\x82\xB7\x81g\x94g\x81h\x8E\x8B\x8A"
    "E\x82\xF0\x95\xA2\x82\xA2\x82\xC4\x97]\x82\xE8\x82\xA0\x82\xE8\x81"
    "B\0"
    "#R\x95\xD5\x8D\xDD\x82\xB7\x82\xE9\x97\xCD\x82\xC9\x8DR\x82\xB7\x82\xD7\x82\xAD\x82\xE0\x82\xC8\x82\xAD\x81"
    "A\0"
    "#R\x89"
    "e\x82\xC8\x82\xAB\x82\xE0\x82\xCC\x82\xBD\x82\xBF\x81"
    "A\x82\xBD\x82\xBE\x92Q\x91\xA7\x82\xB7\x81"
    "B\0",
    "#R\x82\xC8\x82\xC9\x82\xE4\x82\xA6\x82\xC9\x81g\x94g\x81h\x82\xC8\x82\xE9\x82\xA9\x81"
    "B\0"
    "#R\x82\xB9\x82\xDF\x82\xC4\x94g\x93\x93\x82\xCC\x82\xD0\x82\xC6\x82\xC2\x82\xC6\x82\xE0\x82\xA0\x82\xEA\x82\xCE\0"
    "#R\x88\xEA\x96\xEE\x95\xF1\x82\xA2\x82\xF1\x82\xE0\x82\xCC\x82\xF0\0",
};
char* epitaphStr03p[2] = {
    "#R\x93V\x82\xF0\x96\x80\x82\xB7\x81g\x94g\x81h\x8E\x8B\x8A"
    "E\x82\xF0\x95\xA2\x82\xA2\x82\xC4\x97]\x82\xE8\x82\xA0\x82\xE8\x81"
    "B\0"
    "#R\x95\xD5\x8D\xDD\x82\xB7\x82\xE9\x97\xCD\x82\xC9\x8DR\x82\xB7\x82\xD7\x82\xAD\x82\xE0\x82\xC8\x82\xAD\x81"
    "A\0"
    "#R\x89"
    "e\x82\xC8\x82\xAB\x82\xE0\x82\xCC\x82\xBD\x82\xBF\x81"
    "A\x82\xBD\x82\xBE\x92Q\x91\xA7\x82\xB7\x81"
    "B\0",
    "#R\x82\xC8\x82\xC9\x82\xE4\x82\xA6\x82\xC9\x81g\x94g\x81h\x82\xC8\x82\xE9\x82\xA9\x81"
    "B\0"
    "#R\x82\xB9\x82\xDF\x82\xC4\x94g\x93\x93\x82\xCC\x82\xD0\x82\xC6\x82\xC2\x82\xC6\x82\xE0\x82\xA0\x82\xEA\x82\xCE\0"
    "#R\x88\xEA\x96\xEE\x95\xF1\x82\xA2\x82\xF1\x82\xE0\x82\xCC\x82\xF0\0",
};
char* epitaphStr04[3] = {
    "#R\x97\xB3\x8D\x9C\x8ER\x96\xAC\x82\xF0\x89z\x82\xA6\x82\xB5\x82\xA8\x82\xE8\0"
    "#R\x88\xEA\x93\xAF\x81"
    "A\x90l\x8C\xEA\x82\xF0\x89\xF0\x82\xB7\x82\xE9\x89\x8E\x82\xC9\x8Fo\x89\xEF\x82\xA4\x81"
    "B\0"
    "#R\x82\xBB\x82\xCC\x89\x8E\x82\xCC\x96\xE2\x82\xA4\x82\xC4\x82\xA2\x82\xED\x82\xAD\x81"
    "A\0",
    "#R\x81g\x93\xF0\x82\xC9\x82\xC2\x82\xAB\x82\xDC\x82\xC6\x82\xA4\x82\xE0\x82\xCC\x82\xA0\x82\xE8\x81H\0"
    "#R\x82\xBB\x82\xCC\x82\xE0\x82\xCC\x81"
    "A\x82\xA8\x82\xE6\x82\xBB\x93\xF0\x82\xC9\x82\xCD\x91\xCF\x82\xA6\x82\xAA\x82\xBD\x82\xAD\0"
    "#R\x8E\xF3\x82\xAF\x93\xFC\x82\xEA\x82\xAA\x82\xBD\x82\xAB\x82\xE0\x82\xCC\x82\xC8\x82\xE8\x81"
    "B\0",
    "#R\x82\xB3\x82\xEA\x82\xC7\x81"
    "A\x93\xF0\x82\xC6\x82\xCD\x95s\x89\xC2\x95\xAA\x82\xCC\0"
    "#R\x82\xBB\x82\xCC\x82\xE0\x82\xCC\x82\xCC\x96\xBC\x82\xF0\x8F\xA5\x81i\x82\xC6\x82\xC8\x81j\x82\xA6\x82\xE6\x81h\0"
    "#R\x82\xC6\0",
};
char* epitaphStr04p[3] = {
    "#R\x97\xB3\x8D\x9C\x8ER\x96\xAC\x82\xF0\x89z\x82\xA6\x82\xB5\x82\xA8\x82\xE8\0"
    "#R\x88\xEA\x93\xAF\x81"
    "A\x90l\x8C\xEA\x82\xF0\x89\xF0\x82\xB7\x82\xE9\x89\x8E\x82\xC9\x8Fo\x89\xEF\x82\xA4\x81"
    "B\0"
    "#R\x82\xBB\x82\xCC\x89\x8E\x82\xCC\x96\xE2\x82\xA4\x82\xC4\x82\xA2\x82\xED\x82\xAD\x81"
    "A\0",
    "#R\x81g\x93\xF0\x82\xC9\x82\xC2\x82\xAB\x82\xDC\x82\xC6\x82\xA4\x82\xE0\x82\xCC\x82\xA0\x82\xE8\x81H\0"
    "#R\x82\xBB\x82\xCC\x82\xE0\x82\xCC\x81"
    "A\x82\xA8\x82\xE6\x82\xBB\x93\xF0\x82\xC9\x82\xCD\x91\xCF\x82\xA6\x82\xAA\x82\xBD\x82\xAD\0"
    "#R\x8E\xF3\x82\xAF\x93\xFC\x82\xEA\x82\xAA\x82\xBD\x82\xAB\x82\xE0\x82\xCC\x82\xC8\x82\xE8\x81"
    "B\0",
    "#R\x82\xB3\x82\xEA\x82\xC7\x81"
    "A\x93\xF0\x82\xC6\x82\xCD\x95s\x89\xC2\x95\xAA\x82\xCC\0"
    "#R\x82\xBB\x82\xCC\x82\xE0\x82\xCC\x82\xCC\x96\xBC\x82\xF0\x8F\xA5\x81i\x82\xC6\x82\xC8\x81j\x82\xA6\x82\xE6\x81h\0"
    "#R\x82\xC6\0",
};
char* epitaphStr10[3] = {
    "#RAnd so, I shall name her Aura.#W\0"
    "#RWithout you, she would not exist.#W\0"
    "#RThe shining girl, Aura.#W\0",
    "#RWe will entrust her with our will.#W\0"
    "\0"
    "\0",
    "#ROur future is in her hands.#W\0"
    "#RShe is our...#W\0"
    "\0",
};
char* epitaphStr10p[3] = {
    "#R\x94\x92\x82\xA2\x81"
    "A\x91\xE5\x82\xAB\x82\xC8\x91\xE5\x82\xAB\x82\xC8\0"
    "#R\x8F\xAC\x82\xB3\x82\xA2\x8D\x95\x82\xA2\x8C\xA2\x82\xAA\0"
    "#R\x83}\x83T\x83J\x83\x8A\x82\xA9\x82\xC2\x82\xA2\x82\xC5\0",
    "#R\x82\xC7\x82\xF1\x82\xD4\x82\xE7\x82\xB1\x82\xA7\x81@\x82\xC7\x82\xF1\x82\xD4\x82\xE7\x82\xB1\x82\xA7\0"
    "\0"
    "\0",
    "\0"
    "#R\x82\xA8\x82\xDA\x82\xEA\x82\xDC\x82\xB5\x82\xBD\0"
    "\0",
};
char* epitaphStr11[4] = {
    "#R\x82\xC7\x82\xA4\x82\xB5\x82\xC4\x82\xE0\x81"
    "c\x81"
    "c\0"
    "#R\x83\x82\x83\x8B\x83K\x83i\x82\xC6\x98"
    "b\x82\xB5\x8D\x87\x82\xA4\x95K\x97v\x82\xAA\x82\xA0\x82\xE9\x81"
    "B\0"
    "\0",
    "#R\x94\xDE\x8F\x97\x82\xCC\x82\xC6\x82\xB1\x82\xEB\x82\xC9\x8Ds\x82\xAD\x82\xC9\x82\xCD\x81"
    "A\0"
    "#R\x90\xB6\x90g\x82\xCC\x90g\x91\xCC\x82\xAA\x8E\xD7\x96\x82\x82\xC9\x82\xC8\x82\xE9\x81"
    "B\0"
    "\0",
    "#R\x82\xBE\x82\xC6\x82\xB5\x82\xC4\x82\xE0\x81"
    "A\x8Ds\x82\xA9\x82\xC8\x82\xAD\x82\xC4\x82\xCD\x81"
    "B\0"
    "#R\x8E\x84\x82\xBD\x82\xBF\x82\xCC\x83"
    "A\x83"
    "E\x83\x89\x82\xCC\x82\xBD\x82\xDF\x82\xC9\x81"
    "B\0"
    "\0",
    "#R\x83G\x83}\x81"
    "A\x8E\x84\x82\xC9\x82\xA0\x82\xC6\x8F\xAD\x82\xB5\x82\xCC\x97"
    "E\x8B"
    "C\x82\xF0\x81\\\x81\\\0"
    "\0"
    "\0",
};
char* epitaphStr11p[4] = {
    "#R\x82\xA8\x82\xA9\x82\xA0\x82\xB3\x82\xF1\x81"
    "c\x81"
    "c\0"
    "#R\x82\xC6\x82\xA4\x82\xC6\x82\xA4\x81"
    "A\x82\xA0\x82\xC8\x82\xBD\x82\xC9\x88\xA7\x82\xA6\x82\xC8\x82\xA9\x82\xC1\x82\xBD\x81"
    "B\0"
    "\0",
    "#R\x82\xBB\x82\xEA\x82\xC5\x82\xE0\x81"
    "A\x82\xDA\x82\xAD\x82\xCD\x81"
    "A\x91\xB6\x8D\xDD\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81"
    "B\0"
    "#R\x82\xB1\x82\xB1\x82\xC9\x81"
    "A\x82\xB1\x82\xA4\x82\xB5\x82\xC4\x81I\0"
    "\0",
    "#R\x82\xA8\x82\xA9\x82\xA0\x82\xB3\x82\xF1\x81"
    "c\x81"
    "c\0"
    "#R\x82\xDA\x82\xAD\x82\xCD\x81"
    "A\x82\xA0\x82\xC8\x82\xBD\x82\xF0\x88\xA4\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81"
    "B\0"
    "\0",
    "#R\x90S\x82\xA9\x82\xE7\x81H\x81\\\x81\\\0"
    "\0"
    "\0",
};
char* epitaphStrM0[3] = {
    "#R\x83\x8D\x83O\x83"
    "A\x83"
    "E\x83g\x82\xC5\x82\xAB\x82\xC8\x82\xA2\x82\xF1\x82\xB6\x82\xE1\x82\xC8\x82\xAD\x82\xC4\0"
    "#R\x82\xB5\x82\xC8\x82\xAD\x82\xC4\x82\xA2\x82\xA2\x82\xF1\x82\xBE\x82\xC6\x8Ev\x82\xA6\x82\xCE\0"
    "#R\x81\\\x81\\\x81\\\x82\xC7\x82\xC1\x82\xC4\x82\xB1\x82\xC6\x82\xC8\x82\xA2\0",
    "#R\x82\xBE\x82\xC1\x82\xC4\x81"
    "c\0"
    "#R\x82\xA0\x82\xCC\x83N\x83\\\x82\xDD\x82\xBD\x82\xA2\x82\xC8\x90\xA2\x8A"
    "E\x82\xC9\x8B"
    "A\x82\xE7\x82\xC8\x82\xAD\x82\xC4\0"
    "#R\x82\xA2\x82\xA2\x82\xF1\x82\xBE\x82\xA9\x82\xE7\x81"
    "B\0",
    "#R\x82\xB1\x82\xEA\x82\xCD\x82\xB1\x82\xEA\x82\xC5\x88\xAB\x82\xAD\x82\xC8\x82\xA2\x81"
    "B\0"
    "\0"
    "\0",
};
char* epitaphStrM1[3] = {
    "#R\x83L\x81[\x81@\x83I\x83u\x81@\x83U\x81@\x83g\x83\x8F\x83"
    "C\x83\x89\x83"
    "C\x83g\x81"
    "c\0"
    "#R\x82\xA0\x82\xF1\x82\xBD\x81h\x82\xA0\x82\xEA\x81h\x82\xAA\x97~\x82\xB5\x82\xA2\x82\xF1\x82\xC5\x82\xB5\x82\xE5\x81H\0"
    "\0",
    "#R\x83I\x83\x8C\x94\xAD\x8C\xA9\x8E\xD2\x82\xC9\x82\xC8\x82\xE8\x82\xBD\x82\xA2\x82\xBE\x82\xAF\x81"
    "B\0"
    "#R\x83"
    "A\x83"
    "C\x83"
    "e\x83\x80\x82\xBB\x82\xCC\x82\xE0\x82\xCC\x82\xC9\x8B\xBB\x96\xA1\x82\xC8\x82\xA2\x81"
    "B\0"
    "\0",
    "#R\x82\xBE\x82\xA9\x82\xE7\x81"
    "A\x82\xA0\x82\xB0\x82\xE9\0"
    "#R\x82\xC5\x82\xE0\x81"
    "c\x81"
    "B\0"
    "\0",
};
char* epitaphStrM2[3] = {
    "#R\x81"
    "c\x8E\x84\x82\xBD\x82\xBF\x82\xCD\x96\xA2\x82\xBE\x81"
    "A\x91\xE5\x82\xAB\x82\xC8\x97\xAC\x82\xEA\x82\xCC\x8C\xB9\x82\xE0\x81"
    "A\0"
    "#R\x8Ds\x82\xAB\x92\x85\x82\xAD\x90\xE6\x82\xE0\x92m\x82\xE7\x82\xB8\x82\xC9\x82\xA2\x82\xDC\x82\xB7\x81"
    "B\0"
    "\0",
    "#R\x82\xC5\x82\xE0\x81"
    "A\0"
    "#R\x82\xB1\x82\xCC\x93r\x95\xFB\x82\xE0\x82\xC8\x82\xA2\x97\xAC\x82\xEA\x82\xC9\x8B"
    "C\x82\xC3\x82\xA2\x82\xC4\0"
    "#R\x82\xA2\x82\xE9\x8E\xD2\x82\xCD\x81"
    "A\x82\xA2\x82\xE9\x82\xCC\x82\xC5\x82\xB7\x82\xCB\x81"
    "c\x81"
    "B\0",
    "#R\x81"
    "c\x82\xA8\x82\xBB\x82\xE7\x82\xAD\x82\xCD\x81"
    "A\x83t\x83"
    "B\x83"
    "A\x83i\x82\xCC\x96\x96\xE5\xE1\x82\xBD\x82\xE9\0"
    "#R\x91\x93\x93V\x82\xCC\x83o\x83\x8B\x83\x80\x83\x93\x83N\x81"
    "A\x91\x93\x8A"
    "C\x82\xCC\x83I\x83\x8B\x83J\x82\xCC\0"
    "#R\x82\xA8\x93\xF1\x90l\x82\xE0\x81"
    "c\x81"
    "B\0",
};
char* epitaphStrM3[2] = {
    "#R\x82\xB7\x82\xD7\x82\xC4\x82\xF0\x95\xA2\x82\xB7\x8C\xAE\x82\xC5\x81"
    "A\x82\xB1\x82\xCC\x90\xA2\x8A"
    "E\x82\xC9\0"
    "#R\x83\x8A\x83Z\x83"
    "b\x83g\x82\xF0\x82\xA9\x82\xAF\x82\xE6\x82\xA4\x82\xC6\x82\xB7\x82\xE9\x90_\x81"
    "c\0"
    "\0",
    "#R\x8C\x99\x82\xA2\x82\xBE\x82\xC8\x81"
    "B\0"
    "#R\x89\xB4\x82\xCD\x82\xBB\x82\xF1\x82\xC8\x90_\x97l\x82\xCC\x95\xD0\x96_\x82\xF0\x82\xA9\x82\xC2\x82\xAE\x82\xC2\x82\xE0\x82\xE8\x82\xCD\0"
    "#R\x82\xC8\x82\xA2\x81I\0",
};
#endif

void ccPuccigusoStart(int num);
static void ccEpitaphMsg(char** estr0, int mn);

int ccCheckItemUseful(int ca, int id)
{
    int ret;

    ret = 0;

    switch (ca) {
    case 10:
        ret = 1;
        break;
    case 11:
        ret = 1;
        break;
    case 12:
        ret = 2;
        break;
    case 13:
        switch (id) {
        case 0:
            ret = 1;
            break;
        default:
            ret = 2;
            break;
        }
        break;
    case 14:
        break;
    case 15:
        switch (id) {
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
#ifndef VERSION_JP
        case 0x44:
#endif
        case 0x31:
        case 0x3C:
        case 0x3D:
        case 0x45:
#ifndef VERSION_JP
        case 0x11F:
        case 0x120:
        case 0x121:
        case 0x122:
#endif
            ret = 2;
            break;

        case 0x111:
        case 0x112:
        case 0x113:
        case 0x114:
        case 0x115:
        case 0x116:
        case 0x117:
        case 0x118:
            ret = 2;
            break;
        }
        break;
    }
    return ret;
}

int ccCheckSkillUseful(int sid)
{
    int ret;
    ccSkillParam* sk;
    ccChar* cmnd;
    int i;
    sceVu0FVECTOR pos;
    ret = 0;
    if (sid > 0) {
        sk = ccGetSkillParam(sid);

        if (sk->targetType & 3) {
            for (i = 0; i < 3; i++) {
                if ((cmnd = ccPartyManager.GetMemberChar(i))) {
                    if (sid != 0xB4 || (cmnd->condition.dead != 0 && cmnd->condition.dead != 5)) {
                        ret = 1;
                        break;
                    }
                }
            }
        }
        else {
            cmnd = cmndSortRoot;
            while (cmnd) {
                if ((sk->targetType & cmnd->GetType()) && cmnd->GetCmndDist() <= sk->triggerRange + cmnd->base->width && cmnd->condition.dead == 0) {
                    sceVu0CopyVector(pos, cmnd->pos);
                    if (ccCheckCameraDeg(pos, 0x1400)) {
                        if (sid == 2 || sid == 3 || sid == 4 || sid == 5) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                            if (saveData->eventStatus[40]) {
                                cmnd = cmnd->cmndSort;
                                continue;
                            }
#endif
                            if (cmnd->base->type & 0x60) {
                                ccEnemyParam* ep = (ccEnemyParam*)cmnd->personality;
                                if (ep->PPcount == 0) {
                                    cmnd = cmnd->cmndSort;
                                    continue;
                                }
                            }
                            else if (cmnd->base->type & 0x80) {
                                ccBossParam* ep = (ccBossParam*)cmnd->personality;
                                if (ep->PPcount == 0) {
                                    cmnd = cmnd->cmndSort;
                                    continue;
                                }
                            }
                        }
                        ret = 1;
                        break;
                    }
                }
                cmnd = cmnd->cmndSort;
            }
        }
    }
    return ret;
}

inline void OpenInfoMsg(char* m0, char* m1, char* m2)
{
    ccMsg->OpenInfo(m0, m1, m2, 0, -1, -1);
}

inline void SetBgStatus(ccMenuCtrl* m, short st)
{
    m->bgStatus = st;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
inline void SetWordsOffFlag(ccSound* snd, unsigned char flag)
{
    snd->rejectWavFlag = flag;
}
#endif

#ifdef VERSION_JP
void ccUseItemRequest(ccChar* cp, ccChar* tp, int itemID)
#else
void ccUseItemRequest(ccChar* cp, ccChar* tp, int itemID, int pn)
#endif
{
    int category;
    int id;
    char str[52];
    char strNum[34];
    sceVu0FVECTOR pos;
    if (itemID >= 0) {
        if (cp == plw.pw) {
            plw.pw->pauseSW = 1;
        }

        category = itemID >> 16;
        id = itemID & 0xFFFF;

        sceVu0CopyVector(pos, tp->pos);

        switch (category) {
        case 10:
            if (ccCheckTarget(tp)) {
                switch (id) {
                case 21:
#if defined(VERSION_KR) || defined(VERSION_PAL)
                case 22:
                    effHeal(tp, 1);
                    tp->EntryAffect(cp, 7, tp->GetMaxHP(), 0, 0);
                    tp->EntryAffect(cp, 8, tp->GetMaxSP(), 0, 0);
                    break;
#else
                case 22: {
                    int i;
                    effHeal(tp, 1);
                    tp->EntryAffect(cp, 7, tp->GetMaxHP(), 0, 0);

                    ccMenu->CloseMenuDisp();
                    for (i = 0; i < 10; i++) {
                        ccMenu->Disp();
                        ccBreathThread(1);
                    }

                    tp->EntryAffect(cp, 8, tp->GetMaxSP(), 0, 0);
                    break;
                }
#endif
                case 20:
                    tp->EntryAffect(cp, 8, tp->GetMaxSP(), 0, 0);

                    effHeal(tp, 1);
                    break;
                case 19:
#ifdef VERSION_JP
                    tp->EntryAffect(cp, 8, 500, 0, 0);
#else
                    tp->EntryAffect(cp, 8, 250, 0, 0);
#endif

                    effHeal(tp, 1);
                    break;
                case 18:
                    tp->EntryAffect(cp, 8, 100, 0, 0);

                    effHeal(tp, 1);
#ifndef VERSION_JP
                    break;
                case 23:
                    ccItemSkillRequestParam(cp, tp, ccGetItemParam(itemID)->skillID, 800, 0);
#endif
                    break;
                default:

                    ccItemSkillRequest(cp, tp, ccGetItemParam(itemID)->skillID, 0);
                    break;
                }
            }
            break;
        case 11:

            ccItemSkillRequest(cp, tp, ccGetItemParam(itemID)->skillID, 1);
            break;
        case 12: {
            int i;
#if defined(VERSION_US) || defined(VERSION_JP)
            ccSpcParam* spc;
#endif
            ccBattleAbility* bta;
            ccAttribute* atr;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ccSpcParam* spc;
#endif
            int sn;
            int un;
            if (cp == plw.pw && tp == plw.pw) {
#ifdef VERSION_JP
                ccSeOn(0x5B);
                ccMenu->CloseMenuDisp();
#else
                ccSeOn(0x5C);
#endif

                for (i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
            }

            spc = (ccSpcParam*)tp->GetPersonality();
            bta = &spc->elm.battleAbility;
            atr = &spc->elm.attribute;
            sn = 0;
            un = 0;
            switch (id) {
            case 0:

                bta->pAtk += 10;
#ifndef VERSION_JP
                if (bta->pAtk > 999) {
                    bta->pAtk = 999;
                }
#endif
                sn = 2;
                un = 1;
                break;
            case 1:

                bta->pDef += 10;
#ifndef VERSION_JP
                if (bta->pDef > 999) {
                    bta->pDef = 999;
                }
#endif
                sn = 3;
                un = 1;
                break;
            case 2:

                bta->mAtk += 10;
#ifndef VERSION_JP
                if (bta->mAtk > 999) {
                    bta->mAtk = 999;
                }
#endif
                sn = 6;
                un = 1;
                break;
            case 3:

                bta->mDef += 10;
#ifndef VERSION_JP
                if (bta->mDef > 999) {
                    bta->mDef = 999;
                }
#endif
                sn = 7;
                un = 1;
                break;
            case 4:

                bta->pHit += 10;
#ifndef VERSION_JP
                if (bta->pHit > 999) {
                    bta->pHit = 999;
                }
#endif
                sn = 4;
                un = 1;
                break;
            case 5:

                bta->pEva += 10;
#ifndef VERSION_JP
                if (bta->pEva > 999) {
                    bta->pEva = 999;
                }
#endif
                sn = 5;
                un = 1;
                break;
            case 6:

                atr->soil += 10;
#ifndef VERSION_JP
                if (atr->soil > 999) {
                    atr->soil = 999;
                }
#endif
                sn = 10;
                un = 1;
                break;
            case 7:

                atr->water += 10;
#ifndef VERSION_JP
                if (atr->water > 999) {
                    atr->water = 999;
                }
#endif
                sn = 11;
                un = 1;
                break;
            case 8:

                atr->fire += 10;
#ifndef VERSION_JP
                if (atr->fire > 999) {
                    atr->fire = 999;
                }
#endif
                sn = 12;
                un = 1;
                break;
            case 9:

                atr->wind += 10;
#ifndef VERSION_JP
                if (atr->wind > 999) {
                    atr->wind = 999;
                }
#endif
                sn = 13;
                un = 1;
                break;
            case 10:

                atr->thunder += 10;
#ifndef VERSION_JP
                if (atr->thunder > 999) {
                    atr->thunder = 999;
                }
#endif
                sn = 14;
                un = 1;
                break;
            case 11:

                atr->dark += 10;
#ifndef VERSION_JP
                if (atr->dark > 999) {
                    atr->dark = 999;
                }
#endif
                sn = 15;
                un = 1;
                break;
            case 12:

                bta->pAtk += 20;
#ifndef VERSION_JP
                if (bta->pAtk > 999) {
                    bta->pAtk = 999;
                }
#endif
                sn = 2;
                un = 2;
                break;
            case 13:

                bta->pDef += 20;
#ifndef VERSION_JP
                if (bta->pDef > 999) {
                    bta->pDef = 999;
                }
#endif
                sn = 3;
                un = 2;
                break;
            case 14:

                bta->mAtk += 20;
#ifndef VERSION_JP
                if (bta->mAtk > 999) {
                    bta->mAtk = 999;
                }
#endif
                sn = 6;
                un = 2;
                break;
            case 15:

                bta->mDef += 20;
#ifndef VERSION_JP
                if (bta->mDef > 999) {
                    bta->mDef = 999;
                }
#endif
                sn = 7;
                un = 2;
                break;
            case 16:

                bta->pHit += 20;
#ifndef VERSION_JP
                if (bta->pHit > 999) {
                    bta->pHit = 999;
                }
#endif
                sn = 4;
                un = 2;
                break;
            case 17:

                bta->pEva += 20;
#ifndef VERSION_JP
                if (bta->pEva > 999) {
                    bta->pEva = 999;
                }
#endif
                sn = 5;
                un = 2;
                break;
            case 18:

                atr->soil += 20;
#ifndef VERSION_JP
                if (atr->soil > 999) {
                    atr->soil = 999;
                }
#endif
                sn = 10;
                un = 2;
                break;
            case 19:

                atr->water += 20;
#ifndef VERSION_JP
                if (atr->water > 999) {
                    atr->water = 999;
                }
#endif
                sn = 11;
                un = 2;
                break;
            case 20:

                atr->fire += 20;
#ifndef VERSION_JP
                if (atr->fire > 999) {
                    atr->fire = 999;
                }
#endif
                sn = 12;
                un = 2;
                break;
            case 21:

                atr->wind += 20;
#ifndef VERSION_JP
                if (atr->wind > 999) {
                    atr->wind = 999;
                }
#endif
                sn = 13;
                un = 2;
                break;
            case 22:

                atr->thunder += 20;
#ifndef VERSION_JP
                if (atr->thunder > 999) {
                    atr->thunder = 999;
                }
#endif
                sn = 14;
                un = 2;
                break;
            case 23:

                atr->dark += 20;
#ifndef VERSION_JP
                if (atr->dark > 999) {
                    atr->dark = 999;
                }
#endif
                sn = 15;
                un = 2;
                break;
            case 24:

                bta->mAtk -= 10;
#ifndef VERSION_JP
                if (bta->mAtk < 0) {
                    bta->mAtk = 0;
                }
#endif
                sn = 6;
                un = -1;
                break;
            case 25:

                atr->water += 30;
#ifndef VERSION_JP
                if (atr->water > 999) {
                    atr->water = 999;
                }
#endif
                sn = 11;
                un = 3;
                break;
            case 26:

                bta->mHit += 10;
#ifndef VERSION_JP
                if (bta->mHit > 999) {
                    bta->mHit = 999;
                }
#endif
                sn = 8;
                un = 1;
                break;
            case 27:

                bta->mEva += 10;
#ifndef VERSION_JP
                if (bta->mEva > 999) {
                    bta->mEva = 999;
                }
#endif
                sn = 9;
                un = 1;
                break;
            case 28:

                bta->mHit += 20;
#ifndef VERSION_JP
                if (bta->mHit > 999) {
                    bta->mHit = 999;
                }
#endif
                sn = 8;
                un = 2;
                break;
            case 29:

                bta->mEva += 20;
#ifndef VERSION_JP
                if (bta->mEva > 999) {
                    bta->mEva = 999;
                }
#endif
                sn = 9;
                un = 2;
#ifndef VERSION_JP
                break;
            case 30:

                spc->maxHP += 30;
#ifndef VERSION_US
                if (spc->maxHP > 9999) {
                    spc->maxHP = 9999;
                }
#endif
                sn = tp->HP;
                sn += 30;
                if (sn > 9999) {
                    sn = 9999;
                }
                tp->HP = sn;
                sn = 16;
                un = 30;
                break;
            case 31:

                spc->maxSP += 15;
#ifndef VERSION_US
                if (spc->maxSP > 999) {
                    spc->maxSP = 999;
                }
#endif
                sn = tp->SP;
                sn += 15;
                if (sn > 999) {
                    sn = 999;
                }
                tp->SP = sn;
                sn = 17;
                un = 15;
                break;
            case 32:

                spc->maxHP += 10;
#ifndef VERSION_US
                if (spc->maxHP > 9999) {
                    spc->maxHP = 9999;
                }
#endif
                sn = tp->HP;
                sn += 10;
                if (sn > 9999) {
                    sn = 9999;
                }
                tp->HP = sn;
                sn = 16;
                un = 10;
                break;
            case 33:

                spc->maxSP += 5;
#ifndef VERSION_US
                if (spc->maxSP > 999) {
                    spc->maxSP = 999;
                }
#endif
                sn = tp->SP;
                sn += 5;
                if (sn > 999) {
                    sn = 999;
                }
                tp->SP = sn;
                sn = 17;
                un = 5;
#endif
                break;
            }
            if (cp == plw.pw && tp == plw.pw) {
#ifndef VERSION_PAL
                strcpy(str, ccKanjiStrSeparate(statusUpStr, sn));
#endif

                if (un < 0) {
#ifdef VERSION_PAL
                    dec2sjis(-un, strNum, 16, 0);
#if LANGUAGE == LANGUAGE_GERMAN
                    sprintf(str, "%swurde um %s erhöht", ccKanjiStrSeparate(statusUpStr, sn), strNum);
                    sprintf(str, "%swurde um %s erhöht", ccKanjiStrSeparate(statusUpStr, sn), strNum);
#else
                    strcpy(str, ccKanjiStrSeparate(statusUpStr, sn));
                    strcat(str, ccKanjiStrSeparate(statusUpStr, 1));
                    strcat(str, strNum);
                    strcat(str, ".");
#endif
#elif defined(VERSION_US)
                    un = -un;
                    dec2sjis(un, strNum, 16, 0);
                    strcat(str, ccKanjiStrSeparate(statusUpStr, 1));
                    strcat(str, strNum);
                    strcat(str, ".");
#else
                    un = -un;
                    dec2sjis(un, strNum, 16, 0);
                    strcat(str, strNum);
                    strcat(str, ccKanjiStrSeparate(statusUpStr, 1));
#endif
                }
                else {
                    dec2sjis(un, strNum, 16, 0);
#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
                    sprintf(str, "%swurde um %s gesenkt", ccKanjiStrSeparate(statusUpStr, sn), strNum);
                    sprintf(str, "%swurde um %s gesenkt", ccKanjiStrSeparate(statusUpStr, sn), strNum);
#else
                    strcpy(str, ccKanjiStrSeparate(statusUpStr, sn));
                    strcat(str, ccKanjiStrSeparate(statusUpStr, 0));
                    strcat(str, strNum);
                    strcat(str, ".");
#endif
#elif defined(VERSION_US)
                    strcat(str, ccKanjiStrSeparate(statusUpStr, 0));
                    strcat(str, strNum);
                    strcat(str, ".");
#else
                    strcat(str, strNum);
                    strcat(str, ccKanjiStrSeparate(statusUpStr, 0));
#endif
                }

                ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
                SetPanelStatus(ccMenu, 3);
                SetBgStatus(ccMenu, 1);
#ifdef VERSION_JP
                ccSleepAllThread();
                ccMenu->StillOn();
#endif

                while (!ccMsg->Check(0)) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
            }
            break;
        }
        case 13:
            switch (id) {
            case 0: {
                int boxent;
                int i;
                ccChangeCmndTarget(0);
#ifdef VERSION_JP
                ccSeOn(0xDA);
#else
                ccSeOn(0xE4);
#endif

                effRemoveTrap(pos, -1, -1);
                ccMenu->CloseMenuDisp();

                boxent = ((ccEntryObj*)tp)->entParam.entRoot;

                ((ccEntryObj*)tp)->entParam.entRoot = -1;
                for (i = 0; i < 20; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }

                OpenInfoMsg(trapDischargeStr, 0, 0);
                SetPanelStatus(ccMenu, 3);
                SetBgStatus(ccMenu, 1);
                ccSleepAllThread();
                ccMenu->StillOn();
                while (!ccMsg->Check(0)) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();

                ((ccEntryObj*)tp)->entParam.entRoot = boxent;

                tp->EntryAffect(cp, 12, 0, 0, 0);
                break;
            }
            case 1: {
#ifdef VERSION_JP
                ccSeOn(0x5F);

                dneFlag = 1;

                if (cp == plw.pw) {
                    if (plw.pw->CheckControlMode() == 0) {
                        plw.pw->ManualModeAI(1);

                        ccAISysMsgSend(6, -1, plw.pw->CheckSysMsgID(), 0xFFFF, 0, 1);
                        ccAISysMsgSend(7, -1, plw.pw->CheckSysMsgID(), 0xFFFF, 0, 50);
                    }
                }

                ccMenu->ChangeMenu(0x54);
#else
                int i;
                ccSpcChar* ch;
                ccSeOn(0x60);

                dneFlag = 1;

                ccDisableThEvent();

#ifdef VERSION_US
                if (cp == plw.pw) {
                    if (plw.pw->CheckControlMode() == 0) {
                        plw.pw->ManualModeAI(1);

                        ccAISysMsgSend(6, -1, plw.pw->CheckSysMsgID(), 0xFFFF, 0, 1);
                        ccAISysMsgSend(7, -1, plw.pw->CheckSysMsgID(), 0xFFFF, 0, 50);
                    }
                }
#else
                if (cp == plw.pw && plw.pw->CheckControlMode() == 0) {
                    plw.pw->ManualModeAI(1);
                    ccAISysMsgSend(6, -1, plw.pw->CheckSysMsgID(), 0xFFFF, 0, 1);
                    ccAISysMsgSend(7, -1, plw.pw->CheckSysMsgID(), 0xFFFF, 0, 50);
                }
#endif

                for (i = 0; i < 3; i++) {
                    ch = (ccSpcChar*)ccPartyManager.GetMemberChar(i);
                    if (ch) {
                        ch->noDeathFlag = 1;
                    }
                }

#ifndef VERSION_US
                worldman->warpFlag = 0;
#endif

                ccMenu->ChangeMenu(0x56);
#endif
                break;
            }
            case 2: {
                int cnt;

#ifdef VERSION_JP
                ccSeOn(0x60);
                cnt = 0;
                for (; cnt < 7; cnt++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
#elif defined(VERSION_US)
                ccSeOn(0x61);
                cnt = 0;
                for (; cnt < 7; cnt++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
#else
                ccSeOn(0x61);
                for (cnt = 0; cnt < 7; cnt++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
#endif
                OpenInfoMsg(showMapInfo, 0, 0);
                for (cnt = 0; cnt < 7; cnt++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }

                cnt = 0;
                while (!worldman->ShowMap()) {
                    cnt++;
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                while (cnt++ < 20) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
                break;
            }
            }
            break;
        case 14:
            break;
        case 15:
            switch (id) {
            case 0x31: {
#ifndef VERSION_JP
                int ndf;
#endif
                int i;

#ifdef VERSION_JP
                int rn;
                int pn;

                rn = rand() % 3;
                pn = -1;
                for (i = 0; i < 3; i++) {
                    pn = ccPgAdultCheck(game->server, rn);
                    if (pn >= 0) {
                        break;
                    }
                    if (++rn >= 3) {
                        rn = 0;
                    }
                }
                if (pn < 0) {
                    ccMsg->OpenInfo(ccKanjiStrSeparate(puccigusoCallWarnStr, 0), ccKanjiStrSeparate(puccigusoCallWarnStr, 1), 0, 0, -1, -1);
                    for (i = 0; i < 8; i++) {
                        ccMenu->Disp();
                        ccBreathThread(1);
                    }
                    while (!ccMsg->Check(0)) {
                        ccMenu->Disp();
                        ccBreathThread(1);
                    }
                    ccMsg->Close();
                    break;
                }
#elif defined(VERSION_US)
                ndf = plw.pw->noDeathFlag;
                plw.pw->noDeathFlag = 1;
#else
                SetWordsOffFlag(ccSnd, 1);
                ndf = plw.pw->noDeathFlag;
                plw.pw->noDeathFlag = 1;
#endif
                ccMenu->CloseMenuDisp();
                SetPanelStatus(ccMenu, 3);

                ccWakeAllThread();
                ccMenu->Disp();
                ccBreathThread(1);
                ccMenu->StillOff();
                for (i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }

#ifdef VERSION_JP
                ccMsg->CloseInstatnt();

                ccSeOn(0x50);
#else
                ccMsg->CloseInstant();
#endif

                while (checkPartyAnnihilation() || compulsionGameOver) {
#ifndef VERSION_JP
                    ccDamUprStr::CtrlAll();
                    ccChat->Disp(0);
                    ccMenu->menuIcon->Trans();
                    menuWin->Trans();
#endif
                    ccBreathThread(1);
                }

#ifndef VERSION_JP
                ccSeOn(0x51);
                ccClearConditionAllEnemy();
#endif

                if (pn < 0 || pn > 8) {
                    pn = 0;
                }
                ccPuccigusoStart(pn);
                plw.pauseSW = 0;
                while (pgRideFlag) {
#ifndef VERSION_JP
                    ccDamUprStr::CtrlAll();
                    ccChat->Disp(0);
                    ccMenu->menuIcon->Trans();
                    menuWin->Trans();
#endif
                    ccBreathThread(1);
                }

#ifndef VERSION_JP
                plw.pw->noDeathFlag = ndf != 0;
#endif
                break;
            }
            case 0x2A:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStr00, 2);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr00p, 2);
                }
                else {
                    ccEpitaphMsg(epitaphStr00, 2);
                }
#endif
                ccMsg->Close();
                break;
            case 0x2B:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStr01, 1);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr01p, 1);
                }
                else {
                    ccEpitaphMsg(epitaphStr01, 1);
                }
#endif
                ccMsg->Close();
                break;
            case 0x2C:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStr02, 3);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr02p, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStr02, 3);
                }
#endif
                ccMsg->Close();
                break;
            case 0x2D:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStr03, 2);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr03p, 2);
                }
                else {
                    ccEpitaphMsg(epitaphStr03, 2);
                }
#endif
                ccMsg->Close();
                break;
            case 0x2E:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStr04, 3);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr04p, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStr04, 3);
                }
#endif
                ccMsg->Close();
                break;
            case 0x2F: {
                int i;
                ccMsg->OpenInfo(ccKanjiStrSeparate(epitaphStr0X[0], 0), 0, 0, 0, -1, -1);
                for (i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                while (!ccMsg->Check(0)) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
                break;
            }
            case 0x30:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStr10, 3);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr10p, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStr10, 3);
                }
#endif
                ccMsg->Close();
                break;
#ifndef VERSION_JP
            case 0x44:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStr11, 4);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr11p, 4);
                }
                else {
                    ccEpitaphMsg(epitaphStr11, 4);
                }
#endif
                ccMsg->Close();
                break;
#endif
            case 0x3C:
            case 0x3D:
            case 0x45: {
#if defined(VERSION_JP) || defined(VERSION_KR)
                OpenInfoMsg(ccKanjiStrSeparate(installWarnStr, 0), ccKanjiStrSeparate(installWarnStr, 1), 0);
#else
                OpenInfoMsg(ccKanjiStrSeparate(installWarnStr, 0), ccKanjiStrSeparate(installWarnStr, 1), ccKanjiStrSeparate(installWarnStr, 2));
#endif

                for (int i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }

#ifdef VERSION_JP
                ccSeOn(0x3E);
#else
                ccSeOnNote(0xC4, 0x34);
#endif
                for (int i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                while (!ccMsg->Check(0)) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
                break;
            }
            case 0x111:
            case 0x112:
            case 0x113:
            case 0x114:
            case 0x115:
            case 0x116:
            case 0x117:
            case 0x118: {
                ccTscb* booktsm;
                booktsm = ccStartThread(ccThBook, 0x23, 0x1000);
                booktsm->param[0] = id - 0x111;
                booktsm->param[1] = 1;

                ccChat->CloseChat();

                SetBgStatus(ccMenu, 3);
                ccMenu->Disp();
                ccBreathThread(1);

                while (booktsm->param[1]) {
                    if (booktsm->param[1] == 1) {
                        ccMenu->Disp();
                    }
                    ccBreathThread(1);
                }

                ccDeleteThread(booktsm);

                break;
            }

#ifndef VERSION_JP
            case 0x11F:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStrM0, 3);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStrM0, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStrM0, 3);
                }
#endif
                ccMsg->Close();
                break;
            case 0x120:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStrM1, 3);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStrM1, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStrM1, 3);
                }
#endif
                ccMsg->Close();
                break;
            case 0x121:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStrM2, 3);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStrM2, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStrM2, 3);
                }
#endif
                ccMsg->Close();
                break;
            case 0x122:
#ifdef VERSION_KR
                ccEpitaphMsg(epitaphStrM3, 2);
#else
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStrM3, 2);
                }
                else {
                    ccEpitaphMsg(epitaphStrM3, 2);
                }
#endif
                ccMsg->Close();
                break;
#endif
            }
            break;
        default:

            ccItemSkillRequest(cp, tp, ccGetItemParam(itemID)->skillID, 0);
            break;
        }

        if (cp == plw.pw) {
            plw.pw->pauseSW = 0;
        }
    }
}

// Null when the line is empty
inline char* ccStrSeparateOrNull(char* str, int n)
{
    char* s;

    s = ccKanjiStrSeparate(str, n);
    if (!*s) {
        s = 0;
    }

    return s;
}

inline void ccMessage::ChangeEpitaph(char* m0, char* m1, char* m2)
{
    ChangeInfo(m0, m1, m2, 0, -1, -1);
    windowStatus = 0;
    windowAlpha = 0;
}

inline void ccEpitaphPage(char** str)
{
    char* m0;
    char* m1;
    char* m2;

    m0 = ccStrSeparateOrNull(*str, 0);
    m1 = ccStrSeparateOrNull(*str, 1);
    m2 = ccStrSeparateOrNull(*str, 2);
    ccMsg->ChangeEpitaph(m0, m1, m2);
}

static void ccEpitaphMsg(char** estr0, int mn)
{
    int i;

    for (int i = 0; i < 8; i++) {
        ccMenu->Disp();
        ccBreathThread(1);
    }

    int j;

    for (int i = 0; i < mn; i++) {
        ccEpitaphPage(estr0 + i);
        for (j = 0; j < 5; j++) {
            ccMenu->Disp();
            ccBreathThread(1);
        }

        do {
            ccMenu->Disp();
            ccBreathThread(1);
        } while (!(ccSys->pad[0].push & saveData->assignPADok));
    }

    ccMsg->Close();
    for (i = 0; i < 8; i++) {
        ccMenu->Disp();
        ccBreathThread(1);
    }
}
