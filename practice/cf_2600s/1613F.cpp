#include <bits/stdc++.h>
using namespace std;


#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2")
//#define GREATERIC_DEBUG


#ifdef GREATERIC_DEBUG
  #define PRINTVEC(vec) do { \
    fprintf(stderr, "%s:  ", #vec); \
    for (const auto& _x : (vec))  fprintf(stderr, "%d ", _x); \
    fprintf(stderr, "\n"); \
  } while (0)
  #define PRINTVECL(vec) do { \
    fprintf(stderr, "%s:  ", #vec); \
    for (const auto& _x : (vec))  fprintf(stderr, "%lld ", _x); \
    fprintf(stderr, "\n"); \
  } while (0)
  #define PRINTMAP(map) do { \
    fprintf(stderr, "%s:   ", #map); \
    for (const auto& _p : (map))  fprintf(stderr, "%d->%d  ", _p.first, _p.second); \
    fprintf(stderr, "\n"); \
  } while (0)
  #define PRINTVECP(vec) do { \
    fprintf(stderr, "%s:   ", #vec); \
    for (const auto& _p : (vec))  fprintf(stderr, "[%d %d],  ", _p.first, _p.second); \
    fprintf(stderr, "\n"); \
  } while (0)
  #define PRINTVECPL(vec) do { \
    fprintf(stderr, "%s:   ", #vec); \
    for (const auto& _p : (vec))  fprintf(stderr, "[%lld %lld],  ", _p.first, _p.second); \
    fprintf(stderr, "\n"); \
  } while (0)
  #define PRINTVECB(vec) do { \
    fprintf(stderr, "%s:   ", #vec); \
    for (const auto& _p : (vec))  fprintf(stderr, "%s,  ", _p ? "true" : "false"); \
    fprintf(stderr, "\n"); \
  } while (0)
#else
  #define fprintf(...)
  #define PRINTVEC(...)
  #define PRINTVECL(...)
  #define PRINTMAP(...)
  #define PRINTVECP(...)
  #define PRINTVECPL(...)
  #define PRINTVECB(...)
#endif
//#define long int64_t
#define pb push_back
#define LONG(x) ((long) (x))
#define INT(x) ((int) (x))
#define FORI(x) for (int i = 0; i < (x); i++)
#define FORI1(x) for (int i = 1; i <= (x); i++)
using pairii = pair<int, int>;
using pairll = pair<long, long>;
using AdjList = vector<vector<int>>;
// Positive numbers only
constexpr static inline int ceildiv(int a, int b) { return (a + b - 1) / b; }
constexpr static inline long ceildivl(long a, long b) { return (a + b - 1) / b; }
// Round :a: down or up to the closest multiple of :b:
constexpr static inline int rounddown(int a, int b) { return (a / b) * b; }
constexpr static inline int roundup(int a, int b) { return ceildiv(a, b) * b; }
//constexpr static long MOD = 1'000'000'007LL;
//constexpr static long MOD =   998'244'353LL;
#pragma GCC target("avx2")
#include <immintrin.h>
using int64 = int64_t;
constexpr static int64_t FFTMOD = 998'244'353LL;
namespace ntt_detail {
constexpr uint32_t MOD = 998'244'353u;
constexpr uint32_t MOD2 = MOD * 2u;
constexpr uint32_t PRIMITIVE_ROOT = 3u;
constexpr uint32_t MONT_R = static_cast<uint32_t>((1ULL << 32) % MOD);
constexpr uint32_t MONT_R2 = static_cast<uint32_t>((uint64_t(MONT_R) * MONT_R) % MOD);
// Compute -MOD^{-1} mod 2^32 via Newton's method.
constexpr uint32_t compute_neg_inv() {
  uint32_t inv = 1;
  for (int i = 0; i < 5; ++i) inv *= 2u - MOD * inv;
  return -inv;
}
constexpr uint32_t NEG_INV = compute_neg_inv();
static_assert(uint32_t(NEG_INV * MOD) == uint32_t(-1), "NEG_INV check");
constexpr inline uint32_t shrink1(uint32_t x) { return x >= MOD ? x - MOD : x; }
constexpr inline uint32_t shrink2(uint32_t x) { return x >= MOD2 ? x - MOD2 : x; }

// Returns a * b * R^{-1} mod MOD in [0, 2*MOD) for a*b < MOD * 2^32.
constexpr inline uint32_t mont_mul(uint32_t a, uint32_t b) {
  uint64_t prod = uint64_t(a) * b;
  uint32_t t = static_cast<uint32_t>(prod) * NEG_INV;
  return static_cast<uint32_t>((prod + uint64_t(t) * MOD) >> 32);
}

constexpr inline uint32_t to_mont(uint32_t x) { return shrink1(mont_mul(x, MONT_R2)); }

constexpr inline uint32_t mod_pow_u32(uint32_t base, uint64_t exp) {
  uint32_t res = 1;
  uint64_t b = base % MOD;
  while (exp > 0) {
    if (exp & 1) res = static_cast<uint32_t>((res * b) % MOD);
    b = (b * b) % MOD;
    exp >>= 1;
  }
  return res;
}

struct Roots {
  static constexpr int MAX_LOG = 23;
  uint32_t imag = 0, iimag = 0;
  uint32_t imag_ni = 0, iimag_ni = 0;
  std::array<uint32_t, MAX_LOG + 1> rate3{}, irate3{};
  // Stepped rate tables for advancing s by 2, 4, 8 blocks at once.
  std::array<uint32_t, MAX_LOG + 1> rate3_2{}, rate3_4{}, rate3_8{};
  std::array<uint32_t, MAX_LOG + 1> irate3_2{}, irate3_4{}, irate3_8{};
  // First 8 radix-4 twiddles w1(0..7), w2(0..7), w3(0..7) in Montgomery form.
  std::array<uint32_t, 8> w1_init{}, w2_init{}, w3_init{};
  std::array<uint32_t, 8> iw1_init{}, iw2_init{}, iw3_init{};
  std::array<uint32_t, MAX_LOG + 1> inv_n_r2{}, inv_n_r{};

