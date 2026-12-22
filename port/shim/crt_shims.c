/* CRT, MSL math, C++ array helpers, and wasm32 boot exports for native macOS port. */
#include "port_host_api.h"

/* Standard freestanding memory primitives (clang may emit calls to these) */
void *memcpy(void *dst, const void *src, unsigned long n) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    while (n--) *d++ = *s++;
    return dst;
}

void *memmove(void *dst, const void *src, unsigned long n) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    if (d < s) {
        while (n--) *d++ = *s++;
    } else if (d > s) {
        d += n;
        s += n;
        while (n--) *--d = *--s;
    }
    return dst;
}

void *memset(void *dst, int c, unsigned long n) {
    u8 *d = (u8 *)dst;
    u8 v = (u8)c;
    while (n--) *d++ = v;
    return dst;
}

void *__memcpy(void *dst, const void *src, unsigned long n) { return memcpy(dst, src, n); }
void __builtin__clear(void *dst, u32 len) { memset(dst, 0, len); }
int __signbitd(double x) { union { double d; u64 u; } v; v.d = x; return (int)(v.u >> 63); }
int __fpclassifyd(double x) {
    union { double d; u64 u; } v; v.d = x;
    u32 exp = (u32)((v.u >> 52) & 0x7ffu);
    u64 frac = v.u & 0x000fffffffffffffULL;
    if (exp == 0x7ffu) return frac ? 0 : 1; /* NAN / INF */
    if (exp == 0) return frac ? 4 : 2;      /* SUBNORMAL / ZERO */
    return 3; /* NORMAL */
}

/* C++ runtime array construct/destroy helpers (exact Metrowerks ARM signatures, no EH) */
extern void *FUN_020ba8a0(u32);

void FUN_0200c280(void *ptr, void *end, u32 size, void (*dtor)(void *)) {
    u8 *p = (u8 *)end;
    if (!dtor || !size) return;
    while (p > (u8 *)ptr) {
        p -= size;
        dtor(p);
    }
}

void *FUN_0200c2dc(u32 count, u32 size, u32 pad, void (*ctor)(void *), void (*dtor)(void *)) {
    u8 *ptr = (u8 *)FUN_020ba8a0(count * size + pad);
    (void)dtor;
    if (!ptr) return 0;
    if (pad != 0) {
        *(u32 *)(ptr + pad - 4) = count;
        if (pad >= 8) *(u32 *)(ptr + pad - 8) = size;
    }
    if (ctor) {
        u8 *p = ptr + pad;
        u32 i;
        for (i = 0; i < count; i++, p += size) ctor(p);
    }
    return ptr + pad;
}

void FUN_0200c394(void *ptr, u32 count, u32 size, void (*ctor)(void *), void (*dtor)(void *)) {
    u8 *p = (u8 *)ptr;
    u32 i;
    (void)dtor;
    if (p && ctor) {
        for (i = 0; i < count; i++, p += size) ctor(p);
    }
}

void FUN_0200c444(void *ptr, u32 count, u32 size, void (*dtor)(void *)) {
    u8 *p = (u8 *)ptr + count * size;
    if (ptr && dtor) {
        while (count--) {
            p -= size;
            dtor(p);
        }
    }
}

extern void FUN_020ba8b4(void *);
void FUN_0200c4d4(void *ptr, u32 count, u32 size, void (*dtor)(void *)) {
    FUN_0200c444(ptr, count, size, dtor);
}

void FUN_0200c530(void *ptr, u32 size, u32 pad, void (*dtor)(void *)) {
    if (!ptr) return;
    if (dtor) {
        FUN_0200c444(ptr, *((u32 *)ptr - 1), size, dtor);
    }
    FUN_020ba8b4((u8 *)ptr - pad);
}

/* MSL/ARM EABI 64-bit / 32-bit math & division helpers */
s64 FUN_0200a188(s64 a, s64 b) { return b ? (a / b) : 0; } /* _ll_sdiv */
u64 FUN_0200a338(u64 a, u64 b) { return b ? (a / b) : 0; } /* _ll_udiv */
u64 FUN_0200a344(u64 a, u64 b) { return b ? (a % b) : 0; } /* _ll_umod */
u64 FUN_0200a380(u64 a, u64 b) { return a * b; }           /* _ll_mul  */

