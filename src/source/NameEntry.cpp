#line 2 "D:\\usr\\RpgUS\\prog\\source\\NameEntry.cpp"
#include "source/NameEntry.h"
#include "source/NameCodeTbl.h"
#include "string.h"
#include "stdio.h"
#include "source/ccSaveData.h"
#include "source/timing.h"
#ifdef VERSION_PAL
#include "source/mother.h"
#endif
#include "source/sndlib.h"
#include "system/system.h"
#include "system/font.h"
#include "system/syslayer.h"
#include "source/menuwin.h"

// sndlib's unsigned short[4], read as one word here
extern unsigned int hdSynPortVol[];

#include "source/namemsg.h"

// Action labels follow the handlers in Main.
enum {
    ACT_SET_START_INFO_MSG,
    ACT_PLAY_START_INFO_MSG,
#ifdef VERSION_KR
    ACT_SET_HANGUL,
    ACT_PLAY_HANGUL,
#endif
    ACT_SET_HIRA,
    ACT_PLAY_HIRA,
    ACT_SET_KANA,
    ACT_PLAY_KANA,
    ACT_SET_EIGO,
    ACT_PLAY_EIGO,
    ACT_SET_KIGOU,
    ACT_PLAY_KIGOU,
    ACT_SET_KANJI,
    ACT_PLAY_KANJI,
    ACT_SET_NAME_ONE,
    ACT_PLAY_NAME_ONE,
    ACT_SET_NAME_TWO,
    ACT_PLAY_NAME_TWO,
    ACT_SET_NAME_THREE,
    ACT_PLAY_NAME_THREE,
    ACT_SET_INFO_MSG,
    ACT_PLAY_INFO_MSG,
    ACT_SET_SAVE_DATA,
#ifdef VERSION_PAL
    ACT_SET_LATIN,
    ACT_PLAY_LATIN,
#endif
};

#ifdef VERSION_KR
static char hangulLnumStr[103] = "ㄱㄲㄴㄷㄸㄹㅁㅂㅃㅅㅆㅇㅈㅉㅊㅋㅌㅍㅎㄳㄵㄶㄺㄻㄼㄽㄾㄿㅀㅄㅏㅐㅑㅒㅓㅔㅕㅖㅗㅘㅙㅚㅛㅜㅝㅞㅟㅠㅡㅢㅣ";