  constexpr Roots() {
    uint32_t root[MAX_LOG + 1]{};
    uint32_t iroot[MAX_LOG + 1]{};
    root[MAX_LOG] = mod_pow_u32(PRIMITIVE_ROOT, (MOD - 1) >> MAX_LOG);
    iroot[MAX_LOG] = mod_pow_u32(root[MAX_LOG], MOD - 2);
    for (int i = MAX_LOG - 1; i >= 0; --i) {
      root[i] = static_cast<uint32_t>((uint64_t(root[i + 1]) * root[i + 1]) % MOD);
      iroot[i] = static_cast<uint32_t>((uint64_t(iroot[i + 1]) * iroot[i + 1]) % MOD);
    }
    imag = to_mont(root[2]);
    iimag = to_mont(iroot[2]);
    imag_ni = imag * NEG_INV;
    iimag_ni = iimag * NEG_INV;

    uint32_t prod = 1, iprod = 1;
    for (int i = 0; i <= MAX_LOG - 3; ++i) {
      uint32_t r3 = static_cast<uint32_t>((uint64_t(root[i + 3]) * iprod) % MOD);
      uint32_t ir3 = static_cast<uint32_t>((uint64_t(iroot[i + 3]) * prod) % MOD);
      rate3[i] = to_mont(r3);
      irate3[i] = to_mont(ir3);
      prod = static_cast<uint32_t>((uint64_t(prod) * root[i + 3]) % MOD);
      iprod = static_cast<uint32_t>((uint64_t(iprod) * iroot[i + 3]) % MOD);
    }

    uint32_t w = MONT_R, iw = MONT_R;
    for (int s = 0; s < 8; ++s) {
      w1_init[s] = w;
      w2_init[s] = shrink1(mont_mul(w, w));
      w3_init[s] = shrink1(mont_mul(w, w2_init[s]));
      iw1_init[s] = iw;
      iw2_init[s] = shrink1(mont_mul(iw, iw));
      iw3_init[s] = shrink1(mont_mul(iw, iw2_init[s]));
      int tz = 0;
      int tmp = ~s;
      while ((tmp & 1) == 0) { tmp >>= 1; ++tz; }
      w = shrink1(mont_mul(w, rate3[tz]));
      iw = shrink1(mont_mul(iw, irate3[tz]));
    }

    // w1(2*(k+1)) = w1(2*k) * (w1(1) * rate3[1 + ctz(~k)])
    // w1(4*(k+1)) = w1(4*k) * (w1(3) * rate3[2 + ctz(~k)])
    // w1(8*(k+1)) = w1(8*k) * (w1(7) * rate3[3 + ctz(~k)])
    for (int i = 0; i <= MAX_LOG - 4; ++i) {
      rate3_2[i] = shrink1(mont_mul(w1_init[1], rate3[i + 1]));
      irate3_2[i] = shrink1(mont_mul(iw1_init[1], irate3[i + 1]));
    }
    for (int i = 0; i <= MAX_LOG - 5; ++i) {
      rate3_4[i] = shrink1(mont_mul(w1_init[3], rate3[i + 2]));
      irate3_4[i] = shrink1(mont_mul(iw1_init[3], irate3[i + 2]));
    }
    for (int i = 0; i <= MAX_LOG - 6; ++i) {
      rate3_8[i] = shrink1(mont_mul(w1_init[7], rate3[i + 3]));
      irate3_8[i] = shrink1(mont_mul(iw1_init[7], irate3[i + 3]));
    }

    uint32_t inv2 = (MOD + 1) / 2;
    uint32_t inv_n = 1;
    for (int i = 0; i <= MAX_LOG; ++i) {
      inv_n_r[i] = to_mont(inv_n);
      inv_n_r2[i] = to_mont(inv_n_r[i]);
      inv_n = static_cast<uint32_t>((uint64_t(inv_n) * inv2) % MOD);
    }
  }
};

constexpr Roots ROOTS{};

inline uint32_t normalize_i64(int64_t v) {
  if (static_cast<uint64_t>(v) < static_cast<uint64_t>(MOD)) {
    return static_cast<uint32_t>(v);
  }
  v %= FFTMOD;
  if (v < 0) v += FFTMOD;
  return static_cast<uint32_t>(v);
}

inline void normalize_copy_i64(const int64_t* src, uint32_t* dst, size_t n) {
  size_t i = 0;
#if defined(__AVX2__)
  const __m256i vmod = _mm256_set1_epi64x(FFTMOD);
  const __m256i vneg1 = _mm256_set1_epi64x(-1);
  for (; i + 8 <= n; i += 8) {
    __m256i v0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + i));
    __m256i v1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + i + 4));
    __m256i ok0 = _mm256_and_si256(_mm256_cmpgt_epi64(vmod, v0), _mm256_cmpgt_epi64(v0, vneg1));
    __m256i ok1 = _mm256_and_si256(_mm256_cmpgt_epi64(vmod, v1), _mm256_cmpgt_epi64(v1, vneg1));
    if (_mm256_movemask_pd(_mm256_castsi256_pd(_mm256_and_si256(ok0, ok1))) == 0xF) {
      // Pack 8 int64 values (all in [0, MOD)) into 8 uint32 values.
      __m256 shuf = _mm256_shuffle_ps(_mm256_castsi256_ps(v0), _mm256_castsi256_ps(v1), 0x88);
      __m256i packed = _mm256_permute4x64_epi64(_mm256_castps_si256(shuf), 0xD8);
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + i), packed);
    } else {
      for (size_t k = 0; k < 8; ++k) dst[i + k] = normalize_i64(src[i + k]);
    }
  }
#endif
  for (; i < n; ++i) dst[i] = normalize_i64(src[i]);
}

#if defined(__AVX2__)

inline __m256i v_shrink2(__m256i x, __m256i vmod2) {
  return _mm256_min_epu32(x, _mm256_sub_epi32(x, vmod2));
}

inline __m256i v_shrink1(__m256i x, __m256i vmod) {
  return _mm256_min_epu32(x, _mm256_sub_epi32(x, vmod));
}

inline __m256i v_mont_mul_bcast(__m256i x, __m256i vw, __m256i vw_ni, __m256i vmod) {
  __m256i x_odd = _mm256_srli_epi64(x, 32);
  __m256i p0 = _mm256_mul_epu32(x, vw);
  __m256i t0 = _mm256_mul_epu32(x, vw_ni);
  __m256i p1 = _mm256_mul_epu32(x_odd, vw);
  __m256i t1 = _mm256_mul_epu32(x_odd, vw_ni);
  __m256i u0 = _mm256_mul_epu32(t0, vmod);
  __m256i u1 = _mm256_mul_epu32(t1, vmod);
  __m256i s0 = _mm256_add_epi64(p0, u0);
  __m256i s1 = _mm256_add_epi64(p1, u1);
  return _mm256_blend_epi32(_mm256_srli_epi64(s0, 32), s1, 0xAA);
}

inline __m256i v_mont_mul(__m256i a, __m256i b, __m256i vmod, __m256i vneginv) {
  __m256i a_odd = _mm256_srli_epi64(a, 32);
  __m256i b_odd = _mm256_srli_epi64(b, 32);
  __m256i p0 = _mm256_mul_epu32(a, b);
  __m256i p1 = _mm256_mul_epu32(a_odd, b_odd);
  __m256i t0 = _mm256_mul_epu32(p0, vneginv);
  __m256i t1 = _mm256_mul_epu32(p1, vneginv);
  __m256i u0 = _mm256_mul_epu32(t0, vmod);
  __m256i u1 = _mm256_mul_epu32(t1, vmod);
  __m256i s0 = _mm256_add_epi64(p0, u0);
  __m256i s1 = _mm256_add_epi64(p1, u1);
  return _mm256_blend_epi32(_mm256_srli_epi64(s0, 32), s1, 0xAA);
}

inline void v_radix4_fwd_bcast(__m256i& a0, __m256i& a1, __m256i& a2, __m256i& a3,
                               __m256i vw1, __m256i vw1_ni,
                               __m256i vw2, __m256i vw2_ni,
                               __m256i vw3, __m256i vw3_ni,
                               __m256i vimag, __m256i vimag_ni,
                               __m256i vmod, __m256i vmod2) {
  a0 = v_shrink2(a0, vmod2);
  a1 = v_mont_mul_bcast(a1, vw1, vw1_ni, vmod);
  a2 = v_mont_mul_bcast(a2, vw2, vw2_ni, vmod);
  a3 = v_mont_mul_bcast(a3, vw3, vw3_ni, vmod);
  __m256i a0a2 = v_shrink2(_mm256_add_epi32(a0, a2), vmod2);
  __m256i a0s2 = v_shrink2(_mm256_sub_epi32(_mm256_add_epi32(a0, vmod2), a2), vmod2);
  __m256i a1a3 = v_shrink2(_mm256_add_epi32(a1, a3), vmod2);
  __m256i a1s3_i = v_mont_mul_bcast(_mm256_sub_epi32(_mm256_add_epi32(a1, vmod2), a3),
                                    vimag, vimag_ni, vmod);
  a0 = _mm256_add_epi32(a0a2, a1a3);
  a1 = _mm256_sub_epi32(_mm256_add_epi32(a0a2, vmod2), a1a3);
  a2 = _mm256_add_epi32(a0s2, a1s3_i);
  a3 = _mm256_sub_epi32(_mm256_add_epi32(a0s2, vmod2), a1s3_i);
}

inline void v_radix4_fwd_vec(__m256i& a0, __m256i& a1, __m256i& a2, __m256i& a3,
                             __m256i vw1, __m256i vw2, __m256i vw3,
                             __m256i vimag, __m256i vimag_ni,
                             __m256i vmod, __m256i vmod2, __m256i vneginv) {
  a0 = v_shrink2(a0, vmod2);
  a1 = v_mont_mul(a1, vw1, vmod, vneginv);
  a2 = v_mont_mul(a2, vw2, vmod, vneginv);
  a3 = v_mont_mul(a3, vw3, vmod, vneginv);
  __m256i a0a2 = v_shrink2(_mm256_add_epi32(a0, a2), vmod2);
  __m256i a0s2 = v_shrink2(_mm256_sub_epi32(_mm256_add_epi32(a0, vmod2), a2), vmod2);
  __m256i a1a3 = v_shrink2(_mm256_add_epi32(a1, a3), vmod2);
  __m256i a1s3_i = v_mont_mul_bcast(_mm256_sub_epi32(_mm256_add_epi32(a1, vmod2), a3),
                                    vimag, vimag_ni, vmod);
  a0 = _mm256_add_epi32(a0a2, a1a3);
  a1 = _mm256_sub_epi32(_mm256_add_epi32(a0a2, vmod2), a1a3);
  a2 = _mm256_add_epi32(a0s2, a1s3_i);
  a3 = _mm256_sub_epi32(_mm256_add_epi32(a0s2, vmod2), a1s3_i);
}

