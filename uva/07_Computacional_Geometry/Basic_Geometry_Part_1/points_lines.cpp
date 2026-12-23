#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

const double INF = 1e9;
const double EPS = 1e-9;

double DEG_to_RAD(double d) { return d * M_PI / 180.0; }

double RAD_to_DEG(double r) { return r * 180.0 / M_PI; }

// struct point_i { int x, y; };                   // minimalist mode

struct point_i {
    int x, y;                                       // use this if possible
    point_i() { x = y = 0; }                        // default constructor
    point_i(int _x, int _y) : x(_x), y(_y) {}       // constructor
};

struct point {
    double x, y;                                    // if need more precision
    point() { x = y = 0.0; }                        // default constructor
    point(double _x, double _y) : x(_x), y(_y) {}   // constructor
    bool operator < (point other) const {           // override < operator
        if (abs(x - other.x) > EPS)                 // useful for sorting ; mean diferent
            return x < other.x;                     // by x-coordinate
        return y < other.y;                         // if tie, by y-coordinate
    }
    // use EPS (1e-9) when testing equality of two floating points
    bool operator == (point other) const {
        return (abs(x - other.x) < EPS && (abs(y - other.y) < EPS));
    }
};

double dist(point p1, point p2) {                   // Euclidean distance
    // hypot(dx, dy) returns sqrt(dx*dx + dy*dy)
    return hypot(p1.x - p2.x, p1.y - p2.y);         // return double
}

// rotate p by theta degrees CCW w.r.t origin (0, 0)
point rotate(point p, double theta) {
    double rad = DEG_to_RAD(theta);                 // convert to radian
    return point(p.x * cos(rad) - p.y * sin(rad),
                 p.x * sin(rad) + p.y * cos(rad));
}

struct line { double a, b, c; };                    // most versatile

// the answer is stored in the third parameter (pass by reference)
void pointsToLine(point p1, point p2, line &l) {
    if (abs(p1.x - p2.x) < EPS)                     // vertical line is fine
        l = {1.0, 0.0, -p1.x};                      // default values
    else {
        double a = -static_cast<double>(p1.y - p2.y) / (p1.x - p2.x);
        l = {a, 1.0, -static_cast<double>(a * p1.x) - p1.y};  // NOTE: b always 1.0
    }
}

// not needed since we will use the more robust form: ax + by + c = 0
struct line2 { double m, c; };                      // alternative way

int pointsToLine2(point p1, point p2, line2 &l) {
    if (p1.x == p2.x) {                             // vertical line
        l.m = INF;                                  // this is to denote a
        l.c = p1.x;                                 // line x = x_value
        return 0;                                   // differentiate result
    }
    else {
        l.m = static_cast<double>(p1.y - p2.y) / (p1.x - p2.x);
        l.c = p1.y - l.m * p1.x;
        return 1;                                   // standard y = mx + c
    }
}

bool areParallel(line l1, line l2) {                // check a & b
    return (abs(l1.a - l2.a) < EPS) && (abs(l1.b - l2.b) < EPS);
}

bool areSame(line l1, line l2) {                    // also check  c
    return areParallel(l1, l2) && (abs(l1.c - l2.c) < EPS);
}

// returns true (+ intersection point p) if two lines are intersect
bool areIntersect(line l1, line l2, point &p) {
    if (areParallel(l1, l2)) return false;          // no intersection
    // solve system of 2 linear algebraic equations with 2 unknowns
    p.x = (l2.b * l1.c - l1.b * l2.c) / (l2.a * l1.b - l1.a * l2.b);
    // special case: test for vertical line to avoid division by zero
    if (abs(l1.b) > EPS) p.y = -(l1.a * p.x + l1.c);
    else                 p.y = -(l2.a * p.x + l2.c);
    return true;
}

