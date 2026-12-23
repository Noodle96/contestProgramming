/*
==========================================================
|  Archivo       : A_Where_do_I_Turn.cpp
|  Autor         : Russell
|  Fecha         : 2026-12-22 23:13
|--------------------------------------------------------
|  Tópicos utilizados:
|  - geometry
|  - cross product
|  - *1300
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
const double EPS = 1e-9;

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
struct point {
    double x, y;
    point() { x = y = 0.0; }
    point(double _x, double _y) : x(_x), y(_y) {}
    bool operator < (point other) const {
        if (abs(x - other.x) > EPS)
            return x < other.x;
        return y < other.y;
    }
    bool operator == (point other) const {
        return (abs(x - other.x) < EPS && (abs(y - other.y) < EPS));
    }
};

struct vec {
    double x, y;
    vec(double _x, double _y) : x(_x), y(_y) {}
};

vec toVec(const point &a, const point &b) {
    return vec(b.x - a.x, b.y - a.y);
}

double cross(vec a, vec b){
    return a.x *b.y - b.x * a.y;
}

bool ccw(point p, point q, point r){
    return cross(toVec(p,q), toVec(p,r)) > EPS;
}
bool collinear(point p, point q, point r){
    return abs(cross(toVec(p,q), toVec(p,r))) < EPS;
}

void solve() {
    vector<point> points;
    for(int i = 0; i < 3; i++){
        double x,y;
        cin >> x >> y;
        points.emplace_back(x,y);
    }
    if(collinear(points[0], points[1], points[2])){
        cout << "TOWARDS\n";
    }else if(ccw(points[0], points[1], points[2])){
        cout << "LEFT\n";
    }else{
        cout << "RIGHT\n";
    }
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