inline void v_radix4_inv_bcast(__m256i& a0, __m256i& a1, __m256i& a2, __m256i& a3,
                               __m256i vw1, __m256i vw1_ni,
                               __m256i vw2, __m256i vw2_ni,
                               __m256i vw3, __m256i vw3_ni,
                               __m256i viimag, __m256i viimag_ni,
                               __m256i vmod, __m256i vmod2) {
  __m256i a0a1 = v_shrink2(_mm256_add_epi32(a0, a1), vmod2);
  __m256i a2a3 = v_shrink2(_mm256_add_epi32(a2, a3), vmod2);
  __m256i a0s1 = v_shrink2(_mm256_sub_epi32(_mm256_add_epi32(a0, vmod2), a1), vmod2);
  __m256i a2s3_i = v_mont_mul_bcast(_mm256_sub_epi32(_mm256_add_epi32(a2, vmod2), a3),
                                    viimag, viimag_ni, vmod);
  a0 = v_shrink2(_mm256_add_epi32(a0a1, a2a3), vmod2);
  a1 = v_mont_mul_bcast(_mm256_add_epi32(a0s1, a2s3_i), vw1, vw1_ni, vmod);
  a2 = v_mont_mul_bcast(_mm256_sub_epi32(_mm256_add_epi32(a0a1, vmod2), a2a3), vw2, vw2_ni, vmod);
  a3 = v_mont_mul_bcast(_mm256_sub_epi32(_mm256_add_epi32(a0s1, vmod2), a2s3_i), vw3, vw3_ni, vmod);
}

inline void v_radix4_inv_vec(__m256i& a0, __m256i& a1, __m256i& a2, __m256i& a3,
                             __m256i vw1, __m256i vw2, __m256i vw3,
                             __m256i viimag, __m256i viimag_ni,
                             __m256i vmod, __m256i vmod2, __m256i vneginv) {
  __m256i a0a1 = v_shrink2(_mm256_add_epi32(a0, a1), vmod2);
  __m256i a2a3 = v_shrink2(_mm256_add_epi32(a2, a3), vmod2);
  __m256i a0s1 = v_shrink2(_mm256_sub_epi32(_mm256_add_epi32(a0, vmod2), a1), vmod2);
  __m256i a2s3_i = v_mont_mul_bcast(_mm256_sub_epi32(_mm256_add_epi32(a2, vmod2), a3),
                                    viimag, viimag_ni, vmod);
  a0 = v_shrink2(_mm256_add_epi32(a0a1, a2a3), vmod2);
  a1 = v_mont_mul(_mm256_add_epi32(a0s1, a2s3_i), vw1, vmod, vneginv);
  a2 = v_mont_mul(_mm256_sub_epi32(_mm256_add_epi32(a0a1, vmod2), a2a3), vw2, vmod, vneginv);
  a3 = v_mont_mul(_mm256_sub_epi32(_mm256_add_epi32(a0s1, vmod2), a2s3_i), vw3, vmod, vneginv);
}

#endif