/* _s32_div_f / _u32_div_f return quotient in r0 (low 32) and remainder in r1 (high 32).
 * Retail ARM9 (0x0200a3b4->0x0200a598 & 0x0200a5ac): when b == 0, returns r0 = a, r1 = 0 (#107). */
u64 FUN_0200a3a0(s32 a, s32 b) {
    if (b == 0) return (u64)(u32)a;
    if (a == (-2147483647 - 1) && b == -1) return (u64)0x80000000u;
    u32 q = (u32)(a / b);
    u32 r = (u32)(a % b);
    return ((u64)r << 32) | (u64)q;
}
u64 FUN_0200a5ac(u32 a, u32 b) {
    if (b == 0) return (u64)a;
    return ((u64)(a % b) << 32) | (u64)(a / b);
}
u64 FUN_0200a5b4(u32 a, u32 b) { return FUN_0200a5ac(a, b); }

/* ARM soft-float / double helpers (exact MSL ARM addresses, bit-exact IEEE-754) */
static inline float u2f(u32 u) { union { u32 i; float f; } x; x.i = u; return x.f; }
static inline u32 f2u(float f) { union { u32 i; float f; } x; x.f = f; return x.i; }
static inline double u2d(u64 u) { union { u64 i; double d; } x; x.i = u; return x.d; }
static inline u64 d2u(double d) { union { u64 i; double d; } x; x.d = d; return x.i; }

double FUN_02008400(double a, double b) { return a + b; }           /* _dadd */
u32    FUN_02008718(u64 a) { return f2u((float)u2d(a)); }           /* _d2f  */
s32    FUN_0200881c(double a) {                                     /* _dfix */
    if (a >= 2147483647.0) return 2147483647;
    if (a <= -2147483648.0) return (-2147483647 - 1);
    return (s32)a;
}
s64    FUN_02008868(double a) { return (s64)a; }                    /* _ll_sfrom_d */
double FUN_020088f4(s32 a) { return (double)a; }                    /* _dflt */
double FUN_02008934(u32 a) { return (double)a; }                    /* _dfltu */
double FUN_02008970(double a, double b) { return a * b; }           /* _dmul */
double FUN_02008cd4(double a) { return __builtin_sqrt(a); }         /* _dsqrt */
double FUN_02008e88(double a, double b) { return a - b; }           /* _dsub */
u32    FUN_0200923c(u32 a, u32 b) { return f2u(u2f(a) + u2f(b)); }  /* _fadd */
u32    FUN_02009814(u32 a, u32 b) { return f2u(u2f(a) / u2f(b)); }  /* _fdiv */
u64    FUN_02009bcc(u32 a) { return d2u((double)u2f(a)); }          /* _f2d  */
s32    FUN_02009c50(u32 a) {                                        /* _ffix */
    float f = u2f(a);
    if (f >= 2147483648.0f) return 2147483647;
    if (f <= -2147483648.0f) return (-2147483647 - 1);
    return (s32)f;
}
u32    FUN_02009c84(s32 a) { return f2u((float)a); }                /* _fflt */
u32    FUN_02009ccc(u32 a) { return f2u((float)a); }                /* _ffltu */
u32    FUN_02009d14(u32 a, u32 b) { return f2u(u2f(a) * u2f(b)); }  /* _fmul */
u32    FUN_02009f00(u32 a, u32 b) { return f2u(u2f(a) - u2f(b)); }  /* _fsub */
double FUN_0200a7a8(double a, double b) { return a / b; }           /* _ddiv */

/* Semihosting debug SWIs -> no-ops */
void FUN_0200acf0(u32 x) { (void)x; }
u32 FUN_0200ad04(void) { return 0; }
void FUN_0200ad18(void) {}