static char* hangulCodeStr00[21] = {
    "가각　간갇　갈감갑　갓갔강갖　갗　같갚갛　　　갉갊　　　　　값",
    "개객　갠　　갤갬갭　갯갰갱　　　　　　　　　　　　　　　　　　",
    "갸갹　갼　　걀　　　걋　걍　　　　　　　　　　　　　　　　　　",
    "걔　　걘　　걜　　　　　　　　　　　　　　　　　　　　　　　　",
    "거걱　건걷　걸검겁　것겄겅겆　　　겉겊겋　　　　걺　　　　　　",
    "게　　겐　　겔겜겝　겟겠겡　　　　　　　　　　　　　　　　　　",
    "겨격겪견겯　결겸겹　겻겼경　　　　곁　　　　　　　　　　　　　",
    "계　　곈　　곌　곕　곗　　　　　　　　　　　　　　　　　　　　",
    "고곡　곤곧　골곰곱　곳　공곶　　　　　　　　　　곪　곬　　곯　",
    "과곽　관　　괄괌괍　괏　광　　　　　　　　　　　괆　　　　　　",
    "괘　　괜　　괠　괩　　괬괭　　　　　　　　　　　　　　　　　　",
    "괴괵　괸　　괼굄굅　굇　굉　　　　　　　　　　　　　　　　　　",
    "교　　굔　　굘　굡　굣　　　　　　　　　　　　　　　　　　　　",
    "구국　군굳　굴굼굽　굿　궁궂　　　　　　　　　굵굶　　　　굻　",
    "궈궉　권　　궐　　　　궜궝　　　　　　　　　　　　　　　　　　",
    "궤　　　　　　　　　궷　　　　　　　　　　　　　　　　　　　　",
    "귀귁　귄　　귈귐귑　귓　　　　　　　　　　　　　　　　　　　　",
    "규　　균　　귤　　　　　　　　　　　　　　　　　　　　　　　　",
    "그극　근귿　글금급　긋　긍　　　　　　　　　　긁　　　　　　　",
    "긔　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "기긱　긴긷　길김깁　깃　깅깆　　　　깊　　　　　긺　　　　　　",
};
static char* hangulCodeStr01[21] = {
    "까깍깎깐　　깔깜깝　깟깠깡　　　　깥　　　　　　깖　　　　　　",
    "깨깩　깬　　깰깸깹　깻깼깽　　　　　　　　　　　　　　　　　　",
    "꺄꺅　　　　꺌　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "꺼꺽꺾껀　　껄껌껍　껏껐껑　　　　　　　　　　　　　　　　　　",
    "께껙　껜　　　껨　　껫　껭　　　　　　　　　　　　　　　　　　",
    "껴　　껸　　껼　　　꼇꼈　　　　　꼍　　　　　　　　　　　　　",
    "꼐　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "꼬꼭　꼰　　꼴꼼꼽　꼿　꽁꽂　꽃　　　　　　꼲　　　　　　　　",
    "꽈꽉　　　　꽐　　　　꽜꽝　　　　　　　　　　　　　　　　　　",
    "꽤꽥　　　　　　　　　　꽹　　　　　　　　　　　　　　　　　　",
    "꾀　　꾄　　꾈꾐꾑　　　꾕　　　　　　　　　　　　　　　　　　",
    "꾜　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "꾸꾹　꾼　　꿀꿈꿉　꿋　꿍꿎　　　　　　　　　　　　　　　꿇　",
    "꿔　　　　　꿜　　　　꿨꿩　　　　　　　　　　　　　　　　　　",
    "꿰꿱　꿴　　꿸뀀뀁　　뀄　　　　　　　　　　　　　　　　　　　",
    "뀌　　뀐　　뀔뀜뀝　　　　　　　　　　　　　　　　　　　　　　",
    "뀨　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "끄끅　끈　　끌끔끕　끗　끙　　　　끝　　　　끊　끎　　　　끓　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "끼끽　낀　　낄낌낍　낏　낑　　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr02[21] = {
    "나낙낚난낟　날남납　낫났낭낮　낯　낱　낳　　　낡낢　　　　　　",
    "내낵　낸　　낼냄냅　냇냈냉　　　　　　　　　　　　　　　　　　",
    "냐냑　냔　　냘냠　　　　냥　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "너넉　넌　　널넘넙　넛넜넝　　　　　　넣넋　　　넒넓　　　　　",
    "네넥　넨　　넬넴넵　넷넸넹　　　　　　　　　　　　　　　　　　",
    "녀녁　년　　녈념녑　　녔녕　　　녘　　　　　　　　　　　　　　",
    "녜　　녠　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "노녹　논　　놀놈놉　놋　농　　　　　높놓　　　　놂　　　　　　",
    "놔　　놘　　놜　　　　놨　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뇌　　뇐　　뇔뇜뇝　뇟　　　　　　　　　　　　　　　　　　　　",
    "뇨뇩　뇬　　뇰　뇹　뇻　뇽　　　　　　　　　　　　　　　　　　",
    "누눅　눈눋　눌눔눕　눗　눙　　　　　　　　　　　　　　　　　　",
    "눠　　　　　　　　　　눴　　　　　　　　　　　　　　　　　　　",
    "눼　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뉘　　뉜　　뉠뉨뉩　　　　　　　　　　　　　　　　　　　　　　",
    "뉴뉵　　　　뉼늄늅　　　늉　　　　　　　　　　　　　　　　　　",
    "느늑　는　　늘늠늡　늣　능늦　　　　늪　　　　늙늚　　　　　　",
    "늬　　늰　　늴　　　　　　　　　　　　　　　　　　　　　　　　",
    "니닉　닌　　닐님닙　닛　닝　　　　　닢　　　　　닒　　　　　　",
};
static char* hangulCodeStr03[21] = {
    "다닥닦단닫　달담답　닷닸당닺　닻　　　닿　　　닭닮닯　　　닳　",
    "대댁　댄　　댈댐댑　댓댔댕　　　　　　　　　　　　　　　　　　",
    "댜　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "더덕덖던덛　덜덤덥　덧　덩　　덫　　덮　　　　　덞덟　　　　　",
    "데덱　덴　　델뎀뎁　뎃뎄뎅　　　　　　　　　　　　　　　　　　",
    "뎌　　뎐　　뎔　　　　뎠뎡　　　　　　　　　　　　　　　　　　",
    "뎨　　뎬　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "도독　돈돋　돌돔돕　돗　동　　돛　돝　　　　　　돎　돐　　　　",
    "돠　　돤　　돨　　　　　　　　　　　　　　　　　　　　　　　　",
    "돼　　　　　　　　　　됐　　　　　　　　　　　　　　　　　　　",
    "되　　된　　될됨됩　됫　　　　　　　　　　　　　　　　　　　　",
    "됴　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "두둑　둔　　둘둠둡　둣　둥　　　　　　　　　　　　　　　　　　",
    "둬　　　　　　　　　　뒀　　　　　　　　　　　　　　　　　　　",
    "뒈　　　　　　　　　　　뒝　　　　　　　　　　　　　　　　　　",
    "뒤　　뒨　　뒬　뒵　뒷　뒹　　　　　　　　　　　　　　　　　　",
    "듀　　듄　　듈듐　　　　듕　　　　　　　　　　　　　　　　　　",
    "드득　든듣　들듬듭　듯　등　　　　　　　　　　　듦　　　　　　",
    "듸　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "디딕　딘딛　딜딤딥　딧딨딩딪　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr04[21] = {
    "따딱　딴　　딸땀땁　땃땄땅　　　　　　땋　　　　　　　　　　　",
    "때땍　땐　　땔땜땝　땟땠땡　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "떠떡　떤　　떨떰떱　떳떴떵　　　　　　떻　　　　떪떫　　　　　",
    "떼떽　뗀　　뗄뗌뗍　뗏뗐뗑　　　　　　　　　　　　　　　　　　",
    "뗘　　　　　　　　　　뗬　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "또똑　똔　　똘　　　　　똥　　　　　　　　　　　　　　　　　　",
    "똬　　　　　똴　　　　　　　　　　　　　　　　　　　　　　　　",
    "뙈　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뙤　　뙨　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뚜뚝　뚠　　뚤뚬　　　　뚱　　　　　　　　　　　　　　　　뚫　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뛔　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뛰　　뛴　　뛸뜀뜁　　　뜅　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뜨뜩　뜬뜯　뜰뜸뜹　뜻　　　　　　　　　　　　　　　　　　　　",
    "띄　　띈　　띌띔띕　　　　　　　　　　　　　　　　　　　　　　",
    "띠　　띤　　띨띰띱　띳　띵　　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr05[21] = {
    "라락　란　　랄람랍　랏랐랑랒　　　　랖랗　　　　　　　　　　　",
    "래랙　랜　　랠램랩　랫랬랭　　　　　　　　　　　　　　　　　　",
    "랴략　랸　　　　　　럇　량　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "러럭　런　　럴럼럽　럿렀렁　　　　　　렇　　　　　　　　　　　",
    "레렉　렌　　렐렘렙　렛　렝　　　　　　　　　　　　　　　　　　",
    "려력　련　　렬렴렵　렷렸령　　　　　　　　　　　　　　　　　　",
    "례　　롄　　　　롑　롓　　　　　　　　　　　　　　　　　　　　",
    "로록　론　　롤롬롭　롯　롱　　　　　　　　　　　　　　　　　　",
    "롸　　롼　　　　　　　　뢍　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　뢨　　　　　　　　　　　　　　　　　　　",
    "뢰　　뢴　　뢸룀룁　룃　룅　　　　　　　　　　　　　　　　　　",
    "료　　룐　　룔　룝　룟　룡　　　　　　　　　　　　　　　　　　",
    "루룩　룬　　룰룸룹　룻　룽　　　　　　　　　　　　　　　　　　",
    "뤄　　　　　　　　　　뤘　　　　　　　　　　　　　　　　　　　",
    "뤠　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뤼뤽　륀　　륄륌　　륏　륑　　　　　　　　　　　　　　　　　　",
    "류륙　륜　　률륨륩　륫　륭　　　　　　　　　　　　　　　　　　",
    "르륵　른　　를름릅　릇　릉릊　　　릍릎　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "리릭　린　　릴림립　릿　링　　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr06[21] = {
    "마막　만맏　말맘맙　맛　망맞　　　맡　맣　　많맑맒　　　　　　",
    "매맥　맨　　맬맴맵　맷맸맹맺　　　　　　　　　　　　　　　　　",
    "먀먁　　　　먈　　　　　먕　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "머먹　먼　　멀멈멉　멋　멍멎　　　　　멓　　　　멂　　　　　　",
    "메멕　멘　　멜멤멥　멧멨멩　　　　　　　　　　　　　　　　　　",
    "며멱　면　　멸　　　몃몄명　　몇　　　　　　　　　　　　　　　",
    "몌　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "모목　몬　　몰몸몹　못　몽　　　　　　　몫　　　몲　　　　　　",
    "뫄　　뫈　　　　　　　뫘뫙　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뫼　　묀　　묄　묍　묏　묑　　　　　　　　　　　　　　　　　　",
    "묘　　묜　　묠　묩　묫　　　　　　　　　　　　　　　　　　　　",
    "무묵묶문묻　물뭄뭅　뭇　뭉　　　　뭍　뭏　　　묽묾　　　　　　",
    "뭐　　뭔　　뭘　뭡　뭣　　　　　　　　　　　　　　　　　　　　",
    "뭬　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뮈　　뮌　　뮐　　　　　　　　　　　　　　　　　　　　　　　　",
    "뮤　　뮨　　뮬뮴　　뮷　　　　　　　　　　　　　　　　　　　　",
    "므　　믄　　믈믐　　믓　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "미믹　민믿　밀밈밉　밋밌밍　　및　밑　　　　　　밂　　　　　　",
};
static char* hangulCodeStr07[21] = {
    "바박밖반받　발밤밥　밧　방　　　　밭　　밗　　밝밞밟　　　　　",
    "배백　밴　　밸뱀뱁　뱃뱄뱅　　　　뱉　　　　　　　　　　　　　",
    "뱌뱍　뱐　　　　뱝　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "버벅　번벋　벌범법　벗　벙벚　　　　　　　　　　벎　　　　　　",
    "베벡　벤벧　벨벰벱　벳벴벵　　　　　　　　　　　　　　　　　　",
    "벼벽　변　　별　볍　볏볐병　　　　볕　　　　　　　　　　　　　",
    "볘　　볜　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "보복볶본　　볼봄봅　봇　봉　　　　　　　　　　　　　　　　　　",
    "봐　　봔　　　　　　　봤　　　　　　　　　　　　　　　　　　　",
    "봬　　　　　　　　　　뵀　　　　　　　　　　　　　　　　　　　",
    "뵈뵉　뵌　　뵐뵘뵙　　　　　　　　　　　　　　　　　　　　　　",
    "뵤　　뵨　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "부북　분붇　불붐붑　붓　붕　　　　붙붚　　　　붉붊　　　　　　",
    "붜　　　　　붤　　　　붰　　　　　　　　　　　　　　　　　　　",
    "붸　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뷔뷕　뷘　　뷜　　　　　뷩　　　　　　　　　　　　　　　　　　",
    "뷰　　뷴　　뷸븀　　븃　븅　　　　　　　　　　　　　　　　　　",
    "브븍　븐　　블븜븝　븟　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "비빅　빈　　빌빔빕　빗　빙빚　빛　　　　　　　　빎　　　　　　",
};
static char* hangulCodeStr08[21] = {
    "빠빡　빤　　빨빰빱　빳빴빵　　　　　　빻　　　　빪　　　　　　",
    "빼빽　뺀　　뺄뺌뺍　뺏뺐뺑　　　　　　　　　　　　　　　　　　",
    "뺘뺙　　　　　뺨　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뻐뻑　뻔뻗　뻘뻠　　뻣뻤뻥　　　　　　　　　　　　　　　　　　",
    "뻬　　　　　　　　　　　뼁　　　　　　　　　　　　　　　　　　",
    "뼈뼉　　　　　뼘뼙　뼛뼜뼝　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뽀뽁　뽄　　뽈뽐뽑　　　뽕　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뾔　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "뾰　　　　　　　　　　　뿅　　　　　　　　　　　　　　　　　　",
    "뿌뿍　뿐　　뿔뿜　　뿟　뿡　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쀼　　　　　　　　　　　쁑　　　　　　　　　　　　　　　　　　",
    "쁘　　쁜　　쁠쁨쁩　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "삐삑　삔　　삘삠삡　삣　삥　　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr09[21] = {
    "사삭　산삳　살삼삽　삿샀상　　　　샅　　삯　　삵삶　　　　　　",
    "새색　샌　　샐샘샙　샛샜생　　　　　　　　　　　　　　　　　　",
    "샤샥　샨　　샬샴샵　샷　샹　　　　　　　　　　　　　　　　　　",
    "섀　　섄　　섈섐　　　　섕　　　　　　　　　　　　　　　　　　",
    "서석섞선섣　설섬섭　섯섰성　　　　　섶　섟　　　섦섧　　　　　",
    "세섹　센　　셀셈셉　셋셌셍　　　　　　　　　　　　　　　　　　",
    "셔셕　션　　셜셤셥　셧셨셩　　　　　　　　　　　　　　　　　　",
    "셰　　셴　　셸　　　　　솅　　　　　　　　　　　　　　　　　　",
    "소속솎손　　솔솜솝　솟　송　　　　솥　　　　　　솖　　　　　　",
    "솨솩　솬　　솰　　　　　솽　　　　　　　　　　　　　　　　　　",
    "쇄　　쇈　　쇌쇔　　쇗쇘　　　　　　　　　　　　　　　　　　　",
    "쇠　　쇤　　쇨쇰쇱　쇳　　　　　　　　　　　　　　　　　　　　",
    "쇼쇽　숀　　숄숌숍　숏　숑　　　　　　　　　　　　　　　　　　",
    "수숙　순숟　술숨숩　숫　숭　　숯　숱숲　　　　　　　　　　　　",
    "숴　　　　　　　　　　쉈　　　　　　　　　　　　　　　　　　　",
    "쉐쉑　쉔　　쉘쉠　　　　쉥　　　　　　　　　　　　　　　　　　",
    "쉬쉭　쉰　　쉴쉼쉽　쉿　슁　　　　　　　　　　　　　　　　　　",
    "슈슉　　　　슐슘　　슛　슝　　　　　　　　　　　　　　　　　　",
    "스슥　슨　　슬슴습　슷　승　　　　　　　　　　슭　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "시식　신싣　실심십　싯　싱　　　　　싶　　　　　　　　　　싫　",
};
static char* hangulCodeStr10[21] = {
    "싸싹　싼　　쌀쌈쌉　　쌌쌍　　　　　　쌓싻　　　　　　　　　　",
    "쌔쌕　쌘　　쌜쌤쌥　　쌨쌩　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　썅　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "써썩　썬　　썰썸썹　　썼썽　　　　　　　　　　　썲　　　　　　",
    "쎄　　쎈　　쎌　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　쏀　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쏘쏙　쏜쏟　쏠쏨쏩　　　쏭　　　　　　　　　　　쏢　　　　　　",
    "쏴쏵　쏸　　　　　　　쐈　　　　　　　　　　　　　　　　　　　",
    "쐐　　　　　　　　　　쐤　　　　　　　　　　　　　　　　　　　",
    "쐬　　쐰　　쐴쐼쐽　　　　　　　　　　　　　　　　　　　　　　",
    "쑈　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쑤쑥　쑨　　쑬쑴쑵　　　쑹　　　　　　　　　　　　　　　　　　",
    "쒀　　　　　　　　　　쒔　　　　　　　　　　　　　　　　　　　",
    "쒜　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쒸　　쒼　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　쓩　　　　　　　　　　　　　　　　　　",
    "쓰쓱　쓴　　쓸씀씁　　　　　　　　　　　　　　　쓺　　　　쓿　",
    "씌　　씐　　씔씜　　　　　　　　　　　　　　　　　　　　　　　",
    "씨씩　씬　　씰씸씹　씻　씽　　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr11[21] = {
    "아악　안　　알암압　앗았앙　　　　앝앞　　앉않앍앎　　　　앓　",
    "애액　앤　　앨앰앱　앳앴앵　　　　　　　　　　　　　　　　　　",
    "야약　얀　　얄얌얍　얏　양　　　　얕　얗　　　　　얇　　　　　",
    "얘　　얜　　얠　얩　　　　　　　　　　　　　　　　　　　　　　",
    "어억　언얻　얼엄업　엇었엉엊　　엌　엎　　얹　얽얾　　　　　없",
    "에엑　엔　　엘엠엡　엣　엥　　　　　　　　　　　　　　　　　　",
    "여역엮연　　열염엽　엿였영　　　　옅옆옇　　　　엶엷　　　　엾",
    "예　　옌　　옐옘옙　옛옜　　　　　　　　　　　　　　　　　　　",
    "오옥　온　　올옴옵　옷　옹　　옻　　　　　　　옭옮　옰　　옳　",
    "와왁　완　　왈왐왑　왓왔왕　　　　　　　　　　　　　　　　　　",
    "왜왝　왠　　　왬　　왯　왱　　　　　　　　　　　　　　　　　　",
    "외왹　왼　　욀욈욉　욋　욍　　　　　　　　　　　　　　　　　　",
    "요욕　욘　　욜욤욥　욧　용　　　　　　　　　　　　　　　　　　",
    "우욱　운　　울움웁　웃　웅　　　　　　　　　　욹욺　　　　　　",
    "워웍　원　　월웜웝　　웠웡　　　　　　　　　　　　　　　　　　",
    "웨웩　웬　　웰웸웹　　　웽　　　　　　　　　　　　　　　　　　",
    "위윅　윈　　윌윔윕　윗　윙　　　　　　　　　　　　　　　　　　",
    "유육　윤　　율윰윱　윳　융　　　　　　윷　　　　　　　　　　　",
    "으윽　은　　을음읍　읏　응읒　읓읔읕읖읗　　　　　　　　읊　　",
    "의　　읜　　읠읨　　읫　　　　　　　　　　　　　　　　　　　　",
    "이익　인　　일임입　잇있잉잊　　　　잎　　　　읽읾　　　　잃　",
};
static char* hangulCodeStr12[21] = {
    "자작　잔잗　잘잠잡　잣잤장잦　　　　　　　　잖　잚　　　　　　",
    "재잭　잰　　잴잼잽　잿쟀쟁　　　　　　　　　　　　　　　　　　",
    "쟈쟉　쟌　　쟐쟘　　　　쟝　　　　　　　　　쟎　　　　　　　　",
    "쟤　　쟨　　쟬　　　　　　　　　　　　　　　　　　　　　　　　",
    "저적　전　　절점접　젓　정젖　　　　　　　　　　젊　　　　　　",
    "제젝　젠　　젤젬젭　젯　젱　　　　　　　　　　　　　　　　　　",
    "져　　젼　　졀졈졉　　졌졍　　　　　　　　　　　　　　　　　　",
    "졔　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "조족　존　　졸좀좁　좃　종좆　좇　　　좋　　　　졺　　　　　　",
    "좌좍　　　　좔　좝　좟　좡　　　　　　　　　　　　　　　　　　",
    "좨　　　　　　　　　　좼좽　　　　　　　　　　　　　　　　　　",
    "죄　　죈　　죌죔죕　죗　죙　　　　　　　　　　　　　　　　　　",
    "죠죡　죤　　　　　　　　죵　　　　　　　　　　　　　　　　　　",
    "주죽　준　　줄줌줍　줏　중　　　　　　　　　　줅줆　　　　　　",
    "줘　　　　　　　　　　줬　　　　　　　　　　　　　　　　　　　",
    "줴　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쥐쥑　쥔　　쥘쥠쥡　쥣　　　　　　　　　　　　　　　　　　　　",
    "쥬　　쥰　　쥴쥼　　　　　　　　　　　　　　　　　　　　　　　",
    "즈즉　즌　　즐즘즙　즛　증　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "지직　진짇　질짐집　짓　징짖　　　짙짚　　　　　짊　　　　　　",
};
static char* hangulCodeStr13[21] = {
    "짜짝　짠　　짤짬짭　짯짰짱　　　　　　　　　짢　　짧　　　　　",
    "째짹　짼　　쨀쨈쨉　쨋쨌쨍　　　　　　　　　　　　　　　　　　",
    "쨔　　쨘　　　　　　　　쨩　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쩌쩍　쩐　　쩔쩜쩝　쩟쩠쩡　　　　　　　　　　　　　　　　　　",
    "쩨　　　　　　　　　　　쩽　　　　　　　　　　　　　　　　　　",
    "쪄　　　　　　　　　　쪘　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쪼쪽　쫀　　쫄쫌쫍　쫏　쫑　　쫓　　　　　　　　　　　　　　　",
    "쫘쫙　　　　쫠　　　　쫬　　　　　　　　　　　　　　　　　　　",
    "쫴　　　　　　　　　　쬈　　　　　　　　　　　　　　　　　　　",
    "쬐　　쬔　　쬘쬠쬡　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　쭁　　　　　　　　　　　　　　　　　　",
    "쭈쭉　쭌　　쭐쭘쭙　　　쭝　　　　　　　　　　　　　　　　　　",
    "쭤　　　　　　　　　　쭸쭹　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쮜　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쮸　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쯔　　　　　　쯤　　쯧　쯩　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "찌찍　찐　　찔찜찝　　　찡찢　　　　　찧　　　　　　　　　　　",
};
static char* hangulCodeStr14[21] = {
    "차착　찬　　찰참찹　찻찼창찾　　　　　　　　찮　　　　　　　　",
    "채책　챈　　챌챔챕　챗챘챙　　　　　　　　　　　　　　　　　　",
    "챠　　챤　　챨챰　　　　챵　　　　　　　　　챦　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "처척　천　　철첨첩　첫첬청　　　　　　　　　　　　　　　　　　",
    "체첵　첸　　첼쳄쳅　쳇　쳉　　　　　　　　　　　　　　　　　　",
    "쳐　　쳔　　　　　　　쳤　　　　　　　　　　　　　　　　　　　",
    "쳬　　쳰　　　　　　　　촁　　　　　　　　　　　　　　　　　　",
    "초촉　촌　　촐촘촙　촛　총　　　　　　　　　　　　　　　　　　",
    "촤　　촨　　촬　　　　　촹　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "최　　쵠　　쵤쵬쵭　쵯　쵱　　　　　　　　　　　　　　　　　　",
    "쵸　　　　　　춈　　　　　　　　　　　　　　　　　　　　　　　",
    "추축　춘　　출춤춥　춧　충　　　　　　　　　　　　　　　　　　",
    "춰　　　　　　　　　　췄　　　　　　　　　　　　　　　　　　　",
    "췌　　췐　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "취　　췬　　췰췸췹　췻　췽　　　　　　　　　　　　　　　　　　",
    "츄　　츈　　츌츔　　　　츙　　　　　　　　　　　　　　　　　　",
    "츠측　츤　　츨츰츱　츳　층　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "치칙　친칟　칠침칩　칫　칭　　　　　　　　　　칡　　　　　　　",
};
static char* hangulCodeStr15[21] = {
    "카칵　칸　　칼캄캅　캇　캉　　　　　　　　　　　　　　　　　　",
    "캐캑　캔　　캘캠캡　캣캤캥　　　　　　　　　　　　　　　　　　",
    "캬캭　　　　　　　　　　컁　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "커컥　컨컫　컬컴컵　컷컸컹　　　　　　　　　　　　　　　　　　",
    "케켁　켄　　켈켐켑　켓　켕　　　　　　　　　　　　　　　　　　",
    "켜　　켠　　켤켬켭　켯켰켱　　　　　　　　　　　　　　　　　　",
    "켸　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "코콕　콘　　콜콤콥　콧　콩　　　　　　　　　　　　　　　　　　",
    "콰콱　콴　　콸쾀　　　　쾅　　　　　　　　　　　　　　　　　　",
    "쾌　　　　　　　　　　　쾡　　　　　　　　　　　　　　　　　　",
    "쾨　　　　　쾰　　　　　　　　　　　　　　　　　　　　　　　　",
    "쿄　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "쿠쿡　쿤　　쿨쿰쿱　쿳　쿵　　　　　　　　　　　　　　　　　　",
    "쿼　　퀀　　퀄　　　　　퀑　　　　　　　　　　　　　　　　　　",
    "퀘　　　　　　　　　　　퀭　　　　　　　　　　　　　　　　　　",
    "퀴퀵　퀸　　퀼큄큅　큇　큉　　　　　　　　　　　　　　　　　　",
    "큐　　큔　　큘큠　　　　　　　　　　　　　　　　　　　　　　　",
    "크큭　큰　　클큼큽　　　킁　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "키킥　킨　　킬킴킵　킷　킹　　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr16[21] = {
    "타탁　탄　　탈탐탑　탓탔탕　　　　　　　　　　탉　　　　　　　",
    "태택　탠　　탤탬탭　탯탰탱　　　　　　　　　　　　　　　　　　",
    "탸　　　　　　　　　　　턍　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "터턱　턴　　털텀텁　텃텄텅　　　　　　　　　　　턺　　　　　　",
    "테텍　텐　　텔템텝　텟　텡　　　　　　　　　　　　　　　　　　",
    "텨　　텬　　　　　　　텼　　　　　　　　　　　　　　　　　　　",
    "톄　　톈　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "토톡　톤　　톨톰톱　톳　통　　　　　톺　　　　　　　　　　　　",
    "톼　　퇀　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "퇘　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "퇴　　퇸　　　　　　툇　툉　　　　　　　　　　　　　　　　　　",
    "툐　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "투툭　툰　　툴툼툽　툿　퉁　　　　　　　　　　　　　　　　　　",
    "퉈　　　　　　　　　　퉜　　　　　　　　　　　　　　　　　　　",
    "퉤　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "튀튁　튄　　튈튐튑　　　튕　　　　　　　　　　　　　　　　　　",
    "튜　　튠　　튤튬　　　　튱　　　　　　　　　　　　　　　　　　",
    "트특　튼튿　틀틈틉　틋　　　　　　　　　　　　　틂　　　　　　",
    "틔　　틘　　틜틤틥　　　　　　　　　　　　　　　　　　　　　　",
    "티틱　틴　　틸팀팁　팃　팅　　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr17[21] = {
    "파팍팎판　　팔팜팝　팟팠팡　　　　팥　　　　　　팖　　　　　　",
    "패팩　팬　　팰팸팹　팻팼팽　　　　　　　　　　　　　　　　　　",
    "퍄퍅　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "퍼퍽　펀　　펄펌펍　펏펐펑　　　　　　　　　　　　　　　　　　",
    "페펙　펜　　펠펨펩　펫　펭　　　　　　　　　　　　　　　　　　",
    "펴　　편　　펼폄폅　　폈평　　　　　　　　　　　　　　　　　　",
    "폐　　　　　폘　폡　폣　　　　　　　　　　　　　　　　　　　　",
    "포폭　폰　　폴폼폽　폿　퐁　　　　　　　　　　　　　　　　　　",
    "퐈　　　　　　　　　　　퐝　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "푀　　푄　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "표　　푠　　푤　푭　푯　　　　　　　　　　　　　　　　　　　　",
    "푸푹　푼푿　풀품풉　풋　풍　　　　　　　　　　　풂　　　　　　",
    "풔　　　　　　　　　　　풩　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "퓌　　퓐　　퓔퓜　　퓟　　　　　　　　　　　　　　　　　　　　",
    "퓨　　퓬　　퓰퓸　　퓻　퓽　　　　　　　　　　　　　　　　　　",
    "프　　픈　　플픔픕　픗　　　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "피픽　핀　　필핌핍　핏　핑　　　　　　　　　　　　　　　　　　",
};
static char* hangulCodeStr18[21] = {
    "하학　한　　할함합　핫　항　　　　　　　　　　　　　　핥　　　",
    "해핵　핸　　핼햄햅　햇했행　　　　　　　　　　　　　　　　　　",
    "햐　　　　　　　　　　　향　　　　　　　　　　　　　　　　　　",
    "　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　",
    "허헉　헌　　헐험헙　헛　헝　　　　　　　　　　　헒　　　　　　",
    "헤헥　헨　　헬헴헵　헷　헹　　　　　　　　　　　　　　　　　　",
    "혀혁　현　　혈혐협　혓혔형　　　　　　　　　　　　　　　　　　",
    "혜　　혠　　혤　혭　　　　　　　　　　　　　　　　　　　　　　",
    "호혹　혼　　홀홈홉　홋　홍　　　　홑　　　　　　　　　홅　　　",
    "화확　환　　활　　　홧　황　　　　　　　　　　　　　　　　　　",
    "홰홱　홴　　　　　　횃　횅　　　　　　　　　　　　　　　　　　",
    "회획　횐　　횔　횝　횟　횡　　　　　　　　　　　　　　　　　　",
    "효　　횬　　횰　횹　횻　　　　　　　　　　　　　　　　　　　　",
    "후훅　훈　　훌훔　　훗　훙　　　　　　　　　　　　　　훑　　　",
    "훠　　훤　　훨훰　　　　훵　　　　　　　　　　　　　　　　　　",
    "훼훽　휀　　휄　　　　　휑　　　　　　　　　　　　　　　　　　",
    "휘휙　휜　　휠휨휩　휫　휭　　　　　　　　　　　　　　　　　　",
    "휴휵　휸　　휼흄　　흇　흉　　　　　　　　　　　　　　　　　　",
    "흐흑　흔흗　흘흠흡　흣　흥　　　　흩　　　　흖흙　　　　　　　",
    "희　　흰　　흴흼흽　　　힁　　　　　　　　　　　　　　　　　　",
    "히힉　힌　　힐힘힙　힛　힝　　　　　　　　　　　　　　　　　　",
};
static char** hangulCodeStr[19] = {
    hangulCodeStr00, hangulCodeStr01, hangulCodeStr02, hangulCodeStr03, hangulCodeStr04,
    hangulCodeStr05, hangulCodeStr06, hangulCodeStr07, hangulCodeStr08, hangulCodeStr09,
    hangulCodeStr10, hangulCodeStr11, hangulCodeStr12, hangulCodeStr13, hangulCodeStr14,
    hangulCodeStr15, hangulCodeStr16, hangulCodeStr17, hangulCodeStr18,
};
#elif defined(VERSION_PAL)
// The four entries under the grid: left edge, width with the trailing spaces, width without them
static int menuX[4];
static int menuAdv[4];
static int menuW[4];

// Message window the information lines are centered in
static int infoX = 72;
static int infoW = 373;

// Switch between the plain and the accented letters
static inline void ToggleLatin(NameEntry_Control* entry)
{
    if (entry->m_NowMode == 2) {
        entry->m_NowMode = 3;
    }
    else {
        entry->m_NowMode = 2;
    }
}

static inline int MenuCenter(int no)
{
    return menuX[no] + menuW[no] / 2;
}

// Grid column above the middle of the selected entry
static inline int MenuColumn(int no)
{
    float x = MenuCenter(no);

    x = (x - 70.0f) / 24.0f;
    if (!(x <= 14.0f)) {
        x = 14.0f;
    }
    if (x < 0.0f) {
        x = 0.0f;
    }
    return (int)x;
}
#elif defined(VERSION_US)
#pragma stale_helper_args(a0, a1)
#endif

int NameEntry_Control::Main()
{
    if (saveData->newGameFlag) {
        return 1;
    }

    ChangeACT();

    switch (m_MainAct) {
    case ACT_SET_START_INFO_MSG:
        SetStartInfoMsg();
        break;

    case ACT_PLAY_START_INFO_MSG:
        PlayStartInfoMsg();
        break;

    case ACT_SET_HIRA:
        SetHira();
        break;

    case ACT_PLAY_HIRA:
        PlayHira();
        break;

    case ACT_SET_KANA:
        SetKana();
        break;

    case ACT_PLAY_KANA:
        PlayKana();
        break;

    case ACT_SET_EIGO:
        SetEigo();
        break;

    case ACT_PLAY_EIGO:
        PlayEigo();
        break;

#ifdef VERSION_PAL
    case ACT_SET_LATIN:
        SetLatin();
        break;

    case ACT_PLAY_LATIN:
        PlayLatin();
        break;
#endif

    case ACT_SET_KIGOU:
        SetKigou();
        break;

    case ACT_PLAY_KIGOU:
        PlayKigou();
        break;

    case ACT_SET_KANJI:
        SetKanji();
        break;

    case ACT_PLAY_KANJI:
        PlayKanji();
        break;

#ifdef VERSION_KR
    case ACT_SET_HANGUL:
        SetHangul();
        break;

    case ACT_PLAY_HANGUL:
        PlayHangul();
        break;
#endif

    case ACT_SET_NAME_ONE:
        SetNameOne();
        break;

    case ACT_PLAY_NAME_ONE:
        PlayNameOne();
        break;

    case ACT_SET_NAME_TWO:
        SetNameTwo();
        break;

    case ACT_PLAY_NAME_TWO:
        PlayNameTwo();
        break;

    case ACT_SET_NAME_THREE:
        SetNameThree();
        break;

    case ACT_PLAY_NAME_THREE:
        PlayNameThree();
        break;

    case ACT_SET_INFO_MSG:
        SetInfoMsg();
        break;

    case ACT_PLAY_INFO_MSG:
        PlayInfoMsg();
        break;

    case ACT_SET_SAVE_DATA:
        SetSaveData();
        return 1;
    }

#ifdef VERSION_KR
    if (m_MainAct == ACT_PLAY_HANGUL) {
        SubSetHangul();
        NameSelSetHangul();
    }
    else {
        MoveCur();
        NameSelSet();
    }
#else
    MoveCur();

    NameSelSet();
#endif

    if (m_ALL_Lock == 0) {
        JudgmentProcess();

        SetBufBlock();

        SelName();
    }

    AllTlans();

    DrawCur();

    KanjiDraw();

    DrawWindow();

#ifdef VERSION_PAL
    ccCheckPadLost();
#endif

    if (m_ChangeFLg) {
        m_ChangeFLg = 0;
    }
    if (m_ExKanjiLock) {
        m_ExKanjiLock = 0;
    }
    return 0;
}

void NameEntry_Control::MoveCur()
{
    m_SW = 0;
    Cur_SW = 0;
    m_XY = 0;

    if (m_Play_Lock != 1) {
        if (m_Move_Lock != 1) {
#ifdef VERSION_JP
            switch (m_CurAct) {
            case 0:
                NormalMoveCur();
                break;
            case 1:
            case 2:
            case 3:

                MenuMoveCUr();
                break;
            case 4:

                DiaMoveCur();
                break;
            case 5:

                InfoMoveCur();
                break;
            }

            if (m_KanjiFlg == 1) {
                EXMoveCur(m_XY, Cur_SW);
            }
#else
            if (m_Tlans_Act == 0) {
                switch (m_CurAct) {
                case 0:
                    NormalMoveCur();
                    break;
                case 1:
                case 2:
                case 3:

                    MenuMoveCUr();
                    break;
                case 4:

#ifdef VERSION_PAL
                    MenuMoveCUr();
                    break;
                case 5:
#endif

                    DiaMoveCur();
                    break;
#ifdef VERSION_PAL
                case 6:
#else
                case 5:
#endif

                    InfoMoveCur();
                    break;
                }

                if (m_KanjiFlg == 1) {
                    EXMoveCur(m_XY, Cur_SW);
                }
            }
#endif
        }
    }
}

void NameEntry_Control::NormalMoveCur()
{
    unsigned char MenuFlg;
    unsigned char PushFlg;
    MenuFlg = 0;
    PushFlg = 0;

    if (CurRepeat(0x1000)) {
        m_CurPos.Y--;
        m_XY = -1;
        Cur_SW = 1;
        PushFlg = 1;
        ccSeOn(6);
    }

    else if (CurRepeat(0x4000)) {
        m_CurPos.Y++;
        m_XY = 1;
        Cur_SW = 1;
        PushFlg = 1;
        ccSeOn(6);
    }

    else if (CurRepeat(0x8000)) {
        m_CurPos.X--;
        Cur_SW = 1;
        m_XY = 2;
        PushFlg = 1;
        ccSeOn(6);
    }

    else if (CurRepeat(0x2000)) {
        m_CurPos.X++;
        Cur_SW = 1;
        m_XY = 3;
        PushFlg = 1;
        ccSeOn(6);
    }

#ifdef VERSION_JP
    if (PushFlg == 0 && m_KanjiFlg == 0) {
        if (CurRepeat(4)) {
            m_NowMode--;
            ccSeOn(2);
        }
        else if (CurRepeat(8)) {
            m_NowMode++;
            ccSeOn(2);
        }
        else if (CurRepeat(0x800)) {
            m_CurPos.Y = m_Max.Y;
            m_CurAct = 3;
            ccSeOn(6);
        }
    }

    if (CurRepeat(saveData->assignPADok)) {
        m_SW = 1;
        ccSeOn(4);
    }
#else
    else if (CurRepeat(saveData->assignPADok)) {
        m_SW = 1;
        PushFlg = 1;
        ccSeOn(4);
    }
#endif

    else if (CurRepeat(saveData->assignPADcancel)) {
        m_SW = -1;
#ifndef VERSION_JP
        PushFlg = 1;
#endif
        ccSeOn(7);
    }

#ifdef VERSION_PAL
    if (PushFlg == 0 && m_KanjiFlg == 0) {
        if (CurRepeat(4)) {
            ToggleLatin(this);
            ccSeOn(2);
        }
        else if (CurRepeat(8)) {
            ToggleLatin(this);
            ccSeOn(2);
        }
        else if (CurRepeat(0x800)) {
            m_CurPos.Y = m_Max.Y;
            m_CurAct = 4;
            ccSeOn(6);
        }
    }

    if (m_CurPos.Y > m_Max.Y || m_CurPos.Y < m_Min.Y) {
        if (m_KanjiFlg == 0) {
            float x = m_CurPos.X * 24 + 70;

            if (x < menuX[1]) {
                m_CurAct = 1;
            }
            else if (x < menuX[2]) {
                m_CurAct = 2;
            }
            else if (x < menuX[3]) {
                m_CurAct = 3;
            }
            else {
                m_CurAct = 4;
            }
            m_TmpCurAct = m_CurAct;
            m_TmpX = m_CurPos.X;
        }
    }
#else
#ifdef VERSION_KR
    if (PushFlg == 0 && m_KanjiFlg == 0) {
        if (CurRepeat(4)) {
            m_NowMode--;
            ccSeOn(2);
        }
        else if (CurRepeat(8)) {
            m_NowMode++;
            ccSeOn(2);
        }
        else if (CurRepeat(0x800)) {
            m_CurPos.Y = m_Max.Y;
            m_CurAct = 3;
            ccSeOn(6);
        }
    }
#elif defined(VERSION_US)
    if (PushFlg == 0 && m_KanjiFlg == 0) {
        if (CurRepeat(0x800)) {
            m_CurPos.Y = m_Max.Y;
            m_CurAct = 3;
            ccSeOn(6);
        }
    }
#endif

    if (m_CurPos.Y > m_Max.Y) {
        if (m_KanjiFlg == 0) {
            if ((m_Max.X + 1) / 3 > m_CurPos.X) {
                m_CurAct = 1;
            }
            else if (m_CurPos.X < ((m_Max.X + 1) / 3) * 2) {
                m_CurAct = 2;
            }
            else {
                m_CurAct = 3;
            }
            m_TmpCurAct = m_CurAct;
            m_TmpX = m_CurPos.X;
        }
    }

    if (m_CurPos.Y < m_Min.Y) {
        if (m_KanjiFlg == 0) {
            if ((m_Max.X + 1) / 3 > m_CurPos.X) {
                m_CurAct = 1;
            }
            else if (m_CurPos.X < ((m_Max.X + 1) / 3) * 2) {
                m_CurAct = 2;
            }
            else {
                m_CurAct = 3;
            }
            m_TmpCurAct = m_CurAct;
            m_TmpX = m_CurPos.X;
        }
    }
#endif

    if (m_CurPos.X > m_Max.X) {
        m_CurPos.X = m_Min.X;
    }
    if (m_CurPos.X < m_Min.X) {
        m_CurPos.X = m_Max.X;
    }

    if (m_NowMode < 0) {
#ifdef VERSION_KR
        m_NowMode = 2;
#elif defined(VERSION_PAL)
        m_NowMode = 5;
#else
        m_NowMode = 4;
#endif
    }

#ifdef VERSION_KR
    if (2 < m_NowMode) {
        m_NowMode = 0;
    }
#elif defined(VERSION_PAL)
    if (5 < m_NowMode) {
        m_NowMode = 0;
    }
#else
    if (4 < m_NowMode) {
        m_NowMode = 0;
    }
#endif
}

void NameEntry_Control::MenuMoveCUr()
{
#ifndef VERSION_PAL
    int n;
#endif
    if (CurRepeat(0x1000)) {
#ifndef VERSION_PAL
        n = (m_Max.X / 3) / 2;
#endif

        if (m_TmpCurAct == m_CurAct) {
            m_CurPos.X = m_TmpX;
        }
        else {
#ifdef VERSION_PAL
            m_CurPos.X = MenuColumn(m_CurAct - 1);
#else
            if (m_CurAct == 1) {
                m_CurPos.X = n;
            }
            if (m_CurAct == 2) {
                m_CurPos.X = m_Max.X / 3 + n;
            }
            if (m_CurAct == 3) {
                m_CurPos.X = n + (m_Max.X / 3) * 2;
            }
#endif
        }

        m_CurAct = 0;
        m_CurPos.Y = m_Max.Y;
        m_Err = 0;
        ccSeOn(6);
    }

    else if (CurRepeat(0x4000)) {
#ifndef VERSION_PAL
        n = (m_Max.X / 3) / 2;
#endif

        if (m_TmpCurAct == m_CurAct) {
            m_CurPos.X = m_TmpX;
        }
        else {
#ifdef VERSION_PAL
            m_CurPos.X = MenuColumn(m_CurAct - 1);
#else
            if (m_CurAct == 1) {
                m_CurPos.X = n;
            }
            if (m_CurAct == 2) {
                m_CurPos.X = m_Max.X / 3 + n;
            }
            if (m_CurAct == 3) {
                m_CurPos.X = n + (m_Max.X / 3) * 2;
            }
#endif
        }

        m_CurAct = 0;
        m_CurPos.Y = m_Min.Y;
        m_Err = 0;
        ccSeOn(6);
    }

    else if (CurRepeat(0x8000)) {
        m_CurAct--;
        m_Err = 0;
        if (m_CurAct <= 0) {
#ifdef VERSION_PAL
            m_CurAct = 4;
#else
            m_CurAct = 3;
#endif
        }
        ccSeOn(6);
    }

    else if (CurRepeat(0x2000)) {
        m_CurAct++;
        m_Err = 0;
#ifdef VERSION_PAL
        if (4 < m_CurAct) {
            m_CurAct = 1;
        }
#else
        if (3 < m_CurAct) {
            m_CurAct = 1;
        }
#endif
        ccSeOn(6);
    }
    else if (CurRepeat(0x800)) {
        m_Err = 0;
#ifdef VERSION_PAL
        m_CurAct = 4;
#else
        m_CurAct = 3;
#endif
        ccSeOn(6);
    }

#ifdef VERSION_JP
    if (CurRepeat(4)) {
        m_NowMode--;
        ccSeOn(2);
        m_Err = 0;
    }
    else if (CurRepeat(8)) {
        m_NowMode++;
        ccSeOn(2);
        m_Err = 0;
    }

    if (CurRepeat(saveData->assignPADok)) {
        m_SW = 1;
        ccSeOn(4);
    }
#elif defined(VERSION_KR)
    else if (CurRepeat(4)) {
        m_NowMode--;
        ccSeOn(2);
        m_Err = 0;
    }
    else if (CurRepeat(8)) {
        m_NowMode++;
        ccSeOn(2);
        m_Err = 0;
    }
    else if (CurRepeat(saveData->assignPADok)) {
        m_SW = 1;
        ccSeOn(4);
    }
#elif defined(VERSION_PAL)
    else if (CurRepeat(4)) {
        ToggleLatin(this);
        ccSeOn(2);
        m_Err = 0;
    }
    else if (CurRepeat(8)) {
        ToggleLatin(this);
        ccSeOn(2);
        m_Err = 0;
    }

    else if (CurRepeat(saveData->assignPADok)) {
        m_SW = 1;
        if (m_CurAct == 3) {
            ccSeOn(7);
        }
        else {
            ccSeOn(4);
        }
    }
#else
    else if (CurRepeat(saveData->assignPADok)) {
        m_SW = 1;
        ccSeOn(4);
    }
#endif

    else if (CurRepeat(saveData->assignPADcancel)) {
        m_SW = -1;
        ccSeOn(7);
#ifdef VERSION_KR
        m_Err = 0;
#endif
    }

    if (m_NowMode < 0) {
#ifdef VERSION_KR
        m_NowMode = 2;
#elif defined(VERSION_PAL)
        m_NowMode = 5;
#else
        m_NowMode = 4;
#endif
    }

#ifdef VERSION_KR
    if (2 < m_NowMode) {
        m_NowMode = 0;
    }
#elif defined(VERSION_PAL)
    if (5 < m_NowMode) {
        m_NowMode = 0;
    }
#else
    if (4 < m_NowMode) {
        m_NowMode = 0;
    }
#endif
}

void NameEntry_Control::EXMoveCur(int key, int Cur_SW)
{
    unsigned char ReFlg;
    ReFlg = 0;

retry:
    int FLG = CheckSpace();

    if (FLG) {
        switch (key) {
        case -1:
            m_CurPos.Y--;
            ReFlg = 1;
            break;

        case 1:
            m_CurPos.Y++;
            ReFlg = 1;
            break;

        case 2:
            m_CurPos.X--;
            ReFlg = 1;
            if (m_CurPos.X < m_Min.X) {
                m_CurPos.X = m_Max.X;
            }
            break;

        case 3:
            m_CurPos.X++;
            ReFlg = 1;
            if (m_CurPos.X > m_Max.X) {
                m_CurPos.X = m_Min.X;
            }
            break;
        }
    }

    if (m_CurPos.Y > m_Max.Y) {
        m_CurPos.Y = m_Min.Y;
        m_BreakNum = 0;
    }

    if (m_CurPos.Y < m_Min.Y) {
        if (m_BreakNum > 0) {
            m_BreakNum = 0;
            m_CurPos.Y = 1;
        }
        else {
            m_CurPos.Y = m_Max.Y;
            m_BreakNum = m_CurPos.Y - 6;
        }
    }

    int Listremit = m_MaxLine - m_BreakNum;
    if (5 < m_CurPos.Y - m_BreakNum) {
        if (Cur_SW == 1 && Listremit > 0) {
            m_BreakNum++;
        }
    }

    if (m_BreakNum > m_CurPos.Y) {
        m_BreakNum--;
    }

    if (ReFlg) {
        ReFlg = 0;

        goto retry;
    }
}

void NameEntry_Control::DiaMoveCur()
{
    if (CurRepeat(0x1000)) {
        m_dialog = 1;
        ccSeOn(17);
    }

    else if (CurRepeat(0x4000)) {
        m_dialog = 0;
        ccSeOn(17);
    }

#ifdef VERSION_JP
    if (CurRepeat(saveData->assignPADok)) {
        m_SW = 1;
        ccSeOn(18);
    }

    else if (CurRepeat(saveData->assignPADcancel)) {
        m_SW = -1;
        ccSeOn(19);
    }
#else
    else if (ccSys->pad[0].push & saveData->assignPADok) {
        m_SW = 1;
        ccSeOn(18);
    }

    else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        m_SW = -1;
        ccSeOn(19);
    }
#endif
}

void NameEntry_Control::InfoMoveCur()
{
#ifdef VERSION_JP
    if (CurRepeat(saveData->assignPADok)) {
        m_SW = 1;
        ccSeOn(0x12);
    }
#else
    if (ccSys->pad[0].push & saveData->assignPADok) {
        m_SW = 1;
        ccSeOn(0x12);
    }
#endif
}

int NameEntry_Control::CheckSpace()
{
    int res;
    char cbuf[3];
    NameBlockL L_buf;
    ARRAY_ASSIGN(L_buf, KanjiCodeBlock[m_CurPos.Y]);

    cbuf[0] = L_buf[m_CurPos.X * 2];
    cbuf[1] = L_buf[m_CurPos.X * 2 + 1];
    cbuf[2] = 0;

    res = strcmp(cbuf, "");
    if (res != 0) {
        res = strcmp(cbuf, "@A");
    }
    if (res != 0) {
        res = strcmp(cbuf, "ct");
    }
    if (res != 0) {
        res = strcmp(cbuf, "Sp");
    }
    if (res == 0) {
        return 1;
    }
    return 0;
}

inline void SetRealName(ccSaveData* data, char* name)
{
    strcpy(data->plRealName, name);
}

void NameEntry_Control::SetSaveData()
{
    strcpy(saveData->plName, m_EntryGameName);
    SetRealName(saveData, m_EntryName);
}

void NameEntry_Control::NameSelSet()
{
    char* cbuf;
#ifdef VERSION_KR
    if (m_Play_Lock || m_CurAct == 4) {
        return;
    }

    if (m_switch) {
        if (m_TimeCount++ >= 30) {
            m_TimeCount = 0;
            m_switch = 0;
        }
        cbuf = "―";
    }
    else {
        if (m_TimeCount++ >= 15) {
            m_TimeCount = 0;
            m_switch = 1;
        }
        cbuf = "■";
    }
#else
#ifdef VERSION_PAL
    if (m_Play_Lock || m_CurAct == 5) {
        return;
    }
#else
    if (m_Play_Lock || m_CurAct == 4) {
        return;
    }
#endif

    if (m_TimeCount++ == 30) {
        m_TimeCount = 0;
        m_switch = -m_switch;
    }

#ifdef VERSION_JP
    switch (m_switch) {
    case 1:
        cbuf = "＿";
        break;

    case -1:
        cbuf = "■";
        break;
    }
#else
    switch (m_switch) {
    case 1:
        cbuf = "_";
        break;

    case -1:
        cbuf = " ";
        break;
    }
#endif
#endif
    switch (m_NameAct) {
    case 0:
        strcpy(m_TempName, m_MyName);
        break;
    case 1:
        strcpy(m_TempName, m_SurName);
        break;
    case 2:
        strcpy(m_TempName, m_GameName);
        break;
    }
    if (m_NameNum < m_StrMaxNum) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        m_TempName[m_NameNum * 2] = cbuf[0];
        m_TempName[m_NameNum * 2 + 1] = cbuf[1];
#else
        m_TempName[m_NameNum] = *cbuf;
#endif
    }
}

#ifndef VERSION_JP
inline void FillName(char* name, int count)
{
    int n;

    for (n = 0; n < count; n++) {
        name[n] = '_';
    }

    name[n] = 0;
}

inline void FillName(char* name, const char* str, int count)
{
    int n;

    strcpy(name, str);
    for (n = strlen(str); n < count; n++) {
        name[n] = '_';
    }

    name[n] = 0;
}
#endif

void NameEntry_Control::SelName()
{
#if defined(VERSION_US) || defined(VERSION_PAL)
    char* mname;
#endif
    char* cbuf;

#ifdef VERSION_PAL
    if (m_SW == 1 && m_CurAct == 3) {
        m_SW = -1;
    }
#endif

    if (m_SW == 1 && m_CurAct == 0) {
#ifdef VERSION_JP
        if (m_NowMode != 4) {
            if (m_MainAct == ACT_PLAY_KANJI) {
                return;
            }

            switch (m_NameAct) {
            case 0:
                if (m_NameNum < m_StrMaxNum) {
                    m_MyName[m_NameNum * 2] = m_cbuf[0];
                    m_MyName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;

            case 1:
                if (m_NameNum < m_StrMaxNum) {
                    m_SurName[m_NameNum * 2] = m_cbuf[0];
                    m_SurName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;

            case 2:
                if (m_NameNum < m_StrMaxNum) {
                    m_GameName[m_NameNum * 2] = m_cbuf[0];
                    m_GameName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;
            }
        }
#elif defined(VERSION_KR)
        if (m_NowMode != 6) {
            if (m_MainAct == ACT_PLAY_KANJI) {
                return;
            }

            switch (m_NameAct) {
            case 0:
                if (m_NameNum < m_StrMaxNum) {
                    m_MyName[m_NameNum * 2] = m_cbuf[0];
                    m_MyName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;

            case 1:
                if (m_NameNum < m_StrMaxNum) {
                    m_SurName[m_NameNum * 2] = m_cbuf[0];
                    m_SurName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;

            case 2:
                if (m_NameNum < m_StrMaxNum) {
                    m_GameName[m_NameNum * 2] = m_cbuf[0];
                    m_GameName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;
            }
        }
#elif defined(VERSION_PAL)
        if (m_NowMode != 5) {
            if (m_MainAct == ACT_PLAY_KANJI) {
                return;
            }

            if (m_NameNum < m_StrMaxNum) {
                switch (m_NameAct) {
                case 0:
                    mname = m_MyName;
                    break;
                case 1:
                    mname = m_SurName;
                    break;
                case 2:
                    mname = m_GameName;
                    break;
                }
                mname[m_NameNum] = m_cbuf[0];
                m_NameNum++;
            }
        }
#else
        if (m_NowMode != 4) {
            if (m_MainAct == ACT_PLAY_KANJI) {
                return;
            }

            if (m_NameNum < m_StrMaxNum) {
                switch (m_NameAct) {
                case 0:
                    mname = m_MyName;
                    break;
                case 1:
                    mname = m_SurName;
                    break;
                case 2:
                    mname = m_GameName;
                    break;
                }
                mname[m_NameNum] = m_cbuf[0];
                m_NameNum++;
            }
        }
#endif

        else if (m_KanjiFlg == 1) {
            switch (m_NameAct) {
            case 0:
                if (m_NameNum < m_StrMaxNum) {
                    m_MyName[m_NameNum * 2] = m_cbuf[0];
                    m_MyName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;

            case 1:
                if (m_NameNum < m_StrMaxNum) {
                    m_SurName[m_NameNum * 2] = m_cbuf[0];
                    m_SurName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;

            case 2:
                if (m_NameNum < m_StrMaxNum) {
                    m_GameName[m_NameNum * 2] = m_cbuf[0];
                    m_GameName[m_NameNum * 2 + 1] = m_cbuf[1];
                    m_NameNum++;
                }
                break;
            }
        }

        if (m_NameNum == m_StrMaxNum) {
            m_CurPos.Y = m_Max.Y;
#ifdef VERSION_PAL
            m_CurAct = 4;
#else
            m_CurAct = 3;
#endif
        }
    }

#ifdef VERSION_PAL
    else if (m_SW == -1 && m_KanjiFlg == 0 && m_CurAct != 5) {
        cbuf = "_";
        switch (m_NameAct) {
        case 0:
            if (m_NameNum > 0) {
                m_MyName[m_NameNum - 1] = *cbuf;
            }
            break;

        case 1:
            if (m_NameNum > 0) {
                m_SurName[m_NameNum - 1] = *cbuf;
            }
            break;

        case 2:
            if (m_NameNum > 0) {
                m_GameName[m_NameNum - 1] = *cbuf;
            }
            break;
        }

        m_NameNum--;
        if (m_NameNum < 0) {
            m_NameNum = 0;
        }
    }
#elif defined(VERSION_US)
    else if (m_SW == -1 && m_KanjiFlg == 0 && m_CurAct != 4) {
        cbuf = "_";
        switch (m_NameAct) {
        case 0:
            if (m_NameNum > 0) {
                m_MyName[m_NameNum - 1] = *cbuf;
            }
            break;

        case 1:
            if (m_NameNum > 0) {
                m_SurName[m_NameNum - 1] = *cbuf;
            }
            break;

        case 2:
            if (m_NameNum > 0) {
                m_GameName[m_NameNum - 1] = *cbuf;
            }
            break;
        }

        m_NameNum--;
        if (m_NameNum < 0) {
            m_NameNum = 0;
        }
    }
#else
    else if (m_SW == -1 && m_KanjiFlg == 0 && m_CurAct != 4) {
#ifdef VERSION_JP
        cbuf = "＿";
#else
        cbuf = "―";
#endif
        switch (m_NameAct) {
        case 0:
            if (m_NameNum > 0) {
                m_MyName[(m_NameNum - 1) * 2] = cbuf[0];
            }
            if (m_NameNum > 0) {
                m_MyName[(m_NameNum - 1) * 2 + 1] = cbuf[1];
            }
            break;

        case 1:
            if (m_NameNum > 0) {
                m_SurName[(m_NameNum - 1) * 2] = cbuf[0];
            }
            if (m_NameNum > 0) {
                m_SurName[(m_NameNum - 1) * 2 + 1] = cbuf[1];
            }
            break;

        case 2:
            if (m_NameNum > 0) {
                m_GameName[(m_NameNum - 1) * 2] = cbuf[0];
            }
            if (m_NameNum > 0) {
                m_GameName[(m_NameNum - 1) * 2 + 1] = cbuf[1];
            }
            break;
        }

        m_NameNum--;
        if (m_NameNum < 0) {
            m_NameNum = 0;
        }
    }
#endif

    if (m_SW == 1 && m_CurAct == 1) {
        switch (m_NameAct) {
        case 0:
            m_NameNum = 0;
#ifdef VERSION_JP
            strcpy(m_MyName, "＿＿＿＿");
#elif defined(VERSION_KR)
            strcpy(m_MyName, "――――");
#else
            FillName(m_MyName, 7);
#endif
            return;

        case 1:
            m_NameNum = 0;
#ifdef VERSION_JP
            strcpy(m_SurName, "＿＿＿＿");
#elif defined(VERSION_KR)
            strcpy(m_SurName, "――――");
#else
            FillName(m_SurName, 18);
#endif
            return;

        case 2:
#ifdef VERSION_JP
            // Kite
            m_NameNum = 3;
            strcpy(m_GameName, "カイト＿＿＿＿＿");
#elif defined(VERSION_KR)
            // Kite
            m_NameNum = 3;
            strcpy(m_GameName, "카이트―――――");
#elif defined(VERSION_PAL)
            m_NameNum = strlen(LOCALIZED("Kite", "Kite", "Drachen", "Kite", "Kite"));
            FillName(m_GameName, LOCALIZED("Kite", "Kite", "Drachen", "Kite", "Kite"), 14);
#else
            m_NameNum = 4;
            FillName(m_GameName, "Kite", 14);
#endif
            break;
        }
    }
}

void NameEntry_Control::AllTlans()
{
    int n;

    switch (m_Tlans_Act) {
    case 2:

        m_Transparency = 0;
        m_Tlans_Act = 6;
        m_Move_Lock = 1;
        break;
    case 1:
        m_Tlans_Act = 5;
        m_Move_Lock = 1;
        break;
    case 5:

        if (m_WinAct == 0) {
            m_Transparency = 128;
            m_Tlans_Act = 3;
        }
        else {
            m_Transparency -= m_SubTrans;
        }
        if (m_Transparency < 0) {
            m_Transparency = 0;
            m_Tlans_Act = 3;
        }
        break;
    case 3:

        m_Tlans_Act = 6;
        break;
    case 6:

        m_Transparency += m_SubTrans;
        if (128 < m_Transparency) {
            m_Transparency = 128;
            m_Tlans_Act = 4;
        }
        break;
    case 4:

        m_Tlans_Act = 9;
        break;
    case 9:

        m_Move_Lock = 0;
        m_Tlans_Act = 0;
        break;
    }

    switch (m_WinAct) {
    case 0:

        for (n = 0; n < 4; n++) {
            m_Info[n].SetAlpha(m_Transparency);
        }

        m_Windows->SetAlpha(m_Transparency);
        return;
    case 1:

        for (n = 0; n < 4; n++) {
            m_Info[n].SetAlpha(m_Transparency);
        }
        m_menu->SetAlpha(m_Transparency);
        m_kanjiName->SetAlpha(m_Transparency);
        m_EnterEnd->SetAlpha(m_Transparency);
        m_KanjiInfo->SetAlpha(m_Transparency);
        for (n = 0; n < 6; n++) {
            m_NamePrev[n].SetAlpha(m_Transparency);
        }

        if (m_List) {
            for (n = 0; n < 18; n++) {
                m_List[n].SetAlpha(m_Transparency);
            }
        }

        if (m_winFlg) {
            m_winTrans += m_SubTrans >> 1;
            if (128 < m_winTrans) {
                m_winTrans = 128;
                m_winFlg = 0;
            }
        }
        else {
            m_winTrans -= m_SubTrans >> 1;
            if (m_winTrans < 0.0f) {
                m_winTrans = 0;
                m_winFlg = 1;
            }
        }
        if (m_Transparency < 128) {
            m_WinWaku->SetAlpha(m_Transparency);
            m_winTrans = 128;
        }
        else {
            m_WinWaku->SetAlpha(m_winTrans);
        }
        m_Windows->SetAlpha(m_Transparency);
        return;
    case 2:

        m_menu->SetAlpha(m_Transparency);
        m_kanjiName->SetAlpha(m_Transparency);
        m_EnterEnd->SetAlpha(m_Transparency);
        for (n = 0; n < 4; n++) {
            m_Info[n].SetAlpha(m_Transparency);
        }

        if (m_List) {
            for (n = 0; n < 18; n++) {
                m_List[n].SetAlpha(m_Transparency);
            }
        }
        m_Windows->SetAlpha(m_Transparency);
        return;
    case 3:

        m_menu->SetAlpha(m_Transparency);
        m_kanjiName->SetAlpha(m_Transparency);
        m_EnterEnd->SetAlpha(m_Transparency);
        for (n = 0; n < 4; n++) {
            m_Info[n].SetAlpha(m_Transparency);
            m_NameInfo[n].SetAlpha(m_Transparency);
        }

        for (n = 0; n < 2; n++) {
            m_RealName[n].SetAlpha(m_Transparency);
        }

        if (m_List) {
            for (n = 0; n < 18; n++) {
                m_List[n].SetAlpha(m_Transparency);
            }
        }
        m_Windows->SetAlpha(m_Transparency);
#ifdef VERSION_US
        return;
#else
        break;
#endif
    }
}

void NameEntry_Control::DrawWindow()
{
    int x;
    int y;
    float wid;
    float hi;
    m_Windows->SetType(1);
    m_WinWaku->SetType(1);

    x = 240;
    y = 10;
    wid = 70.0f;
    hi = 16.0f;

    switch (m_NameAct) {
#if defined(VERSION_JP) || defined(VERSION_KR)
    case 0:
        hi = 16.0f;
        break;
#endif
    case 1:
#if defined(VERSION_JP) || defined(VERSION_KR)
        x = 340;
#else
        x = m_NamePrevPos.X - 6;
        y = m_NamePrevPos.Y - 4;
        wid = 200.0f;
#endif
        hi = 16.0f;
        break;
    case 2:

#if defined(VERSION_JP) || defined(VERSION_KR)
        y = 55;
        wid = 150.0f;
#else
        x = m_NamePrevPos.X - 6;
        y = m_NamePrevPos.Y + 41;
        wid = 160.0f;
#endif
        hi = 16.0f;
        break;
    }

    switch (m_WinAct) {
    case 0:

        m_Windows->SetDrawPos(m_InfoPos.X - 49, m_InfoPos.Y - 14);
        m_Windows->DispSquare(25, 2, 0);
        m_Windows->SetDrawPos(m_InfoPos.X + 140, m_InfoPos.Y + 40);
        m_Windows->DispPageCursol(0);

        break;
    case 1:

#if defined(VERSION_JP) || defined(VERSION_KR)
        m_Windows->SetDrawPos(m_NamePrevPos.X - 14, m_NamePrevPos.Y - 14);
        m_Windows->DispSquare(13, 4, 0);
#else
        m_Windows->SetDrawPos(m_NamePrevPos.X - 10, m_NamePrevPos.Y - 14);
        m_Windows->DispSquare(15, 4, 0);
#endif

        m_Windows->SetDrawPos(m_ListPos.X - 14, m_ListPos.Y - 14);
#if defined(VERSION_JP) || defined(VERSION_KR)
#ifdef VERSION_JP
        m_Windows->DispSquareTag2(27, 7, m_NowMode, 5, 4);
#else
        m_Windows->DispSquareTag2(27, 7, m_NowMode, 3, 4);
#endif

        if (m_KanjiFlg) {
            m_Windows->SetDrawPos(m_ListPos.X - 14, m_ListPos.Y - 14);
            m_Windows->DispScrollBar(27, 7, m_BreakNum, m_MaxLine);
        }
#else
        m_Windows->DispSquare(27, 7, 0);
#endif

        m_Windows->SetDrawPos(m_MsgInfoPos.X - 14, m_MsgInfoPos.Y - 14);
        m_Windows->DispSquare(27, 2, 0);

#ifdef VERSION_PAL
        m_Windows->SetDrawPos(m_ListPos.X - 14, m_ListPos.Y - 14);
        m_Windows->DispSquareTag2(27, 7, m_NowMode - 2, 2, 5);

        m_Windows->SetDrawPos(m_ModePos.X - 20, m_ModePos.Y - 7);
        m_Windows->DispButton(4);
        m_Windows->SetDrawPos(m_ModePos.X + 384, m_ModePos.Y - 7);
        m_Windows->DispButton(6);
#elif defined(VERSION_JP) || defined(VERSION_KR)
        if (!m_KanjiFlg) {
            m_Windows->SetDrawPos(m_ModePos.X - 20, m_ModePos.Y - 7);
            m_Windows->DispButton(4);
            m_Windows->SetDrawPos(m_ModePos.X + 384, m_ModePos.Y - 7);
            m_Windows->DispButton(6);
        }
#endif

        m_WinWaku->SetTexPos(0, 216, 4);
        m_WinWaku->SetTexelSize(16, 16);

        m_WinWaku->SetDrawPos(x, y);
        m_WinWaku->SetDrawSize(16.0f, 16.0f);
        m_WinWaku->MakePacket(0, 1);
        m_WinWaku->SetDrawSize(wid, hi);
        m_WinWaku->MakePacket(4, 1);
        m_WinWaku->SetDrawSize(16.0f, 16.0f);
        m_WinWaku->MakePacket(1, 1);

        m_WinWaku->SetDrawPos(x, y + 16);
        m_WinWaku->SetDrawSize(16.0f, 16.0f);
        m_WinWaku->MakePacket(2, 1);
        m_WinWaku->SetDrawPos((int)(x + 16 + wid), y + 16);
        m_WinWaku->SetDrawSize(16.0f, 16.0f);
        m_WinWaku->MakePacket(3, 1);

        m_WinWaku->SetDrawPos(x, y + 32);
        m_WinWaku->SetDrawSize(16.0f, 16.0f);
        m_WinWaku->MakePacket(6, 1);
        m_WinWaku->SetDrawSize(wid, hi);
        m_WinWaku->MakePacket(5, 1);
        m_WinWaku->SetDrawSize(16.0f, 16.0f);
        m_WinWaku->MakePacket(7, 1);

        m_Face->Draw(m_FacePos.X, m_FacePos.Y, m_Transparency);

        break;
    case 2:

        m_Windows->SetDrawPos(m_NamePos.X - 40, m_NamePos.Y - 14);
        m_Windows->DispSquare(10, 1, 0);

        m_Windows->SetDrawPos(m_AffPos.X - 14, m_AffPos.Y - 14);
        m_Windows->DispSquare(15, 2, 0);

        m_Windows->SetDrawPos(m_AffPos.X + 45, m_AffPos.Y + 60);

        m_Windows->DispSquare(6, 2, 0);
        if (m_dialog == 0) {
            m_Windows->DispSelectCursol(m_AffPos.X + 45, m_AffPos.Y + 92, 6, 0, m_Transparency, 3);
        }
        else {
            m_Windows->DispSelectCursol(m_AffPos.X + 45, m_AffPos.Y + 72, 6, 1, m_Transparency, 3);
        }
        break;
    case 3:

        m_Windows->SetDrawPos(m_F_AffPos.X - 14, m_F_AffPos.Y - 14);
#ifdef VERSION_KR
        m_Windows->DispSquare(19, 2, 0);

        m_Windows->SetDrawPos(m_NameInfoPos.X - 14, m_NameInfoPos.Y - 14);
        m_Windows->DispSquare(19, 5, 0);

        m_Windows->SetDrawPos(m_F_AffPos.X + 69, m_F_AffPos.Y + 60);
#else
        m_Windows->DispSquare(17, 2, 0);

        m_Windows->SetDrawPos(m_NameInfoPos.X - 14, m_NameInfoPos.Y - 14);
        m_Windows->DispSquare(17, 5, 0);

        m_Windows->SetDrawPos(m_F_AffPos.X + 55, m_F_AffPos.Y + 60);
#endif

        m_Windows->DispSquare(6, 2, 0);
        if (m_dialog == 0) {
#ifdef VERSION_KR
            m_Windows->DispSelectCursol(m_F_AffPos.X + 69, m_F_AffPos.Y + 92, 6, 0, m_Transparency, 3);
#else
            m_Windows->DispSelectCursol(m_F_AffPos.X + 55, m_F_AffPos.Y + 92, 6, 0, m_Transparency, 3);
#endif
        }
        else {
#ifdef VERSION_KR
            m_Windows->DispSelectCursol(m_F_AffPos.X + 69, m_F_AffPos.Y + 72, 6, 1, m_Transparency, 3);
#else
            m_Windows->DispSelectCursol(m_F_AffPos.X + 55, m_F_AffPos.Y + 72, 6, 1, m_Transparency, 3);
#endif
        }
        break;
    }

    m_WinWaku->SendPacket();
    m_Windows->SendPacket();
    menuWin->Trans();
}

void NameEntry_Control::KanjiDraw()
{
    int n;
    int pointX;
    int pointY;
#if defined(VERSION_JP) || defined(VERSION_KR)
    char tmp[80];
#endif
    char TempList[80];
    NameBlockL EntEndList;
    unsigned char NameFlg;
    unsigned char MenuFlg;
    unsigned char EntEndFlg;
    unsigned char MsgFlg;
    unsigned char AffName;
    int DmyMain;
#ifdef VERSION_JP
    ccKanji* mlist;
#elif defined(VERSION_KR)
    ccKanji* lst;
#elif defined(VERSION_PAL)
    ccKanji* mlist;

    static char* MenuBlockE[5] = {
        LOCALIZED("Default        One Back        Backspace        Enter",
                  "Par défaut       Retour       Effacer       Entrée",
                  "Standard   Schritt zurück   Zurücksetzen   Eingabe ",
                  "Predefinito     Indietro       Cancella        Accetta",
                  "Predet.     Uno atrás      Borrar         Introducir"),
        LOCALIZED("#GDefault       #W One Back        Backspace        Enter",
                  "#GPar défaut      #W Retour       Effacer       Entrée",
                  "#GStandard  #W Schritt zurück   Zurücksetzen   Eingabe ",
                  "#GPredefinito    #W Indietro       Cancella        Accetta",
                  "#GPredet.    #W Uno atrás      Borrar         Introducir"),
        LOCALIZED("Default        #GOne Back       #W Backspace        Enter",
                  "Par défaut       #GRetour      #W Effacer       Entrée",
                  "Standard   #GSchritt zurück  #W Zurücksetzen   Eingabe ",
                  "Predefinito     #GIndietro      #W Cancella        Accetta",
                  "Predet.     #GUno atrás     #W Borrar         Introducir"),
        LOCALIZED("Default        One Back        #GBackspace       #W Enter",
                  "Par défaut       Retour       #GEffacer      #W Entrée",
                  "Standard   Schritt zurück   #GZurücksetzen  #W Eingabe ",
                  "Predefinito     Indietro       #GCancella       #W Accetta",
                  "Predet.     Uno atrás      #GBorrar        #W Introducir"),
        LOCALIZED("Default        One Back        Backspace        #GEnter#W",
                  "Par défaut       Retour       Effacer       #GEntrée#W",
                  "Standard   Schritt zurück   Zurücksetzen   #GEingabe #W",
                  "Predefinito     Indietro       Cancella        #GAccetta#W",
                  "Predet.     Uno atrás      Borrar         #GIntroducir#W"),
    };
#else
    ccKanji* mlist;

    static char* MenuBlockE[4] = {
        "Default        One Back        Enter",
        "#GDefault#W        One Back        Enter",
        "Default        #GOne Back#W        Enter",
        "Default        One Back        #GEnter#W",
    };
#endif

    pointX = 0;
    pointY = 0;
    NameFlg = 0;
    MenuFlg = 0;
    EntEndFlg = 0;
    MsgFlg = 0;
    AffName = 0;
#ifndef VERSION_US
    DmyMain = m_MainAct;
#endif
    switch (m_MainAct) {
    case ACT_SET_NAME_ONE:
    case ACT_SET_NAME_TWO:
    case ACT_SET_NAME_THREE:
        DmyMain = m_TempMainAct;
        break;
#ifdef VERSION_US
    default:
        DmyMain = m_MainAct;
        break;
#endif
    }

#ifdef VERSION_KR
    lst = m_List;
    if (ReserveACT != -1) {
        lst = m_DamyList;
    }
#endif

    switch (DmyMain) {
#ifdef VERSION_KR
    case ACT_PLAY_HANGUL:
        NameFlg = 1;
        MenuFlg = 1;
        EntEndFlg = 1;
        MsgFlg = 1;
        for (n = 0; n < 10; n++) {
            if (n < 5) {
                pointX = 64;
                pointY = m_hi * n;
            }
            else {
                pointX = 204;
                pointY = m_hi * (n - 5);
            }
            lst[n].SetDrawPos(m_ListPos.X + pointX, m_ListPos.Y + pointY);
            if (n == m_NO) {
                strcpy(TempList, m_Blockbuf[0]);
                m_DispCurPos.X = pointX + (m_ListPos.X + m_CurPos.X % 6 * 20) - 20;
                m_DispCurPos.Y = m_ListPos.Y + pointY - 10;
            }
            else {
                strcpy(TempList, HangulBlock[n]);
            }
            lst[n].Disp(TempList);
        }
        break;
#endif
    case ACT_PLAY_HIRA:
        NameFlg = 1;
#ifndef VERSION_US
        MenuFlg = 1;
#endif
        EntEndFlg = 1;
        MsgFlg = 1;
        if (ReserveACT == -1) {
            for (n = 0; n < 18; n++) {
                pointX = n / 6;
                m_List[n].SetDrawPos(m_ListPos.X + 20 + pointX * 120, m_ListPos.Y + m_hi * pointY);
                if (n == m_NO) {
                    strcpy(TempList, m_Blockbuf[0]);
                    m_DispCurPos.X = m_ListPos.X + pointX * 120 + (m_CurPos.X % 5) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else {
                    strcpy(TempList, HiraBlock[n]);
                }

                m_List[n].Disp(TempList);
                pointY++;
                if (pointY > 5) {
                    pointY = 0;
                }
            }
        }
        else {
            for (n = 0; n < 18; n++) {
                pointX = n / 6;
                m_DamyList[n].SetDrawPos(m_ListPos.X + 20 + pointX * 120, m_ListPos.Y + m_hi * pointY);
                if (n == m_NO) {
                    strcpy(TempList, m_Blockbuf[0]);
                    m_DispCurPos.X = m_ListPos.X + pointX * 120 + (m_CurPos.X % 5) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else {
                    strcpy(TempList, HiraBlock[n]);
                }

                m_DamyList[n].Disp(TempList);
                pointY++;
                if (pointY > 5) {
                    pointY = 0;
                }
            }
        }
        break;
    case ACT_PLAY_KANA:
        NameFlg = 1;
#ifndef VERSION_US
        MenuFlg = 1;
#endif
        EntEndFlg = 1;
        MsgFlg = 1;
        if (ReserveACT == -1) {
            for (n = 0; n < 18; n++) {
                pointX = n / 6;
                m_List[n].SetDrawPos(m_ListPos.X + 20 + pointX * 120, m_ListPos.Y + m_hi * pointY);
                if (n == m_NO) {
                    strcpy(TempList, m_Blockbuf[0]);
                    m_DispCurPos.X = m_ListPos.X + pointX * 120 + (m_CurPos.X % 5) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else {
                    strcpy(TempList, KanaBlock[n]);
                }

                m_List[n].Disp(TempList);
                pointY++;
                if (pointY > 5) {
                    pointY = 0;
                }
            }
        }
        else {
            for (n = 0; n < 18; n++) {
                pointX = n / 6;
                m_DamyList[n].SetDrawPos(m_ListPos.X + 20 + pointX * 120, m_ListPos.Y + m_hi * pointY);
                if (n == m_NO) {
                    strcpy(TempList, m_Blockbuf[0]);
                    m_DispCurPos.X = m_ListPos.X + pointX * 120 + (m_CurPos.X % 5) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else {
                    strcpy(TempList, KanaBlock[n]);
                }

                m_DamyList[n].Disp(TempList);
                pointY++;
                if (pointY > 5) {
                    pointY = 0;
                }
            }
        }
        break;
    case ACT_PLAY_EIGO:
        NameFlg = 1;
#ifndef VERSION_US
        MenuFlg = 1;
#endif
        EntEndFlg = 1;
        MsgFlg = 1;
#ifdef VERSION_JP
        if (ReserveACT == -1) {
            for (n = 0; n < 15; n++) {
                pointY = n / 3;
                m_List[n].SetDrawPos(m_ListPos.X + 50 + pointX * 100, m_ListPos.Y + m_hi * pointY);
                if (n == m_NO) {
                    strcpy(TempList, m_Blockbuf[0]);
                    m_DispCurPos.X = m_ListPos.X + 30 + pointX * 100 + (m_CurPos.X % 5) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else {
                    strcpy(TempList, EigoBlock[n]);
                }

                m_List[n].Disp(TempList);
                pointX++;
                if (pointX > 2) {
                    pointX = 0;
                }
            }
        }
        else {
            for (n = 0; n < 15; n++) {
                pointY = n / 3;
                m_DamyList[n].SetDrawPos(m_ListPos.X + 50 + pointX * 100, m_ListPos.Y + m_hi * pointY);
                if (n == m_NO) {
                    strcpy(TempList, m_Blockbuf[0]);
                    m_DispCurPos.X = m_ListPos.X + 30 + pointX * 100 + (m_CurPos.X % 5) * 20;
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                }
                else {
                    strcpy(TempList, EigoBlock[n]);
                }

                m_DamyList[n].Disp(TempList);
                pointX++;
                if (pointX > 2) {
                    pointX = 0;
                }
            }
        }
        break;
#elif defined(VERSION_KR)
        for (n = 0; n < 15; n++) {
            pointY = n / 3;
            lst[n].SetDrawPos(m_ListPos.X + 58 + pointX * 100, m_ListPos.Y + m_hi * pointY);
            if (n == m_NO) {
                strcpy(TempList, m_Blockbuf[0]);
                m_DispCurPos.X = m_ListPos.X + 38 + pointX * 100 + (m_CurPos.X % 5) * 20;
                m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
            }
            else {
                strcpy(TempList, EigoBlock[n]);
            }

            lst[n].Disp(TempList);
            pointX++;
            if (pointX > 2) {
                pointX = 0;
            }
        }
        break;
#else
        mlist = ReserveACT == -1 ? m_List : m_DamyList;

        for (n = 0; n < 18; n++) {
            pointY = n / 3;
            mlist[n].SetDrawPos(m_ListPos.X + 18 + pointX * 120, m_ListPos.Y - 4 + m_hi * pointY);
            if (n == m_NO) {
                strcpy(TempList, m_Blockbuf[0]);
                m_DispCurPos.X = (m_CurPos.X % 5) * 24 + (m_ListPos.X - 6 + pointX * 120);
                m_DispCurPos.Y = m_ListPos.Y - 14 + m_hi * pointY;
            }
            else {
                strcpy(TempList, EigoBlock[n]);
            }

            mlist[n].Disp(TempList);
            pointX++;
            if (pointX > 2) {
                pointX = 0;
            }
        }
        break;
#ifdef VERSION_PAL
    case ACT_PLAY_LATIN:
        NameFlg = 1;
        MenuFlg = 1;
        EntEndFlg = 1;
        MsgFlg = 1;
        mlist = ReserveACT == -1 ? m_List : m_DamyList;

        for (n = 0; n < 18; n++) {
            pointY = n / 3;
            mlist[n].SetDrawPos(m_ListPos.X + 18 + pointX * 120, m_ListPos.Y - 4 + m_hi * pointY);
            if (n == m_NO) {
                strcpy(TempList, m_Blockbuf[0]);
                m_DispCurPos.X = (m_CurPos.X % 5) * 24 + (m_ListPos.X - 6 + pointX * 120);
                m_DispCurPos.Y = m_ListPos.Y - 14 + m_hi * pointY;
            }
            else {
                strcpy(TempList, LatinBlock[n]);
            }

            mlist[n].Disp(TempList);
            pointX++;
            if (pointX > 2) {
                pointX = 0;
            }
        }
        break;
#endif
#endif
    case ACT_PLAY_KIGOU:
        NameFlg = 1;
#ifndef VERSION_US
        MenuFlg = 1;
#endif
        EntEndFlg = 1;
        MsgFlg = 1;
#ifdef VERSION_KR
        for (n = 0; n < 15; n++) {
            pointY = n / 3;
            lst[n].SetDrawPos(m_ListPos.X + 38 + pointX * 100, m_ListPos.Y + m_hi * pointY);
            if (n == m_NO) {
                strcpy(TempList, m_Blockbuf[0]);
                m_DispCurPos.X = m_ListPos.X + 18 + pointX * 100 + (m_CurPos.X % 5) * 20;
                m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
            }
            else {
                strcpy(TempList, KigouBlock[n]);
            }

            lst[n].Disp(TempList);
            pointX++;
            if (pointX > 2) {
                pointX = 0;
            }
        }
#else
        if (ReserveACT == -1) {
            for (n = 0; n < 15; n++) {
#ifdef VERSION_US
                m_List[n].SetDrawPos(m_ListPos.X + 50 + pointX * 100, m_ListPos.Y + m_hi * (n / 3));
#else
                pointY = n / 3;
                m_List[n].SetDrawPos(m_ListPos.X + 50 + pointX * 100, m_ListPos.Y + m_hi * pointY);
#endif
                if (n == m_NO) {
                    strcpy(TempList, m_Blockbuf[0]);
                    m_DispCurPos.X = m_ListPos.X + 30 + pointX * 100 + (m_CurPos.X % 5) * 20;
#ifdef VERSION_US
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * (n / 3) - 10;
#else
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
#endif
                }
                else {
                    strcpy(TempList, KigouBlock[n]);
                }

                m_List[n].Disp(TempList);
                pointX++;
                if (pointX > 2) {
                    pointX = 0;
                }
            }
        }
        else {
            for (n = 0; n < 15; n++) {
#ifdef VERSION_US
                m_DamyList[n].SetDrawPos(m_ListPos.X + 50 + pointX * 100, m_ListPos.Y + m_hi * (n / 3));
#else
                pointY = n / 3;
                m_DamyList[n].SetDrawPos(m_ListPos.X + 50 + pointX * 100, m_ListPos.Y + m_hi * pointY);
#endif
                if (n == m_NO) {
                    strcpy(TempList, m_Blockbuf[0]);
                    m_DispCurPos.X = m_ListPos.X + 30 + pointX * 100 + (m_CurPos.X % 5) * 20;
#ifdef VERSION_US
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * (n / 3) - 10;
#else
                    m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
#endif
                }
                else {
                    strcpy(TempList, KigouBlock[n]);
                }

                m_DamyList[n].Disp(TempList);
                pointX++;
                if (pointX > 2) {
                    pointX = 0;
                }
            }
        }
#endif
        break;
    case ACT_PLAY_KANJI:
        if (m_KanjiFlg == 0) {
            NameFlg = 1;
#ifndef VERSION_US
            MenuFlg = 1;
#endif
            EntEndFlg = 1;
            MsgFlg = 1;
            if (ReserveACT == -1) {
                for (n = 0; n < 10; n++) {
                    pointX = n / 5;
                    m_List[n].SetDrawPos(m_ListPos.X + 80 + pointX * 120, m_ListPos.Y + m_hi * pointY);
                    if (n == m_NO) {
                        strcpy(TempList, m_Blockbuf[0]);
                        m_DispCurPos.X = m_ListPos.X + 60 + pointX * 120 + (m_CurPos.X % 5) * 20;
                        m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                    }
                    else {
                        strcpy(TempList, KanjiBlock[n]);
                    }

                    m_List[n].Disp(TempList);
                    pointY++;
                    if (pointY > 4) {
                        pointY = 0;
                    }
                }
            }
            else {
                for (n = 0; n < 10; n++) {
                    pointX = n / 5;
                    m_DamyList[n].SetDrawPos(m_ListPos.X + 80 + pointX * 120, m_ListPos.Y + m_hi * pointY);
                    if (n == m_NO) {
                        strcpy(TempList, m_Blockbuf[0]);
                        m_DispCurPos.X = m_ListPos.X + 60 + pointX * 120 + (m_CurPos.X % 5) * 20;
                        m_DispCurPos.Y = m_ListPos.Y + m_hi * pointY - 10;
                    }
                    else {
                        strcpy(TempList, KanjiBlock[n]);
                    }

                    m_DamyList[n].Disp(TempList);
                    pointY++;
                    if (pointY > 4) {
                        pointY = 0;
                    }
                }
            }

            m_KanjiInfo->SetDrawPos(m_KanjiInfoPos.X, m_KanjiInfoPos.Y);
            m_KanjiInfo->Disp(STR_WARNING);
        }
        else {
            NameFlg = 1;
#ifndef VERSION_US
            MenuFlg = 1;
#endif
            EntEndFlg = 0;
            MsgFlg = 1;
            for (n = 0; n < 6; n++) {
                if (m_MaxLine <= n + m_BreakNum) {
                    break;
                }

                if (m_ListNum[n + m_BreakNum] == -1) {
                    m_KanjiList[n].SetDrawPos(m_ListPos.X, m_ListPos.Y + m_hi * n);
                    if (m_NO == n + m_BreakNum) {
                        strcpy(TempList, m_Blockbuf_L[0]);
                        m_DispCurPos.X = m_ListPos.X + m_CurPos.X * 20;
                        m_DispCurPos.Y = m_ListPos.Y + m_hi * n - 10;
                    }
                    else {
                        strcpy(TempList, KanjiCodeBlock[n + m_BreakNum]);
                    }

                    m_KanjiList[n].Disp(TempList);
                }
                else {
                    m_KanjiList[n].SetDrawPos(m_ListPos.X, m_ListPos.Y + m_hi * n);
                    strcpy(TempList, KanjiList[m_ListNum[n + m_BreakNum]]);
                    m_KanjiList[n].Disp(TempList);
                }
            }
        }
        break;
    case ACT_PLAY_NAME_ONE:
        m_Info[0].SetDrawPos(m_InfoPos.X - 35, m_InfoPos.Y + 7);
        m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
        break;
    case ACT_PLAY_NAME_TWO:
        m_Info[0].SetDrawPos(m_InfoPos.X - 21, m_InfoPos.Y);
        m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
        m_Info[1].SetDrawPos(m_InfoPos.X - 21, m_InfoPos.Y + 20);
        m_Info[1].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1));
        break;
    case ACT_PLAY_NAME_THREE:
        AffName = 1;
        m_NameInfo[0].SetDrawPos(m_NameInfoPos.X, m_NameInfoPos.Y);
        m_NameInfo[0].Disp(STR_ENTRY_NAME);
        m_NameInfo[1].SetDrawPos(m_NameInfoPos.X, m_NameInfoPos.Y + 50);
        m_NameInfo[1].Disp(STR_ENTRY_GAME_NAME);
        m_Info[0].SetDrawPos(m_F_AffPos.X, m_F_AffPos.Y);
        m_Info[0].Disp(ccKanjiStrSeparate(STR_AFFIRMATION2, 0));
        m_Info[1].SetDrawPos(m_F_AffPos.X, m_F_AffPos.Y + 20);
        m_Info[1].Disp(ccKanjiStrSeparate(STR_AFFIRMATION2, 1));
        m_Info[2].SetDrawPos(m_F_AffPos.X + 80, m_F_AffPos.Y + 70);
        m_Info[2].Disp(STR_YES_J);
        m_Info[3].SetDrawPos(m_F_AffPos.X + 80, m_F_AffPos.Y + 90);
        m_Info[3].Disp(STR_NO_J);
        break;
    case ACT_PLAY_START_INFO_MSG:
    case ACT_PLAY_INFO_MSG:
        switch (m_InfoCount) {
        case 0:
#ifdef VERSION_JP
            m_Info[0].SetDrawPos(m_InfoPos.X, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(m_InfoPos.X + 80, m_InfoPos.Y + 20);
#elif defined(VERSION_KR)
            m_Info[0].SetDrawPos(m_InfoPos.X + 40, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(m_InfoPos.X + 90, m_InfoPos.Y + 20);
#elif defined(VERSION_PAL)
            m_Info[0].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0), 2)) / 2, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1), 2)) / 2, m_InfoPos.Y + 20);
#else
            m_Info[0].SetDrawPos(m_InfoPos.X + 18, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(m_InfoPos.X + 26, m_InfoPos.Y + 20);
#endif
            m_Info[1].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1));
            break;
        case 1:
#ifdef VERSION_JP
            m_Info[0].SetDrawPos(m_InfoPos.X - 8, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(m_InfoPos.X + 32, m_InfoPos.Y + 20);
#elif defined(VERSION_KR)
            m_Info[0].SetDrawPos(m_InfoPos.X - 20, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(m_InfoPos.X + 70, m_InfoPos.Y + 20);
#elif defined(VERSION_PAL)
            m_Info[0].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0), 2)) / 2, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1), 2)) / 2, m_InfoPos.Y + 20);
#else
            m_Info[0].SetDrawPos(m_InfoPos.X + 4, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(m_InfoPos.X + 56, m_InfoPos.Y + 20);
#endif
            m_Info[1].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1));
            break;
        case 2:
#ifdef VERSION_JP
            m_Info[0].SetDrawPos(m_InfoPos.X - 8, m_InfoPos.Y + 10);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
#elif defined(VERSION_KR)
            m_Info[0].SetDrawPos(m_InfoPos.X + 15, m_InfoPos.Y + 10);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_FRENCH || LANGUAGE == LANGUAGE_GERMAN
            m_Info[0].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0), 2)) / 2, m_InfoPos.Y);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
            m_Info[1].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1), 2)) / 2, m_InfoPos.Y + 20);
            m_Info[1].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1));