// Run a single radix-4 forward stage (p >= 2) on `blocks` consecutive blocks starting at `a`,
// with global block index starting at `s0` and twiddle state `w1` (updated on return).
inline void ntt_forward_stage(uint32_t* a, int p, size_t blocks, size_t s0, uint32_t& w1) {
  const size_t len = size_t{1} << (p - 2);
  const uint32_t imag = ROOTS.imag;

#if defined(__AVX2__)
  const __m256i vmod = _mm256_set1_epi32(MOD);
  const __m256i vmod2 = _mm256_set1_epi32(MOD2);
  const __m256i vneginv = _mm256_set1_epi32(NEG_INV);
  const __m256i vimag = _mm256_set1_epi32(imag);
  const __m256i vimag_ni = _mm256_set1_epi32(ROOTS.imag_ni);

  if (len >= 8) {
    for (size_t k = 0; k < blocks; ++k) {
      uint32_t w2 = shrink1(mont_mul(w1, w1));
      uint32_t w3 = shrink1(mont_mul(w1, w2));
      __m256i vw1 = _mm256_set1_epi32(w1), vw1_ni = _mm256_set1_epi32(w1 * NEG_INV);
      __m256i vw2 = _mm256_set1_epi32(w2), vw2_ni = _mm256_set1_epi32(w2 * NEG_INV);
      __m256i vw3 = _mm256_set1_epi32(w3), vw3_ni = _mm256_set1_epi32(w3 * NEG_INV);
      uint32_t* p0 = a + (k << p);
      uint32_t* p1 = p0 + len;
      uint32_t* p2 = p1 + len;
      uint32_t* p3 = p2 + len;
      for (size_t i = 0; i < len; i += 8) {
        __m256i a0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p0 + i));
        __m256i a1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p1 + i));
        __m256i a2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p2 + i));
        __m256i a3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p3 + i));
        v_radix4_fwd_bcast(a0, a1, a2, a3, vw1, vw1_ni, vw2, vw2_ni, vw3, vw3_ni,
                           vimag, vimag_ni, vmod, vmod2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(p0 + i), a0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(p1 + i), a1);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(p2 + i), a2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(p3 + i), a3);
      }
      w1 = shrink1(mont_mul(w1, ROOTS.rate3[__builtin_ctzll(~(s0 + k))]));
    }
    return;
  } else if (len == 4 && blocks >= 2) {
    const __m256i c1 = _mm256_set_m128i(_mm_set1_epi32(ROOTS.w1_init[1]), _mm_set1_epi32(ROOTS.w1_init[0]));
    const __m256i c2 = _mm256_set_m128i(_mm_set1_epi32(ROOTS.w2_init[1]), _mm_set1_epi32(ROOTS.w2_init[0]));
    const __m256i c3 = _mm256_set_m128i(_mm_set1_epi32(ROOTS.w3_init[1]), _mm_set1_epi32(ROOTS.w3_init[0]));
    size_t g0 = s0 >> 1;
    for (size_t k = 0; k < blocks; k += 2, ++g0) {
      uint32_t w2 = shrink1(mont_mul(w1, w1));
      uint32_t w3 = shrink1(mont_mul(w1, w2));
      __m256i vw1 = v_shrink1(v_mont_mul_bcast(c1, _mm256_set1_epi32(w1), _mm256_set1_epi32(w1 * NEG_INV), vmod), vmod);
      __m256i vw2 = v_shrink1(v_mont_mul_bcast(c2, _mm256_set1_epi32(w2), _mm256_set1_epi32(w2 * NEG_INV), vmod), vmod);
      __m256i vw3 = v_shrink1(v_mont_mul_bcast(c3, _mm256_set1_epi32(w3), _mm256_set1_epi32(w3 * NEG_INV), vmod), vmod);

      uint32_t* ptr = a + (k << 4);
      __m256i r0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr));
      __m256i r1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 8));
      __m256i r2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 16));
      __m256i r3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 24));

      __m256i a0 = _mm256_permute2x128_si256(r0, r2, 0x20);
      __m256i a1 = _mm256_permute2x128_si256(r0, r2, 0x31);
      __m256i a2 = _mm256_permute2x128_si256(r1, r3, 0x20);
      __m256i a3 = _mm256_permute2x128_si256(r1, r3, 0x31);

      v_radix4_fwd_vec(a0, a1, a2, a3, vw1, vw2, vw3, vimag, vimag_ni, vmod, vmod2, vneginv);

      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr), _mm256_permute2x128_si256(a0, a1, 0x20));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 8), _mm256_permute2x128_si256(a2, a3, 0x20));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 16), _mm256_permute2x128_si256(a0, a1, 0x31));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 24), _mm256_permute2x128_si256(a2, a3, 0x31));

      w1 = shrink1(mont_mul(w1, ROOTS.rate3_2[__builtin_ctzll(~g0)]));
    }
    return;
  } else if (len == 2 && blocks >= 4) {
    const __m256i c1 = _mm256_setr_epi32(ROOTS.w1_init[0], ROOTS.w1_init[0], ROOTS.w1_init[1], ROOTS.w1_init[1],
                                         ROOTS.w1_init[2], ROOTS.w1_init[2], ROOTS.w1_init[3], ROOTS.w1_init[3]);
    const __m256i c2 = _mm256_setr_epi32(ROOTS.w2_init[0], ROOTS.w2_init[0], ROOTS.w2_init[1], ROOTS.w2_init[1],
                                         ROOTS.w2_init[2], ROOTS.w2_init[2], ROOTS.w2_init[3], ROOTS.w2_init[3]);
    const __m256i c3 = _mm256_setr_epi32(ROOTS.w3_init[0], ROOTS.w3_init[0], ROOTS.w3_init[1], ROOTS.w3_init[1],
                                         ROOTS.w3_init[2], ROOTS.w3_init[2], ROOTS.w3_init[3], ROOTS.w3_init[3]);
    size_t g0 = s0 >> 2;
    for (size_t k = 0; k < blocks; k += 4, ++g0) {
      uint32_t w2 = shrink1(mont_mul(w1, w1));
      uint32_t w3 = shrink1(mont_mul(w1, w2));
      __m256i vw1 = v_shrink1(v_mont_mul_bcast(c1, _mm256_set1_epi32(w1), _mm256_set1_epi32(w1 * NEG_INV), vmod), vmod);
      __m256i vw2 = v_shrink1(v_mont_mul_bcast(c2, _mm256_set1_epi32(w2), _mm256_set1_epi32(w2 * NEG_INV), vmod), vmod);
      __m256i vw3 = v_shrink1(v_mont_mul_bcast(c3, _mm256_set1_epi32(w3), _mm256_set1_epi32(w3 * NEG_INV), vmod), vmod);

      uint32_t* ptr = a + (k << 3);
      __m256i r0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr));
      __m256i r1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 8));
      __m256i r2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 16));
      __m256i r3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 24));

      __m256i t0 = _mm256_unpacklo_epi64(r0, r1);
      __m256i t1 = _mm256_unpackhi_epi64(r0, r1);
      __m256i t2 = _mm256_unpacklo_epi64(r2, r3);
      __m256i t3 = _mm256_unpackhi_epi64(r2, r3);

      __m256i a0 = _mm256_permute2x128_si256(t0, t2, 0x20);
      __m256i a1 = _mm256_permute2x128_si256(t1, t3, 0x20);
      __m256i a2 = _mm256_permute2x128_si256(t0, t2, 0x31);
      __m256i a3 = _mm256_permute2x128_si256(t1, t3, 0x31);

      v_radix4_fwd_vec(a0, a1, a2, a3, vw1, vw2, vw3, vimag, vimag_ni, vmod, vmod2, vneginv);

      __m256i u0 = _mm256_unpacklo_epi64(a0, a1);
      __m256i u1 = _mm256_unpackhi_epi64(a0, a1);
      __m256i u2 = _mm256_unpacklo_epi64(a2, a3);
      __m256i u3 = _mm256_unpackhi_epi64(a2, a3);

      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr), _mm256_permute2x128_si256(u0, u2, 0x20));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 8), _mm256_permute2x128_si256(u1, u3, 0x20));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 16), _mm256_permute2x128_si256(u0, u2, 0x31));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 24), _mm256_permute2x128_si256(u1, u3, 0x31));

      w1 = shrink1(mont_mul(w1, ROOTS.rate3_4[__builtin_ctzll(~g0)]));
    }
    return;
  } else if (len == 1 && blocks >= 8) {
    const __m256i c1 = _mm256_setr_epi32(ROOTS.w1_init[0], ROOTS.w1_init[2], ROOTS.w1_init[4], ROOTS.w1_init[6],
                                         ROOTS.w1_init[1], ROOTS.w1_init[3], ROOTS.w1_init[5], ROOTS.w1_init[7]);
    const __m256i c2 = _mm256_setr_epi32(ROOTS.w2_init[0], ROOTS.w2_init[2], ROOTS.w2_init[4], ROOTS.w2_init[6],
                                         ROOTS.w2_init[1], ROOTS.w2_init[3], ROOTS.w2_init[5], ROOTS.w2_init[7]);
    const __m256i c3 = _mm256_setr_epi32(ROOTS.w3_init[0], ROOTS.w3_init[2], ROOTS.w3_init[4], ROOTS.w3_init[6],
                                         ROOTS.w3_init[1], ROOTS.w3_init[3], ROOTS.w3_init[5], ROOTS.w3_init[7]);
    size_t g0 = s0 >> 3;
    for (size_t k = 0; k < blocks; k += 8, ++g0) {
      uint32_t w2 = shrink1(mont_mul(w1, w1));
      uint32_t w3 = shrink1(mont_mul(w1, w2));
      __m256i vw1 = v_shrink1(v_mont_mul_bcast(c1, _mm256_set1_epi32(w1), _mm256_set1_epi32(w1 * NEG_INV), vmod), vmod);
      __m256i vw2 = v_shrink1(v_mont_mul_bcast(c2, _mm256_set1_epi32(w2), _mm256_set1_epi32(w2 * NEG_INV), vmod), vmod);
      __m256i vw3 = v_shrink1(v_mont_mul_bcast(c3, _mm256_set1_epi32(w3), _mm256_set1_epi32(w3 * NEG_INV), vmod), vmod);

      uint32_t* ptr = a + (k << 2);
      __m256i r0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr));
      __m256i r1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 8));
      __m256i r2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 16));
      __m256i r3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 24));

      __m256i t0 = _mm256_unpacklo_epi32(r0, r1);
      __m256i t1 = _mm256_unpackhi_epi32(r0, r1);
      __m256i t2 = _mm256_unpacklo_epi32(r2, r3);
      __m256i t3 = _mm256_unpackhi_epi32(r2, r3);

      __m256i a0 = _mm256_unpacklo_epi64(t0, t2);
      __m256i a1 = _mm256_unpackhi_epi64(t0, t2);
      __m256i a2 = _mm256_unpacklo_epi64(t1, t3);
      __m256i a3 = _mm256_unpackhi_epi64(t1, t3);

      v_radix4_fwd_vec(a0, a1, a2, a3, vw1, vw2, vw3, vimag, vimag_ni, vmod, vmod2, vneginv);

      __m256i u0 = _mm256_unpacklo_epi32(a0, a1);
      __m256i u1 = _mm256_unpackhi_epi32(a0, a1);
      __m256i u2 = _mm256_unpacklo_epi32(a2, a3);
      __m256i u3 = _mm256_unpackhi_epi32(a2, a3);

      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr), _mm256_unpacklo_epi64(u0, u2));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 8), _mm256_unpackhi_epi64(u0, u2));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 16), _mm256_unpacklo_epi64(u1, u3));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 24), _mm256_unpackhi_epi64(u1, u3));

      w1 = shrink1(mont_mul(w1, ROOTS.rate3_8[__builtin_ctzll(~g0)]));
    }
    return;
  }
#endif

  for (size_t k = 0; k < blocks; ++k) {
    uint32_t w2 = shrink1(mont_mul(w1, w1));
    uint32_t w3 = shrink1(mont_mul(w1, w2));
    uint32_t* p0 = a + (k << p);
    uint32_t* p1 = p0 + len;
    uint32_t* p2 = p1 + len;
    uint32_t* p3 = p2 + len;
    for (size_t i = 0; i < len; ++i) {
      uint32_t a0 = shrink2(p0[i]);
      uint32_t a1 = mont_mul(p1[i], w1);
      uint32_t a2 = mont_mul(p2[i], w2);
      uint32_t a3 = mont_mul(p3[i], w3);
      uint32_t a0a2 = shrink2(a0 + a2);
      uint32_t a0s2 = shrink2(a0 + MOD2 - a2);
      uint32_t a1a3 = shrink2(a1 + a3);
      uint32_t a1s3_i = mont_mul(a1 + MOD2 - a3, imag);
      p0[i] = a0a2 + a1a3;
      p1[i] = a0a2 + MOD2 - a1a3;
      p2[i] = a0s2 + a1s3_i;
      p3[i] = a0s2 + MOD2 - a1s3_i;
    }
    w1 = shrink1(mont_mul(w1, ROOTS.rate3[__builtin_ctzll(~(s0 + k))]));
  }
}

