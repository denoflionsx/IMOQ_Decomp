#ifndef IMOQ_VERSION_H
#define IMOQ_VERSION_H

#if (defined(VERSION_JP) + defined(VERSION_KR) + defined(VERSION_US) + defined(VERSION_PAL)) != 1
#error Select exactly one of VERSION_JP, VERSION_KR, VERSION_US or VERSION_PAL
#endif

#endif
