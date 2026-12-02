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
class DSU {
private:


public:
  vector<int> parents;
  vector<int> sizes;
  int number_cc;
  int largest_cc;

  explicit DSU(int n) : parents(n), sizes(n, 1), number_cc(n), largest_cc(1) {
    for (int i = 0; i < n; i++)  parents[i] = i;
  }

  int find(int x) {
    return parents[x] == x ? x : (parents[x] = find(parents[x]));
  }

  bool unite(int x, int y) {
    int x_root = find(x);
    int y_root = find(y);
    if (x_root == y_root)  return false;
    if (sizes[x_root] < sizes[y_root]) {
      swap(x_root, y_root);
    }
    sizes[x_root] += sizes[y_root];
    parents[y_root] = x_root;
    largest_cc = max(largest_cc, sizes[x_root]);
    number_cc--;
    return true;
  }

  bool connected(int x, int y) { return find(x) == find(y); }
};
/* Make sure you initialize parents[root] = root or -1 or some non-vertex number! */
void create_directed_adj(int v, AdjList& adj_undirected, vector<int>& parents, AdjList& adj) {
  for (int child : adj_undirected[v]) {
    if (child == parents[v])  continue;
    parents[child] = v;
    adj[v].push_back(child);
    create_directed_adj(child, adj_undirected, parents, adj);
  }
}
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
bool is_vertex_in_subtree(int v, int look_for, const AdjList& adj) {
  if (v == look_for)  return true;
  for (int child : adj[v]) {
    if (is_vertex_in_subtree(child, look_for, adj))  return true;
  }
  return false;
}
int getsubtreesize(int v, const AdjList& adj) {
  int total = 1;
  for (int child : adj[v]) {
    total += getsubtreesize(child, adj);
  }
  return total;
}











void solve() {
  int n, m;
  cin >> n >> m;

  DSU dsu(n+1);
  AdjList adj_undirected(n+1);
  FORI(m) {
    int u, v;  cin >> u >> v;
    adj_undirected[u].pb(v);
    adj_undirected[v].pb(u);
    dsu.unite(u, v);
  }
  vector<int> parents(n+1, -1);
  AdjList adj(n+1);
  create_directed_adj(n, adj_undirected, parents, adj);

  vector<long> answers(n+1, 0);

  if (dsu.connected(n, n-1)) {
    fprintf(stderr, "===== n and n-1 are in same CC case\n");
    int which = -1;
    for (int child : adj[n]) {
      if (is_vertex_in_subtree(child, n-1, adj)) {
        which = child;
        break;
      }
    }
    assert(which != -1);

    long tot;
    if (m == n-1) {
      tot = 1;
    } else {
      tot = mod_exp(n, dsu.number_cc - 3);
      for (int v = 1; v <= n; v++) {
        if (dsu.find(v) == v) {
          tot = (tot * dsu.sizes[v]) % MOD;
        }
      }
    }
    answers[which] = tot;
  } else if (dsu.number_cc == 3) {
    // actually 2
    long tot = dsu.sizes[dsu.find(n)] * dsu.sizes[dsu.find(n-1)] % MOD;
    long tot2 = (tot * modular_inverse(dsu.sizes[dsu.find(n)])) % MOD;
    // main component
    for (int child : adj[n]) {
      int sz = getsubtreesize(child, adj);
      answers[child] = (tot2 * sz) % MOD;
    }
    // remaining: 1 way each (sums to dsu.sizes[n-1])
    for (int v = 1; v <= n; v++) {
      if (dsu.find(v) == dsu.find(n-1)) {
        answers[v]++;
        answers[v] %= MOD;
      }
    }

  } else {
    long tot = mod_exp(n, dsu.number_cc - 3);
    for (int v = 1; v <= n; v++) {
      if (dsu.find(v) == v) {
        tot = (tot * dsu.sizes[v]) % MOD;
      }
    }

    // total per each vertex in main CC
    long tot2 = (tot * modular_inverse(dsu.sizes[dsu.find(n)])) % MOD;
    // main component
    for (int child : adj[n]) {
      int sz = getsubtreesize(child, adj);
      answers[child] = (tot2 * sz) % MOD;
    }

    // what vertex was at the end of the prufer sequence
    long tot3 = (tot2 * modular_inverse(n)) % MOD;
    //fprintf(stderr, "==== tot3 = %ld\n", tot3);
    for (int v = 1; v <= n; v++) {
      if (dsu.find(v) != dsu.find(n)) {
        answers[v] = tot3;
      }
    }
    //PRINTVECL(answers);

    // remaining unaccounted for: tot3 * size of main CC, since we did tot3 * size of every other CC
    int nminus1_cc = dsu.find(n-1);
    long tot4 = tot3 * dsu.sizes[dsu.find(n)] % MOD * modular_inverse(dsu.sizes[nminus1_cc]) % MOD;
    //fprintf(stderr, "=== tot4 = %ld\n", tot4);
    for (int v = 1; v <= n; v++) {
      if (dsu.find(v) == nminus1_cc) {
        answers[v] += tot4;
        answers[v] %= MOD;
      }
    }
  }




  assert(answers[n] == 0);
  for (int v = 1; v < n; v++) {
    cout << answers[v] << " ";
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
