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
i128 tri(ll k) {
  return static_cast<i128>(k) * (k + 1) / 2;
}

ll blk(i128 p) {
  ll lo = 1, hi = 1;
  while (tri(hi) < p) hi *= 2;
  while (lo < hi) {
    ll mid = lo + (hi - lo) / 2;
    if (tri(mid) < p) lo = mid + 1;
    else hi = mid;
  }
  return lo;
}

char chr(string_view s, i128 p) {
  ll n = static_cast<ll>(s.size());
  while (p > n) {
    ll k = blk(p - n);
    i128 end = n + tri(k);
    p = k + (end - p);
  }
  return s[static_cast<size_t>(p - 1)];
}

string pwd(string_view s, i128 st, ll len) {
  string ans;
  ans.reserve(static_cast<size_t>(len));
  for (ll i = 0; i < len; ++i) ans.pb(chr(s, st + i));
  return ans;
}

void solve() {
  const streamsize lim = numeric_limits<streamsize>::max();
  string sed;
  ll st, len;
  cin.ignore(lim, ':');
  if (!(cin >> sed)) return;
  cin.ignore(lim, ':');
  if (!(cin >> st)) return;
  cin.ignore(lim, ':');
  if (!(cin >> len)) return;

  const ll add = 100'000'000'000'000LL;
  cout << "Part 1: " << pwd(sed, st, len) << endl;
  cout << "Part 2: " << pwd(sed, static_cast<i128>(st) + add, len) << endl;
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
