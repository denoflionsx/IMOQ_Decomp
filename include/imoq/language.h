#ifndef IMOQ_LANGUAGE_H
#define IMOQ_LANGUAGE_H

#include "types.h"

class ccKanji;
class ccMenuList;
class ccMenuWindow;
class ccStream;

namespace imoq {

extern "C" char gText[];

struct Glyph {
    u8 trim[2];
    u8 small[16][4];
    u8 large[20][5];
};
static_assert(sizeof(Glyph) == 166);

enum LanguageId {
    kEnglishUS, kEnglishPAL, kFrench, kGerman, kItalian, kSpanish, kJapanese, kKorean,
};

int TextLanguage();
bool IsCJK();
int MenuColumns();
int KeyboardPages();
void KeyboardBlock(char* keys, int page, int block);
void OpenKeyboard();
void CloseKeyboard();
extern "C" const Glyph gGlyphs[];
const Glyph& GetGlyph(unsigned int index, Glyph& decoded);
int MessageLines(const char* text, int original);
int ArticleHeight(const char* name, int original);
bool LocalizeFile(const char* name, unsigned int& sector, unsigned int& size);
void LocalizeArtwork(ccStream* stream);
void SaveLanguage(char* reserved);
void RestoreLanguage(const char* reserved);

void OpenLanguageMenu(ccMenuList& list, ccKanji* font, short& page);
bool ChooseLanguage(ccMenuList& list, ccKanji* font, short& page, bool cancel);
void DrawLanguageMenu(const ccMenuList& list, ccKanji* font, ccMenuWindow* window, int page, int alpha, int text_alpha, bool title);

} // namespace imoq

#endif
