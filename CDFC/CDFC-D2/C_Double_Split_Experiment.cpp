/*
==========================================================
|  Archivo       : C_Double_Split_Experiment.cpp
|  Autor         : Russell
|  Fecha         : 2026-12-05
|--------------------------------------------------------
|  Tópicos utilizados:
|  - div2
==========================================================
*/

#include <bits/stdc++.h>
#define all(x) x.begin(),x.end()
using namespace std;
using ll = long long;
using i64 = int64_t;
using i32 = int32_t;
using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;
template<typename T>
using pair2 = pair<T, T>;
using pii = pair<int, int>;
using pli = pair<ll, int>;
using pll = pair<ll, ll>;
using vll = vector<ll>;

#define pb push_back
#define mp make_pair

const int INF = 1e9;

ll gcd(ll a, ll b) {
    if (a % b == 0) return b;
    else return gcd(b, a % b);
}

ll floordiv(ll a, ll b) {
    if (a >= 0) return a / b;
    return - ( (-a + b - 1) / b );
}

ll ceildiv(ll a, ll b) {
    // ceil(a/b) = -floor((-a)/b)
    if (a >= 0) return (a + b - 1) / b;
    return - ( (-a) / b );
}

int bitlen_unsigned(unsigned long long n) {
    // __builtin_clzll: Cuenta los ceros a la izquierda
    return (n == 0) ? 1 : 64 - __builtin_clzll(n);
}

clock_t startTime;
double getCurrentTime() {
    return (double)(clock() - startTime) / CLOCKS_PER_SEC;
}

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n + 1);
    for (int k = 1; k <= n; k++) cin >> a[k];

    vector<ll> P(n + 1, 0);
    for (int k = 1; k <= n; k++) P[k] = P[k - 1] + a[k];
    ll S = P[n];

    unordered_map<ll, ll> freq;
    freq.reserve(2 * n);
    for (int j = 2; j <= n - 1; j++) freq[P[j]]++;

    ll remain = n - 2;
    ll ans = 0;

    for (int i = 1; i <= n - 2; i++) {
        ll x = P[i];

        if (x == -1) {
            if (S == -1)
                ans += remain;
        } else {
            ll num = x * (S + 1);
            ll den = x + 1;
            if (num % den == 0) {
                ll y = num / den;
                auto it = freq.find(y);
                if (it != freq.end()) ans += it->second;
            }
        }

        auto it = freq.find(P[i + 1]);
        it->second--;
        if (it->second == 0) freq.erase(it);
        remain--;
    }

    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    #ifdef DEBUG
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int t;
    cin >> t;
    // t = 1;
    while (t--) {
        solve();
    }
    return 0;
}