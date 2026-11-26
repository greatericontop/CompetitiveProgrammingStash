#include <bits/stdc++.h>
using namespace std;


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
#define long int64_t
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
constexpr static long MOD =   998'244'353LL;
/* O(log exp) */
int64_t mod_exp(int64_t base, int64_t exp) {
  int64_t result = 1;
  while (exp > 0) {
    if (exp & 1)  result = (result * base) % MOD;
    base = (base * base) % MOD;
    exp >>= 1;
  }
  return result;
}

/* Only works for primes, O(log MOD) */
int64_t modular_inverse(int64_t a) {
  return mod_exp(a, MOD - 2);
}

/* n may be reduced % MOD, but not k, O(k) */
int64_t choose_mod(int64_t n, int64_t k) {
  if (k > n)  return 0;
  int64_t top = 1; // n * ... * (n - k + 1)
  int64_t bottom = 1; // k!
  for (int64_t i = 1; i <= k; i++) {
    top = (top * ((n - i + 1) % MOD)) % MOD;
    bottom = (bottom * i) % MOD;
  }
  return (top * modular_inverse(bottom)) % MOD;
}









//constexpr int NBIT = 5;
constexpr int NBIT = 29;
constexpr int VALS[] = {0, 15, 12, 10, 9, 6, 5, 3};

void solve() {
  int n, m, A, B;  cin >> n >> m >> A >> B;
  array<int, NBIT+1> A_bit, B_bit = {};
  A_bit[0] = -1;  B_bit[0] = -1;
  for (int i = 0; i < NBIT; i++) {
    A_bit[NBIT-i] = (A >> i) & 1;
    B_bit[NBIT-i] = (B >> i) & 1;
  }
  PRINTVEC(A_bit);
  PRINTVEC(B_bit);

  // dp[i][bitmask of what is free (0 means bound) - LSB is A, MSB is B]
  array<array<int, 16>, NBIT+1> dp = {};
  dp[0][0b0000] = 1;
  for (int i = 1; i <= NBIT; i++) {
    for (int mask = 0; mask < 16; mask++) {
      // at i, transition from dp[i-1][mask]
      int ct = dp[i-1][mask];  //should be <MOD
      for (int v : VALS) {
        int newmask = mask;
        // v[0] -- A
        if (v & 0b0001) {
          // quit if we are bound, A is 0, and v is 1
          if (A_bit[i] == 0 && !(mask & 0b0001))  continue;
        } else {
          // if the bit is 0, then set the position in the mask iff A[i] is 1
          if (A_bit[i] == 1)  newmask |= 0b0001;
        }
        // v[1] -- A
        if (v & 0b0010) {
          if (A_bit[i] == 0 && !(mask & 0b0010))  continue;
        } else {
          if (A_bit[i] == 1)  newmask |= 0b0010;
        }
        // v[2] -- B
        if (v & 0b0100) {
          if (B_bit[i] == 0 && !(mask & 0b0100))  continue;
        } else {
          if (B_bit[i] == 1)  newmask |= 0b0100;
        }
        // v[3] -- B
        if (v & 0b1000) {
          if (B_bit[i] == 0 && !(mask & 0b1000))  continue;
        } else {
          if (B_bit[i] == 1)  newmask |= 0b1000;
        }

        dp[i][newmask] += ct;
        if (dp[i][newmask] >= MOD)  dp[i][newmask] -= MOD;
      }
    }
  }

  long tot = 0;
  for (int num : dp[NBIT])  tot += num;
  tot %= MOD;
  // Subtract out cases where v[0]=v[1] (implies v[2]=v[3]) so (A+1)(B+1) total
  long bad = LONG(A+1) * LONG(B+1) % MOD;
  tot = (tot - bad + MOD) % MOD;
  tot = tot * modular_inverse(4) % MOD;

  fprintf(stderr, "Good total: %ld\n", tot);

  long ans = 0;
  // singleton in both
  ans += LONG(A+1) * LONG(B+1);
  ans %= MOD;
  // singleton in one
  long s1 = LONG(A+1) * choose_mod(B+1, 2) % MOD * (mod_exp(2, m) - 2 + MOD) % MOD;
  long s2 = LONG(B+1) * choose_mod(A+1, 2) % MOD * (mod_exp(2, n) - 2 + MOD) % MOD;
  ans += s1 + s2;
  ans %= MOD;
  // finally
  long ss = tot * (mod_exp(2, n) - 2 + MOD) % MOD * (mod_exp(2, m) - 2 + MOD) % MOD;
  ans += ss;
  ans %= MOD;

  cout << ans << "\n";

}










int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t = 1;
  cin >> t;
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
