#include "types.h"
#include "libmpeg.h"
#include "mpeg_sysbit.h"

typedef struct {
    int scrExt;
    int scrBase;
    int scrBase32;
    int hasSysHdr;
} PackHeader;
typedef struct {
    unsigned long long id;
    unsigned long long mask;
} StrDesc;
typedef struct {
    long long id;
    int length;
    int scramble;
    slong pts;
    slong dts;
    int pos;
    int datalen;
    int startpos;
} PesPkt;
typedef struct {
    PackHeader pack;
    int unk_10[2];
    PesPkt pes;
    int unk_48[2];
} PssPkt;
typedef struct {
    long long id;
    unsigned long long mask;
    sceMpegCallback func;
    void* arg;
} StrCb;
typedef struct {
    sceMpegCallback func;
    void* data;
} MpegCb;
typedef struct {
    int isEnd, refCount, outState;
    MpegCb cb[7];
    StrCb* strCb;
    int nStrCb;
} MpegDecoder;

StrDesc _strmap[10] = {
    { 0xE000000000ULL, 0xFF00000000ULL }, { 0xBDFFC00000ULL, 0xFFFFFFFFFFULL }, { 0xBDFFA00000ULL, 0xFFFFFFFFFFULL }, { 0xBDFFA10000ULL, 0xFFFFFFFFFFULL },
    { 0xBDFF900000ULL, 0xFFFFFFFFFFULL }, { 0xC000000000ULL, 0xFF00000000ULL }, { 0xBD80000000ULL, 0xFFFF000000ULL }, { 0xBDA0000000ULL, 0xFFFF000000ULL },
    { 0xBD88000000ULL, 0xFFFF000000ULL }, { 0xBD90000000ULL, 0xFFFF000000ULL },
};

long long _type2id(int, int);
int _id2type(int*, int*, unsigned long long);
int sceMpegDemuxPss(sceMpeg*, unsigned char*, int);
int _pack_header(SysBit*, PackHeader*);
int _system_header(SysBit*, PackHeader*);
int _PES_packet(MpegDecoder*, SysBit*, PesPkt*);
void _Error(MpegDecoder*, char*);

long long _type2id(int type, int ch)
{
    long long id = 0;
    int sh = 0;

    if ((unsigned int)type < 10) {
        switch (_strmap[type].mask) {
        case 0xFFFFFFFFFFULL:
            sh = 0;
            break;
        case 0xFFFF000000ULL:
            sh = 24;
            break;
        case 0xFF00000000ULL:
            sh = 32;
            break;
        }

        id = _strmap[type].id | ((long long)ch << sh);
    }

    return id;
}

int _id2type(int* type, int* num, unsigned long long id)
{
    StrDesc* p = _strmap;
    unsigned int i;
    int found = 0;

    for (i = 0; i < 10 && found == 0; i++) {
        unsigned long long m = p->mask;
        unsigned long long k;

        switch (m) {
        case 0xFFFFFFFFFFULL:
            m = id & 0xFFFFFF0000ULL;
            if (m == p->id) {
                *type = i;
                *num = id & 0xFFFF;
                found = 1;
            }
            break;
        case 0xFFFF000000ULL:
            switch (p->id) {
            case 0xBD20000000ULL:
                m = id & 0xFFE0000000ULL;
                k = 0x1F;
                break;
            case 0xBD80000000ULL:
            case 0xBD88000000ULL:
            case 0xBD90000000ULL:
            case 0xBDA0000000ULL:
                m = id & 0xFFF8000000ULL;
                k = 7;
                break;
            default:
                m = id & 0xFFFF000000ULL;
                k = 0;
                break;
            }

            if (m == p->id) {
                *type = i;
                *num = (id >> 24) & k;
                found = 1;
            }
            break;
        case 0xFF00000000ULL:
            if (p->id == 0xE000000000ULL) {
                m = id & 0xF000000000ULL;
                k = 0xF;
            }
            else if (p->id == 0xC000000000ULL) {
                m = id & 0xE000000000ULL;
                k = 0x1F;
            }
            else {
                m = id & m;
                k = 0;
            }

            if (m == p->id) {
                *type = i;
                *num = (id >> 32) & k;
                found = 1;
            }
            break;
        }

        p++;
    }

    return found;
}

