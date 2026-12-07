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
struct eq {
  map<int, i128> lhs;
  array<i128, 2> rhs{};
};

i128 igcd(i128 a, i128 b) {
  if (a < 0) a = -a;
  if (b < 0) b = -b;
  while (b != 0) {
    i128 r = a % b;
    a = b;
    b = r;
  }
  return a;
}

void cut(eq& row, const map<int, eq>& piv) {
  while (!row.lhs.empty()) {
    auto [col, a] = *row.lhs.begin();
    auto it = piv.find(col);
    if (it == piv.end()) break;

    const eq& src = it->second;
    i128 b = src.lhs.begin()->second;
    i128 g = igcd(a, b);
    i128 m = b / g, n = a / g;
    for (auto& ent : row.lhs) ent.second *= m;
    for (const auto& [j, v] : src.lhs) row.lhs[j] -= n * v;
    erase_if(row.lhs, [](const auto& ent) { return ent.second == 0; });
    for (int i = 0; i < 2; ++i) row.rhs[i] = m * row.rhs[i] - n * src.rhs[i];
    g = igcd(row.rhs[0], row.rhs[1]);
    for (const auto& ent : row.lhs) g = igcd(g, ent.second);
    if (g > 1) {
      for (auto& ent : row.lhs) ent.second /= g;
      for (i128& v : row.rhs) v /= g;
    }
  }
}

string dec(i128 v) {
  bool neg = v < 0;
  string s;
  do {
    s.pb(static_cast<char>('0' + abs(static_cast<int>(v % 10))));
    v /= 10;
  } while (v != 0);
  if (neg) s.pb('-');
  reverse(all(s));
  return s;
}

string fmt(i128 n, i128 d) {
  i128 g = igcd(n, d);
  n /= g;
  d /= g;
  if (d < 0) {
    n = -n;
    d = -d;
  }
  return d == 1 ? dec(n) : dec(n) + "/" + dec(d);
}

int id(unordered_map<string, int>& ids, const string& s) {
  return ids.try_emplace(s, static_cast<int>(ids.size())).first->second;
}

void out(const unordered_map<string, int>& ids, const map<int, eq>& piv, const string& nm, int p) {
  unordered_map<string, int>::const_iterator it = ids.find(nm);
  if (it == ids.end()) return;
  int k = static_cast<int>(ids.size());
  eq row{{{it->second, 1}, {k, -1}}, {}};
  cut(row, piv);
  if (row.lhs.size() == 1 && row.lhs.begin()->first == k) {
    i128 d = row.lhs.begin()->second;
    cout << "Part " << p << ": " << fmt(row.rhs[0], d) << ',' << fmt(row.rhs[1], d) << endl;
  }
}

void solve() {
  unordered_map<string, int> ids;
  vector<eq> rows;
  for (string ln; getline(cin, ln);) {
    istringstream ss(ln);
    string nm, wd, op;
    if (!(ss >> nm >> wd >> op)) continue;

    eq row;
    int j = id(ids, nm);
    row.lhs[j] = 1;
    if (op == "between") {
      string a, b;
      ss >> a >> wd >> b;
      row.lhs[j] = 2;
      --row.lhs[id(ids, a)];
      --row.lhs[id(ids, b)];
    } else {
      if (op == "at") {
        ss >> op;
      } else {
        string src;
        ss >> wd >> src;
        --row.lhs[id(ids, src)];
      }
      size_t sep = op.find(',');
      row.rhs = {stoll(op.substr(0, sep)), stoll(op.substr(sep + 1))};
    }
    erase_if(row.lhs, [](const auto& ent) { return ent.second == 0; });
    rows.pb(move(row));
  }

  stable_sort(all(rows), [](const eq& a, const eq& b) {
    return a.lhs.size() < b.lhs.size();
  });
  map<int, eq> piv;
  for (eq& row : rows) {
    cut(row, piv);
    if (!row.lhs.empty()) {
      int col = row.lhs.begin()->first;
      piv.emplace(col, move(row));
    }
  }
  out(ids, piv, "SHOVEL", 1);
  out(ids, piv, "X", 2);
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