struct vec {
    double x, y;                                    // name: `vec' is different from STL vector
    vec(double _x, double _y) : x(_x), y(_y) {}
};
vec toVec(const point &a, const point &b) {         // convert 2 points
    return vec(b.x - a.x, b.y - a.y);               // to vector a->b
}
vec scale(const vec &v, double s) {                 // s = [<1..1..>1]
    return vec(v.x * s, v.y * s);                   // shorter/eq/longer
}                                                    // return a new vec
point translate(const point &p, const vec &v) {     // translate p
    return point(p.x + v.x, p.y + v.y);             // according to v
}                                                    // return a new point

// convert point and gradient/slope to line
void pointSlopeToLine(point p, double m, line &l) {
    l.a = -m;                                       // always -m
    l.b = 1;                                        // always 1
    l.c = -((l.a * p.x) + (l.b * p.y));             // compute this
}

void closestPoint(line l, point p, point &ans) {
    // this line is perpendicular to l and pass through p
    line perpendicular;
    if (abs(l.b) < EPS) {                           // vertical line
        ans.x = -(l.c);
        ans.y = p.y;
        return;
    }
    if (abs(l.a) < EPS) {                           // horizontal line
        ans.x = p.x;
        ans.y = -(l.c);
        return;
    }
    pointSlopeToLine(p, 1 / l.a, perpendicular);    // normal line
    // intersect line l with this perpendicular line
    // the intersection point is the closest point
    areIntersect(l, perpendicular, ans);
}

// returns the reflection of point on a line
void reflectionPoint(line l, point p, point &ans) {
    point b;
    closestPoint(l, p, b);                          // similar to distToLine
    vec v = toVec(p, b);                            // create a vector
    ans = translate(translate(p, v), v);            // translate p twice
}

// returns the dot product of two vectors a and b
double dot(vec a, vec b) { return (a.x * b.x + a.y * b.y); }

// returns the squared value of the normalized vector
double norm_sq(vec v) { return v.x * v.x + v.y * v.y; }

double angle(const point &a, const point &o, const point &b) {
    vec oa = toVec(o, a), ob = toVec(o, b);         // a != o != b
    return acos(dot(oa, ob) / sqrt(norm_sq(oa) * norm_sq(ob)));
}                                                    // angle aob in rad

// returns the distance from p to the line defined by
// two points a and b (a and b must be different)
// the closest point is stored in the 4th parameter (byref)
double distToLine(point p, point a, point b, point &c) {
    vec ap = toVec(a, p), ab = toVec(a, b);
    double u = dot(ap, ab) / norm_sq(ab);
    // formula: c = a + u*ab
    c = translate(a, scale(ab, u));                 // translate a to c
    return dist(p, c);                              // Euclidean distance
}

// returns the distance from p to the line segment ab defined by
// two points a and b (technically, a has to be different than b)
// the closest point is stored in the 4th parameter (byref)
double distToLineSegment(point p, point a, point b, point &c) {
    vec ap = toVec(a, p), ab = toVec(a, b);
    double u = dot(ap, ab) / norm_sq(ab);
    if (u < 0.0) {                                  // closer to a
        c = point(a.x, a.y);
        return dist(p, a);                          // dist p to a
    }
    if (u > 1.0) {                                  // closer to b
        c = point(b.x, b.y);
        return dist(p, b);                          // dist p to b
    }
    return distToLine(p, a, b, c);                  // use distToLine
}

// returns the cross product of two vectors a and b
double cross(vec a, vec b) { return a.x * b.y - a.y * b.x; }

//// another variant
// returns 'twice' the area of this triangle A-B-c
// int area2(point p, point q, point r) {
//     return p.x * q.y - p.y * q.x +
//            q.x * r.y - q.y * r.x +
//            r.x * p.y - r.y * p.x;
// }

// note: to accept collinear points, we have to change the `> 0'
// returns true if point r is on the left side of line pq
bool ccw(point p, point q, point r) {
    return cross(toVec(p, q), toVec(p, r)) > -EPS;
}

