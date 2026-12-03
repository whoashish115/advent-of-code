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
void solve() {
  vector<string> grid;
  for (string row; cin >> row;) grid.pb(row);

  vector<pair<int, int>> trees;
  for (int y = 0; y < static_cast<int>(grid.size()); ++y) {
    for (int x = 0; x < static_cast<int>(grid[y].size()); ++x) {
      if (grid[y][x] == '#') trees.emplace_back(x, y);
    }
  }

  auto has_tree = [&grid](int x, int y) {
    return y >= 0 && y < static_cast<int>(grid.size()) &&
           x >= 0 && x < static_cast<int>(grid[y].size()) && grid[y][x] == '#';
  };

  ll first = 0, sec = 0;
  for (size_t i = 0; i < trees.size(); ++i) {
    auto [x, y] = trees[i];
    for (size_t j = i + 1; j < trees.size(); ++j) {
      auto [end_x, end_y] = trees[j];
      int dx = end_x - x;
      int dy = end_y - y;
      // Trees are in row order, so dy is nonnegative. Exactly one side has dx > 0 and dy >= 0.
      if (dx <= 0) continue;

      if (has_tree(x - dy, y + dx) && has_tree(end_x - dy, end_y + dx)) {
        if (dy == 0) ++first;
        ++sec;
      }
    }
  }

  cout << "Part 1: " << first << endl;
  cout << "Part 2: " << sec << endl;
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
