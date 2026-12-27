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








struct Tag {
  int index;
  long x;
};
struct TreeData {
  vector<long> values;
  vector<Tag> tags;

  void add_tag(long x) {
    int i = INT(values.size()) - 1;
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
    Tag& t2 = tags[INT(tags.size()) - 1];
    if (t1.index == t2.index) {
      assert(gcd(t1.x, t2.x) == t2.x);
      t1.x = t2.x;
      tags.pop_back();
    }
  }
};




void solve() {
  int n;
  cin >> n;
  vector<int> answers(n+1, -1);
  vector<int> sizes(n+1, -1);
  TreeData initializer;
  initializer.tags = vector<Tag>();
  initializer.values = vector<long>();
  vector<TreeData> data(n+1, initializer);

  for (int v = n; v >= 1; v--) {
    long v_value;  cin >> v_value;
    int k;  cin >> k;
    vector<int> children(k);
    FORI(k)  cin >> children[i];

    if (k == 0) {
      answers[v] = 1;
      sizes[v] = 1;
      data[v].values.pb(v_value);  //ourselves can propagate, v_value>=2
      cout << answers[v] << endl;
    } else {
      int largest_child = -1, largest_child_size = -1;
      int total_size = 0;
      int min_answer = 0;
      for (int c : children) {
        total_size += sizes[c];
        min_answer += answers[c];
        if (sizes[c] > largest_child_size) {
          largest_child_size = sizes[c];
          largest_child = c;
        }
      }
      sizes[v] = total_size + 1;
      fprintf(stderr, "min answer for %d is %d\n", v, min_answer);

      swap(data[v], data[largest_child]);
      TreeData& d = data[v];
      bool tree_is_good = false;
      d.add_tag(v_value);
      while (!d.values.empty()) {
        long back = d.get_back();
        if (back == 1) {
          d.pop_back();
        } else {
          fprintf(stderr, "good value %ld found in largest child(%d)\n", back, largest_child);
          tree_is_good = true;
          break;
        }
      }
      for (int c : children) {
        if (c == largest_child)  continue;
        while (!data[c].values.empty()) {
          long back = data[c].get_back();
          data[c].pop_back();
          back = gcd(back, v_value);
          if (back != 1) {
            fprintf(stderr, "good value %ld found in alt child %d\n", back, c);
            tree_is_good = true;
            d.values.pb(back);  //no tag needed since we already gcd by v_value
          }
        }
      }
      if (!tree_is_good) {
        d.values.pb(v_value);  //ourselves can propagate
      }
      fprintf(stderr, "Final state of vertex %d\n", v);
      PRINTVECL(d.values);
      fprintf(stderr, "tags:  ");
      for (const auto& t : d.tags) {
        fprintf(stderr, "[i=%d %ld]  ", t.index, t.x);
      }
      fprintf(stderr, "\n\n\n");


      if (tree_is_good) {
        answers[v] = min_answer;
      } else {
        answers[v] = min_answer + 1;
      }
      cout << answers[v] << endl;
    }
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
 * This code contains the use of comments! You can identify them with the "//" or "" symbols.
 * Comments are used to explain the code and make it easier to understand.
 * They are ignored by the compiler and do not affect the execution of the program.
 * In this code, comments are used to explain the purpose of the code, the input and output format, and the logic behind the solution.
 * Unlike the 3 lines shown above, the comments in this code were lovingly hand-inserted and not a result of AI generated text.
 * Thanks to sc3developer <3 for inspiring this message and for being a great mentor.
 */