#else
            m_Info[0].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0), 2)) / 2, m_InfoPos.Y + 10);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
#endif
#else
            m_Info[0].SetDrawPos(m_InfoPos.X - 10, m_InfoPos.Y + 10);
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
#endif
            break;
        case 3:
#ifdef VERSION_JP
            m_Info[0].SetDrawPos(m_InfoPos.X - 40, m_InfoPos.Y);
#elif defined(VERSION_KR)
            m_Info[0].SetDrawPos(m_InfoPos.X + 20, m_InfoPos.Y);
#elif defined(VERSION_PAL)
            m_Info[0].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0), 2)) / 2, m_InfoPos.Y);
#else
            m_Info[0].SetDrawPos(m_InfoPos.X + 12, m_InfoPos.Y);
#endif
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
#ifdef VERSION_PAL
            m_Info[1].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1), 2)) / 2, m_InfoPos.Y + 20);
#elif defined(VERSION_US)
            m_Info[1].SetDrawPos(m_InfoPos.X - 18, m_InfoPos.Y + 20);
#else
            m_Info[1].SetDrawPos(m_InfoPos.X - 20, m_InfoPos.Y + 20);
#endif
            m_Info[1].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1));
            break;
        case 4:
#ifdef VERSION_JP
            m_Info[0].SetDrawPos(m_InfoPos.X, m_InfoPos.Y);
