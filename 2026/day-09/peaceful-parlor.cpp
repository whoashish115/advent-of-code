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
const string sym = "|-F7LJ";
const array<int, 6> msk{5, 10, 6, 12, 3, 9};
const array<int, 6> fee{2, 3, 5, 7, 11, 13};

struct pcb {
  vector<array<int, 4>> adj;
  vector<pair<int, int>> edg;
  vll wt;
};

struct dsu {
  vi par, sz;
  int cnt;

  explicit dsu(int n) : par(n), sz(n, 1), cnt(n) {
    iota(all(par), 0);
  }

  int rt(int u) {
    while (u != par[u]) {
      par[u] = par[par[u]];
      u = par[u];
    }
    return u;
  }

  bool uni(int u, int v) {
    u = rt(u);
    v = rt(v);
    if (u == v) return false;
    if (sz[u] < sz[v]) swap(u, v);
    par[v] = u;
    sz[u] += sz[v];
    --cnt;
    return true;
  }
};

void put(const pcb& b, vi& val, queue<int>& q, int e, int bit) {
  val[e] = bit;
  q.push(b.edg[e].first);
  q.push(b.edg[e].second);
}

bool prop(const pcb& b, vi& val, bool one) {
  int n = static_cast<int>(b.adj.size());
  queue<int> q;
  for (int u = 0; u < n; ++u) q.push(u);

  do {
    while (!q.empty()) {
      int u = q.front();
      q.pop();

      int on = 0, unk = 0;
      for (int e : b.adj[u]) {
        if (e < 0) continue;
        on += val[e] == 1;
        unk += val[e] < 0;
      }
      if (on > 2 || on + unk < 2) return false;
      if (unk && (on == 2 || on + unk == 2)) {
        for (int e : b.adj[u]) {
          if (e >= 0 && val[e] < 0) put(b, val, q, e, on != 2);
        }
      }
    }
    if (!one) return true;

    dsu ds(n);
    bool cyc = false;
    for (int e = 0; e < static_cast<int>(b.edg.size()); ++e) {
      if (val[e] != 1) continue;
      const auto [u, v] = b.edg[e];
      if (!ds.uni(u, v)) cyc = true;
    }
    if (ds.cnt == 1) return true;
    if (cyc) return false;

    // A closed section cannot connect to the rest of the board.
    for (int e = 0; e < static_cast<int>(b.edg.size()); ++e) {
      if (val[e] >= 0) continue;
      const auto [u, v] = b.edg[e];
      if (ds.rt(u) == ds.rt(v)) put(b, val, q, e, 0);
    }
  } while (!q.empty());

  return true;
}

bool dfs(const pcb& b, vi& val) {
  if (!prop(b, val, true)) return false;
  vi::const_iterator it = find(all(val), -1);
  if (it == val.cend()) return true;

  int e = static_cast<int>(it - val.cbegin());
  for (int bit : {1, 0}) {
    vi nxt = val;
    nxt[e] = bit;
    if (dfs(b, nxt)) {
      val = move(nxt);
      return true;
    }
  }
  return false;
}

ll prt(const pcb& b, const vi& val) {
  ll ans = 0;
  for (size_t u = 0; u < b.adj.size(); ++u) {
    int m = 0;
    for (int d = 0; d < 4; ++d) {
      int e = b.adj[u][d];
      if (e >= 0 && val[e] == 1) m |= 1 << d;
    }
    for (size_t k = 0; k < msk.size(); ++k) {
      if (msk[k] == m) ans += fee[k] * b.wt[u];
    }
  }
  return ans;
}

void solve() {
  vector<string> g;
  for (string row; cin >> row;) g.pb(row);
  if (g.empty()) return;

  const int h = static_cast<int>(g.size());
  const int w = static_cast<int>(g[0].size());
  vvi ids(h, vi(w, -1));
  pcb b;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (g[r][c] == '#') continue;
      ids[r][c] = static_cast<int>(b.adj.size());
      b.adj.pb({-1, -1, -1, -1});
      b.wt.pb(1 + r + 1000LL * c);
    }
  }

  const array<int, 4> dr{-1, 0, 1, 0};
  const array<int, 4> dc{0, 1, 0, -1};
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int u = ids[r][c];
      if (u < 0) continue;
      for (int d : {1, 2}) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr >= h || nc >= w || ids[nr][nc] < 0) continue;
        int v = ids[nr][nc];
        int e = static_cast<int>(b.edg.size());
        b.edg.emplace_back(u, v);
        b.adj[u][d] = e;
        b.adj[v][(d + 2) % 4] = e;
      }
    }
  }

  vi val(b.edg.size(), -1);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      size_t k = sym.find(g[r][c]);
      if (k == string::npos) continue;
      for (int d = 0; d < 4; ++d) {
        int e = b.adj[ids[r][c]][d];
        int bit = (msk[k] >> d) & 1;
        if (e < 0) {
          if (bit) return;
        } else {
          if (val[e] >= 0 && val[e] != bit) return;
          val[e] = bit;
        }
      }
    }
  }

  if (!prop(b, val, false)) return;
  cout << "Part 1: " << prt(b, val) << endl;
  if (dfs(b, val)) cout << "Part 2: " << prt(b, val) << endl;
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
