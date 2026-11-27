#include "sifrpc.h"
#include "string.h"
#include "types.h"

typedef struct {
    char bytes[252];
} LfArgBlock;

typedef struct {
    spointer word0;
    int word4;
    char path[252];
    LfArgBlock args;
} LfRequest;

typedef struct {
    char bytes[4];
} LfVersion;

typedef struct {
    unsigned int epc;
    unsigned int gp;
} LfExecData;

extern char __ps2_klibinfo__[16];

static char _senddata[512] __attribute__((aligned(64)));
static sceSifClientData cd __attribute__((aligned(64)));
static LfVersion _lfversion;

static int _bind_check = -1;

static int _lf_bind(void);
static int _lf_version(void);
int sceSifLoadFileReset(void);
static int _sceSifLoadModuleBuffer(void*, int, const char*, int*);
int sceSifStopModule(int, int, const char*, int*);
int sceSifUnloadModule(int);
int sceSifSearchModuleByName(const char*);
int sceSifSearchModuleByAddress(void*);
int sceSifLoadModuleBuffer(void*, int, const char*);
int sceSifLoadStartModuleBuffer(void*, int, const char*, int*);
static int _sceSifLoadModule(const char*, int, const char*, int*, int);
int sceSifLoadStartModule(const char*, int, const char*, int*);
static int _sceSifLoadElfPart(const char*, const char*, LfExecData*, int);
int sceSifLoadElfPart(const char*, const char*, LfExecData*);
int sceSifLoadElf(const char*, LfExecData*);
int sceSifGetIopAddr(unsigned int, void*, int);
int sceSifSetIopAddr(unsigned int, void*, int);

static int _lf_bind(void)
{
    int i;

    if (_bind_check < 0) {
        for (;;) {
            if (sceSifBindRpc(&cd, 0x80000006, 0) < 0) {
                return -1;
            }

            if (cd.serve) {
                _bind_check = 0;
                if (sceSifCallRpc(&cd, 0xFF, 0, 0, 0, _senddata, 4, 0, 0) < 0) {
                    return -0x10001;
                }

                _lfversion = *(LfVersion*)_senddata;
                return 0;
            }

            i = 0x100000;
            do {
                __asm__ volatile("" : "+r"(i));
                i--;
            } while (i != -1);
        }
    }

    return 0;
}

static char* _lfwildcard = "....";

static int _lf_version(void)
{
    const char* version = __ps2_klibinfo__ + 12;
    LfVersion* serverVersion = &_lfversion;
    int result = 0;

    if (memcmp(serverVersion, version, 4) != 0 && memcmp(serverVersion, _lfwildcard, 4) != 0) {
        result = memcmp(version, _lfwildcard, 4) != 0;
    }

    return result;
}

int sceSifLoadFileReset(void)
{
    _bind_check = -1;
    memset(&_lfversion, 0, 4);
    return 0;
}

static int _sceSifLoadModuleBuffer(void* addr, int arglen, const char* args, int* modres)
{
    LfRequest* p;
    int result;

    if (_lf_bind() < 0) {
        return -0x10000;
    }

    if (_lf_version()) {
        return -0x10004;
    }

    p = (LfRequest*)_senddata;
    ((LfRequest*)_senddata)->word0 = (spointer)addr;
    if (args) {
        if (arglen >= 253) {
            p->args = *(const LfArgBlock*)args;
            ((LfRequest*)_senddata)->word4 = 252;
        }
        else {
            memcpy(&p->args, args, arglen);
            p->word4 = arglen;
        }
    }
    else {
        p->word4 = 0;
    }

    if (sceSifCallRpc(&cd, 6, 0, _senddata, 512, _senddata, 8, 0, 0) < 0) {
        return -0x10001;
    }

    result = ((LfRequest*)_senddata)->word0;
    *modres = ((LfRequest*)_senddata)->word4;
    return result;
}

int sceSifStopModule(int id, int arglen, const char* args, int* modres)
{
    LfRequest* p;
    int result;

    if (_lf_bind() < 0) {
        return -0x10000;
    }

    if (_lf_version()) {
        return -0x10004;
    }

    p = (LfRequest*)_senddata;
    ((LfRequest*)_senddata)->word0 = id;
    if (args) {
        if (arglen >= 253) {
            p->args = *(const LfArgBlock*)args;
            ((LfRequest*)_senddata)->word4 = 252;
        }
        else {
            memcpy(&p->args, args, arglen);
            p->word4 = arglen;
        }
    }
    else {
        p->word4 = 0;
    }

    if (sceSifCallRpc(&cd, 7, 0, _senddata, 512, _senddata, 8, 0, 0) < 0) {
        return -0x10001;
    }

    result = ((LfRequest*)_senddata)->word0;
    *modres = ((LfRequest*)_senddata)->word4;
    return result;
}

int sceSifUnloadModule(int id)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }

    if (_lf_version()) {
        return -0x10004;
    }

    ((LfRequest*)_senddata)->word0 = id;
    if (sceSifCallRpc(&cd, 8, 0, _senddata, 4, _senddata, 4, 0, 0) < 0) {
        return -0x10001;
    }

    return ((LfRequest*)_senddata)->word0;
}

