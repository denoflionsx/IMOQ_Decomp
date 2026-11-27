// GCC runtime entry points supplied by the game's math libraries.

extern float __ieee754_sqrtf(float x);
extern double dpadd(double a, double b);
extern double dpsub(double a, double b);
extern double dpmul(double a, double b);
extern double dpdiv(double a, double b);
extern int dpcmp(double a, double b);
extern double fptodp(float a);
extern float dptofp(double a);
extern double litodp(int a);
extern int dptoli(double a);
extern unsigned int dptoul(double a);
extern double __floatdidf(long long a);

// Retail MWCC inlines sqrtf in these releases.
float sqrtf(float x)
{
    return __ieee754_sqrtf(x);
}

// No double arithmetic here: it would call back into these.
static int IsNaN(double a)
{
    union {
        double d;
        unsigned long long u;
    } v;

    v.d = a;
    return (v.u & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (v.u & 0x000FFFFFFFFFFFFFULL) != 0;
}

double __adddf3(double a, double b)
{
    return dpadd(a, b);
}

double __subdf3(double a, double b)
{
    return dpsub(a, b);
}

double __muldf3(double a, double b)
{
    return dpmul(a, b);
}

double __divdf3(double a, double b)
{
    return dpdiv(a, b);
}

double __extendsfdf2(float a)
{
    return fptodp(a);
}

float __truncdfsf2(double a)
{
    return dptofp(a);
}

double __floatsidf(int a)
{
    return litodp(a);
}

double __floatunsidf(unsigned int a)
{
    return __floatdidf((long long)a);
}

double __floatundidf(unsigned long long a)
{
    double half;

    if (!(a >> 63)) {
        return __floatdidf((long long)a);
    }

    half = __floatdidf((long long)(a >> 1));
    return dpadd(dpadd(half, half), litodp((int)(a & 1)));
}

int __fixdfsi(double a)
{
    return dptoli(a);
}

unsigned int __fixunsdfsi(double a)
{
    return dptoul(a);
}

// libgcc's contract: an unordered comparison is false.
int __eqdf2(double a, double b)
{
    return IsNaN(a) || IsNaN(b) ? 1 : dpcmp(a, b);
}

int __nedf2(double a, double b)
{
    return IsNaN(a) || IsNaN(b) ? 1 : dpcmp(a, b);
}

int __ltdf2(double a, double b)
{
    return IsNaN(a) || IsNaN(b) ? 1 : dpcmp(a, b);
}

int __ledf2(double a, double b)
{
    return IsNaN(a) || IsNaN(b) ? 1 : dpcmp(a, b);
}

int __gtdf2(double a, double b)
{
    return IsNaN(a) || IsNaN(b) ? -1 : dpcmp(a, b);
}

int __gedf2(double a, double b)
{
    return IsNaN(a) || IsNaN(b) ? -1 : dpcmp(a, b);
}

// The game never exits, so static destructors never run.
void* __dso_handle = 0;

int __cxa_atexit(void (*func)(void*), void* arg, void* dso)
{
    return 0;
}

int __cxa_guard_acquire(long long* guard)
{
    return !*(char*)guard;
}

void __cxa_guard_release(long long* guard)
{
    *(char*)guard = 1;
}

void __cxa_guard_abort(long long* guard)
{
}

// MSL can throw length_error, the game never does; a throw halts
void* __cxa_allocate_exception(unsigned int size)
{
    __builtin_trap();
}

void __cxa_free_exception(void* p)
{
}

void __cxa_throw(void* obj, void* type, void (*dtor)(void*))
{
    __builtin_trap();
}

void* __cxa_begin_catch(void* p)
{
    return p;
}

void __cxa_end_catch(void)
{
}

void __cxa_rethrow(void)
{
    __builtin_trap();
}

int __gxx_personality_v0(void)
{
    __builtin_trap();
}

void _Unwind_Resume(void* p)
{
    __builtin_trap();
}

const void* _ZTVN10__cxxabiv117__class_type_infoE[4];
const void* _ZTVN10__cxxabiv120__si_class_type_infoE[4];