#elif defined(VERSION_KR)
            m_Info[0].SetDrawPos(m_InfoPos.X + 25, m_InfoPos.Y);
#elif defined(VERSION_PAL)
            m_Info[0].SetDrawPos(infoX + (infoW - ccKanjiStrWidth(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0), 2)) / 2, m_InfoPos.Y + 10);
#else
            m_Info[0].SetDrawPos(m_InfoPos.X + 10, m_InfoPos.Y + 10);
#endif
            m_Info[0].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 0));
#ifdef VERSION_JP
            m_Info[1].SetDrawPos(m_InfoPos.X + 32, m_InfoPos.Y + 20);
            m_Info[1].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1));
#elif defined(VERSION_KR)
            m_Info[1].SetDrawPos(m_InfoPos.X + 55, m_InfoPos.Y + 20);
            m_Info[1].Disp(ccKanjiStrSeparate(InfoMsg[m_InfoCount], 1));
#endif
            break;
        }
        break;
    }

#ifdef VERSION_PAL
    if (MenuFlg) {
        m_menu->SetDrawPos(m_ModePos.X, m_ModePos.Y);
        if (m_NowMode == 2) {
            m_menu->Disp(LOCALIZED("#G   ABC#W       Symbols",
                                   "#G   ABC#W       Symboles",
                                   "#G   ABC#W       Symbole",
                                   "#G   ABC#W       Simboli",
                                   "#G   ABC#W       Símbolos"));
        }
        else {
            m_menu->Disp(LOCALIZED("#W   ABC#G       Symbols",
                                   "#W   ABC#G       Symboles",
                                   "#W   ABC#G       Symbole",
                                   "#W   ABC#G       Simboli",
                                   "#W   ABC#G       Símbolos"));
        }
    }