/* Freestanding vsnprintf/snprintf/printf for wasm32 (handles %s %c %d %i %u %x %X %p %% with width/zero-pad) */
static int psz_vsnprintf_impl(char *out, u32 max_len, const char *fmt, __builtin_va_list ap) {
    u32 pos = 0;
    if (!fmt) return 0;
    while (*fmt) {
        if (*fmt != '%') {
            if (out && pos + 1 < max_len) out[pos] = *fmt;
            pos++;
            fmt++;
            continue;
        }
        fmt++;
        int zero_pad = 0, left_align = 0, width = 0, is_long = 0;
        while (*fmt == '0' || *fmt == '-' || *fmt == '+' || *fmt == ' ') {
            if (*fmt == '0') zero_pad = 1;
            else if (*fmt == '-') left_align = 1;
            fmt++;
        }
        while (*fmt >= '0' && *fmt <= '9') { width = width * 10 + (*fmt - '0'); fmt++; }
        if (*fmt == '.') {
            fmt++;
            while (*fmt >= '0' && *fmt <= '9') fmt++;
        }
        while (*fmt == 'l' || *fmt == 'h') { if (*fmt == 'l') is_long++; fmt++; }
        char spec = *fmt ? *fmt++ : 0;
        char tmp[32];
        const char *str = tmp;
        int slen = 0;
        if (spec == '%') {
            tmp[0] = '%'; slen = 1;
        } else if (spec == 'c') {
            tmp[0] = (char)__builtin_va_arg(ap, int); slen = 1;
        } else if (spec == 's') {
            str = __builtin_va_arg(ap, const char *);
            if (!str) str = "(null)";
            while (str[slen]) slen++;
        } else if (spec == 'd' || spec == 'i' || spec == 'u' || spec == 'x' || spec == 'X' || spec == 'p') {
            u64 uv;
            int neg = 0;
            u32 base = (spec == 'x' || spec == 'X' || spec == 'p') ? 16u : 10u;
            const char *digs = (spec == 'X') ? "0123456789ABCDEF" : "0123456789abcdef";
            if (spec == 'd' || spec == 'i') {
                s64 sv = (is_long >= 2) ? __builtin_va_arg(ap, s64) : (s64)__builtin_va_arg(ap, s32);
                if (sv < 0) { neg = 1; uv = (u64)(-sv); } else { uv = (u64)sv; }
            } else {
                uv = (is_long >= 2) ? __builtin_va_arg(ap, u64) : (u64)__builtin_va_arg(ap, u32);
            }
            char rev[32];
            int rn = 0;
            if (uv == 0) rev[rn++] = '0';
            while (uv > 0) { rev[rn++] = digs[uv % base]; uv /= base; }
            if (neg) tmp[slen++] = '-';
            while (rn--) tmp[slen++] = rev[rn];
        } else {
            continue;
        }
        if (!left_align) {
            char pad = zero_pad ? '0' : ' ';
            while (slen < width) {
                if (out && pos + 1 < max_len) out[pos] = pad;
                pos++;
                width--;
            }
        }
        for (int i = 0; i < slen; i++) {
            if (out && pos + 1 < max_len) out[pos] = str[i];
            pos++;
        }
        while (slen < width) {
            if (out && pos + 1 < max_len) out[pos] = ' ';
            pos++;
            width--;
        }
    }
    if (out && max_len > 0) out[pos < max_len ? pos : max_len - 1] = '\0';
    return (int)pos;
}

int FUN_02003884(char *buf, u32 max_len, const char *fmt, __builtin_va_list ap) {
    return psz_vsnprintf_impl(buf, max_len, fmt, ap);
}

int FUN_020038ec(char *buf, u32 max_len, const char *fmt, ...) {
    __builtin_va_list ap;
    int r;
    __builtin_va_start(ap, fmt);
    r = psz_vsnprintf_impl(buf, max_len, fmt, ap);
    __builtin_va_end(ap);
    return r;
}

int FUN_020662b4(char *buf, u32 max_len, const char *fmt, ...) { /* OS_SNPrintf */
    __builtin_va_list ap;
    int r;
    __builtin_va_start(ap, fmt);
    r = psz_vsnprintf_impl(buf, max_len, fmt, ap);
    __builtin_va_end(ap);
    return r;
}

