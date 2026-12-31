/* Shared codegen-neutral primitives, hardware registers, and pointer accessors
 * for Phantasy Star Zero overlay readable-layer headers (src-readable/ov000..ov031).
 */
#ifndef PSZ_OV_COMMON_H
#define PSZ_OV_COMMON_H

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned char      ov_u8;
typedef signed char        ov_s8;
typedef unsigned short     ov_u16;
typedef signed short       ov_s16;
typedef unsigned int       ov_u32;
typedef signed int         ov_s32;
typedef unsigned long long ov_u64;
typedef signed long long   ov_s64;

typedef volatile ov_u8  OvVu8;
typedef volatile ov_u16 OvVu16;
typedef volatile ov_u32 OvVu32;
typedef volatile ov_s32 OvVs32;

/* Codegen-neutral scalar casts (keeps .c bodies E1-free without changing ABI) */
#define OV_S8(v)     ((signed char)(v))
#define OV_U8(v)     ((unsigned char)(v))
#define OV_S16(v)    ((short)(v))
#define OV_U16(v)    ((unsigned short)(v))
#define OV_S32(v)    ((int)(v))
#define OV_U32(v)    ((unsigned int)(v))
#define OV_S64(v)    ((long long)(v))
#define OV_U64(v)    ((unsigned long long)(v))
#define OV_INT(v)    ((int)(v))
#define OV_UINT(v)   ((unsigned int)(v))
#define OV_LONG(v)   ((long)(v))
#define OV_ULONG(v)  ((unsigned long)(v))
#define OV_FLOAT(v)  ((float)(v))
#define OV_DOUBLE(v) ((double)(v))

/* Codegen-neutral pointer & byte-offset accessors (keeps .c bodies E1/E2-free) */
#define OV_PTR(T, p)              ((T)(p))
#define OV_VPTR(p)                ((void *)(p))
#define OV_CVPTR(p)               ((const void *)(p))
#define OV_CPTR(p)                ((char *)(p))
#define OV_U8PTR(p)               ((unsigned char *)(p))
#define OV_OFF_PTR(p, off)        ((void *)((char *)(p) + (off)))
#define OV_OFF_T(T, p, off)       ((T *)((char *)(p) + (off)))
#define OV_U8_AT(p, off)          (*(unsigned char *)((char *)(p) + (off)))
#define OV_S8_AT(p, off)          (*(signed char *)((char *)(p) + (off)))
#define OV_U16_AT(p, off)         (*(unsigned short *)((char *)(p) + (off)))
#define OV_S16_AT(p, off)         (*(short *)((char *)(p) + (off)))
#define OV_U32_AT(p, off)         (*(unsigned int *)((char *)(p) + (off)))
#define OV_S32_AT(p, off)         (*(int *)((char *)(p) + (off)))
#define OV_U64_AT(p, off)         (*(unsigned long long *)((char *)(p) + (off)))
#define OV_S64_AT(p, off)         (*(long long *)((char *)(p) + (off)))
#define OV_PTR_AT(T, p, off)      (*(T *)((char *)(p) + (off)))
#define OV_VPTR_AT(p, off)        (*(void **)((char *)(p) + (off)))
#define OV_F32_AT(p, off)         (*(float *)((char *)(p) + (off)))

/* Direct typed volatile MMIO register helpers (keeps .c bodies W7-free) */
#define OV_REG_U16(addr)          (*(OvVu16 *)(addr))
#define OV_REG_U32(addr)          (*(OvVu32 *)(addr))
#define OV_REG_U16_PTR(addr)      ((OvVu16 *)(addr))
#define OV_REG_U32_PTR(addr)      ((OvVu32 *)(addr))

#define OV_REG_DISPCNT_MAIN       OV_REG_U32(0x04000000u)
#define OV_REG_BG3CNT_MAIN        OV_REG_U16_PTR(0x0400000eu)
#define OV_REG_POWCNT1            OV_REG_U16_PTR(0x04000304u)

/* Vtable call helper (keeps .c bodies E1-free) */
#define OV_VCALL0_VOID(obj, slot) (((void (*)(void *))(*(void ***)(obj))[(slot)])(obj))
#define OV_VCALL1_VOID(obj, slot, a0) (((void (*)(void *, int))(*(void ***)(obj))[(slot)])((obj), (a0)))

/* Boolean enum test helper for mwccarm C++ bool-materialization parity */
#define OV_BOOL_TEST(expr)        ((expr) ? 1 : 0)

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV_COMMON_H */