inline void ntt_inverse_stage(uint32_t* a, int p, size_t blocks, size_t s0, uint32_t& w1) {
  const size_t len = size_t{1} << (p - 2);
  const uint32_t iimag = ROOTS.iimag;

#if defined(__AVX2__)
  const __m256i vmod = _mm256_set1_epi32(MOD);
  const __m256i vmod2 = _mm256_set1_epi32(MOD2);
  const __m256i vneginv = _mm256_set1_epi32(NEG_INV);
  const __m256i viimag = _mm256_set1_epi32(iimag);
  const __m256i viimag_ni = _mm256_set1_epi32(ROOTS.iimag_ni);

  if (len >= 8) {
    for (size_t k = 0; k < blocks; ++k) {
      uint32_t w2 = shrink1(mont_mul(w1, w1));
      uint32_t w3 = shrink1(mont_mul(w1, w2));
      __m256i vw1 = _mm256_set1_epi32(w1), vw1_ni = _mm256_set1_epi32(w1 * NEG_INV);
      __m256i vw2 = _mm256_set1_epi32(w2), vw2_ni = _mm256_set1_epi32(w2 * NEG_INV);
      __m256i vw3 = _mm256_set1_epi32(w3), vw3_ni = _mm256_set1_epi32(w3 * NEG_INV);
      uint32_t* p0 = a + (k << p);
      uint32_t* p1 = p0 + len;
      uint32_t* p2 = p1 + len;
      uint32_t* p3 = p2 + len;
      for (size_t i = 0; i < len; i += 8) {
        __m256i a0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p0 + i));
        __m256i a1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p1 + i));
        __m256i a2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p2 + i));
        __m256i a3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p3 + i));
        v_radix4_inv_bcast(a0, a1, a2, a3, vw1, vw1_ni, vw2, vw2_ni, vw3, vw3_ni,
                           viimag, viimag_ni, vmod, vmod2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(p0 + i), a0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(p1 + i), a1);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(p2 + i), a2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(p3 + i), a3);
      }
      w1 = shrink1(mont_mul(w1, ROOTS.irate3[__builtin_ctzll(~(s0 + k))]));
    }
    return;
  } else if (len == 4 && blocks >= 2) {
    const __m256i c1 = _mm256_set_m128i(_mm_set1_epi32(ROOTS.iw1_init[1]), _mm_set1_epi32(ROOTS.iw1_init[0]));
    const __m256i c2 = _mm256_set_m128i(_mm_set1_epi32(ROOTS.iw2_init[1]), _mm_set1_epi32(ROOTS.iw2_init[0]));
    const __m256i c3 = _mm256_set_m128i(_mm_set1_epi32(ROOTS.iw3_init[1]), _mm_set1_epi32(ROOTS.iw3_init[0]));
    size_t g0 = s0 >> 1;
    for (size_t k = 0; k < blocks; k += 2, ++g0) {
      uint32_t w2 = shrink1(mont_mul(w1, w1));
      uint32_t w3 = shrink1(mont_mul(w1, w2));
      __m256i vw1 = v_shrink1(v_mont_mul_bcast(c1, _mm256_set1_epi32(w1), _mm256_set1_epi32(w1 * NEG_INV), vmod), vmod);
      __m256i vw2 = v_shrink1(v_mont_mul_bcast(c2, _mm256_set1_epi32(w2), _mm256_set1_epi32(w2 * NEG_INV), vmod), vmod);
      __m256i vw3 = v_shrink1(v_mont_mul_bcast(c3, _mm256_set1_epi32(w3), _mm256_set1_epi32(w3 * NEG_INV), vmod), vmod);

      uint32_t* ptr = a + (k << 4);
      __m256i r0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr));
      __m256i r1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 8));
      __m256i r2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 16));
      __m256i r3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 24));

      __m256i a0 = _mm256_permute2x128_si256(r0, r2, 0x20);
      __m256i a1 = _mm256_permute2x128_si256(r0, r2, 0x31);
      __m256i a2 = _mm256_permute2x128_si256(r1, r3, 0x20);
      __m256i a3 = _mm256_permute2x128_si256(r1, r3, 0x31);

      v_radix4_inv_vec(a0, a1, a2, a3, vw1, vw2, vw3, viimag, viimag_ni, vmod, vmod2, vneginv);

      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr), _mm256_permute2x128_si256(a0, a1, 0x20));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 8), _mm256_permute2x128_si256(a2, a3, 0x20));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 16), _mm256_permute2x128_si256(a0, a1, 0x31));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 24), _mm256_permute2x128_si256(a2, a3, 0x31));

      w1 = shrink1(mont_mul(w1, ROOTS.irate3_2[__builtin_ctzll(~g0)]));
    }
    return;
  } else if (len == 2 && blocks >= 4) {
    const __m256i c1 = _mm256_setr_epi32(ROOTS.iw1_init[0], ROOTS.iw1_init[0], ROOTS.iw1_init[1], ROOTS.iw1_init[1],
                                         ROOTS.iw1_init[2], ROOTS.iw1_init[2], ROOTS.iw1_init[3], ROOTS.iw1_init[3]);
    const __m256i c2 = _mm256_setr_epi32(ROOTS.iw2_init[0], ROOTS.iw2_init[0], ROOTS.iw2_init[1], ROOTS.iw2_init[1],
                                         ROOTS.iw2_init[2], ROOTS.iw2_init[2], ROOTS.iw2_init[3], ROOTS.iw2_init[3]);
    const __m256i c3 = _mm256_setr_epi32(ROOTS.iw3_init[0], ROOTS.iw3_init[0], ROOTS.iw3_init[1], ROOTS.iw3_init[1],
                                         ROOTS.iw3_init[2], ROOTS.iw3_init[2], ROOTS.iw3_init[3], ROOTS.iw3_init[3]);
    size_t g0 = s0 >> 2;
    for (size_t k = 0; k < blocks; k += 4, ++g0) {
      uint32_t w2 = shrink1(mont_mul(w1, w1));
      uint32_t w3 = shrink1(mont_mul(w1, w2));
      __m256i vw1 = v_shrink1(v_mont_mul_bcast(c1, _mm256_set1_epi32(w1), _mm256_set1_epi32(w1 * NEG_INV), vmod), vmod);
      __m256i vw2 = v_shrink1(v_mont_mul_bcast(c2, _mm256_set1_epi32(w2), _mm256_set1_epi32(w2 * NEG_INV), vmod), vmod);
      __m256i vw3 = v_shrink1(v_mont_mul_bcast(c3, _mm256_set1_epi32(w3), _mm256_set1_epi32(w3 * NEG_INV), vmod), vmod);

      uint32_t* ptr = a + (k << 3);
      __m256i r0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr));
      __m256i r1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 8));
      __m256i r2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 16));
      __m256i r3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 24));

      __m256i t0 = _mm256_unpacklo_epi64(r0, r1);
      __m256i t1 = _mm256_unpackhi_epi64(r0, r1);
      __m256i t2 = _mm256_unpacklo_epi64(r2, r3);
      __m256i t3 = _mm256_unpackhi_epi64(r2, r3);

      __m256i a0 = _mm256_permute2x128_si256(t0, t2, 0x20);
      __m256i a1 = _mm256_permute2x128_si256(t1, t3, 0x20);
      __m256i a2 = _mm256_permute2x128_si256(t0, t2, 0x31);
      __m256i a3 = _mm256_permute2x128_si256(t1, t3, 0x31);

      v_radix4_inv_vec(a0, a1, a2, a3, vw1, vw2, vw3, viimag, viimag_ni, vmod, vmod2, vneginv);

      __m256i u0 = _mm256_unpacklo_epi64(a0, a1);
      __m256i u1 = _mm256_unpackhi_epi64(a0, a1);
      __m256i u2 = _mm256_unpacklo_epi64(a2, a3);
      __m256i u3 = _mm256_unpackhi_epi64(a2, a3);

      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr), _mm256_permute2x128_si256(u0, u2, 0x20));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 8), _mm256_permute2x128_si256(u1, u3, 0x20));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 16), _mm256_permute2x128_si256(u0, u2, 0x31));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 24), _mm256_permute2x128_si256(u1, u3, 0x31));

      w1 = shrink1(mont_mul(w1, ROOTS.irate3_4[__builtin_ctzll(~g0)]));
    }
    return;
  } else if (len == 1 && blocks >= 8) {
    const __m256i c1 = _mm256_setr_epi32(ROOTS.iw1_init[0], ROOTS.iw1_init[2], ROOTS.iw1_init[4], ROOTS.iw1_init[6],
                                         ROOTS.iw1_init[1], ROOTS.iw1_init[3], ROOTS.iw1_init[5], ROOTS.iw1_init[7]);
    const __m256i c2 = _mm256_setr_epi32(ROOTS.iw2_init[0], ROOTS.iw2_init[2], ROOTS.iw2_init[4], ROOTS.iw2_init[6],
                                         ROOTS.iw2_init[1], ROOTS.iw2_init[3], ROOTS.iw2_init[5], ROOTS.iw2_init[7]);
    const __m256i c3 = _mm256_setr_epi32(ROOTS.iw3_init[0], ROOTS.iw3_init[2], ROOTS.iw3_init[4], ROOTS.iw3_init[6],
                                         ROOTS.iw3_init[1], ROOTS.iw3_init[3], ROOTS.iw3_init[5], ROOTS.iw3_init[7]);
    size_t g0 = s0 >> 3;
    for (size_t k = 0; k < blocks; k += 8, ++g0) {
      uint32_t w2 = shrink1(mont_mul(w1, w1));
      uint32_t w3 = shrink1(mont_mul(w1, w2));
      __m256i vw1 = v_shrink1(v_mont_mul_bcast(c1, _mm256_set1_epi32(w1), _mm256_set1_epi32(w1 * NEG_INV), vmod), vmod);
      __m256i vw2 = v_shrink1(v_mont_mul_bcast(c2, _mm256_set1_epi32(w2), _mm256_set1_epi32(w2 * NEG_INV), vmod), vmod);
      __m256i vw3 = v_shrink1(v_mont_mul_bcast(c3, _mm256_set1_epi32(w3), _mm256_set1_epi32(w3 * NEG_INV), vmod), vmod);

      uint32_t* ptr = a + (k << 2);
      __m256i r0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr));
      __m256i r1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 8));
      __m256i r2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 16));
      __m256i r3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ptr + 24));

      __m256i t0 = _mm256_unpacklo_epi32(r0, r1);
      __m256i t1 = _mm256_unpackhi_epi32(r0, r1);
      __m256i t2 = _mm256_unpacklo_epi32(r2, r3);
      __m256i t3 = _mm256_unpackhi_epi32(r2, r3);

      __m256i a0 = _mm256_unpacklo_epi64(t0, t2);
      __m256i a1 = _mm256_unpackhi_epi64(t0, t2);
      __m256i a2 = _mm256_unpacklo_epi64(t1, t3);
      __m256i a3 = _mm256_unpackhi_epi64(t1, t3);

      v_radix4_inv_vec(a0, a1, a2, a3, vw1, vw2, vw3, viimag, viimag_ni, vmod, vmod2, vneginv);

      __m256i u0 = _mm256_unpacklo_epi32(a0, a1);
      __m256i u1 = _mm256_unpackhi_epi32(a0, a1);
      __m256i u2 = _mm256_unpacklo_epi32(a2, a3);
      __m256i u3 = _mm256_unpackhi_epi32(a2, a3);

      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr), _mm256_unpacklo_epi64(u0, u2));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 8), _mm256_unpackhi_epi64(u0, u2));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 16), _mm256_unpacklo_epi64(u1, u3));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr + 24), _mm256_unpackhi_epi64(u1, u3));

      w1 = shrink1(mont_mul(w1, ROOTS.irate3_8[__builtin_ctzll(~g0)]));
    }
    return;
  }