/* MSL __StringRead(void *stream, int ch, int act) — character reader for strtol/strtoul/strtod/atoi/atof */
int FUN_02003abc(void *p, int ch, int act) {
    struct { const u8 *NextChar; s32 NullCharDetected; } *isc = p;
    if (act == 0) {
        u8 c = *isc->NextChar;
        if (c == 0) {
            isc->NullCharDetected = 1;
            return -1;
        }
        isc->NextChar++;
        return (int)c;
    } else if (act == 1) {
        if (isc->NullCharDetected != 0) {
            isc->NullCharDetected = 0;
        } else {
            isc->NextChar--;
        }
        return ch;
    } else if (act == 2) {
        return isc->NullCharDetected;
    }
    return 0;
}

/* Clean-room C strtod (FUN_02005260) & atof (FUN_02005340) — replaces MSL BigInt __dec2num */
double FUN_02005260(const char *s, char **endptr) {
    const char *p = s;
    double val = 0.0;
    double sign = 1.0;
    int any = 0;

    if (!s) {
        if (endptr) *endptr = (char *)0;
        return 0.0;
    }
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r' || *p == '\f' || *p == '\v') p++;
    if (*p == '-') { sign = -1.0; p++; }
    else if (*p == '+') { p++; }

    while (*p >= '0' && *p <= '9') {
        val = val * 10.0 + (double)(*p - '0');
        p++;
        any = 1;
    }
    if (*p == '.') {
        double scale = 0.1;
        p++;
        while (*p >= '0' && *p <= '9') {
            val += (double)(*p - '0') * scale;
            scale *= 0.1;
            p++;
            any = 1;
        }
    }
    if (any && (*p == 'e' || *p == 'E')) {
        const char *ep = p + 1;
        int esign = 1, exp = 0, eany = 0;
        if (*ep == '-') { esign = -1; ep++; }
        else if (*ep == '+') { ep++; }
        while (*ep >= '0' && *ep <= '9') {
            if (exp < 308) exp = exp * 10 + (*ep - '0');
            ep++;
            eany = 1;
        }
        if (eany) {
            double pow10 = 1.0;
            int k;
            for (k = 0; k < exp; k++) pow10 *= 10.0;
            if (esign < 0) val /= pow10;
            else val *= pow10;
            p = ep;
        }
    }
    if (endptr) *endptr = (char *)(any ? p : s);
    return sign * val;
}

double FUN_02005340(const char *s) {
    return FUN_02005260(s, (char **)0);
}

int FUN_02066274(char *buf, const char *fmt, ...) { /* OS_SPrintf */
    __builtin_va_list ap;
    int r;
    __builtin_va_start(ap, fmt);
    r = psz_vsnprintf_impl(buf, 0x10000u, fmt, ap);
    __builtin_va_end(ap);
    return r;
}

int FUN_0200376c(const char *fmt, ...) {
    char buf[256];
    __builtin_va_list ap;
    int r;
    __builtin_va_start(ap, fmt);
    r = psz_vsnprintf_impl(buf, sizeof(buf), fmt, ap);
    __builtin_va_end(ap);
    psz_host_log((u32)(unsigned long)buf);
    return r;
}

/* WASM32-ABI varargs overrides for ARM9 functions that hand-rolled ARM32
 * stack-relative VA_START (&last + 4) in src/arm9/. */
extern u8 g_arm9_mem[];
extern void FUN_0200c938(void *, u32);
extern u32  FUN_020c3f00(s8 *, const s8 *, u32);
extern void FUN_020c4320(s8 *, int, int, u32, int);
extern void FUN_020c439c(s8 *, u32, u32, int, u32);
extern int  FUN_0206c044(int, const char *, char *);