#elif defined(VERSION_JP) || defined(VERSION_KR)
    if (MenuFlg) {
        strcpy(tmp, ModeBlock[m_NowMode]);
        m_menu->SetDrawPos(m_ModePos.X, m_ModePos.Y);
        m_menu->Disp(tmp);
    }
#endif

    if (EntEndFlg) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        strcpy(EntEndList, MenuBlock[m_CurAct]);
#else
        strcpy(EntEndList, MenuBlockE[m_CurAct]);
#endif
        m_EnterEnd->SetDrawPos(m_EnterEndPos.X, m_EnterEndPos.Y);
        m_EnterEnd->Disp(EntEndList);
#ifdef VERSION_JP
        switch (m_CurAct) {
        case 1:
            m_DispCurPos.X = m_EnterEndPos.X - 20;
            m_DispCurPos.Y = m_EnterEndPos.Y - 8;
            break;
        case 2:
            m_DispCurPos.X = m_EnterEndPos.X + 92;
            m_DispCurPos.Y = m_EnterEndPos.Y - 8;
            break;
        case 3:
            m_DispCurPos.X = m_EnterEndPos.X + 231;
            m_DispCurPos.Y = m_EnterEndPos.Y - 8;
            break;
        }
#elif defined(VERSION_KR)
        switch (m_CurAct) {
        case 1:
            m_DispCurPos.X = m_EnterEndPos.X - 24;
            m_DispCurPos.Y = m_EnterEndPos.Y - 20;
            break;
        case 2:
            m_DispCurPos.X = m_EnterEndPos.X + 88;
            m_DispCurPos.Y = m_EnterEndPos.Y - 20;
            break;
        case 3:
            m_DispCurPos.X = m_EnterEndPos.X + 192;
            m_DispCurPos.Y = m_EnterEndPos.Y - 20;
            break;
        }
#elif defined(VERSION_PAL)
        if (m_CurAct > 0 && m_CurAct < 5) {
            m_DispCurPos.X = MenuCenter(m_CurAct - 1);
            m_DispCurPos.Y = m_EnterEndPos.Y - 16;
        }
#else
        switch (m_CurAct) {
        case 1:
            m_DispCurPos.X = m_EnterEndPos.X - 26;
            m_DispCurPos.Y = m_EnterEndPos.Y - 16;
            break;
        case 2:
            m_DispCurPos.X = m_EnterEndPos.X + 82;
            m_DispCurPos.Y = m_EnterEndPos.Y - 16;
            break;
        case 3:
            m_DispCurPos.X = m_EnterEndPos.X + 200;
            m_DispCurPos.Y = m_EnterEndPos.Y - 16;
            break;
        }
#endif
    }

    if (MsgFlg) {
        if (m_Err != 0) {
            m_Info[0].SetDrawPos(m_MsgInfoPos.X + 7, m_MsgInfoPos.Y);
            m_Info[1].SetDrawPos(m_MsgInfoPos.X + 7, m_MsgInfoPos.Y + 20);
            switch (m_Err) {
            case 1:
                m_Info[0].Disp(ccKanjiStrSeparate(StrMsg[3], 0));
                break;
            case 2:
                m_Info[0].Disp(ccKanjiStrSeparate(StrMsg[3], 1));
                break;
            case 3:
                m_Info[0].Disp(ccKanjiStrSeparate(StrMsg[3], 2));
                m_Info[1].Disp(ccKanjiStrSeparate(StrMsg[3], 3));
                break;
            }
        }
        else {
            switch (m_CurAct) {
            case 1:
                m_Info[0].SetDrawPos(m_MsgInfoPos.X + 7, m_MsgInfoPos.Y);
                m_Info[0].Disp(ResetMsg[m_NameAct]);
                break;
            case 2:
                m_Info[0].SetDrawPos(m_MsgInfoPos.X + 7, m_MsgInfoPos.Y);
                m_Info[0].Disp(STR_ALLNAME_RESET);
                break;
#ifdef VERSION_PAL
            case 4:
                m_Info[0].SetDrawPos(m_MsgInfoPos.X + 7, m_MsgInfoPos.Y);
                m_Info[0].Disp(STR_ENTER2);
                break;
#endif
            case 3:
                m_Info[0].SetDrawPos(m_MsgInfoPos.X + 7, m_MsgInfoPos.Y);
#ifdef VERSION_PAL
                m_Info[0].Disp(LOCALIZED("Delete the last character",
                                         "Effacer la dernière lettre",
                                         "Letzten Buchstaben löschen",
                                         "Cancella l'ultimo carattere",
                                         "Suprimir el último caracter"));
#else
                m_Info[0].Disp(STR_ENTER2);
#endif
                break;
            default:
                m_Info[0].SetDrawPos(m_MsgInfoPos.X + 7, m_MsgInfoPos.Y);
                m_Info[0].Disp(ccKanjiStrSeparate(StrMsg[m_NameAct], 0));
                m_Info[1].SetDrawPos(m_MsgInfoPos.X + 7, m_MsgInfoPos.Y + 20);
                m_Info[1].Disp(ccKanjiStrSeparate(StrMsg[m_NameAct], 1));
                break;
            }
        }
    }

    if (AffName) {
        switch (m_NameAct) {
        case 0:
        case 1:
            break;
        case 2:
            m_RealName[0].SetDrawPos(m_NameInfoPos.X, m_NameInfoPos.Y + 20);
            m_RealName[0].Disp(m_EntryName);
            m_RealName[1].SetDrawPos(m_NameInfoPos.X, m_NameInfoPos.Y + 70);
            m_RealName[1].Disp(m_EntryGameName);
            break;
        }
    }

    if (NameFlg) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        m_NamePrev[0].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y);
        m_NamePrev[0].Disp(ccKanjiStrSeparate(NameInfoBlock[m_NameAct], 0));
        m_NamePrev[1].SetDrawPos(m_NamePrevPos.X + 100, m_NamePrevPos.Y);
#else
        m_NamePrev[1].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y);
#endif
        m_NamePrev[1].Disp(ccKanjiStrSeparate(NameInfoBlock[m_NameAct], 1));
        m_NamePrev[2].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 45);
        m_NamePrev[2].Disp(ccKanjiStrSeparate(NameInfoBlock[m_NameAct], 2));
        switch (m_NameAct) {
        case 0:
#if defined(VERSION_JP) || defined(VERSION_KR)
            m_NamePrev[3].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 20);
            m_NamePrev[3].Disp(m_TempName);
            m_NamePrev[4].SetDrawPos(m_NamePrevPos.X + 100, m_NamePrevPos.Y + 20);
#else
            m_NamePrev[4].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 20);
#endif
            m_NamePrev[4].Disp(m_SurName);
            m_NamePrev[5].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 60);
            m_NamePrev[5].Disp(m_GameName);
            return;
        case 1:
#if defined(VERSION_JP) || defined(VERSION_KR)
            m_NamePrev[3].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 20);
            m_NamePrev[3].Disp(m_MyName);
            m_NamePrev[4].SetDrawPos(m_NamePrevPos.X + 100, m_NamePrevPos.Y + 20);
#else
            m_NamePrev[4].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 20);
#endif
            m_NamePrev[4].Disp(m_TempName);
            m_NamePrev[5].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 60);
            m_NamePrev[5].Disp(m_GameName);
            return;
        case 2:
#if defined(VERSION_JP) || defined(VERSION_KR)
            m_NamePrev[3].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 20);
            m_NamePrev[3].Disp(m_MyName);
            m_NamePrev[4].SetDrawPos(m_NamePrevPos.X + 100, m_NamePrevPos.Y + 20);
#else
            m_NamePrev[4].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 20);
#endif
            m_NamePrev[4].Disp(m_SurName);
            m_NamePrev[5].SetDrawPos(m_NamePrevPos.X, m_NamePrevPos.Y + 60);
            m_NamePrev[5].Disp(m_TempName);
            break;
        }
    }
}

void NameEntry_Control::DrawCur()
{
    if (m_WinAct == 1) {
        if (m_KanjiFlg == 0) {
            m_DispCurPos.X += 20.0f;
            m_DispCurPos.Y += 20.0f;
        }
        else {
            m_DispCurPos.Y += 20.0f;
        }

#ifdef VERSION_JP
        m_Windows->DispSelectCursol(m_DispCurPos.X, m_DispCurPos.Y, 1, 1, m_Transparency, 1);
        m_Windows->SendPacket();
#else
        if (m_Transparency) {
            m_Windows->DispSelectCursol(m_DispCurPos.X, m_DispCurPos.Y, 1, 1, m_Transparency, 1);
            m_Windows->SendPacket();
        }
#endif
    }
}

#ifdef VERSION_US
inline int NameCount(NameEntry_Control* entry, char* name)
#else
static inline int NameCount(NameEntry_Control* entry, char* name)
#endif
{
    int num;
    char* cbuf;

    num = 0;
#ifdef VERSION_JP
    cbuf = strstr(name, "＿");
#elif defined(VERSION_KR)
    cbuf = strstr(name, "―");
#else
    cbuf = strstr(name, "_");
#endif
    if (cbuf) {
        num = strlen(cbuf);
    }

#if defined(VERSION_JP) || defined(VERSION_KR)
    if (num) {
        num /= 2;
    }
#endif

    num = entry->m_StrMaxNum - num;
    return num;
}