#endif

  for (size_t k = 0; k < blocks; ++k) {
    uint32_t w2 = shrink1(mont_mul(w1, w1));
    uint32_t w3 = shrink1(mont_mul(w1, w2));
    uint32_t* p0 = a + (k << p);
    uint32_t* p1 = p0 + len;
    uint32_t* p2 = p1 + len;
    uint32_t* p3 = p2 + len;
    for (size_t i = 0; i < len; ++i) {
      uint32_t a0 = p0[i];
      uint32_t a1 = p1[i];
      uint32_t a2 = p2[i];
      uint32_t a3 = p3[i];
      uint32_t a0a1 = shrink2(a0 + a1);
      uint32_t a2a3 = shrink2(a2 + a3);
      uint32_t a0s1 = shrink2(a0 + MOD2 - a1);
      uint32_t a2s3_i = mont_mul(a2 + MOD2 - a3, iimag);
      p0[i] = shrink2(a0a1 + a2a3);
      p1[i] = mont_mul(a0s1 + a2s3_i, w1);
      p2[i] = mont_mul(a0a1 + MOD2 - a2a3, w2);
      p3[i] = mont_mul(a0s1 + MOD2 - a2s3_i, w3);
    }
    w1 = shrink1(mont_mul(w1, ROOTS.irate3[__builtin_ctzll(~(s0 + k))]));
  }
}

// L1-cache-blocked forward bit-reversed NTT (outputs in [0, 4*MOD)).
inline void ntt_forward(uint32_t* a, size_t n) {
  if (n <= 1) return;
  int h = __builtin_ctzll(n);
  int rem = h;

  if (rem & 1) {
    size_t half = n >> 1;
#if defined(__AVX2__)
    if (half >= 8) {
      const __m256i vmod2 = _mm256_set1_epi32(MOD2);
      for (size_t i = 0; i < half; i += 8) {
        __m256i x = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i));
        __m256i y = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i + half));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(a + i), _mm256_add_epi32(x, y));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(a + i + half),
                            _mm256_sub_epi32(_mm256_add_epi32(x, vmod2), y));
      }
    } else
#endif
    {
      for (size_t i = 0; i < half; ++i) {
        uint32_t x = a[i];
        uint32_t y = a[i + half];
        a[i] = x + y;
        a[i + half] = x + MOD2 - y;
      }
    }
    rem -= 1;
  }

  // Block size 2^12 = 4096 uint32_t = 16 KiB (fits cleanly in 32 KiB / 48 KiB L1d cache).
  static constexpr int L1_BITS = 12;
  if (rem <= L1_BITS) {
    for (int p = rem; p >= 2; p -= 2) {
      uint32_t w1 = MONT_R;
      ntt_forward_stage(a, p, n >> p, 0, w1);
    }
    return;
  }

  // Outer stages above L1 block size.
  for (int p = rem; p > L1_BITS; p -= 2) {
    uint32_t w1 = MONT_R;
    ntt_forward_stage(a, p, n >> p, 0, w1);
  }

  // Inner stages (p = L1_BITS down to 2) processed one 16 KiB L1 block at a time!
  constexpr int INNER_STAGES = L1_BITS / 2;
  uint32_t w_state[INNER_STAGES];
  for (int i = 0; i < INNER_STAGES; ++i) w_state[i] = MONT_R;
  const size_t num_chunks = n >> L1_BITS;
  for (size_t c = 0; c < num_chunks; ++c) {
    uint32_t* chunk = a + (c << L1_BITS);
    for (int idx = 0, p = L1_BITS; p >= 2; ++idx, p -= 2) {
      size_t sub_blocks = size_t{1} << (L1_BITS - p);
      ntt_forward_stage(chunk, p, sub_blocks, c * sub_blocks, w_state[idx]);
    }
  }
}

// L1-cache-blocked inverse bit-reversed NTT (inputs in [0, 2*MOD), outputs in [0, 2*MOD)).
inline void ntt_inverse(uint32_t* a, size_t n) {
  if (n <= 1) return;
  int h = __builtin_ctzll(n);
  int pairs = h & ~1;

  static constexpr int L1_BITS = 12;
  if (pairs <= L1_BITS) {
    for (int p = 2; p <= pairs; p += 2) {
      uint32_t w1 = MONT_R;
      ntt_inverse_stage(a, p, n >> p, 0, w1);
    }
  } else {
    constexpr int INNER_STAGES = L1_BITS / 2;
    uint32_t w_state[INNER_STAGES];
    for (int i = 0; i < INNER_STAGES; ++i) w_state[i] = MONT_R;
    const size_t num_chunks = n >> L1_BITS;
    for (size_t c = 0; c < num_chunks; ++c) {
      uint32_t* chunk = a + (c << L1_BITS);
      for (int idx = 0, p = 2; p <= L1_BITS; ++idx, p += 2) {
        size_t sub_blocks = size_t{1} << (L1_BITS - p);
        ntt_inverse_stage(chunk, p, sub_blocks, c * sub_blocks, w_state[idx]);
      }
    }
    for (int p = L1_BITS + 2; p <= pairs; p += 2) {
      uint32_t w1 = MONT_R;
      ntt_inverse_stage(a, p, n >> p, 0, w1);
    }
  }

  if (h & 1) {
    size_t half = n >> 1;
#if defined(__AVX2__)
    if (half >= 8) {
      const __m256i vmod2 = _mm256_set1_epi32(MOD2);
      for (size_t i = 0; i < half; i += 8) {
        __m256i x = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i));
        __m256i y = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i + half));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(a + i),
                            v_shrink2(_mm256_add_epi32(x, y), vmod2));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(a + i + half),
                            v_shrink2(_mm256_sub_epi32(_mm256_add_epi32(x, vmod2), y), vmod2));
      }
    } else