int sceMpegDemuxPssRing(sceMpeg* mp, unsigned char* buf, int size, unsigned char* ring, int ringSize)
{
    // Bit positions stay input-relative across ring wraps
    SysBit bsbuf;
    PssPkt pktbuf;
    SysBit* bs;
    PssPkt* pkt = &pktbuf;
    sceMpegCbDataStr rec;
    MpegDecoder* p = mp->sys;
    sceMpegCallback func = 0;
    void* arg = 0;
    StrCb* tbl = p->strCb;
    int ret = 0;
    int i;
    int cont = 1;

    _sysbitInit(&bsbuf, buf, ring, ringSize);
    bs = &bsbuf;
    i = 0;
    if (p->nStrCb > 0) {
        do {
            if (tbl[i].id == 0xBDFF000000LL) {
                func = tbl[i].func;
                arg = tbl[i].arg;
            }

            if (func != 0) {
                break;
            }

            i++;
        } while (i < p->nStrCb);
    }

    do {
        if (_sysbitNext(bs, 32) == 0x1BA) {
            _pack_header(bs, &pkt->pack);
        }

        while (_sysbitNext(bs, 24) == 1 && _sysbitNext(bs, 32) != 0x1BA && _sysbitNext(bs, 32) != 0x1B9 && (unsigned long long)bs->position < size * 8 && cont != 0) {
            _PES_packet(p, bs, &pkt->pes);
            if ((unsigned long long)bs->position > size * 8) {
                continue;
            }

            for (i = 0; i < p->nStrCb; i++) {
                if (tbl[i].id == (pkt->pes.id & tbl[i].mask)) {
                    rec.type = sceMpegCbStr;
                    rec.header = (unsigned char*)_sysbitPtr(bs, pkt->pes.startpos);
                    rec.data = (unsigned char*)_sysbitPtr(bs, pkt->pes.pos);
                    rec.len = pkt->pes.datalen;
                    rec.pts = pkt->pes.pts;
                    rec.dts = pkt->pes.dts;
                    cont = tbl[i].func(mp, (sceMpegCbData*)&rec, tbl[i].arg);
                    break;
                }
            }

            if (i == p->nStrCb && func != 0) {
                rec.type = sceMpegCbStr;
                rec.header = (unsigned char*)_sysbitPtr(bs, pkt->pes.startpos);
                rec.data = (unsigned char*)_sysbitPtr(bs, pkt->pes.pos);
                rec.len = pkt->pes.datalen;
                rec.pts = pkt->pes.pts;
                rec.dts = pkt->pes.dts;
                cont = func(mp, (sceMpegCbData*)&rec, arg);
            }

            if (cont != 0) {
                ret = (int)((unsigned long long)bs->position >> 3);
            }
        }

        if (size * 8 < (unsigned long long)bs->position) {
            break;
        }
    } while (_sysbitNext(bs, 32) == 0x1BA);
    return ret;
}

int sceMpegDemuxPss(sceMpeg* mp, unsigned char* buf, int size)
{
    return sceMpegDemuxPssRing(mp, buf, size, 0, -1);
}

sceMpegCallback sceMpegAddStrCallback(sceMpeg* mp, sceMpegStrType type, int ch, sceMpegCallback func, void* data)
{
    sceMpegCallback ret = 0;
    MpegDecoder* p = mp->sys;
    StrCb* tbl = p->strCb;
    long long id = _type2id(type, ch);
    int n = p->nStrCb;
    int i;

    for (i = 0; i < n; i++) {
        if (id == tbl[i].id) {
            ret = tbl[i].func;
            break;
        }
    }

    if (i < 0x40) {
        p->nStrCb = n + 1;
        tbl[i].id = id;
        tbl[i].arg = data;
        tbl[i].func = func;
        tbl[i].mask = _strmap[type].mask;
    }

    return ret;
}

int _pack_header(SysBit* bs, PackHeader* pkt)
{
    unsigned int i = 0;
    unsigned int a, b, c, n;
    int last;

    _sysbitGet(bs, 0x22);
    a = _sysbitGet(bs, 0x3);
    _sysbitMarker(bs);
    b = _sysbitGet(bs, 0xF);
    _sysbitMarker(bs);
    c = _sysbitGet(bs, 0xF);
    _sysbitMarker(bs);
    pkt->scrExt = _sysbitGet(bs, 0x9);
    _sysbitGet(bs, 0x1E);
    n = _sysbitGet(bs, 0x3);
    pkt->scrBase32 = (a >> 2) & 1;
    pkt->scrBase = (a << 30) | (b << 15) | c;
    for (i = 0; i < n; i++) {
        _sysbitGet(bs, 0x8);
    }

    last = _sysbitNext(bs, 0x20);
    if (last != 0x1BB) {
        goto unset;
    }

    pkt->hasSysHdr = 1;
    _system_header(bs, pkt);
    goto end;
unset:
    pkt->hasSysHdr = 0;
end:
    return 1;
}

int _system_header(SysBit* bs, PackHeader* pkt)
{
    _sysbitGet(bs, 0x38);
    _sysbitGet(bs, 0x28);
    while (_sysbitNext(bs, 1) == 1) {
        _sysbitGet(bs, 0x18);
    }

    return 1;
}