int sceSifSearchModuleByName(const char* name)
{
    LfRequest* p;

    if (_lf_bind() < 0) {
        return -0x10000;
    }

    if (_lf_version()) {
        return -0x10004;
    }

    strncpy(((LfRequest*)_senddata)->path, name, 252);
    p = (LfRequest*)_senddata;
    p->path[251] = 0;
    if (sceSifCallRpc(&cd, 9, 0, p, 512, p, 4, 0, 0) < 0) {
        return -0x10001;
    }

    return p->word0;
}

int sceSifSearchModuleByAddress(void* addr)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }

    if (_lf_version()) {
        return -0x10004;
    }

    ((LfRequest*)_senddata)->word0 = (spointer)addr;
    if (sceSifCallRpc(&cd, 10, 0, _senddata, 4, _senddata, 4, 0, 0) < 0) {
        return -0x10001;
    }

    return ((LfRequest*)_senddata)->word0;
}

int sceSifLoadModuleBuffer(void* addr, int arglen, const char* args)
{
    int result;

    return _sceSifLoadModuleBuffer(addr, arglen, args, &result);
}

int sceSifLoadStartModuleBuffer(void* addr, int arglen, const char* args, int* modres)
{
    return _sceSifLoadModuleBuffer(addr, arglen, args, modres);
}

static int _sceSifLoadModule(const char* name, int arglen, const char* args, int* modres, int fno)
{
    LfRequest* p;
    int result;

    if (_lf_bind() < 0) {
        return -0x10000;
    }

    if (_lf_version()) {
        return -0x10004;
    }

    strncpy(((LfRequest*)_senddata)->path, name, 252);
    p = (LfRequest*)_senddata;
    p->path[251] = 0;
    if (args) {
        if (arglen >= 253) {
            p->args = *(const LfArgBlock*)args;
            ((LfRequest*)_senddata)->word0 = 252;
        }
        else {
            memcpy(&p->args, args, arglen);
            p->word0 = arglen;
        }
    }
    else {
        p->args.bytes[0] = 0;
        p->word0 = 0;
    }

    if (sceSifCallRpc(&cd, fno, 0, _senddata, 512, _senddata, 8, 0, 0) < 0) {
        return -0x10001;
    }

    result = ((LfRequest*)_senddata)->word0;
    *modres = ((LfRequest*)_senddata)->word4;
    return result;
}

int sceSifLoadModule(const char* name, int arglen, const char* args)
{
    int result;

    return _sceSifLoadModule(name, arglen, args, &result, 0);
}

int sceSifLoadStartModule(const char* name, int arglen, const char* args, int* modres)
{
    return _sceSifLoadModule(name, arglen, args, modres, 0);
}

static int _sceSifLoadElfPart(const char* name, const char* section, LfExecData* out, int fno)
{
    LfRequest* p;
    int epc;

    if (_lf_bind() < 0) {
        return -0x10000;
    }

    if (_lf_version()) {
        return -0x10004;
    }

    strncpy(((LfRequest*)_senddata)->path, name, 252);
    p = (LfRequest*)_senddata;
    p->path[251] = 0;
    strncpy(p->args.bytes, section, 252);
    p->args.bytes[251] = 0;
    if (sceSifCallRpc(&cd, fno, 0, p, 512, p, 16, 0, 0) < 0) {
        return -0x10001;
    }

    epc = p->word0;
    if (!epc) {
        return -0x10003;
    }

    out->epc = epc;
    out->gp = p->word4;
    return 0;
}

int sceSifLoadElfPart(const char* name, const char* section, LfExecData* out)
{
    return _sceSifLoadElfPart(name, section, out, 1);
}

int sceSifLoadElf(const char* name, LfExecData* out)
{
    return _sceSifLoadElfPart(name, "all", out, 1);
}

int sceSifGetIopAddr(unsigned int addr, void* data, int type)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }

    if ((unsigned int)type >= 3) {
        return -0x10002;
    }

    ((LfRequest*)_senddata)->word0 = addr;
    ((LfRequest*)_senddata)->word4 = type;
    if (sceSifCallRpc(&cd, 3, 0, _senddata, 32, _senddata, 32, 0, 0) < 0) {
        return -0x10001;
    }

    if (type == 0) {
        *(unsigned char*)data = *(unsigned char*)_senddata;
    }
    else if (type == 1) {
        *(unsigned short*)data = *(unsigned short*)_senddata;
    }
    else if (type == 2) {
        *(unsigned int*)data = *(unsigned int*)_senddata;
    }
    else {
        return -0x10002;
    }

    return 0;
}

int sceSifSetIopAddr(unsigned int addr, void* data, int type)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }

    ((LfRequest*)_senddata)->word0 = addr;
    ((LfRequest*)_senddata)->word4 = type;
    if (type == 0) {
        *(unsigned char*)((LfRequest*)_senddata)->path = *(unsigned char*)data;
    }
    else if (type == 1) {
        *(unsigned short*)((LfRequest*)_senddata)->path = *(unsigned short*)data;
    }
    else if (type == 2) {
        *(unsigned int*)((LfRequest*)_senddata)->path = *(unsigned int*)data;
    }
    else {
        return -0x10002;
    }

    if (sceSifCallRpc(&cd, 2, 0, _senddata, 32, _senddata, 16, 0, 0) < 0) {
        return -0x10001;
    }

    return 0;
}