#endif
    {
      for (size_t i = 0; i < half; ++i) {
        uint32_t x = a[i];
        uint32_t y = a[i + half];
        a[i] = shrink2(x + y);
        a[i + half] = shrink2(x + MOD2 - y);
      }
    }
  }
}

inline void bit_reverse_permute(uint32_t* a, size_t n) {
  for (size_t i = 1, j = 0; i < n; ++i) {
    size_t bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) std::swap(a[i], a[j]);
  }
}

// Fast naive convolution for small polynomials (inputs normalized in [0, MOD)).
inline vector<uint32_t> multiply_naive_u32(const uint32_t* a, size_t na,
                                           const uint32_t* b, size_t nb) {
  if (na > nb) {
    std::swap(a, b);
    std::swap(na, nb);
  }
  size_t out_n = na + nb - 1;
  vector<uint32_t> res(out_n);

  // Stack buffer avoids heap allocation for almost all small/tree_multiply leaves.
  uint64_t stack_acc[256];
  vector<uint64_t> heap_acc;
  uint64_t* acc = stack_acc;
  if (out_n <= 256) {
    std::memset(stack_acc, 0, out_n * sizeof(uint64_t));
  } else {
    heap_acc.assign(out_n, 0);
    acc = heap_acc.data();
  }

  for (size_t i = 0; i < na; ++i) {
    uint64_t ai = a[i];
    if (ai == 0) continue;
    uint64_t* dst = acc + i;
    for (size_t j = 0; j < nb; ++j) {
      dst[j] += ai * b[j];
    }
    if ((i & 15) == 15) {
      for (size_t j = 0; j < nb; ++j) dst[j] %= MOD;
    }
  }
  for (size_t i = 0; i < out_n; ++i) res[i] = static_cast<uint32_t>(acc[i] % MOD);
  return res;
}

inline vector<uint32_t> multiply_u32(const vector<uint32_t>& a, const vector<uint32_t>& b) {
  if (a.empty() || b.empty()) return {};
  size_t na = a.size(), nb = b.size();
  size_t result_size = na + nb - 1;
  assert(result_size <= (size_t{1} << 23));

  if (std::min(na, nb) <= 64) {
    return multiply_naive_u32(a.data(), na, b.data(), nb);
  }

  size_t n = 1;
  int h = 0;
  while (n < result_size) {
    n <<= 1;
    ++h;
  }

  static vector<uint32_t> buf_x, buf_y;
  if (buf_x.size() < n) buf_x.resize(n);
  uint32_t* x = buf_x.data();
  std::memcpy(x, a.data(), na * sizeof(uint32_t));
  std::memset(x + na, 0, (n - na) * sizeof(uint32_t));
  ntt_forward(x, n);

  const bool same = (&a == &b);
  uint32_t* y = x;
  if (!same) {
    if (buf_y.size() < n) buf_y.resize(n);
    y = buf_y.data();
    std::memcpy(y, b.data(), nb * sizeof(uint32_t));
    std::memset(y + nb, 0, (n - nb) * sizeof(uint32_t));
    ntt_forward(y, n);
  }

#if defined(__AVX2__)
  if (n >= 8) {
    const __m256i vmod = _mm256_set1_epi32(MOD);
    const __m256i vmod2 = _mm256_set1_epi32(MOD2);
    const __m256i vneginv = _mm256_set1_epi32(NEG_INV);
    if (same) {
      for (size_t i = 0; i < n; i += 8) {
        __m256i vx = v_shrink2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(x + i)), vmod2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(x + i), v_mont_mul(vx, vx, vmod, vneginv));
      }
    } else {
      for (size_t i = 0; i < n; i += 8) {
        __m256i vx = v_shrink2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(x + i)), vmod2);
        __m256i vy = v_shrink2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(y + i)), vmod2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(x + i), v_mont_mul(vx, vy, vmod, vneginv));
      }
    }
  } else
#endif
  {
    for (size_t i = 0; i < n; ++i) {
      x[i] = mont_mul(shrink2(x[i]), shrink2(y[i]));
    }
  }

  ntt_inverse(x, n);

  vector<uint32_t> res(result_size);
  uint32_t scale = ROOTS.inv_n_r2[h];
  size_t i = 0;
#if defined(__AVX2__)
  {
    const __m256i vmod = _mm256_set1_epi32(MOD);
    const __m256i vscale = _mm256_set1_epi32(scale);
    const __m256i vscale_ni = _mm256_set1_epi32(scale * NEG_INV);
    for (; i + 8 <= result_size; i += 8) {
      __m256i vx = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(x + i));
      __m256i vr = v_shrink1(v_mont_mul_bcast(vx, vscale, vscale_ni, vmod), vmod);
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(res.data() + i), vr);
    }
  }
#endif
  for (; i < result_size; ++i) {
    res[i] = shrink1(mont_mul(x[i], scale));
  }
  return res;
}

}  // namespace ntt_detail

// Public API — drop-in compatible with the original template.

inline int64 fft_modexp(int64_t base, int64_t exp) {
  int64 result = 1;
  uint64_t b = ntt_detail::normalize_i64(base);
  while (exp > 0) {
    if (exp & 1) result = static_cast<int64>((result * b) % ntt_detail::MOD);
    b = (b * b) % ntt_detail::MOD;
    exp >>= 1;
  }
  return result;
}

inline int64 fft_modinv(int64 a) {
  return fft_modexp(a, FFTMOD - 2);
}

// p[0] x^0 + p[1] x^1 + ...
using Poly = vector<int64>;

inline Poly fft(const Poly& a) {
  size_t n = a.size();
  if (n <= 1) return a;
  vector<uint32_t> buf(n);
  ntt_detail::normalize_copy_i64(a.data(), buf.data(), n);
  ntt_detail::ntt_forward(buf.data(), n);
  ntt_detail::bit_reverse_permute(buf.data(), n);
  Poly res(n);
  for (size_t i = 0; i < n; ++i) {
    res[i] = ntt_detail::shrink1(ntt_detail::shrink2(buf[i]));
  }
  return res;
}

inline Poly invfft(const Poly& a) {
  size_t n = a.size();
  if (n <= 1) return a;
  int h = __builtin_ctzll(n);
  vector<uint32_t> buf(n);
  ntt_detail::normalize_copy_i64(a.data(), buf.data(), n);
  ntt_detail::bit_reverse_permute(buf.data(), n);
  ntt_detail::ntt_inverse(buf.data(), n);
  uint32_t scale = ntt_detail::ROOTS.inv_n_r[h];
  Poly res(n);
  for (size_t i = 0; i < n; ++i) {
    res[i] = ntt_detail::shrink1(ntt_detail::mont_mul(buf[i], scale));
  }
  return res;
}

