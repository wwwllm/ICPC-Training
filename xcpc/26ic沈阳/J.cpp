#include <bits/stdc++.h>
#include <cassert>
#define int long long
using namespace std;

const int inf = 1LL << 61;
struct Info
{
    int sum1, sum2;
    Info() : sum1(0), sum2(inf - 1) {};
    Info(int value) : sum1(value), sum2(value) {};
    Info operator+(const Info &other) const
    {
        Info res;
        res.sum1 = sum1 | other.sum1;
        res.sum2 = sum2 & other.sum2;
        return res;
    }
};
struct ST
{
    int n, K;
    vector<vector<Info>> st;
    vector<int> lg;
    vector<int> val;
    ST() {}
    ST(int n) : n(n), val(n, -1)
    {
        // init(a);
    }
    ST(vector<int> &a) : n(a.size()), val(a)
    {
        init();
    }
    void init()
    {
        n = val.size();
        lg.resize(n + 1);
        for (int i = 2; i <= n; i++)
            lg[i] = lg[i >> 1] + 1;
        int K = lg[n] + 1;
        st.assign(K, vector<Info>(n));
        for (int i = 0; i < n; i++)
        {
            if (val[i] != -1)
                st[0][i] = val[i];
        }
        for (int k = 1; k < K; k++)
        {
            for (int i = 0; i + (1LL << k) <= n; i++)
            {
                st[k][i] = st[k - 1][i] + st[k - 1][i + (1LL << (k - 1))];
            }
        }
    }
    Info query(int l, int r)
    {
        if (r == l)
            return Info();
        int k = lg[r - l];
        return st[k][l] + st[k][r - (1LL << k)];
    }
};
void solve()
{
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    vector<ST> T(m + 1);
    vector siz(m + 1, vector<int>(n));
    vector pos(m + 1, vector<int>());
    for (int i = 0; i < n; i++)
    {
        auto x = a[i];
        int cnt = __builtin_popcountll(x);
        pos[cnt].push_back(i);
        siz[cnt][i]++;
    }
    for (int i = 0; i <= m; i++)
    {
        T[i].val.assign(pos[i].size(), 0);
        for (int j = 0; j < pos[i].size(); j++)
        {
            T[i].val[j] = a[pos[i][j]];
        }
        T[i].init();
        for (int j = 1; j < n; j++)
        {
            siz[i][j] += siz[i][j - 1];
        }
    }
    vector<int> pre(m + 1);
    vector<int> suf(m + 1);
    vector<int> val(m + 1);
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        r--, l--;
        for (int i = 0; i <= m; i++)
        {
            int size = siz[i][r] - (l == 0 ? 0 : siz[i][l - 1]);
            if (size == 0)
            {
                pre[i] = 0;
                suf[i] = inf - 1;
                continue;
            }
            int ll = ranges::lower_bound(pos[i], l) - pos[i].begin();
            int rr = ranges::upper_bound(pos[i], r) - pos[i].begin();
            if (ll == -1)
                ll = 0;
            auto [sum1, sum2] = T[i].query(ll, rr);
            pre[i] = sum1;
            suf[i] = sum2;
            val[i] = sum1;
        }
        for (int i = 1; i <= m; i++)
            pre[i] |= pre[i - 1];
        for (int i = m - 1; i >= 0; i--)
            suf[i] &= suf[i + 1];
        int res = 0;
        for (int i = 0; i <= m; i++)
        {
            int size = siz[i][r] - (l == 0 ? 0 : siz[i][l - 1]);
            if (size != 1)
                continue;
            int val1 = 0, val2 = inf - 1;
            if (i > 0)
                val1 = pre[i - 1];
            if (i < m)
                val2 = suf[i + 1];
            if ((val1 | val[i]) == val[i] && (val2 & val[i]) == val[i])
                res++;
        }
        cout << res << '\n';
    }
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