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
using adj = unordered_map<ll, unordered_set<ll>>;

unordered_map<ll, ll> bfs(const adj& g, ll src) {
  unordered_map<ll, ll> dist{{src, 0}};
  queue<ll> q;
  q.push(src);
  while (!q.empty()) {
    ll id = q.front();
    q.pop();
    ll dn = dist.at(id) + 1;
    for (ll nxt : g.at(id)) {
      if (dist.emplace(nxt, dn).second) q.push(nxt);
    }
  }
  return dist;
}

void solve() {
  adj g;
  ll dst = 0;
  vector<array<ll, 3>> refs;
  for (string line; getline(cin, line);) {
    if (line.starts_with("target ")) {
      dst = stoll(line.substr(7));
      for (ll id, x, y; cin >> id >> x >> y;) {
        refs.pb({id, x, y});
      }
      break;
    }

    replace(all(line), '-', ' ');
    replace(all(line), ',', ' ');
    istringstream row(line);
    ll id;
    if (!(row >> id)) continue;
    auto& nbr = g[id];
    for (ll nxt; row >> nxt;) {
      nbr.insert(nxt);
      g[nxt].insert(id);
    }
  }
  if (g.empty()) return;

  ll c0 = g.begin()->first;
  for (const auto& [id, nbr] : g) {
    if (nbr.size() == 2) {
      c0 = id;
      break;
    }
  }

  auto d0 = bfs(g, c0);
  ll span = 0;
  for (const auto& [id, d] : d0) span = max(span, d);
  span /= 2;

  ll c1 = c0;
  for (const auto& [id, nbr] : g) {
    if (nbr.size() == 2 && d0.at(id) == span) {
      c1 = id;
      break;
    }
  }

  auto d1 = bfs(g, c1);
  for (const auto& [id, d] : d0) {
    if (d == span && d1.at(id) == span) {
      cout << "Part 1: " << id << endl;
      break;
    }
  }
  if (refs.empty()) return;

  auto pos = [&](ll id, int ori) {
    ll d = d0.at(id);
    ll x = (d - d1.at(id) + span) / 2;
    ll y = d - x;
    if (ori & 1) swap(x, y);
    if (ori & 2) x = -x;
    if (ori & 4) y = -y;
    return pair{x, y};
  };

  set<pair<ll, ll>> ans;
  for (int ori = 0; ori < 8; ++ori) {
    auto [ref, rx, ry] = refs.front();
    auto [x, y] = pos(ref, ori);
    ll ox = rx - x;
    ll oy = ry - y;

    bool ok = ranges::all_of(refs, [&](const auto& a) {
      auto [id, ex, ey] = a;
      auto [lx, ly] = pos(id, ori);
      return lx + ox == ex && ly + oy == ey;
    });
    if (ok) {
      auto [tx, ty] = pos(dst, ori);
      ans.emplace(tx + ox, ty + oy);
    }
  }

  if (ans.size() == 1) {
    auto [x, y] = *ans.begin();
    cout << "Part 2: " << x << ',' << y << endl;
  } else {
    cout << "Part 2: reference coordinates " << dst << endl;
  }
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