// Performs resizing up and back down automatically.
inline Poly multiply(const Poly& a, const Poly& b) {
  if (a.empty() || b.empty()) return {};
  const size_t na = a.size(), nb = b.size();
  const size_t result_size = na + nb - 1;
  assert(result_size <= (size_t{1} << 23));

  if (std::min(na, nb) <= 64) {
    vector<uint32_t> au(na), bu;
    ntt_detail::normalize_copy_i64(a.data(), au.data(), na);
    if (&a == &b) {
      auto ru = ntt_detail::multiply_naive_u32(au.data(), na, au.data(), na);
      Poly res(result_size);
      for (size_t i = 0; i < result_size; ++i) res[i] = ru[i];
      return res;
    }
    bu.resize(nb);
    ntt_detail::normalize_copy_i64(b.data(), bu.data(), nb);
    auto ru = ntt_detail::multiply_naive_u32(au.data(), na, bu.data(), nb);
    Poly res(result_size);
    for (size_t i = 0; i < result_size; ++i) res[i] = ru[i];
    return res;
  }

  size_t n = 1;
  int h = 0;
  while (n < result_size) {
    n <<= 1;
    ++h;
  }

  static vector<uint32_t> buf_x, buf_y;
  if (buf_x.size() < n) buf_x.resize(n);
  uint32_t* x = buf_x.data();
  ntt_detail::normalize_copy_i64(a.data(), x, na);
  std::memset(x + na, 0, (n - na) * sizeof(uint32_t));
  ntt_detail::ntt_forward(x, n);

  const bool same = (&a == &b);
  uint32_t* y = x;
  if (!same) {
    if (buf_y.size() < n) buf_y.resize(n);
    y = buf_y.data();
    ntt_detail::normalize_copy_i64(b.data(), y, nb);
    std::memset(y + nb, 0, (n - nb) * sizeof(uint32_t));
    ntt_detail::ntt_forward(y, n);
  }

#if defined(__AVX2__)
  if (n >= 8) {
    const __m256i vmod = _mm256_set1_epi32(ntt_detail::MOD);
    const __m256i vmod2 = _mm256_set1_epi32(ntt_detail::MOD2);
    const __m256i vneginv = _mm256_set1_epi32(ntt_detail::NEG_INV);
    if (same) {
      for (size_t i = 0; i < n; i += 8) {
        __m256i vx = ntt_detail::v_shrink2(
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(x + i)), vmod2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(x + i),
                            ntt_detail::v_mont_mul(vx, vx, vmod, vneginv));
      }
    } else {
      for (size_t i = 0; i < n; i += 8) {
        __m256i vx = ntt_detail::v_shrink2(
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(x + i)), vmod2);
        __m256i vy = ntt_detail::v_shrink2(
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(y + i)), vmod2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(x + i),
                            ntt_detail::v_mont_mul(vx, vy, vmod, vneginv));
      }
    }
  } else
#endif
  {
    for (size_t i = 0; i < n; ++i) {
      x[i] = ntt_detail::mont_mul(ntt_detail::shrink2(x[i]), ntt_detail::shrink2(y[i]));
    }
  }

  ntt_detail::ntt_inverse(x, n);

  Poly res(result_size);
  uint32_t scale = ntt_detail::ROOTS.inv_n_r2[h];
  size_t i = 0;
#if defined(__AVX2__)
  {
    const __m256i vmod = _mm256_set1_epi32(ntt_detail::MOD);
    const __m256i vscale = _mm256_set1_epi32(scale);
    const __m256i vscale_ni = _mm256_set1_epi32(scale * ntt_detail::NEG_INV);
    for (; i + 8 <= result_size; i += 8) {
      __m256i vx = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(x + i));
      __m256i vr = ntt_detail::v_shrink1(
          ntt_detail::v_mont_mul_bcast(vx, vscale, vscale_ni, vmod), vmod);
      __m256i lo = _mm256_cvtepu32_epi64(_mm256_castsi256_si128(vr));
      __m256i hi = _mm256_cvtepu32_epi64(_mm256_extracti128_si256(vr, 1));
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(res.data() + i), lo);
      _mm256_storeu_si256(reinterpret_cast<__m256i*>(res.data() + i + 4), hi);
    }
  }
#endif
  for (; i < result_size; ++i) {
    res[i] = ntt_detail::shrink1(ntt_detail::mont_mul(x[i], scale));
  }
  return res;
}

inline Poly tree_multiply2(const vector<Poly>& polys, int begin, int end) {
  if (begin >= end) return Poly{1};
  if (begin + 1 == end) return polys[begin];

  // Two-queue Huffman merge in compact uint32_t (no priority_queue overhead).
  int cnt = end - begin;
  vector<int> order(cnt);
  std::iota(order.begin(), order.end(), begin);
  bool all_sorted = true;
  for (int i = 1; i < cnt; ++i) {
    if (polys[order[i - 1]].size() > polys[order[i]].size()) {
      all_sorted = false;
      break;
    }
  }
  if (!all_sorted) {
    std::sort(order.begin(), order.end(),
              [&](int i, int j) { return polys[i].size() < polys[j].size(); });
  }
  if (polys[order[0]].empty()) return {};

  vector<vector<uint32_t>> merged;
  merged.reserve(cnt - 1);
  int q1 = 0, q2 = 0;

  auto pop_min = [&](vector<uint32_t>& tmp_buf) -> const vector<uint32_t>& {
    if (q1 < cnt && (q2 >= static_cast<int>(merged.size()) ||
                     polys[order[q1]].size() <= merged[q2].size())) {
      const Poly& p = polys[order[q1++]];
      tmp_buf.resize(p.size());
      ntt_detail::normalize_copy_i64(p.data(), tmp_buf.data(), p.size());
      return tmp_buf;
    }
    return merged[q2++];
  };

  vector<uint32_t> tmp_a, tmp_b;
  for (int step = 0; step < cnt - 1; ++step) {
    int prev_q2 = q2;
    const auto& a = pop_min(tmp_a);
    int mid_q2 = q2;
    const auto& b = pop_min(tmp_b);
    merged.push_back(ntt_detail::multiply_u32(a, b));
    if (mid_q2 > prev_q2) vector<uint32_t>().swap(merged[prev_q2]);
    if (q2 > mid_q2) vector<uint32_t>().swap(merged[mid_q2]);
  }

  const auto& ans_u = merged.back();
  Poly res(ans_u.size());
  for (size_t i = 0; i < ans_u.size(); ++i) res[i] = ans_u[i];
  return res;
}

inline Poly tree_multiply(const vector<Poly>& polys) {
  return tree_multiply2(polys, 0, static_cast<int>(polys.size()));
}
/* Make sure you initialize parents[root] = root or -1 or some non-vertex number! */
void create_directed_adj(int v, AdjList& adj_undirected, vector<int>& parents, AdjList& adj) {
  for (int child : adj_undirected[v]) {
    if (child == parents[v])  continue;
    parents[child] = v;
    adj[v].push_back(child);
    create_directed_adj(child, adj_undirected, parents, adj);
  }
}











void solve() {
  int n;  cin >> n;
  AdjList adj_undirected(n+1);
  FORI(n-1) {
    int u, v;  cin >> u >> v;
    adj_undirected[u].pb(v);
    adj_undirected[v].pb(u);
  }
  vector<int> parents(n+1, -1);
  AdjList adj(n+1);
  create_directed_adj(1, adj_undirected, parents, adj);

  vector<Poly> polys;  polys.reserve(n);
  for (int v = 1; v <= n; v++) {
    if (!adj[v].empty()) {
      polys.pb({1, (int64)adj[v].size()});
    }
  }
  //for (Poly p : polys) {
  //  PRINTVECL(p);
  //}
  //Poly result = tree_multiply1(polys);
  Poly result = tree_multiply(polys);
  //PRINTVECL(result);
  result.resize(n+1);

  vector<int64> FACTORIALS(n+1, 1);
  for (int i = 1; i <= n; i++) {
    FACTORIALS[i] = (FACTORIALS[i-1] * i) % FFTMOD;
  }

  int64 ans = 0;
  for (int z = 0; z <= n; z++) {
    int64 ways = result[z];
    int64 factorial = FACTORIALS[n-z];
    int64 pm = (z % 2 == 0) ? 1 : -1;
    ans += pm * (ways * factorial % FFTMOD);
    ans += FFTMOD;
    ans %= FFTMOD;
  }

  cout << ans << "\n";

}










int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;
  //cin >> t;
  while (t--)  solve();
  return 0;
}

/*  -fsanitize=undefined -fsanitize=address -fno-sanitize-recover -Wall -Werror -Wextra -Wshadow -Wfloat-equal
    -Wno-error=unused-variable -Wno-error=unused-parameter -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -D_FORTIFY_SOURCE=2 -O1  */

/*
 * This code contains the use of comments! You can identify them with the "//" or "/*" symbols.
 * Comments are used to explain the code and make it easier to understand.
 * They are ignored by the compiler and do not affect the execution of the program.
 * In this code, comments are used to explain the purpose of the code, the input and output format, and the logic behind the solution.
 * Unlike the 3 lines shown above, the comments in this code were lovingly hand-inserted and not a result of AI generated text.
 * Thanks to sc3developer <3 for inspiring this message and for being a great mentor.
 */
