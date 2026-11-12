typedef struct {
    /* 0x00 */ int sema;
    /* 0x04 */ void* buff;
} sceCslBuffCtx; /* size 0x8 */

typedef struct {
    /* 0x00 */ int buffNum;
    /* 0x04 */ sceCslBuffCtx* buffCtx;
} sceCslBuffGrp; /* size 0x8 */

typedef struct {
    /* 0x00 */ int buffGrpNum;
    /* 0x04 */ sceCslBuffGrp* buffGrp;
    /* 0x08 */ void* conf;
    /* 0x0C */ void* callBack;
    /* 0x10 */ char** extmod;
} sceCslCtx; /* size 0x14 */

typedef struct {
    unsigned char d[7];
} sceMSInHsMsg; /* size 0x7 */

// Each MIDI buffer starts with its allocation size and queued-byte count.
typedef struct {
    /* 0x00 */ unsigned int buffsize;
    /* 0x04 */ unsigned int validsize;
    /* 0x08 */ unsigned char data[0];
} sceCslMidiStream; /* size 0x8 */

int sceMSIn_Init(sceCslCtx* ctx)
{
    sceCslBuffGrp* groups;
    sceCslBuffCtx* buffers;
    int count;
    int i;

    if (ctx) {
        groups = ctx->buffGrp;
        if (ctx->buffGrpNum >= 2 && groups) {
            count = groups[1].buffNum;
            buffers = groups[1].buffCtx;
            if (count && buffers) {
                i = 0;
                if (count > 0) {
                    do {
                        sceCslMidiStream* buffer = buffers[i].buff;

                        if (!buffer || buffer->buffsize < 8) {
                            goto buffer_error;
                        }
                    } while (++i < count);
                }
                return 0;
            buffer_error:
                return -1;
            }
        }
    }
    return -1;
}

int sceMSIn_ATick(sceCslCtx* ctx)
{
    return 0;
}

int sceMSIn_Load(sceCslCtx* ctx)
{
    return 0;
}

static int put_message(sceCslCtx* ctx, unsigned int port, const unsigned char* data, unsigned int size)
{
    sceCslBuffGrp* group;
    sceCslMidiStream* buffer;
    unsigned int used;
    unsigned int next;
    unsigned char* out;

    if (!ctx) {
        return -1;
    }
    group = &ctx->buffGrp[1];
    if (port >= (unsigned int)group->buffNum) {
        return -1;
    }
    buffer = group->buffCtx[port].buff;
    used = buffer->validsize;
    next = used + size;
    if (buffer->buffsize < next + 8) {
        return -1;
    }
    out = buffer->data + used;
    buffer->validsize = next;
    while (size--) {
        *out++ = *data++;
    }
    return 0;
}

int sceMSIn_PutMsg(sceCslCtx* ctx, unsigned int port, unsigned int msg)
{
    unsigned int size;

    switch (msg & 0xF0) {
    case 0x80:
    case 0xC0:
    case 0xD0:
        size = 2;
        break;
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xE0:
        size = 3;
        break;
    default:
        return -1;
    }
    return put_message(ctx, port, (const unsigned char*)&msg, size);
}

int sceMSIn_PutExcMsg(sceCslCtx* ctx, unsigned int port, unsigned char* msg, unsigned int size)
{
    const unsigned char* p = msg;
    unsigned int length;

    if (*p++ != 0xF0) {
        return -1;
    }
    for (length = 2; length <= size; length++) {
        if (*p++ == 0xF7) {
            return put_message(ctx, port, msg, length);
        }
    }
    return -1;
}

int sceMSIn_PutHsMsg(sceCslCtx* ctx, unsigned int port, sceMSInHsMsg* msg)
{
    unsigned int size;

    switch (msg->d[0]) {
    case 0xF9:
        size = 5;
        break;
    case 0xFD:
        size = 7;
        break;
    default:
        return -1;
    }
    return put_message(ctx, port, msg->d, size);
}
