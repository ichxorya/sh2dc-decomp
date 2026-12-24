/* CFLAGS: -O2,p */
/* efRainDropDrawLINE (src/Effect/ef_rain.c, beta debug symbols, align) */
/* NON_MATCHING: score 118. Code, stack layout and order match; the original leaves a0/a1 unused from the z test to
 * the spotlight branch (z1 and the clamp lows sit in a2, the colour copy uses t0/a3/a2), this build does not. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32; typedef unsigned long long u64; typedef float f32;
extern f32 D_002D6E10, D_002D6E14, D_002D6E18, D_002D6E1C;
extern u64 *D_0064D810;
extern f32 D_010F6D50[], D_010F6C30;
extern s32 D_011C1DB0;
extern f32 D_011C1DC8;
extern f32 D_011C1DD0[], D_011C1DE0[], D_011C1E00, D_011C1E08, D_011C1E10[];

s32 HH_ClassWrapper_RotTrans_PerspectiveProjection_Clip(s32 *, f32 *, f32 *, f32 *, f32 *);
f32 HH_ClassWrapper_SpotLight_ColorRatio_Calculator(f32 *, f32 *, f32 *, f32, f32);
void spkCloseOpenDGiftag(u64, u64);

static inline s32 clamp(s32 v) {
    s32 lo = 0;
    s32 hi = 0xFF;
    asm {
        slt t6, v, lo
        slt t7, hi, v
        movn v, lo, t6
        movn v, hi, t7
    }
    return v;
}
static inline s32 clamp40(s32 v) {
    s32 lo = 0;
    s32 hi = 0x40;
    asm {
        slt t6, v, lo
        slt t7, hi, v
        movn v, lo, t6
        movn v, hi, t7
    }
    return v;
}
static inline s32 clamp50(s32 v) {
    s32 lo = 0;
    s32 hi = 0x50;
    asm {
        slt t6, v, lo
        slt t7, hi, v
        movn v, lo, t6
        movn v, hi, t7
    }
    return v;
}
static inline f32 fclamp1(register f32 v) {
    register f32 lo = 0.0f;
    register f32 hi = 1.0f;
    asm {
        .set noreorder
        max.s v, v, lo
        min.s v, v, hi
        .set reorder
    }
    return v;
}
#define FOG(o, w) { f32 b_ = (D_002D6E10 * D_002D6E18 - D_002D6E14 * D_002D6E1C) / (D_002D6E10 - D_002D6E14); f32 a_ = D_002D6E10 * D_002D6E14 * (D_002D6E1C - D_002D6E18) / (D_002D6E10 - D_002D6E14); o = clamp(b_ + w * a_); }
static inline void PK(u64 v) {
    u64 *p = D_0064D810;

    D_0064D810 = p + 1;
    *p = v;
}
#define RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)*(u32 *)&(q) << 32))
#define XYZF(v, f) ((u64)(v)[0] | ((u64)(v)[1] << 16) | ((u64)(v)[2] << 32) | ((u64)(f) << 56))
static inline u64 prim(void) {
    u64 v = 0x69;

    return v;
}
typedef struct {
    f32 pos[2][4];
    u8 col[4];
} Line;
typedef struct {
    u8 c[4];
} Col;

static inline f32 ratio64(f32 d) {
    return 64.0f / d;
}

void efRainDropDrawLINE(Line *l) {
    s32 sp[2][4];
    f32 q;
    u8 rgba[4];
    s8 dim[4];
    f32 z;
    s32 i;
    u8 fog;
    u32 alpha;

    q = 1.0f;
    for (i = 0; i < 2; i++) {
        if (HH_ClassWrapper_RotTrans_PerspectiveProjection_Clip(sp[i], &z, D_010F6D50, D_011C1E10, l->pos[i])) {
            return;
        }
    }
    if (sp[0][2] >= 0xFFFC || sp[1][2] >= 0xFFFC) {
        return;
    }
    alpha = (u8)clamp40((u32)(sp[0][2] * ratio64(D_010F6C30)));
    FOG(fog, z);
    *(Col *)rgba = *(Col *)l->col;
    dim[0] = rgba[0] - 0x40;
    dim[1] = rgba[1] - 0x40;
    dim[2] = rgba[2] - 0x40;
    if (D_011C1DB0) {
        f32 ratio = HH_ClassWrapper_SpotLight_ColorRatio_Calculator(D_011C1DD0, D_011C1DE0, l->pos[0], D_011C1E00, D_011C1E08);
        ratio = fclamp1(0.3f + ratio);
        alpha = (u8)clamp50((s32)(80.0f * ratio));
    } else {
        f32 half = D_011C1DC8 / 2.0f;
        alpha = (u8)clamp((s32)(alpha * half));
    }
    spkCloseOpenDGiftag(0x5400000000008000ULL, 0x41410);
    PK(prim());
    PK(RGBAQ((u8)dim[0], (u8)dim[1], (u8)dim[2], (u8)alpha, q));
    PK(XYZF(sp[0], fog));
    PK(RGBAQ(rgba[0], rgba[1], rgba[2], (u8)alpha, q));
    PK(XYZF(sp[1], fog));
}
