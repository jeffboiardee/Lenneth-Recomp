#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>
typedef unsigned __int128 u128;
struct St { uint64_t x[31]; uint64_t nzcv; alignas(16) u128 v[32]; };
extern "C" { St *g_st; unsigned char *g_buf; }
alignas(16) static unsigned char bufA[8192], bufB[8192], bufC[8192];
static uint64_t rng = 88172645463325252ULL;
static uint64_t rnd();
extern "C" uint64_t rnd_small() { return rnd(); }
static uint64_t rnd() { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }
static uint64_t val() {
    static const uint64_t edge[] = {0, 1, 2, 0xffffffffffffffffULL, 0x7fffffff, 0x80000000ULL, 0xffffffff, 0x8000000000000000ULL, 0x7fffffffffffffffULL, 0xffff8000ULL, 0x7fff, 0x8000, 0xfffffffffffff000ULL, 0x1000, 0x3f800000, 0xbf800000, 0x40490fdb, 0x3ff0000000000000ULL, 0xc059000000000000ULL};
    switch (rnd() % 6) {
    case 0: return edge[rnd() % (sizeof edge / 8)];
    case 1: return rnd() & 0xffff;
    case 2: return (uint64_t)(int64_t)(int32_t)(rnd() & 0xffffffff);
    case 3: { float f = (float)((int)(rnd() % 20001) - 10000) / 7.0f; uint32_t b; memcpy(&b, &f, 4); return b | ((rnd() & 1) ? 0 : (rnd() << 32)); }
    case 4: { double d = (double)((int)(rnd() % 20001) - 10000) / 7.0; uint64_t b; memcpy(&b, &d, 8); return b; }
    default: return rnd();
    }
}
static bool isnan32(uint32_t b) { return (b & 0x7f800000) == 0x7f800000 && (b & 0x7fffff); }
static bool isnan64(uint64_t b) { return (b & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (b & 0xfffffffffffffULL); }
extern "C" uint64_t rnd_small();
extern "C" int run_one(const char *name, void (*nat)(St *), void (*cc)(St *), void (*su)(St *)) {
    if (getenv("DT_TRACE")) printf("RUN %s\n", name);
    for (int t = 0; t < 400; ++t) {
        St a; memset(&a, 0, sizeof a);
        for (int r = 0; r < 31; ++r) a.x[r] = val();
        for (int r = 0; r < 32; ++r) a.v[r] = ((u128)val() << 64) | val();
        a.nzcv = (rnd() & 0xf) << 28;
        for (int k = 0; k < 8192; ++k) bufA[k] = (unsigned char)rnd();
        memcpy(bufB, bufA, 8192); memcpy(bufC, bufA, 8192);
        St b = a, c = a;
        g_buf = bufB; su(&b); g_buf = bufC; su(&c);
        // the C side sees addresses into bufC; the base was set per run
        nat(&b); cc(&c);
        if (memcmp(bufB, bufC, 8192)) { int k = 0; while (bufB[k] == bufC[k]) ++k; printf("MEM %s | byte %d native=%02x c=%02x\n", name, k - 4096, bufB[k], bufC[k]); return 1; }
        for (int r = 0; r < 31; ++r) { if (b.x[r] >= (uint64_t)bufB && b.x[r] < (uint64_t)bufB + 8192) b.x[r] = b.x[r] - (uint64_t)bufB + (uint64_t)bufC; }
        for (int r = 0; r < 29; ++r) {
            if (r == 18) continue;
            if (b.x[r] != c.x[r]) { printf("MISMATCH %s | x%d native=%llx c=%llx (in x0..x3=%llx %llx %llx %llx)\n", name, r, (unsigned long long)b.x[r], (unsigned long long)c.x[r], (unsigned long long)a.x[0], (unsigned long long)a.x[1], (unsigned long long)a.x[2], (unsigned long long)a.x[3]); return 1; }
        }
        for (int r = 0; r < 32; ++r) {
            if (b.v[r] == c.v[r]) continue;
            uint64_t bl = (uint64_t)b.v[r], cl = (uint64_t)c.v[r];
            if ((b.v[r] >> 64) == (c.v[r] >> 64) && (uint32_t)(bl >> 32) == (uint32_t)(cl >> 32) && isnan32((uint32_t)bl) && isnan32((uint32_t)cl)) continue;
            if ((b.v[r] >> 64) == (c.v[r] >> 64) && isnan64(bl) && isnan64(cl)) continue;
            printf("MISMATCH %s | v%d native=%016llx%016llx c=%016llx%016llx\n", name, r, (unsigned long long)(b.v[r] >> 64), (unsigned long long)bl, (unsigned long long)(c.v[r] >> 64), (unsigned long long)cl);
            return 1;
        }
        if (b.nzcv != c.nzcv) { printf("FLAGS %s | native=%llx c=%llx in nzcv=%llx\n", name, (unsigned long long)b.nzcv >> 28, (unsigned long long)c.nzcv >> 28, (unsigned long long)a.nzcv >> 28); return 1; }
    }
    return 0;
}
#define C(n) extern "C" int chunk_##n();
C(0) C(1) C(2) C(3) C(4) C(5) C(6) C(7) C(8) C(9)
int main() { setvbuf(stdout, nullptr, _IONBF, 0); int bad = chunk_0() + chunk_1() + chunk_2() + chunk_3() + chunk_4() + chunk_5() + chunk_6() + chunk_7() + chunk_8() + chunk_9(); printf("total bad %d\n", bad); }