void NameEntry_Control::JudgmentProcess()
{
    int ErrFlg;
    NameBuf TempName;
    int num;
    ErrFlg = 0;

    switch (m_CurAct) {
    case 2:

        if (m_SW == 1) {
            switch (m_NameAct) {
            case 0:
                m_Err = 2;
                break;
            case 1:

#if defined(VERSION_JP) || defined(VERSION_KR)
                m_TempMainAct = m_MainAct;
                m_TmpWinAct = m_WinAct;
                m_TmpNowMode = m_NowMode;
                m_SW = 0;
                strcpy(m_TempName, m_MyName);
                if (m_Play_Lock == 0) {
                    m_Tlans_Act = 3;
                    m_Play_Lock = 2;
                }
#else
                m_Err = 2;
#endif

                break;
            case 2:

                m_TempMainAct = m_MainAct;
                m_TmpWinAct = m_WinAct;
                m_TmpNowMode = m_NowMode;
                m_SW = 0;
                strcpy(m_TempName, m_SurName);
                if (m_Play_Lock == 0) {
                    m_Tlans_Act = 3;
                    m_Play_Lock = 2;
                }
                break;
            }
        }

        break;
#ifdef VERSION_PAL
    case 4:
#else
    case 3:
#endif

        if (m_SW == 1) {
            if (m_NameNum > 0) {
                switch (m_NameAct) {
#if defined(VERSION_JP) || defined(VERSION_KR)
                case 0:
                    num = NameCount(this, m_MyName);
                    strncpy(TempName, m_MyName, num * 2);
                    break;
#endif
                case 1:
                    num = NameCount(this, m_SurName);
#if defined(VERSION_JP) || defined(VERSION_KR)
                    strncpy(TempName, m_SurName, num * 2);
#else
                    strncpy(TempName, m_SurName, num);
#endif
                    break;
                case 2:

                    num = NameCount(this, m_GameName);
#if defined(VERSION_JP) || defined(VERSION_KR)
                    strncpy(TempName, m_GameName, num * 2);
#else
                    strncpy(TempName, m_GameName, num);
#endif
                    break;
                }

#if defined(VERSION_JP) || defined(VERSION_KR)
                TempName[num * 2] = 0;
#else
                TempName[num] = 0;
#endif

                ErrFlg = CheckName(&TempName, m_NameAct);

                if (ErrFlg == 2) {
                    ErrFlg = 0;
                    m_Err = 1;
                }
                else if (ErrFlg != 1) {
                    m_TempMainAct = m_MainAct;
                    m_TmpWinAct = m_WinAct;
                    m_TmpNowMode = m_NowMode;
                    m_SW = 0;

                    if (m_Play_Lock == 0) {
                        if (m_NameAct == 2) {
                            m_Tlans_Act = 1;
                        }
                        else {
                            m_Tlans_Act = 3;
                        }
                        m_Play_Lock = 1;
                    }
                }
            }
            else {
                m_Err = 1;
            }
        }
        break;
    }

    if (ErrFlg) {
        m_Err = 3;
    }

    if (m_Play_Lock == 1 && m_Tlans_Act == 3) {
        if (m_Q_Act == 0) {
            m_MainAct = ACT_SET_NAME_ONE;
        }
        if (m_Q_Act == 1) {
            m_MainAct = ACT_SET_NAME_TWO;
        }
        if (m_Q_Act == 2) {
            m_MainAct = ACT_SET_NAME_THREE;
        }
        m_Play_Lock = 0;
    }

    if (m_Play_Lock == 2 && m_Tlans_Act == 3) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        if (m_Q_Act == 1) {
            m_NameAct = 0;
            m_Q_Act = 0;

#ifdef VERSION_KR
            m_StrMaxNum = 4;
#endif

            m_Windows->InitCursol(0);
            m_CurAct = 0;
            InitCurXY(m_CurPos);
            m_NameNum = NameCount(this, m_MyName);
            m_MainAct = m_TempMainAct;
            m_WinAct = m_TmpWinAct;
            m_NowMode = m_TmpNowMode;
        }
#endif
        if (m_Q_Act == 2) {
#ifdef VERSION_JP
            m_StrMaxNum = 4;
#elif defined(VERSION_KR)
            m_NameAct = 1;
            m_Q_Act = 1;

            m_StrMaxNum = 4;
#else
            m_NameAct = 1;
            m_Q_Act = 1;

            m_StrMaxNum = 18;
#endif

            m_Windows->InitCursol(0);
            m_CurAct = 0;
            InitCurXY(m_CurPos);
#ifndef VERSION_JP
            m_NameNum = NameCount(this, m_SurName);
#endif
            m_MainAct = m_TempMainAct;
            m_WinAct = m_TmpWinAct;
            m_NowMode = m_TmpNowMode;
#ifdef VERSION_JP
            m_NameAct = 1;
            m_Q_Act = 1;
            m_NameNum = NameCount(this, m_SurName);
#endif
        }

        switch (m_NowMode) {
        case 0:
#ifdef VERSION_KR
            SetHangul();
            break;
        case 4:
#endif
            SetHira();
            break;
#ifdef VERSION_KR
        case 5:
#else
        case 1:
#endif

            SetKana();
            break;
#ifdef VERSION_KR
        case 1:
#else
        case 2:
#endif

            SetEigo();
            break;
#ifdef VERSION_KR
        case 2:
#elif defined(VERSION_PAL)
        case 3:

            SetLatin();
            break;
        case 4:
#else
        case 3:
#endif

            SetKigou();
            break;
#ifdef VERSION_KR
        case 6:
#elif defined(VERSION_PAL)
        case 5:
#else
        case 4:
#endif

            SetKanji();
            break;
        }
        m_Play_Lock = 0;
    }
}

int NameEntry_Control::CheckName(NameBuf* TmpName, int NameAct)
{
#ifdef VERSION_KR
    char* List[136] = {
        "미아", "오르카", "마로", "산쥬로", "뉴크우사기마루", "발뭉크", "문스톤", "피로시",
        "와이즈맨", "엘크", "나츠메", "레이첼", "가르데니아", "테라시마료우코", "블랙로즈", "미스터럴",
        "헬바", "츠카사", "스바루", "소라", "료스", "아우라", "윙", "마키",
        "ＮＯＶＡ", "사치코", "니자", "헤비", "벤케이", "하야테", "ＴＡＳＫ", "히나타",
        "Ａ－길", "크레마", "그리도", "쿠에스", "고양이좋아", "교쿠로", "오스기", "ＡＣＥＲＯＬＡ",
        "보르시치", "Ｍ－７８", "유기", "니쥬카타", "히라미", "헤나고", "ＢＩＧ", "유지",
        "시마", "코지", "크레스트", "마유노스케", "무츠키", "오보로츠키요", "스즈", "코자크경관",
        "아류", "알파이치고로", "아리시아", "스테아", "프레아", "프루", "테리아", "왓플",
        "시안", "펜더", "유타", "안리", "베노와", "존", "미치노", "티무",
        "에다지마", "슬레이어", "아페이론", "봅", "에릭", "린다", "맥", "헤릴",
        "모에리", "메리아", "유노레", "모건", "니스", "사사키", "Ｑ", "메론",
        "정의", "평화", "ＡＮＮＥ", "베이트", "캐서린", "딕", "타르타르가", "쿠루후후",
        "스피리타스", "시아", "도린", "스컹크", "진", "프레아드", "세라턴", "츠쿠네",
        "마티니", "안쵸비", "반체타", "２１１２", "상츄", "비아", "빈", "마리건",
        "카즈", "지크", "츠토무", "토오루", "키다", "아카이", "아오야마", "히기노스（♂）",
        "ＰＩＮＡ（♀）", "아쿠아마린", "타로", "지로", "하나코", "ＪＪ", "시스템관리자", "츠카사",
        "미미루", "베어", "스바루", "크림", "은한", "ＢＴ", "소라", "Ａ－２０",
    };
#elif defined(VERSION_PAL)
    char* List[24] = {
        "mia",      "orca",          "marlo",     "sanjuro", "nukeusagimaru", "balmung", "moonstone",         "piros", LOCALIZED("wiseman", "le sage", "wiseman", "saggio", "hombre sabio"),  LOCALIZED("elk", "elan", "elk", "elk", "elk"),     "natsume", "rachel",
        "gardenia", "terajimaryoko", LOCALIZED("blackrose", "rose noire", "blackrose", "blackrose", "blackrose"), "mistral", "helba",         "lios",    "bandai@uchiyamada", "linda", "tartarga", "tsukasa", "subaru",  "sora",
    };
#elif defined(VERSION_US)
    char* List[21] = {
        "mia",      "orca",          "marlo",     "sanjuro", "nukeusagimaru", "balmung", "moonstone",         "piros", "wiseman",  "elk", "natsume", "rachel",
        "gardenia", "terajimaryoko", "blackrose", "mistral", "helba",         "lios",    "bandai@uchiyamada", "linda", "tartarga",
    };
#endif
    int n;
#ifdef VERSION_JP
    char ch[3] = "";
    char cbuf[3];
    char name[18];
    strcpy(name, "\0");
    char* List[22] = {
        "ミア", // mia
        "オルカ", // orca
        "マーロー", // marlo
        "砂嵐三十郎", // sanjuro
        "ニューク兎丸", // nuke usagimaru
        "バルムンク", // balmung
        "月長石", // moonstone
        "ぴろし", // piros
        "ワイズマン", // wiseman
        "エルク", // elk
        "なつめ", // natsume
        "レイチェル", // rachel
        "ガルデニア", // gardenia
        "寺島良子", // ryoko terajima
        "ブラックローズ", // blackrose
        "ミストラル", // mistral
        "ヘルバ", // helba
        "サイバーコネクト", // cyberconnect
        "リョース", // lios
        "バンダイ＠内山田", // bandai@uchiyamada
        "リンダ", // linda
        "タルタルガ", // tartarga
    };
    NameBuf J_buf;

    strcpy(J_buf, *TmpName);

    for (n = 0; n < (int)sizeof(J_buf); n += 2) {
        cbuf[0] = J_buf[n];
        cbuf[1] = J_buf[n + 1];
        cbuf[2] = 0;
        if (cbuf[0] == 0) {
            break;
        }
        // Skip spaces
        if (strcmp(cbuf, "　") != 0) {
            strcat(name, cbuf);
        }
    }
#elif defined(VERSION_KR)
    NameBuf name;
    char cbuf[3];
    NameBuf J_buf;

    name[0] = 0;
    strcpy(J_buf, *TmpName);

    for (n = 0; n < 18; n += 2) {
        cbuf[0] = J_buf[n];
        cbuf[1] = J_buf[n + 1];
        cbuf[2] = 0;
        if (cbuf[0] == 0) {
            break;
        }
        if (strcmp(cbuf, "　") != 0) {
            strcat(name, cbuf);
        }
    }
#else
    int i;
    NameBuf name;
    NameBuf J_buf;

    strcpy(J_buf, *TmpName);
    strlwr(J_buf);
    name[0] = 0;

    for (n = i = 0; n < sizeof(name) - 1; n++) {
        if (J_buf[n] == 0) {
            break;
        }
        if (J_buf[n] != ' ') {
            name[i++] = J_buf[n];
        }
    }
    name[i] = 0;
#endif

    if (name[0] == 0) {
        return 2;
    }

    if (NameAct == 2) {
#ifdef VERSION_JP
        for (n = 0; n < 22; n++) {
            if (strcmp(name, List[n]) == 0) {
                return 1;
            }
        }
#elif defined(VERSION_KR)
        for (n = 0; n < 136; n++) {
            if (strcmp(name, List[n]) == 0) {
                return 1;
            }
        }
#elif defined(VERSION_PAL)
        for (n = 0; n < 24; n++) {
            if (strcmp(name, List[n]) == 0) {
                return 1;
            }
        }
#else
        for (n = 0; n < 21; n++) {
            if (strcmp(name, List[n]) == 0) {
                return 1;
            }
        }
#endif
    }
    return 0;
}

void NameEntry_Control::SetBufBlock()
{
#ifdef VERSION_KR
    int pointX;
#endif
    switch (m_MainAct) {
#ifdef VERSION_KR
    case ACT_PLAY_HANGUL:
        if (m_CurPos.X >= 6) {
            m_NO = m_CurPos.Y + 5;
        }
        else {
            m_NO = m_CurPos.Y;
        }
        ARRAY_ASSIGN(m_Blockbuf[0], HangulBlock[m_NO]);
        if (m_CurAct == 0) {
            pointX = m_CurPos.X;
            if (pointX >= 6) {
                pointX -= 6;
            }
            CutInBlock(m_Blockbuf[0], pointX);
        }
        break;
#endif
    case ACT_PLAY_HIRA:
        m_NO = m_CurPos.Y + (m_CurPos.X / 5) * 5 + (m_CurPos.X / 5);
        ARRAY_ASSIGN(m_Blockbuf[0], HiraBlock[m_NO]);

        if (m_CurAct == 0) {
            CutInBlock(m_Blockbuf[0], m_CurPos.X % 5);
        }
        break;

    case ACT_PLAY_KANA:
        m_NO = m_CurPos.Y + (m_CurPos.X / 5) * 5 + (m_CurPos.X / 5);
        ARRAY_ASSIGN(m_Blockbuf[0], KanaBlock[m_NO]);
        if (m_CurAct == 0) {
            CutInBlock(m_Blockbuf[0], m_CurPos.X % 5);
        }
        break;

    case ACT_PLAY_EIGO:
        m_NO = m_CurPos.X / 5 + m_CurPos.Y * 3;
        ARRAY_ASSIGN(m_Blockbuf[0], EigoBlock[m_NO]);
        if (m_CurAct == 0) {
            CutInBlock(m_Blockbuf[0], m_CurPos.X % 5);
        }
        break;

#ifdef VERSION_PAL
    case ACT_PLAY_LATIN:
        m_NO = m_CurPos.X / 5 + m_CurPos.Y * 3;
        ARRAY_ASSIGN(m_Blockbuf[0], LatinBlock[m_NO]);
        if (m_CurAct == 0) {
            CutInBlock(m_Blockbuf[0], m_CurPos.X % 5);
        }
        break;
#endif

    case ACT_PLAY_KIGOU:
        m_NO = m_CurPos.X / 5 + m_CurPos.Y * 3;
        ARRAY_ASSIGN(m_Blockbuf[0], KigouBlock[m_NO]);
        if (m_CurAct == 0) {
            CutInBlock(m_Blockbuf[0], m_CurPos.X % 5);
        }
        break;

    case ACT_PLAY_KANJI:
        if (m_KanjiFlg == 0) {
            m_NO = m_CurPos.Y + (m_CurPos.X / 5) * 5;
            ARRAY_ASSIGN(m_Blockbuf[0], KanjiBlock[m_NO]);
            if (m_CurAct == 0) {
                CutInBlock(m_Blockbuf[0], m_CurPos.X % 5);
            }
        }
        else {
            m_NO = m_CurPos.Y;
            ARRAY_ASSIGN(m_Blockbuf_L[0], KanjiCodeBlock[m_NO]);
            if (m_CurAct == 0) {
                CutInBlock(m_Blockbuf_L[0], m_CurPos.X);
            }
        }
        break;
    }
}

void NameEntry_Control::CutInBlock(char* cblk, int point)
{
    int n;
    int res;
    char cbuf[3];
    char set[3] = "";
    char* torken;
    NameBlockL dummy;
    NameBlockL bufBlock;
    strcpy(set, "#G");
    strcpy(dummy, cblk);

    for (n = point * 2; n < m_dat->Wid; n += 2) {
        dummy[n] = 0;
        dummy[n + 1] = 0;
    }

    cbuf[0] = cblk[point * 2];
    cbuf[1] = cblk[point * 2 + 1];
    cbuf[2] = 0;

    strcpy(m_cbuf, cbuf);

#ifdef VERSION_PAL
    res = strcmp(cbuf, "  ");
#elif defined(VERSION_US)
    res = strcmp(cbuf, "\x81\x40");
#else
    res = strcmp(cbuf, "　");
#endif

    if (m_dat->NullFlg) {
        if (res == 0) {
#ifdef VERSION_PAL
            strcpy(cbuf, "  ");
#elif defined(VERSION_US)
            strcpy(cbuf, "\x81\xA1");
#else
            strcpy(cbuf, "■");
#endif
        }
        if (res == 0 && m_dat->ResetFlg && m_SW == 1) {
            m_SW = 0;
        }
    }

    else if (res == 0) {
        m_SW = 0;
    }

    torken = cblk + point * 2 + 2;

    strcpy(bufBlock, torken);
    sprintf(cblk, "%s%s%s#W%s", dummy, set, cbuf, bufBlock);
}

NameEntry_Control::NameEntry_Control()
{
#ifdef VERSION_KR
    m_HangulCode.Init();
#endif
    Init();
}

NameEntry_Control::~NameEntry_Control()
{
    Delete();
}

void NameEntry_Control::Init()
{
    int n;

    m_hi = 20;
    m_NO = 0;
    m_Pushflg = 0;
    m_Pushcnt = 0;
#if defined(VERSION_US) || defined(VERSION_PAL)
    m_RepeatCount = GAME_FRAMES(30);

    m_NowMode = 2;
    m_NameAct = 1;
    m_Q_Act = 1;
    m_StrMaxNum = 18;
#else
    m_RepeatCount = 30;

    m_NowMode = 0;
    m_NameAct = 0;
    m_Q_Act = 0;
    m_StrMaxNum = 4;
#endif

    m_WinAct = 0;
#ifdef VERSION_PAL
    m_CurAct = 6;
#else
    m_CurAct = 5;
#endif
    m_ChangeFLg = 1;
    m_winFlg = 1;
    m_List = 0;
    m_NameNum = 0;
    m_dialog = 0;
    m_InfoCount = 0;
    m_Play_Lock = 0;
    m_ALL_Lock = 1;
    m_Move_Lock = 0;
    m_Err = 0;
    m_TimeCount = 0;
    m_switch = 1;
    SetALLPos();

    strcpy(m_MyName, "\0");
    strcpy(m_SurName, "\0");
    strcpy(m_GameName, "\0");
    strcpy(m_TempName, "\0");
    strcpy(m_TrueName, "\0");
    strcpy(m_TrueGameName, "\0");

#ifdef VERSION_JP
    strcpy(m_MyName, "＿＿＿＿");
    strcpy(m_SurName, "＿＿＿＿");
    // Kite
    strcpy(m_GameName, "カイト＿＿＿＿＿");
    m_NameNum = NameCount(this, m_MyName);
#elif defined(VERSION_KR)
    strcpy(m_MyName, "――――");
    strcpy(m_SurName, "――――");
    // Kite
    strcpy(m_GameName, "카이트―――――");
    m_NameNum = NameCount(this, m_MyName);
#elif defined(VERSION_PAL)
    FillName(m_MyName, 7);
    FillName(m_SurName, 18);
    FillName(m_GameName, LOCALIZED("Kite", "Kite", "Drachen", "Kite", "Kite"), 14);
    m_NowMode = 2;
    m_NameNum = NameCount(this, m_SurName);
#else
    FillName(m_MyName, 7);
    FillName(m_SurName, 18);
    FillName(m_GameName, "Kite", 14);
    m_NowMode = 2;
    m_NameNum = NameCount(this, m_SurName);
#endif

    m_KanjiLayer = new ccLayer(131, 0);
    m_MainAct = ACT_SET_START_INFO_MSG;
    ReserveACT = -1;

    m_menu = new ccKanji;
    m_menu->SetDrawLayer(m_KanjiLayer);
    m_menu->SetColor(7);

    m_kanjiName = new ccKanji;
    m_kanjiName->SetDrawLayer(m_KanjiLayer);
    m_kanjiName->SetColor(7);

#if defined(VERSION_JP) || defined(VERSION_KR)
    SetKanjiType(m_kanjiName, 1);
#else
    SetKanjiType(m_kanjiName, 3);
#endif

    m_EnterEnd = new ccKanji;
    m_EnterEnd->SetDrawLayer(m_KanjiLayer);
    m_EnterEnd->SetColor(7);

    m_KanjiInfo = new ccKanji;
    m_KanjiInfo->SetDrawLayer(m_KanjiLayer);
    m_KanjiInfo->SetColor(18);
    m_KanjiInfo->ctrl &= ~0x10;

    m_Blockbuf = new NameBlock[1];
    ARRAY_ASSIGN(m_Blockbuf[0], HiraBlock[m_NO]);
    m_Blockbuf_L = new NameBlockL[1];

    m_KanjiAct = 0;
    m_KanjiFlg = 0;

    SearchPoint();

    m_RealName = new ccKanji[2];

    for (n = 0; n < 2; n++) {
        m_RealName[n].SetDrawLayer(m_KanjiLayer);
        m_RealName[n].SetColor(7);

#if defined(VERSION_JP) || defined(VERSION_KR)
        SetKanjiType(&m_RealName[n], 1);
#else
        SetKanjiType(&m_RealName[n], 3);
#endif
    }

    m_KanjiList = new ccKanji[6];
    m_BreakNum = 0;
    for (n = 0; n < 6; n++) {
        m_KanjiList[n].SetDrawLayer(m_KanjiLayer);
        m_KanjiList[n].SetColor(7);

#if defined(VERSION_JP) || defined(VERSION_KR)
        SetKanjiType(&m_KanjiList[n], 1);
#else
        SetKanjiType(&m_KanjiList[n], 3);
#endif
    }

    m_RemitLine = 6;

    m_dat = new ExtCutInData;
    m_dat->Wid = 14;
    m_dat->NullFlg = 1;
    m_dat->ResetFlg = 0;

    ccInitMenuWindow(m_KanjiLayer);
    m_Windows = new ccMenuWindow;
    m_Windows->SetPrim(300, 0);
    m_Windows->SetDrawLayer(m_KanjiLayer);
    m_Windows->SetType(1);
#ifndef VERSION_JP
    m_Windows->InitCursol(0);
#endif

    m_WinWaku = new ccMenuWindow;
    m_WinWaku->SetPrim(300, 0);
    m_WinWaku->SetDrawLayer(m_KanjiLayer);
    m_WinWaku->SetType(1);

    m_Face = new ccFacePanel(m_KanjiLayer);

    m_Info = new ccKanji[4];
    m_NameInfo = new ccKanji[4];

    for (n = 0; n < 4; n++) {
        m_Info[n].SetDrawLayer(m_KanjiLayer);
        m_Info[n].SetColor(7);

#if defined(VERSION_JP) || defined(VERSION_KR)
        SetKanjiType(&m_Info[n], 1);
#else
        SetKanjiType(&m_Info[n], 2);
#endif

        m_NameInfo[n].SetDrawLayer(m_KanjiLayer);
        m_NameInfo[n].SetColor(7);

#ifdef VERSION_KR
        SetKanjiType(&m_NameInfo[n], 1);
#elif defined(VERSION_US) || defined(VERSION_PAL)
        SetKanjiType(&m_NameInfo[n], 2);
#endif
    }

    m_List = new ccKanji[18];
    m_DamyList = new ccKanji[18];

    for (n = 0; n < 18; n++) {
        m_List[n].SetDrawLayer(m_KanjiLayer);
        m_List[n].SetColor(7);

#if defined(VERSION_JP) || defined(VERSION_KR)
        SetKanjiType(&m_List[n], 1);
#else
        SetKanjiType(&m_List[n], 3);
#endif

        m_DamyList[n].SetDrawLayer(m_KanjiLayer);
        m_DamyList[n].SetColor(7);

#if defined(VERSION_JP) || defined(VERSION_KR)
        SetKanjiType(&m_DamyList[n], 1);
#else
        SetKanjiType(&m_DamyList[n], 3);
#endif
    }

    m_NamePrev = new ccKanji[6];
    for (n = 0; n < 6; n++) {
        m_NamePrev[n].SetDrawLayer(m_KanjiLayer);
        m_NamePrev[n].SetColor(7);

        if (n > 2) {
#if defined(VERSION_JP) || defined(VERSION_KR)
            SetKanjiType(&m_NamePrev[n], 1);
#else
            SetKanjiType(&m_NamePrev[n], 3);
#endif
        }
    }

    m_Tlans_Act = 2;
    m_Transparency = 128;
    m_SubTrans = 10;
    m_winTrans = 128;

    ccPortVolSet(0, hdSynPortVol[0]);
}

