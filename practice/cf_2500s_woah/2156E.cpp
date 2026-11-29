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
    for (const auto& _x : (vec))  fprintf(stderr, "%ld ", _x); \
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


struct Entry {
  int val;
  int idx;

  bool operator < (const Entry& other) const {
    if (val != other.val)  return val < other.val;
    return idx < other.idx;
  }
};








void solve() {
  int n;  cin >> n;
  vector<int> a(n+1);  FORI1(n)  cin >> a[i];

  vector<vector<Entry>> best_left(n+1);
  set<Entry> s1;  //keep the lowest numbers
  for (int i = 1; i <= n; i++) {
    int j = 0;
    auto it = s1.begin();
    while (j < 3 && it != s1.end()) {
      best_left[i].pb(*it);
      it = next(it);
      j++;
    }
    s1.insert(Entry{a[i], i});
  }
  vector<vector<Entry>> best_right(n+1);
  set<Entry> s2;
  for (int i = n; i >= 1; i--) {
    int j = 0;
    auto it = s2.rbegin();
    while (j < 3 && it != s2.rend()) {
      best_right[i].pb(*it);
      it = next(it);
      j++;
    }
    s2.insert(Entry{a[i], i});
  }

  vector<set<int>> check(n+1);  //do not insert same one twice
  for (int i = 1; i <= n; i++) {
    // redo i if it might change when entry.idx is deleted
    for (const auto& entry : best_left[i])  check[entry.idx].insert(i);
    for (const auto& entry : best_right[i])  check[entry.idx].insert(i);
  }

  auto calc = [&](int i, int banned_i) {
    vector<long> values;  values.reserve(7);
    for (const auto& entry : best_left[i]) {
      if (entry.idx != banned_i)  values.pb(LONG(a[i]) - entry.val);
    }
    long max_right = -1e18;
    for (const auto& entry : best_right[i]) {
      if (entry.idx != banned_i)  values.pb(LONG(entry.val) - a[i]);
    }
    // return second max
    sort(values.begin(), values.end());
    assert(values.size() >= 2);
    return values[values.size()-2];
  };

  multiset<long> all;
  for (int i = 1; i <= n; i++)  all.insert(calc(i, -1));

  long best = 1e18;
  for (int banned_i = 1; banned_i <= n; banned_i++) {
    fprintf(stderr, "banned_i = %d\n", banned_i);
    PRINTVECL(all);
    for (int i = 1; i <= n; i++) {
      if (i == banned_i)  continue;
      long score = calc(i, banned_i);
      fprintf(stderr, "calc(i=%d, banned_i=%d) = %ld\n", i, banned_i, score);
    }

    assert(check[banned_i].find(banned_i) == check[banned_i].end());
    all.erase(all.find(calc(banned_i, -1)));
    for (int i : check[banned_i]) {
      //fprintf(stderr, "recalc i = %d (calc(i) = %d)\n", i, calc(i, -1));
      auto it = all.find(calc(i, -1));
      assert(it != all.end());
      all.erase(it);
      all.insert(calc(i, banned_i));
    }

    long score_here = *all.rbegin();  //maximum
    fprintf(stderr, "score for banned_i = %d is %ld\n", banned_i, score_here);
    best = min(best, score_here);

    all.insert(calc(banned_i, -1));
    for (int i : check[banned_i]) {
      all.erase(all.find(calc(i, banned_i)));
      all.insert(calc(i, -1));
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