int FUN_020c3f90(s8 *dest, u32 capacity, const s8 *format, ...) {
    __builtin_va_list args;
    s8 *scratch = (s8 *)(g_arm9_mem + (0x0211ced8u - 0x02000000u));
    const s8 *fmt_int = (const s8 *)(g_arm9_mem + (0x020fcb64u - 0x02000000u));
    const s8 *fmt_flt = (const s8 *)(g_arm9_mem + (0x020fcb68u - 0x02000000u));
    int ch;
    int zero;
    int side;
    int width;
    int precision;
    int integer;
    int local_length_int;
    int local_length_flt;
    s8 *end;

    if (!dest || !format || dest == format || capacity < 1u) {
        return 0;
    }

    __builtin_va_start(args, format);
    end = dest;
    while ((ch = format[0]) != 0 && capacity >= 1u) {
        if (ch == '%') {
            int index = 1;
            zero = 0;
            side = 0;
            width = 0;
            precision = 0;

            if (format[index] == '-') {
                index++;
                side = 1;
            }
            if (format[index] == '0') {
                index++;
                zero = 1;
            }
            if (format[index] >= '0' && format[index] <= '9') {
                width = format[index] - '0';
                index++;
                if (format[index] >= '0' && format[index] <= '9') {
                    width = width * 10 + (format[index] - '0');
                    index++;
                }
                if (side == 0) {
                    side = 2;
                }
            }
            if (format[index] == '.') {
                precision = format[index + 1] - '0';
                if (format[index + 2] >= '0' && format[index + 2] <= '9') {
                    precision = precision * 10 + (format[index + 2] - '0');
                }
                index += 3;
            }
            if (width >= 20 || (precision > 0 && width + 1 + precision >= 20)) {
                precision = 0;
                if (width >= 20) {
                    width = 19;
                }
            }

            switch (format[index]) {
            case 'c':
            case 'C': {
                s8 c = (s8)__builtin_va_arg(args, int);
                if (c != 0) {
                    *dest = c;
                    dest++;
                    capacity--;
                }
                format += index + 1;
                break;
            }
            case 'd':
            case 'D':
            case 'i':
            case 'I': {
                s8 integer_text[128];
                s8 *p;
                u32 copied;
                integer = __builtin_va_arg(args, int);
                local_length_int = 0;
                FUN_0200c938(integer_text, 128u);
                FUN_020038ec((char *)integer_text, 128u, (const char *)fmt_int, integer);
                p = scratch;
                while (integer_text[local_length_int] != 0) {
                    *p++ = integer_text[local_length_int++];
                }
                *p = 0;
                FUN_020c4320(scratch, width, side, 20u, zero ? '0' : ' ');
                copied = FUN_020c3f00(dest, scratch, capacity);
                dest += copied;
                capacity -= copied;
                format += index + 1;
                break;
            }
            case 'e':
            case 'E':
            case 'f':
            case 'F':
            case 'g':
            case 'G': {
                s8 float_text[128];
                float single = (float)__builtin_va_arg(args, double);
                int n, trim;
                u32 copied;
                local_length_flt = 0;
                FUN_0200c938(float_text, 128u);
                FUN_020038ec((char *)float_text, 128u, (const char *)fmt_flt, (double)single);
                n = 0;
                trim = -1;
                while (float_text[n] != 0) {
                    if (float_text[n] == '0') {
                        if (trim == -1) trim = n - 1;
                    } else {
                        trim = -1;
                    }
                    n++;
                }
                if (trim > 0) {
                    if (trim < 126) trim++;
                    float_text[trim] = 0;
                }
                while (float_text[local_length_flt] != 0) {
                    local_length_flt++;
                }
                FUN_020c439c(scratch, (u32)width, (u32)precision, side, 20u);
                copied = FUN_020c3f00(dest, scratch, capacity);
                dest += copied;
                capacity -= copied;
                format += index + 1;
                break;
            }
            case 's':
            case 'S': {
                const s8 *text = __builtin_va_arg(args, const s8 *);
                if (text != (const s8 *)0) {
                    u32 copied = FUN_020c3f00(dest, text, capacity);
                    if ((int)copied >= 1) {
                        dest += copied;
                        capacity -= copied;
                    }
                }
                format += index + 1;
                break;
            }
            case '%':
                *dest = '%';
                dest++;
                capacity--;
                format += index + 1;
                break;
            case 'x':
            case 'X': {
                u32 bits = __builtin_va_arg(args, u32);
                int j = 0;
                int n;
                u32 copied;
                for (n = 0; n < 8; n++) {
                    int nibble;
                    scratch[j] = (s8)(bits & (0xf0000000u >> (n * 4)));
                    nibble = scratch[j];
                    if (nibble > 0 || j > 1) {
                        scratch[j] = (s8)((nibble >> ((7 - n) * 4)) + '0');
                        j++;
                    }
                }
                scratch[j] = 0;
                copied = FUN_020c3f00(dest, scratch, capacity);
                dest += copied;
                capacity -= copied;
                format += index + 1;
                break;
            }
            case 'o':
            case 'O':
            default:
                *dest = (s8)ch;
                capacity--;
                dest++;
                format++;
                break;
            }
        } else {
            *dest = (s8)ch;
            capacity--;
            dest++;
            format++;
        }
    }

    if (capacity >= 1u) {
        end = dest;
    } else if (dest - 1 > end) {
        end = dest - 1;
    }
    *end = 0;
    __builtin_va_end(args);
    return 1;
}

