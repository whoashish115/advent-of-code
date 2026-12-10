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
struct hsh {
  size_t operator()(const vi& pos) const {
    size_t h = 0;
    for (int p : pos) h = h * 1000003 + p;
    return h;
  }
};

int ast(const vector<array<int, 4>>& adj, const vi& dis, const vi& src) {
  using nd = tuple<int, int, vi>;
  priority_queue<nd, vector<nd>, greater<nd>> pq;
  unordered_map<vi, int, hsh> bst;
  bst[src] = 0;
  int h = 0;
  for (int p : src) h = max(h, dis[p]);
  pq.emplace(h, 0, src);

  while (!pq.empty()) {
    const nd cur = pq.top();
    pq.pop();
    const auto& [f, g, pos] = cur;
    if (bst.at(pos) != g) continue;
    if (f == g) return g;
    vi nxt(pos.size());
    for (int d = 0; d < 4; d++) {
      int rem = 0;
      for (size_t i = 0; i < pos.size(); i++) {
        nxt[i] = adj[pos[i]][d];
        rem = max(rem, dis[nxt[i]]);
      }
      int ng = g + 1;
      auto [it, ins] = bst.try_emplace(nxt, ng);
      if (!ins && it->second <= ng) continue;
      it->second = ng;
      pq.emplace(ng + rem, ng, nxt);
    }
  }

  return -1;
}

pair<int, int> run(const vector<string>& brd) {
  int n = brd.size(), m = brd[0].size();
  const int dr[] = {-1, 1, 0, 0};
  const int dc[] = {0, 0, -1, 1};
  vector<array<int, 4>> adj(n * m);
  vi dis(n * m, -1), src;
  queue<int> q;

  for (int r = 0; r < n; r++) {
    for (int c = 0; c < m; c++) {
      if (brd[r][c] == '#') continue;
      int p = r * m + c;
      if (brd[r][c] == '@') src.pb(p);
      if (brd[r][c] == 'S') {
        dis[p] = 0;
        q.push(p);
      }

      for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        adj[p][d] = p;
        if (nr >= 0 && nr < n && nc >= 0 && nc < m && brd[nr][nc] != '#') {
          adj[p][d] = nr * m + nc;
        }
      }
    }
  }

  while (!q.empty()) {
    int p = q.front();
    q.pop();
    for (int np : adj[p]) {
      if (dis[np] != -1) continue;
      dis[np] = dis[p] + 1;
      q.push(np);
    }
  }

  int sum = 0;
  for (int p : src) sum += dis[p];
  return {sum, ast(adj, dis, src)};
}

void solve() {
  ll a = 1, b = 1;
  vector<string> brd;

  for (string ln; getline(cin, ln); ) {
    if (ln.ends_with('\r')) ln.pop_back();
    if (!ln.empty()) {
      brd.pb(ln);
    } else if (!brd.empty()) {
      const auto [x, y] = run(brd);
      a *= x;
      b *= y;
      brd.clear();
    }
  }

  if (!brd.empty()) {
    const auto [x, y] = run(brd);
    a *= x;
    b *= y;
  }

  cout << "Part 1: " << a << endl;
  cout << "Part 2: " << b << endl;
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
