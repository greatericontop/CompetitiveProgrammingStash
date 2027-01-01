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
using ll =  int64_t;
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


#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
template <class T>
using Tree = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;







struct Data {
  Tree<int> flats;
  int base;

  int query(int x) {
    int ans = base + x - flats.order_of_key(x+1);
    return ans;
  }

  // Returns first (lowest) x with query(x) >= value
  // log A log q   (q is size of flats)
  int lower_bound(int value) {
    int low = 0, high = 2e9;
    while (low < high) {
      int mid = low + (high - low) / 2;
      if (query(mid) >= value) {
        high = mid;
      } else {
        low = mid + 1;
      }
    }
    assert(query(2e9) >= value);
    return low;
  }


  void new_temp(int t) {
    int cur_x0 = query(0);
    if (t < cur_x0) {
      // range -1 to everyone
      base--;
    } else if (t == cur_x0) {
      // range -1 to those above us (us means t)
      int highest_x = lower_bound(t + 1) - 1;
      assert(query(highest_x) + 1 == query(highest_x+1));
      flats.insert(highest_x+1);
      assert(query(highest_x) == query(highest_x+1));
    } else {
      // normal case
      // range -1 to those above us
      int highest_x = lower_bound(t + 1) - 1;
      flats.insert(highest_x+1);
      // range +1 to those below us
      int lowest_x = lower_bound(t);
      base++;
      flats.insert(lowest_x);
    }
  }


  void print(string prefix) {
#ifdef GREATERIC_DEBUG
    fprintf(stderr, "%sData(base=%d, flats={", prefix.c_str(), base);
    for (const auto& x : flats) {
      fprintf(stderr, "%d,", x);
    }
    fprintf(stderr, "})\n");
#endif
  }

};








void solve() {
  int n;
  cin >> n;
  Data data{Tree<int>(), 0};
  int lastans = 0;
  data.print("initial ");

  for (int day = 1; day <= n; day++) {
    int t_today;  cin >> t_today;
    fprintf(stderr, "day %d, t_today=%d\n", day, t_today);
    data.new_temp(t_today);
    data.print("after day " + to_string(day) + " ");
    int queries_today;  cin >> queries_today;
    while (queries_today --> 0) {
      int x;  cin >> x;
      x = (x + lastans) % 1'000'000'001;

      lastans = data.query(x);
      cout << lastans << "\n";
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
 * This code contains the use of comments! You can identify them with the "//" or "/*" symbols.
 * Comments are used to explain the code and make it easier to understand.
 * They are ignored by the compiler and do not affect the execution of the program.
 * In this code, comments are used to explain the purpose of the code, the input and output format, and the logic behind the solution.
 * Unlike the 3 lines shown above, the comments in this code were lovingly hand-inserted and not a result of AI generated text.
 * Thanks to sc3developer <3 for inspiring this message and for being a great mentor.
 */
