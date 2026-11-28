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
/* Make sure you initialize parents[root] = root or -1 or some non-vertex number! */
void create_directed_adj(int v, AdjList& adj_undirected, vector<int>& parents, vector<set<int>>& adj) {
  for (int child : adj_undirected[v]) {
    if (child == parents[v])  continue;
    parents[child] = v;
    adj[v].insert(child);
    create_directed_adj(child, adj_undirected, parents, adj);
  }
}
enum Type {
  NONE,
  PATH,
  DOUBLE,
};
struct Operation {
  int type;  //1=check, 2=cut
  int on;
};











void solve() {
  int n;
  cin >> n;
  AdjList adj_undirected(n+1);
  FORI(n-1) {
    int u, v;  cin >> u >> v;
    adj_undirected[u].pb(v);
    adj_undirected[v].pb(u);
  }
  vector<int> parents(n+1, -1);
  vector<set<int>> adj(n+1);
  create_directed_adj(1, adj_undirected, parents, adj);

  vector<Operation> ops;
  vector<Type> types(n+1, NONE);

  auto cut = [&](int v) {
    int p = parents[v];
    parents[v] = -1;
    if (p != -1) {
      adj[p].erase(v);
    }
    for (int child : adj[v]) {
      parents[child] = -1;
    }
    adj[v].clear();
    ops.pb({2, v});
  };

  function<void(int)> rec = [&](int v) {
    //fprintf(stderr, "  Called rec on %d\n", v);
    vector<int> children_copy(adj[v].begin(), adj[v].end());
    for (int child : children_copy) {
      rec(child);
    }
    // number of children may have changed after the rec() calls
    int num_children = adj[v].size();
    bool any_are_double = false;
    for (int child : adj[v]) {
      assert(types[child] == DOUBLE || types[child] == PATH);
      if (types[child] == DOUBLE) {
        any_are_double = true;
      }
    }

    if (any_are_double) {
      cut(v);
      types[v] = NONE;
    } else if (num_children <= 1) {  //and child if it exists is path
      types[v] = PATH;
    } else if (num_children == 2) {
      types[v] = DOUBLE;
    } else {  //>=3
      cut(v);
      types[v] = NONE;
    }
  };
  rec(1);

  vector<bool> visited(n+1, false);

  AdjList new_adj(n+1);
  for (int v = 1; v <= n; v++) {
    for (int child : adj[v]) {
      new_adj[v].pb(child);
    }
    if (parents[v] != -1)  new_adj[v].pb(parents[v]);
  }
  for (int v = 1; v <= n; v++) {
    PRINTVEC(new_adj[v]);
  }


  function<void(vector<int>&, int)> follow_dfs = [&](vector<int>& path, int v) {
    if (visited[v])  return;
    visited[v] = true;
    path.pb(v);
    for (int child : new_adj[v]) {
      // only the one child that matters will be included
      follow_dfs(path, child);
    }
  };

  // new_adj is now a set of disjoint paths
  for (int v = 1; v <= n; v++) {
    if (visited[v])  continue;
    if (new_adj[v].size() == 0) {
      ops.pb({1, v});
    } else if (new_adj[v].size() == 1) {
      vector<int> path;
      follow_dfs(path, v);
      PRINTVEC(path);
      for (int u : path) {
        ops.pb({1, u});
      }
    } else {
      assert(new_adj[v].size() == 2);
      //do nothing, let an endpoint cover us
    }
  }

  cout << ops.size() << "\n";
  for (auto [type, on] : ops) {
    cout << type << " " << on << "\n";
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
