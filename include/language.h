#line 2 "include/language.h"
#ifndef LANGUAGE_H
#define LANGUAGE_H

// PAL looks in include/pal/<language>/ first. LOCALIZED selects inline text and values.
#define LANGUAGE_ENGLISH 0
#define LANGUAGE_FRENCH 1
#define LANGUAGE_GERMAN 2
#define LANGUAGE_ITALIAN 3
#define LANGUAGE_SPANISH 4

#ifndef LANGUAGE
#define LANGUAGE LANGUAGE_ENGLISH
#endif

// English uses unsuffixed filenames.
#if LANGUAGE == LANGUAGE_ENGLISH
#define LANGUAGE_SUFFIX ""
#define LOCALIZED(english, french, german, italian, spanish) english
#elif LANGUAGE == LANGUAGE_FRENCH
#define LANGUAGE_SUFFIX "f"
#define LOCALIZED(english, french, german, italian, spanish) french
#elif LANGUAGE == LANGUAGE_GERMAN
#define LANGUAGE_SUFFIX "g"
#define LOCALIZED(english, french, german, italian, spanish) german
#elif LANGUAGE == LANGUAGE_ITALIAN
#define LANGUAGE_SUFFIX "i"
#define LOCALIZED(english, french, german, italian, spanish) italian
#elif LANGUAGE == LANGUAGE_SPANISH
#define LANGUAGE_SUFFIX "s"
#define LOCALIZED(english, french, german, italian, spanish) spanish
#endif

#endif
