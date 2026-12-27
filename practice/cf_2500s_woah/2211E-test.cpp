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
//constexpr static long MOD = 1'000'000'007LL;
//constexpr static long MOD =   998'244'353LL;








struct Tag {
  int index;
  long x;
};
struct TreeData {
  vector<long> values;
  vector<Tag> tags;

  void add_tag(long x) {
    int i = INT(values.size()) - 1;
    assert(tags.empty() || tags.back().index <= i);
    long xx = tags.empty() ? LONG(x) : gcd(tags.back().x, LONG(x));
    tags.pb(Tag{i, xx});
    fold_tags();
  }

  long get_back() {
    if (!tags.empty()) {
      Tag t = tags.back();
      assert(t.index < INT(values.size()));
      if (t.index == INT(values.size()) - 1) {
        return gcd(values.back(), t.x);
      }
    }
    return values.back();
  }

  void pop_back() {
    assert(!values.empty());
    if (!tags.empty()) {
      Tag& t = tags.back();
      assert(t.index < INT(values.size()));
      if (t.index == INT(values.size()) - 1) {
        t.index = INT(values.size()) - 2;
      }
      fold_tags();
    }
    values.pop_back();
  }

  /* Maintain strictly increasing invariant */
  void fold_tags() {
    while (!tags.empty() && tags.back().index < 0)  tags.pop_back();
    if (tags.size() < 2)  return;
    Tag& t1 = tags[INT(tags.size()) - 2];
    Tag& t2 = tags[INT(tags.size()) - 1];  //this one is back
    assert(t1.index <= t2.index);
    if (t1.index == t2.index) {
      assert(gcd(t1.x, t2.x) == t2.x);
      t1.x = t2.x;
      tags.pop_back();
    }
  }
};




void solve() {
  TreeData d;
  mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

  vector<int> own;
  for (int i = 0; i < 15; i++) {
    int o = rng() % 3;
    if (o == 0) {
      if (!d.values.empty()) {
        long v = d.get_back();
        fprintf(stderr, "pop, expected %d found %d\n", own.back(), v);
        assert(v == own.back());
        d.pop_back();
        own.pop_back();
      }
    } else if (o == 1) {
      long x = rng() % 100 + 1;
      fprintf(stderr, "push %d\n", x);
      own.pb(x);
      d.values.pb(x);
    } else {
      long x = rng() % 100 + 1;
      fprintf(stderr, "tag %d\n", x);
      for (int& y : own)  y = gcd(y, x);
      d.add_tag(x);
    }
  }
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
 * This code contains the use of comments! You can identify them with the "//" or "" symbols.
 * Comments are used to explain the code and make it easier to understand.
 * They are ignored by the compiler and do not affect the execution of the program.
 * In this code, comments are used to explain the purpose of the code, the input and output format, and the logic behind the solution.
 * Unlike the 3 lines shown above, the comments in this code were lovingly hand-inserted and not a result of AI generated text.
 * Thanks to sc3developer <3 for inspiring this message and for being a great mentor.
 */