void NameEntry_Control::Delete()
{
    ccDelMenuWindow();

    delete[] m_KanjiList;
    delete m_KanjiLayer;
    delete m_menu;
    delete[] m_Blockbuf;
    delete[] m_Blockbuf_L;
    delete[] m_KanjiCordNum;
    delete[] m_List;
    delete[] m_DamyList;
    delete m_dat;
    delete m_EnterEnd;
    delete[] m_NameInfo;
    delete[] m_Info;
    delete m_kanjiName;
    delete m_Windows;
    delete m_WinWaku;
    delete m_Face;
    delete[] m_ListNum;
    delete[] m_RealName;
    delete[] m_NamePrev;
    delete m_KanjiInfo;
}

#ifdef VERSION_PAL
// Measure one entry under the grid, with and without the spaces that follow it
static inline void SetMenuWidth(int no, char* item)
{
    char buf[64];
    char* end;

    strcpy(buf, item);
    end = buf + strlen(buf) - 1;
    while (*end == ' ' && end > buf) {
        end--;
    }
    end[1] = 0;

    menuW[no] = ccKanjiStrWidth(buf, 0);
    menuAdv[no] = ccKanjiStrWidth(item, 0);
}
#endif

void NameEntry_Control::SetALLPos()
{
#ifdef VERSION_PAL
    slong space;
#endif
    InitCurXY(m_NamePos);
    InitCurXY(m_ModePos);
    InitCurXY(m_CurPos);
    InitCurXY(m_ListPos);
    InitCurXY(m_EnterEndPos);

    m_InfoPos.X = 0x78;
    m_InfoPos.Y = 0xAA;

    m_ListPos.X = 0x46;
#ifdef VERSION_PAL
    m_ListPos.Y = 0x96;
#else
    m_ListPos.Y = 0x91;
#endif

    m_MsgInfoPos.X = 0x46;
    m_MsgInfoPos.Y = 0x13B;

    m_NamePos.X = 0xD4;
    m_NamePos.Y = 0x5A;

    m_ModePos.X = 0x4D;
#ifdef VERSION_JP
    m_ModePos.Y = 0x75;

    m_EnterEndPos.X = 0x6C;
    m_EnterEndPos.Y = 0x10E;
#elif defined(VERSION_KR)
    m_ModePos.Y = 0x75;

    m_EnterEndPos.X = 132;
    m_EnterEndPos.Y = 264;
#elif defined(VERSION_PAL)
    m_ModePos.Y = 0x7A;

    m_EnterEndPos.X = m_ListPos.X;

    space = ccKanjiStrWidth(" ", 0);
    menuX[0] = 44;
    SetMenuWidth(0, LOCALIZED("Default       ", "Par défaut      ", "Standard  ", "Predefinito    ", "Predet.    "));
    menuX[1] = space + (menuX[0] + menuAdv[0]);
    SetMenuWidth(1, LOCALIZED("One Back       ", "Retour      ", "Schritt zurück  ", "Indietro      ", "Uno atrás     "));
    menuX[2] = space + (menuX[1] + menuAdv[1]);
    SetMenuWidth(2, LOCALIZED("Backspace       ", "Effacer      ", "Zurücksetzen  ", "Cancella       ", "Borrar        "));
    menuX[3] = space + (menuX[2] + menuAdv[2]);
    SetMenuWidth(3, LOCALIZED("Enter", "Entrée", "Eingabe ", "Accetta", "Introducir"));

    m_EnterEndPos.Y = 0x10E;
#else
    m_ModePos.Y = 0x75;

    m_EnterEndPos.X = 0x7C;
    m_EnterEndPos.Y = 0x10E;
#endif

    m_DispCurPos.X = 0;
    m_DispCurPos.Y = 0;

    m_AffPos.X = 0x96;
    m_AffPos.Y = 0x96;

#ifdef VERSION_KR
    m_F_AffPos.X = 136;
    m_F_AffPos.Y = 0xC8;

    m_NameInfoPos.X = 136;
#else
    m_F_AffPos.X = 0x96;
    m_F_AffPos.Y = 0xC8;

    m_NameInfoPos.X = 0x96;
#endif
    m_NameInfoPos.Y = 0x32;

#ifdef VERSION_JP
    m_NamePrevPos.X = 0xFA;
    m_NamePrevPos.Y = 0xE;
#elif defined(VERSION_KR)
    m_NamePrevPos.X = 250;
    m_NamePrevPos.Y = 14;
#else
    m_NamePrevPos.X = 0xEA;
    m_NamePrevPos.Y = 0x18;
#endif

    m_KanjiInfoPos.X = 0xB9;
    m_KanjiInfoPos.Y = 0xFA;

    m_FacePos.X = 0x32;
    m_FacePos.Y = 0xE;
}

void NameEntry_Control::SearchPoint()
{
#ifdef VERSION_JP
    int n;
    int Num;
    int CutIn;

    n = 0;
    Num = 0;
    CutIn = 0;
    m_MaxLine = 0;

    for (;;) {
        if (strncmp(KanjiCodeBlock[n], "NULL", 5) == 0) {
            m_MaxLine = n;
            break;
        }
        if (strncmp(KanjiCodeBlock[n], "@Act", 4) == 0) {
            CutIn++;
            if (strncmp(KanjiCodeBlock[n], "@ActSp", 6) == 0) {
                CutIn++;
            }
        }
        n++;
    }

    m_KanjiCordNum = new int[CutIn];
    m_ListNum = new int[m_MaxLine];

    for (n = 0; n < m_MaxLine; n++) {
        if (strncmp(KanjiCodeBlock[n], "@Act", 4) == 0) {
            m_KanjiCordNum[Num] = n;
            m_ListNum[n] = Num;
            if (strncmp(KanjiCodeBlock[n], "@ActSp", 6) == 0) {
                m_KanjiCordNum[Num + 1] = n;
                m_ListNum[n + 1] = -1;
                Num++;
                n++;
            }
            Num++;
        }
        else {
            m_ListNum[n] = -1;
        }
    }
#else
    m_ListNum = 0;
    m_KanjiCordNum = 0;
#endif
}

void NameEntry_Control::InitCurXY(CUR_XY& xypos)
{
    xypos.X = 0;
    xypos.Y = 0;
}

void NameEntry_Control::ChangeACT()
{
    if (ReserveACT != -1) {
        m_MainAct = ReserveACT;
        ReserveACT = -1;
        m_ChangeFLg = 1;

        m_dat->ResetFlg = 0;
        m_CurPos.Y = 0;
        m_CurPos.X = 0;

        m_CurAct = 0;

        m_ALL_Lock = 0;
    }
}

#ifdef VERSION_KR
#pragma dont_inline on
void NameEntry_Control::ChangeMode(int mode)
{
    switch (mode) {
    case 0:
        ReserveACT = ACT_SET_HANGUL;
        break;
    case 4:
        ReserveACT = ACT_SET_HIRA;
        break;
    case 5:
        ReserveACT = ACT_SET_KANA;
        break;
    case 1:
        ReserveACT = ACT_SET_EIGO;
        break;
    case 2:
        ReserveACT = ACT_SET_KIGOU;
        break;
    case 6:
        ReserveACT = ACT_SET_KANJI;
        break;
    }
    m_ALL_Lock = 1;
}
#pragma dont_inline reset
#elif defined(VERSION_PAL)
void NameEntry_Control::ChangeMode(int mode)
{
    switch (mode) {
    case 0:
        ReserveACT = ACT_SET_HIRA;
        break;
    case 1:
        ReserveACT = ACT_SET_KANA;
        break;
    case 2:
        ReserveACT = ACT_SET_EIGO;
        break;
    case 3:
        ReserveACT = ACT_SET_LATIN;
        break;
    case 4:
        ReserveACT = ACT_SET_KIGOU;
        break;
    case 5:
        ReserveACT = ACT_SET_KANJI;
        break;
    case 6:
        break;
    }

    m_ALL_Lock = 1;
}
#endif

unsigned char NameEntry_Control::CurRepeat(unsigned int key)
{
    if (ccSys->pad[0].push & key) {
        m_Pushflg = 1;
        return 1;
    }
    if (ccSys->pad[0].unpush & key) {
#ifdef VERSION_PAL
        m_RepeatCount = 30 * 5 / 6;
#else
        m_RepeatCount = 0x1E;
#endif
        m_Pushflg = 0;
        return 0;
    }

    if (ccSys->pad[0].repeat & key) {
        m_Pushcnt += 1;
        if (m_Pushcnt == m_RepeatCount) {
#ifdef VERSION_PAL
            m_RepeatCount = 10 * 5 / 6;
#else
            m_RepeatCount = 9;
#endif
            m_Pushcnt = 2;
            return 1;
        }
    }

    return 0;
}

void NameEntry_Control::SetNameOne()
{
#ifndef VERSION_JP
    int num;
#endif

    m_dialog = 0;
#ifdef VERSION_JP
    int num = 0;
#endif

    strcpy(m_MyName, "\0");

#if defined(VERSION_JP) || defined(VERSION_KR)
    strncpy(m_MyName, m_TempName, m_NameNum * 2);
#else
    strncpy(m_MyName, m_TempName, m_NameNum);
#endif

    num = NameCount(this, m_MyName);

    strcpy(m_TrueName, m_MyName);

    m_InfoCount += 1;
    m_Windows->InitCursol(0);
    m_CurAct = 0;
    InitCurXY(m_CurPos);

    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;
    m_NameNum = num = NameCount(this, m_SurName);
    m_NameAct = 1;
    m_Q_Act = 1;
    m_NowMode = m_TmpNowMode;
    m_InfoCount = 2;

    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;

    switch (m_NowMode) {
    case 0:
#ifdef VERSION_KR
        SetHangul();
        break;
    case 4:
#endif
        SetHira();
#ifdef VERSION_KR
        break;
    case 5:
        SetKana();
        break;
    case 1:
        SetEigo();
        break;
#else
        return;

    case 1:
        SetKana();
        return;
#endif

    case 2:
#ifdef VERSION_PAL
        SetEigo();
        return;

    case 3:
        SetLatin();
        return;

    case 4:
#elif defined(VERSION_US) || defined(VERSION_JP)
        SetEigo();
        return;

    case 3:
#endif
        SetKigou();
#ifdef VERSION_KR
        break;
    case 6:
#elif defined(VERSION_PAL)
        return;

    case 5:
#else
        return;

    case 4:
#endif
        SetKanji();
#ifdef VERSION_US
        return;
#else
        break;
#endif
    }
}

void NameEntry_Control::PlayNameOne()
{
#ifdef VERSION_JP
    int num = 0;
#else
    int num;
#endif

    strcpy(m_MyName, "\0");

#if defined(VERSION_JP) || defined(VERSION_KR)
    strncpy(m_MyName, m_TempName, m_NameNum * 2);
#else
    strncpy(m_MyName, m_TempName, m_NameNum);
#endif

    num = NameCount(this, m_MyName);

    strcpy(m_TrueName, m_MyName);

    m_InfoCount += 1;
    m_Windows->InitCursol(0);
    m_CurAct = 0;
    InitCurXY(m_CurPos);

    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;
    m_NameNum = num = NameCount(this, m_SurName);
    m_NameAct = 1;
    m_Q_Act = 1;
    m_NowMode = 0;

    m_InfoCount = 2;
}

void NameEntry_Control::SetNameTwo()
{
#ifndef VERSION_JP
    int num;
#endif
    m_dialog = 0;
#ifdef VERSION_JP
    int num = 0;
#endif

    strcpy(m_SurName, "\0");

#if defined(VERSION_JP) || defined(VERSION_KR)
    strncpy(m_SurName, m_TempName, m_NameNum * 2);
#else
    strncpy(m_SurName, m_TempName, m_NameNum);
#endif

    num = NameCount(this, m_SurName);

    strcpy(m_TrueSurName, m_SurName);

    m_InfoCount += 1;
    m_Windows->InitCursol(0);
    m_CurAct = 0;
    InitCurXY(m_CurPos);

    m_InfoCount = 2;

#if defined(VERSION_JP) || defined(VERSION_KR)
    m_StrMaxNum = 8;
#else
    m_StrMaxNum = 0xE;
#endif
    m_NameNum = num = NameCount(this, m_GameName);
    m_NameAct = 2;
    m_Q_Act = 2;
    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;
    m_NowMode = m_TmpNowMode;

    switch (m_NowMode) {
    case 0:
#ifdef VERSION_KR
        SetHangul();
        break;
    case 4:
#endif
        SetHira();
#ifdef VERSION_KR
        break;
    case 5:
        SetKana();
        break;
    case 1:
        SetEigo();
        break;
#else
        return;

    case 1:
        SetKana();
        return;
#endif

    case 2:
#ifdef VERSION_PAL
        SetEigo();
        return;

    case 3:
        SetLatin();
        return;

    case 4:
#elif defined(VERSION_US) || defined(VERSION_JP)
        SetEigo();
        return;

    case 3:
#endif
        SetKigou();
#ifdef VERSION_KR
        break;
    case 6:
#elif defined(VERSION_PAL)
        return;

    case 5:
#else
        return;

    case 4:
#endif
        SetKanji();
#ifdef VERSION_US
        return;
#else
        break;
#endif
    }
}

void NameEntry_Control::PlayNameTwo()
{
#ifdef VERSION_JP
    int num = 0;
#else
    int num;
#endif

    strcpy(m_SurName, "\0");

#if defined(VERSION_JP) || defined(VERSION_KR)
    strncpy(m_SurName, m_TempName, m_NameNum * 2);
#else
    strncpy(m_SurName, m_TempName, m_NameNum);
#endif

    num = NameCount(this, m_SurName);

    strcpy(m_TrueSurName, m_SurName);

    m_InfoCount += 1;
    m_Windows->InitCursol(0);
    m_CurAct = 0;
    InitCurXY(m_CurPos);

    m_MainAct = m_TempMainAct;
    m_WinAct = m_TmpWinAct;

    m_InfoCount = 2;

#if defined(VERSION_JP) || defined(VERSION_KR)
    m_StrMaxNum = 8;
#else
    m_StrMaxNum = 0xE;
#endif
    m_NameNum = num = NameCount(this, m_GameName);
    m_NameAct = 2;
    m_Q_Act = 2;
    m_NowMode = 0;
}

void NameEntry_Control::SetNameThree()
{
#ifdef VERSION_KR
    int num;
#endif
    m_TmpWinAct = m_WinAct;
    m_MainAct = ACT_PLAY_NAME_THREE;
    m_WinAct = 3;
#ifdef VERSION_PAL
    m_CurAct = 5;
#else
    m_CurAct = 4;
#endif
    m_dialog = 0;

#ifdef VERSION_JP
    m_StrMaxNum = 4;
    strcpy(m_EntryName, "\0");
    strcpy(m_EntryName, m_TrueName);
    int num = NameCount(this, m_TrueName);
    m_EntryName[num * 2] = 0;

    strcpy(m_EntrySurName, "\0");
#elif defined(VERSION_KR)
    m_StrMaxNum = 4;
    strcpy(m_EntryName, "\0");
    strcpy(m_EntryName, m_TrueName);
    num = NameCount(this, m_TrueName);
    m_EntryName[num * 2] = 0;

    m_StrMaxNum = 4;
    strcpy(m_EntrySurName, "\0");
#else
    m_StrMaxNum = 0x12;
    strcpy(m_EntryName, m_TrueSurName);
    int num = NameCount(this, m_TrueSurName);
    m_EntryName[num] = 0;

    m_StrMaxNum = 0x12;
#endif
    strcpy(m_EntrySurName, m_TrueSurName);
    num = NameCount(this, m_TrueSurName);
#if defined(VERSION_JP) || defined(VERSION_KR)
    m_EntrySurName[num * 2] = 0;
    strcat(m_EntryName, "　");
    strcat(m_EntryName, m_EntrySurName);

    m_StrMaxNum = 8;
    strcpy(m_EntryGameName, "\0");
#else
    m_EntrySurName[num] = 0;

    m_StrMaxNum = 0xE;
#endif
    strcpy(m_EntryGameName, m_GameName);
    num = NameCount(this, m_GameName);
#if defined(VERSION_JP) || defined(VERSION_KR)
    m_EntryGameName[num * 2] = 0;
#else
    m_EntryGameName[num] = 0;
#endif
}

void NameEntry_Control::PlayNameThree()
{
    switch (m_SW) {
    case 1:
        if (m_dialog != 0) {
            m_NameFlg = 1;
        }
        else {
            m_NameFlg = -1;
        }

        m_Tlans_Act = 1;
        break;

    case -1:
        m_NameFlg = -1;
        m_Tlans_Act = 1;
        m_SW = 0;
        break;
    }

    if ((m_NameFlg != 0) && (m_Tlans_Act == 3)) {
        m_Windows->InitCursol(0);
        m_CurAct = 0;
        InitCurXY(m_CurPos);

        switch (m_NameFlg) {
        case 1:
            m_NameNum = 0;
            m_MainAct = ACT_SET_INFO_MSG;

            strcat(m_TrueGameName, m_TempName);
            return;

        case -1:
            m_MainAct = m_TempMainAct;
            m_WinAct = m_TmpWinAct;
#ifdef VERSION_PAL
            m_CurAct = 4;
#else
            m_CurAct = 3;
#endif
            break;
        }
    }
}

void NameEntry_Control::SetStartInfoMsg()
{
    m_MainAct = ACT_PLAY_START_INFO_MSG;
}

void NameEntry_Control::PlayStartInfoMsg()
{
    switch (m_SW) {
    case 1:
        m_Tlans_Act = 1;
        break;

    case -1:
        m_SW = 0;
        break;
    }

    if (m_Tlans_Act == 3) {
        m_InfoCount += 1;
    }

    if (1 < m_InfoCount) {
        m_Tlans_Act = 2;
#ifdef VERSION_KR
        m_MainAct = ACT_SET_HANGUL;
#elif defined(VERSION_PAL)
        m_MainAct = ACT_SET_EIGO;
#else
        m_MainAct = ACT_SET_HIRA;
#endif
        m_WinAct = 1;
        m_CurAct = 0;
        m_Max.X = 0xE;
        m_Max.Y = 5;
        m_Min.X = 0;
        m_Min.Y = 0;
    }
}

void NameEntry_Control::SetInfoMsg()
{
#ifdef VERSION_PAL
    m_CurAct = 6;
#else
    m_CurAct = 5;
#endif
    m_MainAct = ACT_PLAY_INFO_MSG;
    m_WinAct = 0;
}

