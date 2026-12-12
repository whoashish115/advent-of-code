#include <bits/stdc++.h>
using namespace std;

// ================== MACROS ==================
#define ll long long
#define vll vector<ll>
#define vi vector<int>
#define uset unordered_set<int>
#define vvi vector<vi>
#define endl '\n'
#define ld long double
#define sp ' '
#define i128 __int128_t
#define pb push_back
#define all(x) (x).begin(), (x).end()

// ================== CONSTANTS ==================
const ll INF = 1e18;
// const int MOD = 1e8;  // sometimes
const int MOD = 1e9 + 7;  // leetcode, codechef
// const int MOD = 998244353;  // atcoder, codeforces
// const int MOD = 1811939329;  // luogu
// const int MOD = 1001113;  // kattis
const ll NEG = -(1LL << 60);
const int N = 3e6 + 5;
string v = "aeiou";
string V = "AEIOU";

// ================== MATH ==================
ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }
ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }

ll mod_add(ll a, ll b) { return (a % MOD + b % MOD) % MOD; }
ll mod_sub(ll a, ll b) { return (a - b + MOD) % MOD; }
ll mod_mul(ll a, ll b) { return (a % MOD * b % MOD) % MOD; }
ll mod_pow(ll a, ll b) {
  ll res = 1;
  while (b) {
    if (b & 1) res = mod_mul(res, a);
    a = mod_mul(a, a);
    b >>= 1;
  }
  return res;
}
ll mod_pow(ll a, ll b, ll mod) {
  ll res = 1 % mod;
  a %= mod;
  while (b) {
    if (b & 1) res = (__int128)res * a % mod;
    a = (__int128)a * a % mod;
    b >>= 1;
  }
  return res;
}

// ll fact[N], invfact[N];
// void precompute() {
//   fact[0] = 1;
//   for (int i = 1; i < N; i++) fact[i] = fact[i - 1] * i % MOD;
//   invfact[N - 1] = mod_pow(fact[N - 1], MOD - 2);
//   for (int i = N - 1; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
// }

// ================== TEMPLATE ==================

// ================== SOLUTION ==================
using pt = pair<ll, ll>;
using gra = vector<vector<pair<int, ll>>>;
struct box {
  ll len;
  vector<pt> pos;
  gra adj;
};

void lnk(gra& adj, int a, int b, ll w) {
  adj[a].emplace_back(b, w);
  adj[b].emplace_back(a, w);
}

vll dijkstra(const gra& adj, int src) {
  vll dis(adj.size(), INF);
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
  dis[src] = 0;
  pq.emplace(0, src);
  while (!pq.empty()) {
    const auto [d, a] = pq.top();
    pq.pop();
    if (d != dis[a]) continue;

    for (const auto& [b, w] : adj[a]) {
      if (d + w >= dis[b]) continue;
      dis[b] = d + w;
      pq.emplace(dis[b], b);
    }
  }

  return dis;
}

void jn(gra& adj, const map<pt, int>& ids, ll len) {
  for (const auto& [p, a] : ids) {
    const auto [r, c] = p;
    if ((r + 1) % len == 0) {
      auto it = ids.find({r + 1, c});
      if (it != ids.end()) lnk(adj, a, it->second, 1);
    }
    if ((c + 1) % len == 0) {
      auto it = ids.find({r, c + 1});
      if (it != ids.end()) lnk(adj, a, it->second, 1);
    }
  }
}

box cut(const gra& adj, const map<pt, int>& ids, ll len) {
  vector<pair<pt, int>> bnd;
  for (const auto& [p, a] : ids) {
    const auto [r, c] = p;
    if (r == 0 || r == len - 1 || c == 0 || c == len - 1) {
      bnd.emplace_back(p, a);
    }
  }

  gra edg(bnd.size());
  for (size_t i = 0; i < bnd.size(); i++) {
    vll dis = dijkstra(adj, bnd[i].second);
    for (size_t j = i + 1; j < bnd.size(); j++) {
      ll d = dis[bnd[j].second];
      if (d < INF) lnk(edg, i, j, d);
    }
  }

  box out{len, {}, {}};
  vi idx(bnd.size(), -1);
  for (size_t i = 0; i < bnd.size(); i++) {
    const auto [r, c] = bnd[i].first;
    bool crn = (r == 0 || r == len - 1) && (c == 0 || c == len - 1);
    if (edg[i].empty() && !crn) continue;
    idx[i] = out.pos.size();
    out.pos.pb(bnd[i].first);
  }

  out.adj.resize(out.pos.size());
  for (size_t i = 0; i < bnd.size(); i++) {
    for (const auto& [j, d] : edg[i]) {
      out.adj[idx[i]].emplace_back(idx[j], d);
    }
  }
  return out;
}

box raw(const vector<string>& brd) {
  int n = brd.size();
  map<pt, int> ids;
  for (int r = 0; r < n; r++) {
    for (int c = 0; c < n; c++) {
      if (brd[r][c] == '.') ids.emplace(pt{r, c}, ids.size());
    }
  }
  gra adj(ids.size());
  jn(adj, ids, 1);
  return cut(adj, ids, n);
}

box exp(const vector<string>& brd, const map<char, box>& prv) {
  int n = brd.size();
  ll len = prv.at(brd[0][0]).len;
  map<pt, int> ids;
  gra adj;

  for (int r = 0; r < n; r++) {
    for (int c = 0; c < n; c++) {
      const box& b = prv.at(brd[r][c]);
      int off = adj.size();
      adj.resize(off + b.pos.size());
      for (size_t i = 0; i < b.pos.size(); i++) {
        const auto [x, y] = b.pos[i];
        ids.emplace(pt{r * len + x, c * len + y}, off + i);
        for (const auto& [j, d] : b.adj[i]) {
          adj[off + i].emplace_back(off + j, d);
        }
      }
    }
  }

  jn(adj, ids, len);
  return cut(adj, ids, n * len);
}

ll ans(const box& b) {
  ll res = INF;
  for (size_t i = 0; i < b.pos.size(); i++) {
    if (b.pos[i].second != 0) continue;
    if (b.len == 1) return 0;
    for (const auto& [j, d] : b.adj[i]) {
      if (b.pos[j].second == b.len - 1) res = min(res, d);
    }
  }
  return res == INF ? -1 : res;
}

void solve() {
  map<char, vector<string>> rec, mnd;
  char n = 0;
  for (string ln; getline(cin, ln);) {
    if (ln.ends_with('\r')) ln.pop_back();
    if (ln.empty()) continue;
    if (ln.starts_with("Room ")) {
      n = ln[6];
    } else if (rec[n].empty() || rec[n].size() < rec[n][0].size()) {
      rec[n].pb(ln);
    } else {
      mnd[n].pb(ln);
    }
  }

  map<char, box> prev;
  for (const auto& [k, brd] : mnd) prev.emplace(k, raw(brd));
  for (int i = 0; i < 8; i++) {
    map<char, box> next;
    for (const auto& [k, brd] : rec) next.emplace(k, exp(brd, prev));
    prev = move(next);
  }

  cout << "Part 1: " << ans(exp(rec.at('T'), prev)) << endl;
}

// ================== MAIN ==================
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  // freopen("inputf.in", "r", stdin);
  // freopen("outputf.out", "w", stdout);

  // precompute();
  int t = 1;
  cin >> t;
  while (t--) {
    solve();
  }

  return 0;
}
