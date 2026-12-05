/*
==========================================================
|  Archivo       : B_Grapefruit_Juice.cpp
|  Autor         : Russell
|  Fecha         : 2026-11-27 10:15
|--------------------------------------------------------
|  Tópicos utilizados:
|  - div3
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
    int n,k;
    cin >> n >> k;
    ll p;
    cin >> p;
    vector<ll> a(n);
    for ( auto &x: a) cin >> x;
    sort(all(a));
    vector<ll> prefixSum(n + 1, 0);
    for(int i = 1; i<= n; i++){
        prefixSum[i] = prefixSum[i - 1] + a[i - 1];
    }
    int idx = 1;
    int totalBags = 0;
    while(idx <= n){
        int idx_ = idx + k - 1;
        if(idx_ > n) break;
        ll sum = prefixSum[idx_] - prefixSum[idx - 1];
        if(sum  > p) break;
        idx = idx_ + 1;
        totalBags++;
    }
    ll ans = totalBags * p;
    for(int i = idx; i <= n; i++){
        ans += a[i - 1];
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