void NameEntry_Control::PlayInfoMsg()
{
    switch (m_SW) {
    case 1:
        m_Tlans_Act = 1;
        break;

    case -1:
        m_SW = 0;
        break;
    }

    if (m_Tlans_Act == 3) {
        m_InfoCount += 1;
    }

    if (4 < m_InfoCount) {
        m_MainAct = ACT_SET_SAVE_DATA;
    }
}

#if defined(VERSION_US) || defined(VERSION_JP)
inline void NameEntry_Control::SetReserveACT()
{
    switch (m_NowMode) {
    case 0:
        ReserveACT = ACT_SET_HIRA;
        break;
    case 1:
        ReserveACT = ACT_SET_KANA;
        break;
    case 2:
        ReserveACT = ACT_SET_EIGO;
        break;
    case 3:
        ReserveACT = ACT_SET_KIGOU;
        break;
    case 4:
        ReserveACT = ACT_SET_KANJI;
        break;
    case 5:
        break;
    }

    m_ALL_Lock = 1;
}
#endif

void NameEntry_Control::SetKana()
{
    if (m_ALL_Lock != 0) {
        m_ALL_Lock = 0;
    }

    m_MainAct = ACT_PLAY_KANA;

    m_Max.X = 0xE;
    m_Max.Y = 5;
    m_Min.X = 0;
    m_Min.Y = 0;
}

void NameEntry_Control::PlayKana()
{
#ifdef VERSION_KR
    if (m_NowMode != 5) {
        ChangeMode(m_NowMode);
    }
#elif defined(VERSION_PAL)
    if (m_NowMode != 1) {
        ChangeMode(m_NowMode);
    }
#else
    if (m_NowMode != 1) {
        SetReserveACT();
    }
#endif
}

void NameEntry_Control::SetHira()
{
    m_MainAct = ACT_PLAY_HIRA;

    if (m_ALL_Lock != 0) {
        m_ALL_Lock = 0;
    }

    m_Max.X = 0xE;
    m_Max.Y = 5;
    m_Min.X = 0;
    m_Min.Y = 0;
}

void NameEntry_Control::PlayHira()
{
#ifdef VERSION_KR
    if (m_NowMode != 4) {
        ChangeMode(m_NowMode);
    }
#elif defined(VERSION_PAL)
    if (m_NowMode != 0) {
        ChangeMode(m_NowMode);
    }
#else
    if (m_NowMode != 0) {
        SetReserveACT();
    }
#endif
}

void NameEntry_Control::SetEigo()
{
    if (m_ALL_Lock != 0) {
        m_ALL_Lock = 0;
    }

    m_MainAct = ACT_PLAY_EIGO;

#ifdef VERSION_JP
    m_Max.X = 0xC;
    m_Max.Y = 4;
#elif defined(VERSION_KR)
    m_Max.X = 12;
    m_Max.Y = 4;
#else
    m_Max.X = 0xE;
    m_Max.Y = 5;
#endif
    m_Min.X = 0;
    m_Min.Y = 0;
}

void NameEntry_Control::PlayEigo()
{
#ifdef VERSION_KR
    if (m_NowMode != 1) {
        ChangeMode(m_NowMode);
    }
#elif defined(VERSION_PAL)
    if (m_NowMode != 2) {
        ChangeMode(m_NowMode);
    }
#else
    if (m_NowMode != 2) {
        SetReserveACT();
    }
#endif
}

#ifdef VERSION_PAL
void NameEntry_Control::SetLatin()
{
    if (m_ALL_Lock != 0) {
        m_ALL_Lock = 0;
    }

    m_MainAct = ACT_PLAY_LATIN;

    m_Max.X = 0xE;
    m_Max.Y = 5;
    m_Min.X = 0;
    m_Min.Y = 0;
}

void NameEntry_Control::PlayLatin()
{
    if (m_NowMode != 3) {
        ChangeMode(m_NowMode);
    }
}
#endif

void NameEntry_Control::SetKanji()
{
    if (m_ALL_Lock != 0) {
        m_ALL_Lock = 0;
    }

    m_MainAct = ACT_PLAY_KANJI;

    m_Max.X = 9;
    m_Max.Y = 4;
    m_Min.X = 0;
    m_Min.Y = 0;

    m_dat->ResetFlg = 1;
    m_ExKanjiLock = 1;
}

void NameEntry_Control::PlayKanji()
{
    switch (m_KanjiAct) {
    case 0:

        if ((m_SW == 1) && (m_NameNum < m_StrMaxNum) && (m_CurAct == 0)) {
            SubSetKanji(0);
        }
        break;
    case 1:

        if (m_SW != 0) {
            SubSetKanji(1);
        }
        break;
    }

#ifdef VERSION_KR
    if (m_NowMode != 6) {
        if (m_KanjiAct != 0) {
            SubSetKanji(1);
        }
        ChangeMode(m_NowMode);
    }
#elif defined(VERSION_PAL)
    if (m_NowMode != 5) {
        if (m_KanjiAct != 0) {
            SubSetKanji(1);
        }
        ChangeMode(m_NowMode);
    }
#else
    if (m_NowMode != 4) {
        if (m_KanjiAct != 0) {
            SubSetKanji(1);
        }
        SetReserveACT();
    }
#endif
}

void NameEntry_Control::SubSetKanji(int mode)
{
    int num;

    switch (mode) {
    case 0:
        m_ExKanjiLock = 0;
        m_KanjiFlg = 1;
        m_KanjiAct = 1;
        m_Max.X = 16;
        m_Max.Y = m_MaxLine - 1;
        m_Min.X = 0;
        m_Min.Y = 1;
        m_tempCur = m_CurPos;

        num = (m_CurPos.X % 5) + m_CurPos.Y * 5 + (m_CurPos.X / 5) * 25;
        m_CurPos.Y = m_KanjiCordNum[num];
        m_CurPos.X = 0;

        if (m_CurPos.Y == 0) {
            m_dat->Wid = 38;
        }

        m_dat->Wid = 38;
        m_dat->NullFlg = 0;
        m_RemitLine = 0;
        m_DispMax.Y = 5;
        m_DispMax.X = 17;

        m_BreakNum = m_CurPos.Y;
        if (m_BreakNum < 0) {
            m_BreakNum = 0;
        }

        m_CurPos.Y++;

        while (m_MaxLine < m_BreakNum + 6) {
            m_BreakNum--;
        }

        return;

    case 1:
        m_KanjiFlg = 0;
        m_CurPos = m_tempCur;
        m_KanjiAct = 0;
        m_Max.X = 9;
        m_Max.Y = 4;
        m_Min.X = 0;
        m_Min.Y = 0;

        m_dat->Wid = 14;
        m_dat->NullFlg = 1;

        m_RemitLine = 6;

        m_ExKanjiLock = 1;
#ifdef VERSION_US
        return;
#else
        break;
#endif
    }
}

void NameEntry_Control::SetKigou()
{
    if (m_ALL_Lock != 0) {
        m_ALL_Lock = 0;
    }

    m_MainAct = ACT_PLAY_KIGOU;

#ifdef VERSION_KR
    m_Max.X = 14;
#else
    m_Max.X = 0xC;
#endif
    m_Max.Y = 4;
    m_Min.X = 0;
    m_Min.Y = 0;
}

void NameEntry_Control::PlayKigou()
{
#ifdef VERSION_KR
    if (m_NowMode != 2) {
        ChangeMode(m_NowMode);
    }
#elif defined(VERSION_PAL)
    if (m_NowMode != 4) {
        ChangeMode(m_NowMode);
    }
#else
    if (m_NowMode != 3) {
        SetReserveACT();
    }
#endif
}

#ifdef VERSION_KR
void NameEntry_Control::SetHangul()
{
    m_MainAct = ACT_PLAY_HANGUL;

    if (m_ALL_Lock != 0) {
        m_ALL_Lock = 0;
    }

    m_Max.X = 10;
    m_Max.Y = 4;
    m_Min.X = 0;
    m_Min.Y = 0;
}

void NameEntry_Control::PlayHangul()
{
    if (m_NowMode != 0) {
        ChangeMode(m_NowMode);
    }
}

void NameEntry_Control::SubSetHangul()
{
    unsigned short code;
    int curPos;
    char* blk;
    char* lst;

    m_SW = 0;
    Cur_SW = 0;
    m_XY = 0;
    if (m_Play_Lock == 1) {
        return;
    }
    if (m_Move_Lock == 1) {
        return;
    }
    if (m_Tlans_Act != 0) {
        return;
    }

    if (CurRepeat(0x800)) {
        m_CurPos.Y = m_Max.Y;
        m_CurAct = 3;
        ccSeOn(6);
    }
    else {
        switch (m_CurAct) {
        case 0:
            if (CurRepeat(0x1000)) {
                m_CurPos.Y--;
                m_XY = -1;
                Cur_SW = 1;
                m_Err = 0;
                ccSeOn(6);
            }

            else if (CurRepeat(0x4000)) {
                m_CurPos.Y++;
                m_XY = 1;
                Cur_SW = 1;
                m_Err = 0;
                ccSeOn(6);
            }

            else if (CurRepeat(0x8000)) {
                m_CurPos.X--;
                Cur_SW = 1;
                m_XY = 2;
                m_Err = 0;
                ccSeOn(6);
            }

            else if (CurRepeat(0x2000)) {
                m_CurPos.X++;
                Cur_SW = 1;
                m_XY = 3;
                m_Err = 0;
                ccSeOn(6);
            }

            if (m_CurPos.X > m_Max.X) {
                m_CurPos.X = m_Min.X;
            }
            if (m_CurPos.X < m_Min.X) {
                m_CurPos.X = m_Max.X;
            }

            if (m_CurPos.Y > m_Max.Y || m_CurPos.Y < m_Min.Y) {
                if (m_CurPos.X < 3) {
                    m_CurAct = 1;
                }
                else if (m_CurPos.X < 8) {
                    m_CurAct = 2;
                }
                else {
                    m_CurAct = 3;
                }
                m_TmpCurAct = m_CurAct;
                m_TmpX = m_CurPos.X;
            }
            break;
        case 1:
        case 2:
        case 3:
            if (CurRepeat(0x1000)) {
                if (m_TmpCurAct == m_CurAct) {
                    m_CurPos.X = m_TmpX;
                }
                else {
                    if (m_CurAct == 1) {
                        m_CurPos.X = 0;
                    }
                    if (m_CurAct == 2) {
                        m_CurPos.X = 5;
                    }
                    if (m_CurAct == 3) {
                        m_CurPos.X = 8;
                    }
                }

                m_CurAct = 0;
                m_CurPos.Y = m_Max.Y;
                m_Err = 0;
                ccSeOn(6);
            }

            else if (CurRepeat(0x4000)) {
                if (m_TmpCurAct == m_CurAct) {
                    m_CurPos.X = m_TmpX;
                }
                else {
                    if (m_CurAct == 1) {
                        m_CurPos.X = 0;
                    }
                    if (m_CurAct == 2) {
                        m_CurPos.X = 5;
                    }
                    if (m_CurAct == 3) {
                        m_CurPos.X = 8;
                    }
                }

                m_CurAct = 0;
                m_CurPos.Y = m_Min.Y;
                m_Err = 0;
                ccSeOn(6);
            }

            else if (CurRepeat(0x8000)) {
                m_CurAct--;
                if (m_CurAct <= 0) {
                    m_CurAct = 3;
                }
                m_Err = 0;
                ccSeOn(6);
            }

            else if (CurRepeat(0x2000)) {
                m_CurAct++;
                if (3 < m_CurAct) {
                    m_CurAct = 1;
                }
                m_Err = 0;
                ccSeOn(6);
            }
            break;
        }
    }

    if (CurRepeat(saveData->assignPADok)) {
        ccSeOn(4);
        if (m_CurAct == 0) {
            if (m_NameNum < m_StrMaxNum) {
                curPos = m_CurPos.Y;
                if (m_CurPos.X >= 6) {
                    curPos += 5;
                }
                blk = HangulBlock[curPos];
                curPos = m_CurPos.X;
                if (curPos >= 6) {
                    curPos -= 6;
                }
                blk += curPos * 2;
                code = (unsigned char)blk[0] << 8;
                code |= (unsigned char)blk[1];
                m_HangulCode.InputCode(code);
            }
            else {
                m_CurPos.Y = m_Max.Y;
                m_CurAct = 3;
                m_TimeCount = 0;
                m_switch = 1;
                m_HangulCode.Init();
            }
        }
        else {
            m_SW = 1;
            m_HangulCode.InputCode(0);
        }
    }
    else if (CurRepeat(saveData->assignPADcancel)) {
        m_Err = 0;
        ccSeOn(7);
        if (m_HangulCode.index) {
            m_HangulCode.DeleteCode();
        }
        else {
            m_SW = -1;
        }
    }

    if (m_SW == 0) {
        if (CurRepeat(4)) {
            m_NowMode--;
            m_HangulCode.InputCode(0);
            m_Err = 0;
            ccSeOn(2);
        }
        else if (CurRepeat(8)) {
            m_NowMode++;
            m_HangulCode.InputCode(0);
            m_Err = 0;
            ccSeOn(2);
        }

        if (m_NowMode < 0) {
            m_NowMode = 2;
        }
        if (m_NowMode > 2) {
            m_NowMode = 0;
        }
    }

    if (m_HangulCode.result == 0) {
        return;
    }
    if (m_HangulCode.result == 5) {
        return;
    }

    lst = 0;
    switch (m_NameAct) {
    case 0:
        lst = m_MyName;
        break;
    case 1:
        lst = m_SurName;
        break;
    case 2:
        lst = m_GameName;
        break;
    }
    switch (m_HangulCode.result) {
    case 1:
        code = m_HangulCode.ncode;
        lst[m_NameNum * 2] = code >> 8;
        lst[m_NameNum * 2 + 1] = code;
        m_NameNum++;
        m_HangulCode.result = 0;
        break;
    case 2:
        code = m_HangulCode.pcode;
        lst[m_NameNum * 2] = code >> 8;
        lst[m_NameNum * 2 + 1] = code;
        m_NameNum++;
        if (m_NameNum < m_StrMaxNum) {
            code = m_HangulCode.ncode;
            lst[m_NameNum * 2] = code >> 8;
            lst[m_NameNum * 2 + 1] = code;
            m_NameNum++;
            m_HangulCode.result = 0;
        }
        break;
    case 3:
        code = m_HangulCode.ncode;
        lst[m_NameNum * 2 - 2] = code >> 8;
        lst[m_NameNum * 2 - 1] = code;
        m_HangulCode.result = 0;
        break;
    case 4:
        code = m_HangulCode.ncode;
        lst[m_NameNum * 2 - 2] = code >> 8;
        lst[m_NameNum * 2 - 1] = code;
        m_NameNum--;
        m_HangulCode.result = 0;
        break;
    }

    if (m_NameNum >= m_StrMaxNum) {
        m_CurPos.Y = m_Max.Y;
        m_CurAct = 3;
        m_TimeCount = 0;
        m_switch = 1;
        m_HangulCode.Init();
    }
}

void NameEntry_Control::NameSelSetHangul()
{
    char cbuf[8];
    int cn;
    if (m_Play_Lock || m_CurAct == 4) {
        return;
    }

    unsigned short code = m_HangulCode.dcode;
    if (m_switch) {
        if (m_TimeCount++ >= 30) {
            m_TimeCount = 0;
            m_switch = 0;
        }
        cn = code & 0xFFFF;
        if (cn == 0) {
            strcpy(cbuf, "―");
        }
        else {
            cbuf[0] = cn >> 8;
            cbuf[1] = cn;
            cbuf[2] = 0;
        }
    }
    else {
        if (m_TimeCount++ >= 15) {
            m_TimeCount = 0;
            m_switch = 1;
        }
        strcpy(cbuf, "■");
    }
    m_TempName[0] = 0;
    switch (m_NameAct) {
    case 0:
        strcpy(m_TempName, m_MyName);
        break;
    case 1:
        strcpy(m_TempName, m_SurName);
        break;
    case 2:
        strcpy(m_TempName, m_GameName);
        break;
    }
    if (m_NameNum < m_StrMaxNum) {
        for (cn = 0; cbuf[cn]; cn++) {
            m_TempName[cn + m_NameNum * 2] = cbuf[cn];
        }
    }
}

void HangulCode::Init()
{
    dcode = 0;
    ncode = 0;
    pcode = 0;
    index = 0;
    result = 0;
}

void HangulCode::InputCode(unsigned short code)
{
    unsigned short temp;
    int lnum;

    result = 0;
    if (code == 0) {
        index = 0;
        if (!dcode) {
            return;
        }
        ncode = dcode;
        dcode = 0;
        result = 1;
        return;
    }
    lnum = Code2Lnum(code);
    switch (index) {
    case 0:
        if (lnum < 0 || lnum >= 19) {
            ncode = code;
            pcode = 0;
            dcode = 0;
            index = 0;
            result = 1;
        }
        else {
            ncode = 0;
            pcode = 0;
            dcode = code;
            lst[0] = lnum;
            index = 1;
            result = 0;
        }
        break;
    case 1:
        if (lnum < 0 || (lnum >= 19 && lnum < 30) || lnum >= 51) {
            ncode = code;
            pcode = dcode;
            dcode = 0;
            index = 0;
            result = 2;
        }
        else if (lnum < 19) {
            ncode = dcode;
            pcode = 0;
            dcode = code;
            lst[0] = lnum;
            index = 1;
            result = 1;
        }
        else {
            temp = Analyze(lst[0], lnum, -1);
            if (temp == 0xA1A1) {
                if (lnum >= 19) {
                    ncode = code;
                    pcode = dcode;
                    dcode = 0;
                    index = 0;
                    result = 2;
                }
                else {
                    ncode = dcode;
                    pcode = 0;
                    dcode = code;
                    lst[0] = lnum;
                    index = 1;
                    result = 1;
                }
            }
            else {
                ncode = 0;
                pcode = dcode;
                dcode = temp;
                lst[1] = lnum;
                index = 2;
                result = 0;
            }
        }
        break;
    case 2:
        if (lnum < 0 || lnum >= 30) {
            ncode = code;
            pcode = dcode;
            dcode = 0;
            index = 0;
            result = 2;
        }
        else {
            temp = Analyze(lst[0], lst[1], lnum);
            if (temp == 0xA1A1) {
                if (lnum >= 19) {
                    ncode = code;
                    pcode = dcode;
                    dcode = 0;
                    index = 0;
                    result = 2;
                }
                else {
                    ncode = dcode;
                    pcode = 0;
                    dcode = code;
                    lst[0] = lnum;
                    index = 1;
                    result = 1;
                }
            }
            else {
                ncode = temp;
                pcode = dcode;
                dcode = 0;
                lst[2] = lnum;
                index = 3;
                result = 1;
            }
        }
        break;
    case 3:
        if (lnum < 0 || (lnum >= 19 && lnum < 30) || lnum >= 51) {
            ncode = code;
            pcode = 0;
            dcode = 0;
            index = 0;
            result = 1;
        }
        else if (lnum < 19) {
            ncode = 0;
            pcode = 0;
            dcode = code;
            lst[0] = lnum;
            index = 1;
            result = 0;
        }
        else {
            temp = Analyze(lst[2], lnum, -1);
            if (temp == 0xA1A1) {
                ncode = code;
                pcode = 0;
                dcode = 0;
                index = 0;
                result = 1;
            }
            else {
                ncode = pcode;
                pcode = Lnum2Code(lst[2]);
                dcode = temp;
                lst[0] = lst[2];
                lst[1] = lnum;
                index = 2;
                result = 3;
            }
        }
        break;
    }
}

void HangulCode::DeleteCode()
{
    switch (index) {
    case 0:
        break;
    case 1:
        dcode = 0;
        index = 0;
        break;
    case 2:
        dcode = pcode;
        pcode = 0;
        index = 1;
        break;
    case 3:
        dcode = pcode;
        pcode = Lnum2Code(lst[0]);
        ncode = 0xA3AD;
        index = 2;
        result = 4;
        break;
    }
}

unsigned short HangulCode::Analyze(int ln0, int ln1, int ln2)
{
    unsigned short code = 0xA1A1;
    char* str;
    int ln3;
    if (ln0 >= 0 && ln0 < 19 && ln1 >= 30 && ln1 < 51) {
        str = hangulCodeStr[ln0][ln1 - 30];
        ln3 = -1;
        if (ln2 < 0) {
            ln3 = 0;
        }
        else if (ln2 < 30) {
            ln3 = (ln2 + 1) * 2;
        }

        if (ln3 >= 0) {
            code = ((unsigned char)str[ln3] << 8) | (unsigned char)str[ln3 + 1];
        }
    }
    return code;
}

unsigned short HangulCode::Lnum2Code(int lnum)
{
    unsigned short code = 0;
    char* str;
    if (lnum >= 0 && lnum < 51) {
        str = hangulLnumStr + (lnum + lnum);
        code = ((unsigned char)str[0] << 8) | (unsigned char)str[1];
    }
    return code;
}

int HangulCode::Code2Lnum(unsigned short code)
{
    int lnum = -1;
    int n = 0;
    char* str = hangulLnumStr;
    char chi = code >> 8;
    char clo = code & 0xFF;
    while (*str) {
        if (str[0] == chi && str[1] == clo) {
            lnum = n;
            break;
        }
        n++;
        str += 2;
    }
    return lnum;
}
#endif