int _PES_packet(MpegDecoder* decoder, SysBit* bs, PesPkt* pkt)
{
    int ptsdts;
    int escr;
    int flags;
    int ext;
    int hdrlen;
    int base;
    int n;
    int len;

    unsigned char headerBits[16] = {
        0, 16, 8, 24, 8, 24, 16, 32, 24, 40, 32, 48, 32, 48, 40, 56,
    };

    pkt->startpos = (int)bs->position;
    _sysbitGet(bs, 0x18);
    pkt->id = (long long)_sysbitGet(bs, 8) << 32;
    pkt->length = _sysbitGet(bs, 0x10);
    pkt->pts = pkt->dts = -1;
    if (pkt->id != 0xBC00000000 && pkt->id != 0xBE00000000 && pkt->id != 0xBF00000000 && pkt->id != 0xF000000000 && pkt->id != 0xF100000000 && pkt->id != 0xFF00000000
        && pkt->id != 0xF200000000 && pkt->id != 0xF800000000) {
        _sysbitGet(bs, 2);
        pkt->scramble = _sysbitGet(bs, 2);
        _sysbitGet(bs, 4);
        ptsdts = _sysbitGet(bs, 2);
        escr = _sysbitGet(bs, 1);
        flags = _sysbitGet(bs, 4);
        ext = _sysbitGet(bs, 1);
        hdrlen = _sysbitGet(bs, 8);
        base = (int)bs->position;
        if (ptsdts & 2) {
            unsigned int a;
            int b;
            int c;
            unsigned int low;

            _sysbitGet(bs, 4);
            a = _sysbitGet(bs, 3);
            _sysbitMarker(bs);
            b = _sysbitGet(bs, 0xF);
            _sysbitMarker(bs);
            c = _sysbitGet(bs, 0xF);
            _sysbitMarker(bs);
            low = (a << 30) | (b << 15) | c;
            pkt->pts = ((long long)((a >> 2) & 1) << 32) | low;
        }

        if (ptsdts == 3) {
            unsigned int a;
            int b;
            int c;
            unsigned int low;

            _sysbitGet(bs, 4);
            a = _sysbitGet(bs, 3);
            _sysbitMarker(bs);
            b = _sysbitGet(bs, 0xF);
            _sysbitMarker(bs);
            c = _sysbitGet(bs, 0xF);
            _sysbitMarker(bs);
            low = (a << 30) | (b << 15) | c;
            pkt->dts = ((long long)((a >> 2) & 1) << 32) | low;
        }

        if (escr == 1) {
            _sysbitGet(bs, 0x30);
        }

        if (flags != 0) {
            _sysbitGet(bs, headerBits[flags]);
        }

        if (ext == 1) {
            int priv;
            int pack;
            int seq;
            int pstd;
            int ext2;
            unsigned int i;
            unsigned int cnt;

            priv = _sysbitGet(bs, 1);
            pack = _sysbitGet(bs, 1);
            seq = _sysbitGet(bs, 1);
            pstd = _sysbitGet(bs, 1);
            _sysbitGet(bs, 3);
            ext2 = _sysbitGet(bs, 1);
            if (priv == 1) {
                _sysbitGet(bs, 0x30);
                _sysbitGet(bs, 0x30);
                _sysbitGet(bs, 0x20);
            }

            if (pack == 1) {
                _Error(decoder, "pack_header_field_flag needs to be '0' in PS\n");
                return 0;
            }

            if (seq == 1) {
                _sysbitGet(bs, 0x10);
            }

            if (pstd == 1) {
                _sysbitGet(bs, 0x10);
            }

            if (ext2 == 1) {
                _sysbitMarker(bs);
                cnt = _sysbitGet(bs, 7);
                for (i = 0; i < cnt; i++) {
                    _sysbitGet(bs, 8);
                }
            }
        }

        n = hdrlen - (int)((bs->position - base) >> 3);
        if (n != 0) {
            _sysbitJump(bs, n);
        }

        len = pkt->length - hdrlen;
        n = len - 3;
        pkt->datalen = n;
        pkt->pos = (int)bs->position;
        if (pkt->id == 0xBD00000000) {
            pkt->id = pkt->id | (unsigned int)_sysbitGet(bs, 0x20);
            n = len - 7;
        }

        if (n != 0) {
            _sysbitJump(bs, n);
        }
    }
    else if (pkt->id == 0xBC00000000 || pkt->id == 0xBF00000000 || pkt->id == 0xF000000000 || pkt->id == 0xF100000000 || pkt->id == 0xFF00000000
             || pkt->id == 0xF200000000 || pkt->id == 0xF800000000) {
        len = pkt->length;
        if (pkt->id == 0xBF00000000) {
            len = len - 4;
            pkt->id = pkt->id | (unsigned int)_sysbitGet(bs, 0x20);
        }

        if (len != 0) {
            _sysbitJump(bs, len);
        }
    }
    else if (pkt->id == 0xBE00000000) {
        n = pkt->length;
        if (n != 0) {
            _sysbitJump(bs, n);
        }
    }

    return 1;
}
