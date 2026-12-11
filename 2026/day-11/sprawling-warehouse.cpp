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
struct ins {
  ll k, lim;
  bool add;
  char cmp;
};

bool chk(const ins& op, ll x) {
  if (op.cmp == '<') return x < op.lim;
  if (op.cmp == '>') return x > op.lim;
  return true;
}

void rev(vector<pair<ll, ll>>& seg, const ins& op) {
  vector<pair<ll, ll>> nxt;
  next.reserve(2 * seg.size());
  for (auto [l, r] : seg) {
    if (op.cmp == '<' && r > op.lim) {
      nxt.emplace_back(max(l, op.lim), r);
    }
    if (op.cmp == '>' && l <= op.lim) {
      nxt.emplace_back(l, min(r, op.lim + 1));
    }
    if (op.add) {
      l -= op.k;
      r -= op.k;
    } else {
      tie(l, r) = pair{op.k - r + 1, op.k - l + 1};
    }

    if (op.cmp == '<') r = min(r, op.lim);
    if (op.cmp == '>') l = max(l, op.lim + 1);
    if (l < r) nxt.emplace_back(l, r);
  }

  sort(all(nxt));
  seg.clear();
  for (auto [l, r] : nxt) {
    if (seg.empty() || l > seg.back().second) {
      seg.emplace_back(l, r);
    } else {
      seg.back().second = max(seg.back().second, r);
    }
  }
}

void solve() {
  const ll tar = 2026;
  ll acc = tar;
  vector<ins> ops;
  for (string ln; getline(cin, ln);) {
    istringstream ss(ln);
    string tok, lhs;
    if (!(ss >> tok >> tok >> lhs >> tok)) continue;
    ins op{};
    op.add = lhs == "acc";
    if (op.add) {
      ss >> op.k;
    } else {
      op.k = stoll(lhs);
      ss >> tok;
    }
    if (ss >> tok) ss >> tok >> op.cmp >> op.lim;

    ops.pb(op);
    if (chk(op, acc)) acc = op.add ? acc + op.k : op.k - acc;
  }

  vector<pair<ll, ll>> seg{{tar, tar + 1}};
  for (auto it = ops.rbegin(); it != ops.rend(); ++it) rev(seg, *it);

  ll c = 0;
  for (auto [l, r] : seg) c += r - l;
  cout << "Part 1: " << acc << endl;
  cout << "Part 2: " << c << endl;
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
