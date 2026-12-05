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
ll press(ll value, const string& bt) {
  if (bt == "bksp") return value / 10;
  if (bt == "oct") {
    ostringstream digits;
    digits << oct << value;
    return stoll(digits.str());
  }
  if (bt.front() == '*') return value * stoll(bt.substr(1));
  if (bt.front() == '/') return value / stoll(bt.substr(1));

  string nums = to_string(value);
  auto aw = bt.find("->");
  if (aw == string::npos) return stoll(nums + bt);

  string from = bt.substr(0, aw);
  string to = bt.substr(aw + 2);
  for (size_t pos = nums.find(from); pos != string::npos;
       pos = nums.find(from, pos + to.size())) {
    nums.replace(pos, from.size(), to);
  }
  return stoll(nums);
}

ll sum_reachable(const vector<string>& bts, int mp, ll mv) {
  unordered_set<ll> seen{0};
  queue<pair<ll, int>> qu;
  qu.emplace(0, 0);
  ll k = 0;

  while (!qu.empty()) {
    auto [v, p] = qu.front();
    qu.pop();
    if (p ==  mp) continue;

    for (const string& bt : bts) {
      ll next = press(v, bt);
      if (next <= mv && seen.insert(next).second) {
        k += next;
        qu.emplace(next, p + 1);
      }
    }
  }
  return k;
}

void solve() {
  vector<string> bts;
  string separator, bt;
  while (getline(cin, separator, '[') && getline(cin, bt, ']')) {
    bts.pb(bt);
  }

  cout << "Part 1: " << sum_reachable(bts, 3, numeric_limits<ll>::max()) << endl;
  cout << "Part 2: " << sum_reachable(bts, numeric_limits<int>::max(), 9999) << endl;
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
