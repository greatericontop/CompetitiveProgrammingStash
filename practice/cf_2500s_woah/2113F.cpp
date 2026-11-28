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








struct EdgeEntry {
  int v;
  int id;

  bool operator < (const EdgeEntry& other) const {
    // YOU FUCKING IDIOT
    // STOP RELYING ON GITHUB COPILOT
    return id < other.id;
  }
};

/* Return true if there is a cycle */
bool find_cycle(int vstart, const vector<set<EdgeEntry>>& adj, vector<bool>& visited, vector<int>& cycle) {
  if (adj[vstart].empty())  return false;
  cycle.pb(vstart);
  int v = adj[vstart].begin()->v;
  while (true) {
    fprintf(stderr, "v = %d\n", v);
    if (v == -1)  return false;
    cycle.pb(v);
    assert(!visited[v]);  visited[v] = true;
    if (adj[v].size() < 2)  return false;
    assert(adj[v].size() == 2);
    EdgeEntry e1 = *adj[v].begin(), e2 = *adj[v].rbegin();
    if (e1.v == cycle[cycle.size()-2])  swap(e1, e2);

    v = e1.v;
    if (v == vstart)  return true;
  }
}

void dfsdirection(int vstart, int vparent, const vector<set<EdgeEntry>>& adj, vector<bool>& visited, vector<pairii>& directions, bool cur) {
  if (vstart == -1)  return;
  visited[vstart] = true;

  for (const EdgeEntry& e : adj[vstart]) {
    if (e.v == vparent)  continue;
    directions[e.id] = cur ? pairii{vstart, e.v} : pairii{e.v, vstart};
    dfsdirection(e.v, vstart, adj, visited, directions, cur);
  }
}


void solve() {
  int n;  cin >> n;
  vector<int> a(n), b(n);
  FORI(n)  cin >> a[i];
  FORI(n)  cin >> b[i];
  vector<pairii> directions(n, {-1, -1});

  vector<set<EdgeEntry>> adj(2*n+1);
  for (int id = 0; id < n; id++) {
    int u = a[id], v = b[id];
    if (u == v)  continue;  //self loops are not added, they are already good anyways
    adj[u].insert({v, id});
    adj[v].insert({u, id});
  }

  // trimming
  for (int v = 1; v <= 2*n; v++) {
    while (adj[v].size() > 2) {
      auto it = adj[v].begin();
      EdgeEntry e = *it;
      adj[v].erase(it);
      if (e.v != -1) {
        adj[e.v].erase({v, e.id});
        adj[e.v].insert({-1, e.id});  //edge leaves nowhere, e.v can do whatever it wants to it
      }
    }
  }

  fprintf(stderr, "Adjacency list:\n");
  for (int v = 1; v <= 2*n; v++) {
    fprintf(stderr, "v = %d:  ", v);
    for (const EdgeEntry& e : adj[v]) {
      fprintf(stderr, "[v%d id%d]  ", e.v, e.id);
    }
    fprintf(stderr, "\n");
  }

  vector<bool> visited(2*n+1, false);
  for (int vstart = 1; vstart <= 2*n; vstart++) {
    if (visited[vstart])  continue;
    visited[vstart] = true;
    if (adj[vstart].empty())  continue;
    fprintf(stderr, "Start vstart = %d\n", vstart);
    vector<int> cycle;
    bool is_cycle = find_cycle(vstart, adj, visited, cycle);
    if (is_cycle) {
      fprintf(stderr, "vstart = %d is a cycle\n", vstart);
      PRINTVEC(cycle);
      // traverse the cycle
      if (cycle.size() == 2) {
        EdgeEntry e1 = *adj[cycle[0]].begin(), e2 = *adj[cycle[0]].rbegin();
        directions[e1.id] = {cycle[0], cycle[1]};
        directions[e2.id] = {cycle[1], cycle[0]};
      } else {
        for (int i = 0; i < cycle.size(); i++) {
          int v1 = cycle[i], v2 = cycle[(i+1) % cycle.size()];
          bool found = false;
          for (const EdgeEntry& e : adj[v1]) {
            if (e.v == v2) {
              directions[e.id] = {v1, v2};
              found = true;
              break;
            }
          }
          assert(found);
        }
      }
    } else {
      // dfs style thing
      // long forward line in both cases
      if (adj[vstart].size() == 1) {
        fprintf(stderr, "vstart = %d is a line\n", vstart);
        EdgeEntry e1 = *adj[vstart].begin();
        directions[e1.id] = {vstart, e1.v};
        dfsdirection(e1.v, vstart, adj, visited, directions, true);
      } else {
        fprintf(stderr, "vstart = %d is a doubleline\n", vstart);
        EdgeEntry e1 = *adj[vstart].begin();
        directions[e1.id] = {vstart, e1.v};
        dfsdirection(e1.v, vstart, adj, visited, directions, true);

        EdgeEntry e2 = *adj[vstart].rbegin();
        directions[e2.id] = {e2.v, vstart};
        dfsdirection(e2.v, vstart, adj, visited, directions, false);
      }
    }
  }


  for (int id = 0; id < n; id++) {
    pairii dir = directions[id];
    if (dir.first == -1 && dir.second == -1)  continue;
    if (dir.first == a[id] || dir.second == b[id])  continue;
    assert(dir.first == b[id] || dir.second == a[id]);
    swap(a[id], b[id]);
  }

  set<int> sa, sb;
  for (int x : a)  sa.insert(x);
  for (int x : b)  sb.insert(x);

  cout << sa.size() + sb.size() << "\n";
  for (int x : a)  cout << x << " ";
  cout << "\n";
  for (int x : b)  cout << x << " ";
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
