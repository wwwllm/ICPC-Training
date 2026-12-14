#include <bits/stdc++.h>
#include <cassert>
#define int long long
using namespace std;

using u64 = unsigned long long;
using u128 = __uint128_t;

const u64 MOD = (1ULL << 61) - 1;
const u64 B =
    (chrono::steady_clock::now().time_since_epoch().count() % (MOD / 2) + MOD / 4) | 1;

inline u64 mul(u64 a, u64 b)
{
    return (u64)((u128)a * b % MOD);
}

inline u64 add(u64 a, u64 b)
{
    a += b;
    if (a >= MOD)
        a -= MOD;
    return a;
}

inline u64 sub(u64 a, u64 b)
{
    return a >= b ? a - b : a + MOD - b;
}

inline u64 norm(int x)
{
    x %= (int)MOD;
    if (x < 0)
        x += (int)MOD;
    return x;
}

struct BIT
{
    int n;
    vector<u64> tr;

    BIT(int n) : n(n), tr(n + 1) {}

    void modify(int x, u64 v)
    {
        for (; x <= n; x += x & -x)
            tr[x] = add(tr[x], v);
    }

    u64 sum(int x)
    {
        u64 res = 0;
        for (; x > 0; x -= x & -x)
            res = add(res, tr[x]);
        return res;
    }

    // 区间查询 [l, r)
    u64 query(int l, int r)
    {
        return sub(sum(r - 1), sum(l - 1));
    }
};

void solve()
{
    int n, q;
    cin >> n >> q;
    vector a(n + 1, vector<int>(n + 1));
    vector b(n + 1, vector<int>(n + 1));

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
            cin >> b[i][j];
    }

    auto d = b;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
            d[i][j] -= a[i][j];

        for (int j = n; j >= 1; j--)
            d[i][j] -= d[i][j - 1];
    }

    vector<u64> p(n + 2);
    p[0] = 1;
    for (int i = 1; i <= n + 1; i++)
        p[i] = mul(p[i - 1], B);

    vector H(n + 1, BIT(n + 1));

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
            H[i].modify(j, mul(norm(d[i][j]), p[j]));
    }

    while (q--)
    {
        char op;
        int r1, c1, r2, c2;
        cin >> op >> r1 >> c1 >> r2 >> c2;

        if (op == 'U')
        {
            int x;
            cin >> x;

            u64 v1 = mul(norm(-x), p[c1]);
            u64 v2 = mul(norm(x), p[c2 + 1]);

            for (int r = r1; r <= r2; r++)
            {
                H[r].modify(c1, v1);
                H[r].modify(c2 + 1, v2);
            }
        }
        else
        {
            int lo = c1 + 1, hi = c2 + 1;
            auto ha = H[r1].query(lo, hi);

            bool ok = 1;
            for (int r = r1 + 1; r <= r2 && ok; r++)
            {
                if (ha != H[r].query(lo, hi))
                    ok = 0;
            }

            cout << (ok ? "Yes\n" : "No\n");
        }
    }
}

signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    while (t--)
        solve();
    return 0;
}