// returns true if point r is on the same line as the line pq
bool collinear(point p, point q, point r) {
    return abs(cross(toVec(p, q), toVec(p, r))) < EPS;
}
void solve(){
    vector<point> P;
    P.emplace_back(2e-9, 0);                        // largest
    P.push_back({0, 2});                            // smallest
    P.push_back({1e-9, 1});                         // second smallest
    sort(P.begin(), P.end());
    cout << fixed << setprecision(9);
    for (auto &pt : P)                              // the result is
        cout << pt.x << ", " << pt.y << "\n";       // unexpected
    // change
    // const double EPS = 1e-9;
    // to
    // const double EPS = 1e-10;
    // to fix that issue, Rule of Thumb: check the required precision

    point P1, P2, P3(0, 1);  // note that both P1 and P2 are (0.00, 0.00)
    cout << (P1 == P2) << "\n";                     // true
    cout << (P1 == P3) << "\n";                     // false

    P.clear();
    P.push_back(point(2, 2));
    P.push_back(point(4, 3));
    P.push_back(point(2, 4));
    P.push_back(point(6, 6));
    P.push_back(point(2, 6));
    P.push_back(point(6, 5));

    // sorting points demo
    sort(P.begin(), P.end());
    cout << fixed << setprecision(2);
    for (int i = 0; i < static_cast<int>(P.size()); i++)
        cout << "(" << P[i].x << ", " << P[i].y << ")\n";

    // rearrange the points as shown in the diagram below
    P.clear();
    P.push_back(point(2, 2));
    P.push_back(point(4, 3));
    P.push_back(point(2, 4));
    P.push_back(point(6, 6));
    P.push_back(point(2, 6));
    P.push_back(point(6, 5));
    P.push_back(point(8, 6));

    /*
    // the positions of these 7 points (0-based indexing)
    6   P4      P3  P6
    5           P5
    4   P2
    3       P1
    2   P0
    1
    0 1 2 3 4 5 6 7 8
    */

    double d = dist(P[0], P[5]);
    cout << "Euclidean distance between P[0] and P[5] = " << d << "\n";  // should be 5.00

    // line equations
    line l1, l2, l3, l4;
    pointsToLine(P[0], P[1], l1);
    cout << l1.a << " * x + " << l1.b << " * y + " << l1.c << " = 0.00\n";  // should be -0.50 * x + 1.00 * y - 1.00 = 0.00

    pointsToLine(P[0], P[2], l2);  // a vertical line, not a problem in "ax + by + c = 0" representation
    cout << l2.a << " * x + " << l2.b << " * y + " << l2.c << " = 0.00\n";  // should be 1.00 * x + 0.00 * y - 2.00 = 0.00

    // parallel, same, and line intersection tests
    pointsToLine(P[2], P[3], l3);
    cout << "l1 & l2 are parallel? " << areParallel(l1, l2) << "\n";  // no
    cout << "l1 & l3 are parallel? " << areParallel(l1, l3) << "\n";  // yes, l1 (P[0]-P[1]) and l3 (P[2]-P[3]) are parallel

    pointsToLine(P[2], P[4], l4);
    cout << "l1 & l2 are the same? " << areSame(l1, l2) << "\n";  // no
    cout << "l2 & l4 are the same? " << areSame(l2, l4) << "\n";  // yes, l2 (P[0]-P[2]) and l4 (P[2]-P[4]) are the same line (note, they are two different line segments, but same line)

    point p12;
    bool res = areIntersect(l1, l2, p12);  // yes, l1 (P[0]-P[1]) and l2 (P[0]-P[2]) are intersect at (2.0, 2.0)
    cout << "l1 & l2 are intersect? " << res << ", at (" << p12.x << ", " << p12.y << ")\n";

    // other distances
    point ans;
    d = distToLine(P[0], P[2], P[3], ans);
    cout << "Closest point from P[0] to line         (P[2]-P[3]): (" << ans.x << ", " << ans.y << "), dist = " << d << "\n";
    closestPoint(l3, P[0], ans);
    cout << "Closest point from P[0] to line V2      (P[2]-P[3]): (" << ans.x << ", " << ans.y << "), dist = " << dist(P[0], ans) << "\n";

    d = distToLineSegment(P[0], P[2], P[3], ans);
    cout << "Closest point from P[0] to line SEGMENT (P[2]-P[3]): (" << ans.x << ", " << ans.y << "), dist = " << d << "\n";  // closer to A (or P[2]) = (2.00, 4.00)
    d = distToLineSegment(P[1], P[2], P[3], ans);
    cout << "Closest point from P[1] to line SEGMENT (P[2]-P[3]): (" << ans.x << ", " << ans.y << "), dist = " << d << "\n";  // closer to midway between AB = (3.20, 4.60)
    d = distToLineSegment(P[6], P[2], P[3], ans);
    cout << "Closest point from P[6] to line SEGMENT (P[2]-P[3]): (" << ans.x << ", " << ans.y << "), dist = " << d << "\n";  // closer to B (or P[3]) = (6.00, 6.00)

    reflectionPoint(l4, P[1], ans);
    cout << "Reflection point from P[1] to line      (P[2]-P[4]): (" << ans.x << ", " << ans.y << ")\n";  // should be (0.00, 3.00)

    cout << "Angle P[0]-P[4]-P[3] = " << RAD_to_DEG(angle(P[0], P[4], P[3])) << "\n";  // 90 degrees
    cout << "Angle P[0]-P[2]-P[1] = " << RAD_to_DEG(angle(P[0], P[2], P[1])) << "\n";  // 63.43 degrees
    cout << "Angle P[4]-P[3]-P[6] = " << RAD_to_DEG(angle(P[4], P[3], P[6])) << "\n";  // 180 degrees

    cout << "P[0], P[2], P[3] form A left turn? " << ccw(P[0], P[2], P[3]) << "\n";  // no
    cout << "P[0], P[3], P[2] form A left turn? " << ccw(P[0], P[3], P[2]) << "\n";  // yes

    cout << "P[0], P[2], P[3] are collinear? " << collinear(P[0], P[2], P[3]) << "\n";  // no
    cout << "P[0], P[2], P[4] are collinear? " << collinear(P[0], P[2], P[4]) << "\n";  // yes

    point p(3, 7), q(11, 13), r(35, 30);  // collinear if r(35, 31)
    cout << "r is on the " << (ccw(p, q, r) ? "left" : "right") << " of line p-q (direction p->q)\n";  // right

    /*
    // the positions of these 6 points
       E<--  4
             3       B D<--
             2   A C
             1
    -4-3-2-1 0 1 2 3 4 5 6
            -1
            -2
     F<--   -3
    */

    // translation
    point A(2.0, 2.0);
    point B(4.0, 3.0);
    vec v = toVec(A, B);  // imagine there is an arrow from A to B (see the diagram above)
    point C(3.0, 2.0);
    point D = translate(C, v);  // D will be located in coordinate (3.0 + 2.0, 2.0 + 1.0) = (5.0, 3.0)
    cout << "D = (" << D.x << ", " << D.y << ")\n";
    point E = translate(C, scale(v, 0.5));  // E will be located in coordinate (3.0 + 1/2 * 2.0, 2.0 + 1/2 * 1.0) = (4.0, 2.5)
    cout << "E = (" << E.x << ", " << E.y << ")\n";

    // rotation
    cout << "B = (" << B.x << ", " << B.y << ")\n";  // B = (4.0, 3.0)
    point F = rotate(B, 90);  // rotate B by 90 degrees COUNTER clockwise, F = (-3.0, 4.0)
    cout << "F = (" << F.x << ", " << F.y << ")\n";
    point G = rotate(B, 180);  // rotate B by 180 degrees COUNTER clockwise, G = (-4.0, -3.0)
    cout << "G = (" << G.x << ", " << G.y << ")\n";
}

void solve2(){
    cout << EPS << endl;
}
int main() {
    solve2();

    return 0;
}
