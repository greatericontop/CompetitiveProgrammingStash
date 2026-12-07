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
//constexpr static long MOD =   998'244'353LL;










void solve() {
  int n;  cin >> n;
  array<int, 128> freq{};
  FORI(n) {
    int x;  cin >> x;
    freq[x]++;
  }
  if (freq[0] == n) {
    cout << 0 << "\n";
    return;
  }
  // if bit is all 0, then set it to all 1
  for (int b = 0; b < 7; b++) {
    bool all_zero = true;
    for (int x = 0; x < 128; x++) {
      if (freq[x] > 0 && ((x >> b) & 1)) {
        all_zero = false;
        break;
      }
    }
    if (all_zero) {
      fprintf(stderr, "flipping bit #%d\n", b);
      for (int x_old = 0; x_old < 128; x_old++) {
        if (freq[x_old] > 0) {
          int x_new = x_old | (1 << b);
          if (x_new == x_old)  continue;
          freq[x_new] += freq[x_old];
          freq[x_old] = 0;
        }
      }
    }
  }
  for (int x = 0; x < 128; x++) {
    if (freq[x] > 0) {
      fprintf(stderr, "%d x%d\n", x, freq[x]);
    }
  }
  // given current mask m, dp[m] is how much it costs to cover everything (go to 1111111)
  array<int, 128> dp{};
  dp[0b1111111] = 0;
  for (int popcnt = 6; popcnt >= 0; popcnt--) {
    for (int m = 0; m < 128; m++) {
      if (__builtin_popcount(m) != popcnt)  continue;
      int best = 1e8;
      dp[m] = best;  //so we don't hit ourselves
      for (int x = 0; x < 128; x++) {
        if (freq[x] == 0)  continue;
        int m_new = m | x;  //m_new should be strictly higher, or itself (in which case we ignore)
        best = min(best, 1 + dp[m_new]);
      }
      dp[m] = best;
    }
  }


  int min_cost = 1e8;
  for (int target_bit = 0; target_bit < 7; target_bit++) {
    int cost = 0;
    int m = 0;
    for (int x = 0; x < 128; x++) {
      if ((x & (1 << target_bit)) && freq[x] > 0) {
        cost += freq[x];
        m |= x;
      }
    }
    // bits that are less significant than M don't matter
    for (int b = 0; b < target_bit; b++)  m |= (1 << b);
    // turn m into 1111111
    cost += dp[m];
    fprintf(stderr, "cost for bit %d is %d, dp[%d]=%d\n", target_bit, cost, m, dp[m]);
    min_cost = min(min_cost, cost);
  }

  cout << n - min_cost << "\n";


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
