#include <bits/stdc++.h>
#define int long long
using namespace std;

using i64 = long long;
using i128 = __int128_t;

const double eps = 1e-9;
const double pi = acos(-1.0);

using T = i64;
int sign(T x)
{
    // x为int改成x==0
    if (x == 0)
        return 0;
    return x < 0 ? -1 : 1;
}

int cmp(T x, T y)
{
    return sign(x - y);
}

double Acos(double x)
{
    if (x < -1)
        return pi;
    if (x > 1)
        return 0;
    return acos(x);
}

// ==========================================
// 点与向量的结构体
// ==========================================
struct Point;
using Vector = Point;

struct Point
{
    T x, y;
    Point(T x = 0, T y = 0) : x(x), y(y) {}

    Point operator+(const Point &b) const { return Point(x + b.x, y + b.y); }
    Point operator-(const Point &b) const { return Point(x - b.x, y - b.y); }
    Point operator*(T k) const { return Point(x * k, y * k); }
    Point operator/(T k) const { return Point(x / k, y / k); }

    friend istream &operator>>(istream &in, Point &p)
    {
        in >> p.x >> p.y;
        return in;
    }

    bool operator==(const Point &b) const
    {
        return cmp(x, b.x) == 0 && cmp(y, b.y) == 0;
    }

    // 点的大小比较：以 x 为第一关键字，y 为第二关键字（常用于排序）
    bool operator<(const Point &b) const
    {
        int c = cmp(x, b.x);
        if (c != 0)
            return c == -1;
        return cmp(y, b.y) == -1;
    }

    // 计算向量模长的平方
    T len2() const
    {
        return x * x + y * y;
    }
};

// 计算两个向量的点积（内积）
T dot(const Vector &a, const Vector &b)
{
    return a.x * b.x + a.y * b.y;
}

// 计算两个向量的叉积（外积）
T cross(const Vector &a, const Vector &b)
{
    return a.x * b.y - b.x * a.y;
}

// 判断三点是否共线
bool is_collinear(const Point &a, const Point &b, const Point &c)
{
    return sign(cross(b - a, c - a)) == 0;
}
struct Frac
{
    i128 p;
    i64 q;

    bool operator<(const Frac &o) const
    {
        return p * o.q < o.p * q;
    }

    bool operator==(const Frac &o) const
    {
        return p * o.q == o.p * q;
    }
};
struct Line
{
    Point p;  // 直线上的基准点
    Vector v; // 直线的方向向量（参数方程：p + t*v）
    Line() {}
    Line(Point p, Vector v) : p(p), v(v) {}

    // 计算点 a 到该直线的垂直距离
    Frac dist(const Point &a) const
    {
        i128 c = cross(v, a - p);
        return {c * c, v.len2()};
    }
};

// ==========================================
// 线段
// ==========================================
struct Segment
{
    Point a, b; // 线段的两个端点
    Segment() {}
    Segment(Point a, Point b) : a(a), b(b) {}

    // 计算点 p 到当前线段的最短距离
    Frac dist(const Point &p) const
    {
        if (a == b)
            return {(p - a).len2(), 1};
        Vector v1 = b - a, v2 = p - a, v3 = p - b;
        if (sign(dot(v1, v2)) < 0)
            return {v2.len2(), 1};
        if (sign(dot(v1, v3)) > 0)
            return {v3.len2(), 1};
        Line l{a, b - a};
        return l.dist(p); // 正常向线段作垂线距离
    }
};
void solve()
{
    int n;
    cin >> n;

    vector<Point> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];

    vector<pair<Frac, int>> ev;
    ev.reserve(4 * n);

    auto add = [&](Frac l, Frac r)
    {
        if (r < l)
            swap(l, r);
        ev.push_back({l, 1});
        ev.push_back({r, -1});
    };

    for (int i = 0; i < n; i++)
    {
        auto u = a[i];
        auto v = a[(i + 1) % n];

        Frac l{u.len2(), 1};
        Frac r{v.len2(), 1};
        Frac mi = Segment(u, v).dist({0, 0});

        if (mi == l || mi == r)
        {
            add(l, r);
        }
        else
        {
            add(mi, l);
            add(mi, r);
        }
    }

    ranges::sort(ev, [](const auto &a, const auto &b)
                 { return a.first < b.first; });

    int cur = 0, ans = 0;

    for (int i = 0, j; i < (int)ev.size(); i = j)
    {
        int sum = 0;

        for (j = i; j < (int)ev.size() &&
                    ev[j].first == ev[i].first;
             j++)
        {
            sum += ev[j].second;
        }

        ans = max(ans, cur + sum);

        cur += 2 * sum;

        ans = max(ans, cur);
    }

    cout << ans / 2 << '\n';
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        solve();

    return 0;
}