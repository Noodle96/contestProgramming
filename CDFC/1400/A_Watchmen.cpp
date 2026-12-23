/*
==========================================================
|  Archivo       : A_Watchmen.cpp
|  Autor         : Russell
|  Fecha         : 2026-12-23 14:35
|--------------------------------------------------------
|  Tópicos utilizados:
|  - data structures
|  - geometry
|  - math
|  - *1400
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

struct point{
    ll x,y;
    point(ll x_, ll y_): x(x_), y(y_){}
    bool operator < (point other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    bool operator == (point other) const{
        return x == other.x && y == other.y;
    }
};

struct PointHash {
    size_t operator()(const point& p) const noexcept {
        size_t h1 = std::hash<ll>{}(p.x);
        size_t h2 = std::hash<ll>{}(p.y);
        // Combina ambos hashes para reducir colisiones
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
};

void solve() {
    int n;
    cin >> n;
    unordered_map<ll,ll> X,Y;
    unordered_map<point, ll, PointHash> repeated;
    for(int i = 0; i < n; i++){
        ll x,y;
        cin >> x >> y;
        X[x]++;
        Y[y]++;
        repeated[point(x,y)]++;
    }

    auto nC2 = [&](ll n_) -> ll {
        return n_*(n_ - 1) / 2;
    };

    ll ans = 0;
    for(auto [f,s]: X ) ans  += nC2(s);
    
    for(auto [f,s]: Y ) ans  += nC2(s);

    for(auto [f,s]: repeated ) ans  -= nC2(s);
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
    // cin >> t;
    t = 1;
    while (t--) {
        solve();
    }
    return 0;
}