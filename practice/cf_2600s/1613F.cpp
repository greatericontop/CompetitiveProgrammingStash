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
using int64 = int64_t;
constexpr static int64_t FFTMOD = 998'244'353LL;
int64 fft_modexp(int64_t base, int64_t exp) {
  int64 result = 1;
  while (exp > 0) {
    if (exp & 1)  result = (result * base) % FFTMOD;
    base = (base * base) % FFTMOD;
    exp >>= 1;
  }
  return result;
}
int64 fft_modinv(int64 a) {
  return fft_modexp(a, FFTMOD - 2);
}
// p[0] x^0 + p[1] x^1 + ...
using Poly = vector<int64>;
// this code is ai generated
Poly fft(const Poly& a) {
  size_t n = a.size();
  if (n == 1)  return a;
  Poly even(n / 2), odd(n / 2);
  for (size_t i = 0; i < n / 2; ++i) {
    even[i] = a[2 * i];
    odd[i] = a[2 * i + 1];
  }
  Poly e = fft(even);
  Poly o = fft(odd);
  int64 omega = fft_modexp(3, (FFTMOD - 1) / n);
  int64 w = 1;
  Poly result(n);
  for (size_t k = 0; k < n / 2; ++k) {
    int64 t = w * o[k] % FFTMOD;
    result[k]         = (e[k] + t) % FFTMOD;
    result[k + n / 2] = (e[k] - t + FFTMOD) % FFTMOD;
    w = w * omega % FFTMOD;
  }
  return result;
}
Poly invfft(const Poly& a) {
  size_t n = a.size();
  if (n == 1)  return a;
  Poly even(n / 2), odd(n / 2);
  for (size_t i = 0; i < n / 2; ++i) {
    even[i] = a[2 * i];
    odd[i] = a[2 * i + 1];
  }
  Poly e = invfft(even);
  Poly o = invfft(odd);
  int64 omega = fft_modinv(
      fft_modexp(3, (FFTMOD - 1) / n));
  constexpr int64 INV2 = (FFTMOD + 1) / 2;
  int64 w = 1;
  Poly result(n);
  for (size_t k = 0; k < n / 2; ++k) {
    int64 t = w * o[k] % FFTMOD;
    result[k] =
        ((e[k] + t) % FFTMOD) * INV2 % FFTMOD;
    result[k + n / 2] =
        ((e[k] - t + FFTMOD) % FFTMOD) * INV2 % FFTMOD;
    w = w * omega % FFTMOD;
  }
  return result;
}
// performs resizing up and back down automatically
Poly multiply(const Poly& a, const Poly& b) {
  if (a.empty() || b.empty())  return {};
  const size_t result_size = a.size() + b.size() - 1;
  assert(result_size <= (size_t{1} << 23));
  size_t n = 1;
  while (n < result_size)  n <<= 1;
  Poly x(n, 0), y(n, 0);
  // Normalize coefficients, including negative inputs.
  for (size_t i = 0; i < a.size(); ++i)  x[i] = (a[i] % FFTMOD + FFTMOD) % FFTMOD;
  for (size_t i = 0; i < b.size(); ++i)  y[i] = (b[i] % FFTMOD + FFTMOD) % FFTMOD;
  x = fft(x);
  y = fft(y);
  for (size_t i = 0; i < n; ++i)
    x[i] = x[i] * y[i] % FFTMOD;
  x = invfft(x);
  x.resize(result_size);
  return x;
}
Poly tree_multiply1(const vector<Poly>& polys) {
  if (polys.empty())  return Poly{1};
  if (polys.size() == 1)  return polys[0];
  size_t mid = polys.size() / 2;
  Poly left = tree_multiply1(vector<Poly>(polys.begin(), polys.begin() + mid));
  Poly right = tree_multiply1(vector<Poly>(polys.begin() + mid, polys.end()));
  return multiply(left, right);
}

Poly tree_multiply(const vector<Poly>& polys, int begin, int end) {
  if (begin >= end)  return Poly{1};
  if (begin + 1 == end)  return polys[begin];
  int mid = (end - begin) / 2;
  Poly left = tree_multiply(polys, begin, begin+mid);
  Poly right = tree_multiply(polys, begin+mid, end);
  return multiply(left, right);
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
  Poly result = tree_multiply(polys, 0, polys.size());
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