int FUN_0206bfa0(int a, const char *fmt, ...) {
    __builtin_va_list ap;
    int r;
    __builtin_va_start(ap, fmt);
    r = FUN_0206c044(a, fmt, (char *)ap);
    __builtin_va_end(ap);
    return r;
}

extern int FUN_02052f80(void);
extern void FUN_020673d4(void *, int);
int FUN_02052fe4(u32 count, ...) {
    int status = FUN_02052f80();
    __builtin_va_list ap;
    u16 value;
    int result;
    u8 *mgr;
    if (status) return status;
    mgr = *(u8 **)(g_arm9_mem + (0x02110b00u - 0x02000000u) + 4u);
    FUN_020673d4(*(void **)(mgr + 4), 2);
    value = **(u16 **)(mgr + 4);
    __builtin_va_start(ap, count);
    result = 3;
    while (count) {
        if (__builtin_va_arg(ap, u32) == (u32)value) result = 0;
        count--;
    }
    __builtin_va_end(ap);
    return result;
}

extern void *FUN_02052dfc(void);
extern void FUN_020673f0(void *, int);
extern void FUN_02066f34(void *, void *, int);
extern int FUN_020688c0(int, void *, int);
int FUN_02052e54(u16 tag, u16 count, ...) {
    int result;
    __builtin_va_list ap;
    int i;
    u8 *p = (u8 *)FUN_02052dfc();
    if (!p) return 8;
    *(u16 *)(p + 0) = tag;
    __builtin_va_start(ap, count);
    for (i = 0; i < (int)count; i++) {
        *(u32 *)(p + 4 + i * 4) = __builtin_va_arg(ap, u32);
    }
    __builtin_va_end(ap);
    FUN_020673f0(p, 256);
    result = FUN_020688c0(10, p, 0);
    FUN_02066f34(g_arm9_mem + (0x02110b08u - 0x02000000u), p, 1);
    return result < 0 ? 8 : 2;
}

/* ARM9 NitroMain boot entry points exported to macOS host */
extern void FUN_0200acec(void); /* NitroStaticInit */
extern void FUN_02000b98(void); /* NitroStartUp */
extern int FUN_0200c95c(void);  /* App_Init */
extern int FUN_0200cbb8(void);  /* App_TickFrame */
extern void FUN_0200cb20(void); /* App_Shutdown */
extern void (*DAT_020f6058[])(void); /* ARM9 __sinit C++ global constructor table (37 entries) */

__attribute__((export_name("psz_boot_init")))
int psz_boot_init(void) {
    int i;
    psz_host_log((u32)(unsigned long)"[psz] Running ARM9 __sinit (37 ctors) + NitroStartUp + App_Init...");
    FUN_0200acec();
    for (i = 0; DAT_020f6058[i] != (void (*)(void))0; i++) {
        DAT_020f6058[i]();
    }
    FUN_02000b98();
    {
        int rc = FUN_0200c95c();
        psz_host_log_hex((u32)(unsigned long)"[psz] App_Init returned", (u32)rc, 0);
        return rc;
    }
}

__attribute__((export_name("psz_boot_frame")))
int psz_boot_frame(void) {
    return FUN_0200cbb8();
}

__attribute__((export_name("psz_boot_shutdown")))
void psz_boot_shutdown(void) {
    FUN_0200cb20();
}
