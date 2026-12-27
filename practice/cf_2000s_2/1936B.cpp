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











void solve() {
  int n;  cin >> n;
  string s;  cin >> s;  s = '.' + s;

  auto solve2 = [&](vector<long>& ans) {
    // >'s from left
    long left_sum = 0;
    set<int> left_indices;
    long right_sum = 0;
    set<int> right_indices;
    int j = 1;

    for (int i = 1; i <= n; i++) {
      if (right_indices.count(i)) {
        right_indices.erase(i);
        right_sum -= i;
      }
      if (j <= i)  j = i+1;

      // We are forced to exit to the left
      if (s[i] == '>') {
        int required_right = INT(left_indices.size()) + 1;
        while (j <= n && right_indices.size() < required_right) {
          if (s[j] == '<') {
            right_sum += j;
            right_indices.insert(j);
          }
          j++;
        }
        if (right_indices.size() < required_right) {
          continue;
        }
        // (R1 - i) (R1 - L1) (R2 - L1) (R2 - 0)
        // -i + 2(sum R) - 2(sum L)
        ans[i] = LONG(-i) + 2 * right_sum - 2 * left_sum;
      } else {
        int required_right = INT(left_indices.size());
        while (j <= n && right_indices.size() < required_right) {
          if (s[j] == '<') {
            right_sum += j;
            right_indices.insert(j);
          }
          j++;
        }
        if (right_indices.size() < required_right) {
          continue;
        }
        // (i - L1) (R1 - L1) (R1 - L2) (R2 - L2) (R2 - 0)
        // i + 2(sum R) - 2(sum L)
        ans[i] = LONG(i) + 2 * right_sum - 2 * left_sum;
      }

      if (s[i] == '>') {
        left_sum += i;
        left_indices.insert(i);
      }
    }
  };

  vector<long> answers(n+1, -1);
  solve2(answers);

  vector<long> answers2(n+1, -1);
  reverse(s.begin()+1, s.end());
  for (int i = 1; i <= n; i++) {
    if (s[i] == '<')  s[i] = '>';
    else  s[i] = '<';
  }
  solve2(answers2);

  for (int i = 1; i <= n; i++) {
    assert((answers[i] == -1) ^ (answers2[n+1-i] == -1));
    if (answers[i] != -1) {
      cout << answers[i] << " ";
    } else {
      cout << answers2[n+1-i] << " ";
    }
  }
  cout << "\n";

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
