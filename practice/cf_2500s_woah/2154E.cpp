#include <bits/stdc++.h>
using namespace std;


#define GREATERIC_DEBUG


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







long calc(int i, int x, int k, const vector<long>& a, const vector<long>& a_prefix, int n) {
  assert(LONG(x) * LONG(k) <= 1e8);
  long tot = 0;
  // 1 through i1 are set to a[i]
  int i1 = min(i-1, x*k);
  tot += LONG(i1) * a[i];
  // i1+1 through i-1 are set according to a
  tot += a_prefix[i-1] - a_prefix[i1];
  // i through i+x are set to a[i]
  assert(i+x <= n);
  tot += LONG(x + 1) * a[i];
  // i+x+1 onward are set according to a
  tot += a_prefix[n] - a_prefix[i+x];
  return tot;
}


void solve() {
  int n, k;  cin >> n >> k;
  vector<long> a(n+1);  FORI1(n)  cin >> a[i];
  sort(a.begin()+1, a.end());
  vector<long> a_prefix(n+1, 0);
  FORI1(n)  a_prefix[i] = a_prefix[i-1] + a[i];

  long best = a_prefix[n];  //do nothing

  for (int i = 2; i <= n-1; i++) {
    int max_x = min(n-i, ceildiv(i-1, k));
    // so no BS with the last partial section while trying to ternary search
    best = max(best, calc(i, max_x, k, a, a_prefix, n));
    max_x--;

    int l = 1, r = max_x;
    while (r - l >= 7) {
      int m1 = l + (r-l)/2;
      int m2 = l + (r-l)/2 + 1;
      long f1 = calc(i, m1, k, a, a_prefix, n);
      long f2 = calc(i, m2, k, a, a_prefix, n);
      if (f1 < f2) {
        l = m1;
      } else {
        r = m2;
      }
    }
    for (int x = l; x <= r; x++) {
      best = max(best, calc(i, x, k, a, a_prefix, n));
    }
  }

  cout << best << "\n";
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
