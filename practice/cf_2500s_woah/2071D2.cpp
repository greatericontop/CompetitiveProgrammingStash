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








struct Segment {
  long root;
  int layer;

  pair<Segment, Segment> split() {
    return {
      Segment{root*2, layer-1},
      Segment{root*2+1, layer-1},
    };
  }

  bool operator < (const Segment& other) const {
    if (layer != other.layer)  return layer < other.layer;
    return root < other.root;
  }
};
struct BitPref {
  int bit;
  int pref;
};


void solve() {
  int n;  cin >> n;
  long l, r;  cin >> l >> r;
  vector<int> a(n+1);  FORI1(n)  cin >> a[i];  //0-1
  vector<int> prefix(n+1, 0);
  FORI1(n)  prefix[i] = prefix[i-1] ^ a[i];
  if (n % 2 == 0) {
    n++;
    int next = prefix[n/2];
    a.pb(next);
    prefix.pb(prefix.back() ^ next);
    // prefix.back() is the always-before-each-even-odd-expanded-pair value
  }

  fprintf(stderr, "prefix.back() = %d\n", prefix.back());

  // dp[log2 size][bit][prefix]
  vector<array<array<long, 2>, 2>> dp(61, array<array<long, 2>, 2>{});
  dp[0][0][0] = 0;  dp[0][0][1] = 0;
  dp[0][1][0] = 1;  dp[0][1][1] = 1;
  for (int layer = 1; layer <= 60; layer++) {
    for (int bit = 0; bit < 2; bit++) {
      for (int pref = 0; pref < 2; pref++) {
        int new_bit = pref;
        int new_left_pref = prefix.back() ^ new_bit;
        int new_right_pref = prefix.back();
        // only count target region
        if (layer == 2 && bit == 0 && pref == 1) {
          fprintf(stderr, "layer=%d, bit=%d, pref=%d, new_bit=%d, new_left_pref=%d, new_right_pref=%d\n", layer, bit, pref, new_bit, new_left_pref, new_right_pref);
        }
        long ans = dp[layer-1][new_bit][new_left_pref] + dp[layer-1][new_bit][new_right_pref];
        dp[layer][bit][pref] = ans;
      }
    }
  }
  for (int layer = 1; layer <= 3; layer++) {
    for (int bit = 0; bit < 2; bit++) {
      for (int pref = 0; pref < 2; pref++) {
        fprintf(stderr, "dp[layer=%d][bit=%d][pref=%d] = %ld\n", layer, bit, pref, dp[layer][bit][pref]);
      }
    }
  }
  // n log A
  vector<vector<long>> dp2(61, vector<long>(n+1));
  for (int i = 1; i <= n; i++) {
    dp2[0][i] = a[i];
  }
  for (int layer = 1; layer <= 60; layer++) {
    for (int i = n; i >= 1; i--) {
      int new_bit = prefix[i];
      long ans = 0;
      if (2*i <= n) {
        ans += dp2[layer-1][2*i];
      } else {
        // OH MY GOD HOW COULD YOU WRITE THIS SO WRONG
        //   FOR FUTURE VIEWERS LOOKING THIS LINE UISED TO SAY
        //   prefix[i-1] ^ a[i]
        // LIKE WHAT
        // UR LITERALLY GRAY
        int new_left_pref = prefix.back() ^ new_bit;
        ans += dp[layer-1][new_bit][new_left_pref];
      }
      if (2*i+1 <= n) {
        ans += dp2[layer-1][2*i+1];
      } else {
        int new_right_pref = prefix.back();
        ans += dp[layer-1][new_bit][new_right_pref];
      }
      dp2[layer][i] = ans;
    }
  }

  long ans = 0;
  if (l <= n) {
    for (long i = l; i <= min<long>(r, n); i++) {
      ans += a[i];
    }
    l = min<long>(r, n) + 1;
  }

  // 2 log A segments
  multiset<Segment> pending_segments;
  r++;  //r is exclusive
  for (int layer = 0; layer <= 60; layer++) {
    if (l >= r)  break;
    if (l % 2 == 1) {
      pending_segments.insert(Segment{l, layer});
      l++;
    }
    if (l >= r)  break;
    if (r % 2 == 1) {
      r--;
      pending_segments.insert(Segment{r, layer});
    }
    l /= 2;  r /= 2;
  }
  // while (l < r) {
  //   // find common power of 2
  //   int ctz = __builtin_ctzll(l | r);
  //
  //   long size = (1LL << ctz);
  //   long root = l / size;
  //   pending_segments.insert(Segment{root, ctz});
  //   fprintf(stderr, "%ld...%ld gives segment{root=%ld, layer=%d}\n", l, r, root, ctz);
  //   l += size;
  // }
  for (const auto& seg : pending_segments) {
    fprintf(stderr, "pending segment: root=%ld, layer=%d aka %ld...%ld\n", seg.root, seg.layer, seg.root << seg.layer, ((seg.root+1) << seg.layer) - 1);
  }

  // log^2 A
  function<BitPref(long)> calc_bit_and_prefix = [&](long i) -> BitPref {
    if (i <= n) {
      return BitPref{a[i], prefix[i]};
    } else {
      // by squaring
      BitPref root = calc_bit_and_prefix(i/2);
      BitPref left = {root.pref, prefix.back() ^ root.pref};
      BitPref right = {root.pref, prefix.back()};
      if (i % 2 == 0)  return left;
      else  return right;
    }
  };

  for (const auto [root, layer] : pending_segments) {
    if (root <= n) {
      fprintf(stderr, "root=%ld, layer=%d is within n=%d, adding dp2[%d][%ld]=%ld\n", root, layer, n, layer, root, dp2[layer][root]);
      ans += dp2[layer][root];
    } else {
      auto [bit, pref] = calc_bit_and_prefix(root);
      fprintf(stderr, "root=%ld, layer=%d is beyond n=%d, bit=%d, pref=%d, adding dp[%d][%d][%d]=%ld\n", root, layer, n, bit, pref, layer, bit, pref, dp[layer][bit][pref]);
      ans += dp[layer][bit][pref];
    }
  }

  cout << ans << "\n";

  {
    for (int i = n+1; i <= 25; i++) {
      int new_bit = prefix[i/2];
      a.push_back(new_bit);
      prefix.push_back(prefix.back() ^ new_bit);
    }
    PRINTVEC(a);
    PRINTVEC(prefix);
  }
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
