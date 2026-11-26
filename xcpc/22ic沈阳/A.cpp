#include <bits/stdc++.h>
#define int long long
#define double long double
using namespace std;

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<array<int, 2>> a(n), b(m);
    for (auto &[l, r] : a)
        cin >> l >> r;
    for (auto &[l, r] : b)
        cin >> l >> r;
    auto init = [&](vector<array<int, 2>> &a) -> int
    {
        vector<array<int, 2>> aa;
        int len = 0;
        for (auto [l, r] : a)
            len += r - l;

        for (auto [l, r] : a)
        {
            if (l == r && len == 0)
                aa.push_back({l, r});
            if (r - l > 0 && len != 0)
                aa.push_back({l, r});
        }
        a = move(aa);
        return len;
    };
    auto lena = init(a), lenb = init(b);
    n = a.size(), m = b.size();

    vector<int> c;
    int siz;
    auto find = [&](int x) -> int
    { return ranges::lower_bound(c, x) - c.begin(); };

    {
        for (auto [l, r] : a)
            c.push_back(l), c.push_back(r);
        for (auto [l, r] : b)
            c.push_back(l), c.push_back(r);
        ranges::sort(c);
        c.erase(unique(c.begin(), c.end()), c.end());
        siz = c.size();
    }

    vector<int> prea(siz + 1), preb(siz + 1);
    vector<int> pa(siz), pb(siz);
    {
        for (auto [l, r] : a)
        {
            prea[find(l)]++, prea[find(r)]--;
            pa[find(l)]++;
        }
        for (auto [l, r] : b)
        {
            preb[find(l)]++, preb[find(r)]--;
            pb[find(l)]++;
        }

        for (int i = 1; i < siz; i++)
        {
            prea[i] += prea[i - 1];
            preb[i] += preb[i - 1];
        }
    }
    double ans = 0;

    int B1 = 0, B2 = 0;
    int K1 = 0, K2 = 0;
    for (int i = 0; i < siz - 1; i++)
    {
        K1 = prea[i], K2 = preb[i];
        if (lena == 0)
            B1 += pa[i];
        if (lenb == 0)
            B2 += pb[i];
        int l = c[i + 1] - c[i];
        auto calc = [&](double x) -> double
        {
            double fa = (double)(B1 + K1 * x) / (lena == 0 ? n : lena);
            double fb = (double)(B2 + K2 * x) / (lenb == 0 ? m : lenb);
            return fa + fb - 2 * fa * fb;
        };
        ans += (double)l / 6 * (calc(0) + 4 * calc((double)l / 2) + calc(l));

        B1 += l * K1, B2 += l * K2;
    }

    cout << fixed << setprecision(15) << ans << '\n';
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    // cin >> t;
    while (t--)
        solve();
    return 0;
}