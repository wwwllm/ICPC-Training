#include <bits/stdc++.h>

#define int long long
using namespace std;

const int inf = 1e9;
struct Info
{
    int sum;
    int w;
    Info() : sum(0), w(0) {};
    Info(int value, int k) : sum(value), w(value * k) {};
    Info operator+(const Info &other) const
    {
        Info res;
        res.sum = sum + other.sum;
        res.w = w + other.w;
        return res;
    }
};
struct SegTree
{
    int n;
    vector<int> tag;
    vector<Info> info;
    SegTree(int _n) : n(_n), tag(4 * _n), info(4 * n, Info()) {};
    void pull(int p) // 更新上移
    {
        info[p] = info[p << 1] + info[p << 1 | 1];
    }
    void add(int p, int v, int l, int r)
    {
        int len = r - l;
        tag[p] += v;
        info[p].sum += v * len;
        info[p].w += v * (r + l - 1) * len / 2;
    }
    void push(int p, int l, int r) // 懒标记下放
    {
        if (!tag[p])
            return;
        int mid = l + r >> 1;
        add(p << 1, tag[p], l, mid);
        add(p << 1 | 1, tag[p], mid, r);
        tag[p] = 0;
    }
    // 区间查询[x,y)
    Info query(int p, int l, int r, int x, int y)
    {
        if (l >= y || r <= x)
            return {};
        if (l >= x && r <= y)
        {
            return info[p];
        }
        int mid = l + r >> 1;
        push(p, l, r);
        return query(p << 1, l, mid, x, y) + query(p << 1 | 1, mid, r, x, y);
    };
    Info query(int x, int y)
    {
        return query(1, 0, n, x, y);
    };
    // 区间修改[x,y)
    void rangeAdd(int p, int l, int r, int x, int y, int v)
    {
        if (l >= y || r <= x)
            return;
        if (l >= x && r <= y)
        {
            return add(p, v, l, r);
        }
        int mid = l + r >> 1;
        push(p, l, r);
        rangeAdd(p << 1, l, mid, x, y, v);
        rangeAdd(p << 1 | 1, mid, r, x, y, v);
        pull(p);
    };
    void rangeAdd(int x, int y, int v)
    {
        rangeAdd(1, 0, n, x, y, v);
    }
    // 单点修改
    void modify(int p, int l, int r, int x, const Info &v)
    {
        if (r - l == 1)
        {
            info[p] = info[p] + v;
            return;
        }
        int mid = l + r >> 1;
        push(p, l, r);
        if (x < mid)
        {
            modify(p << 1, l, mid, x, v);
        }
        else
        {
            modify(p << 1 | 1, mid, r, x, v);
        }
        pull(p);
    }
    void modify(int x, int v)
    {
        modify(1, 0, n, x, Info(v, x));
    }
};
void solve()
{
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    s = ' ' + s;
    int cur = 0;
    SegTree t(n + 1);
    array<int, 2> cnt = {0, 0};
    for (int i = 1; i <= n;)
    {
        int j = i;
        while (j <= n && s[i] == s[j])
        {
            t.modify(j, cur);
            cnt[s[j] - '0']++;
            j++;
        }
        i = j;
        cur++;
    }
    auto calc = [&]() -> int
    {
        auto info = t.query(1, n + 1);
        // cerr << info.w << ' ' << info.sum << '\n';
        int res = info.w + (cnt[0] * cnt[1] - (n + 1) * info.sum) / 2;
        return res;
    };
    cout << calc() << ' ';
    while (q--)
    {
        int pos;
        cin >> pos;
        if (pos > 1 && pos < n && s[pos] != s[pos - 1] && s[pos] != s[pos + 1])
        {
            t.modify(pos, -1);
            t.rangeAdd(pos + 1, n + 1, -2);
        }
        else if (s[pos - 1] != s[pos] && (s[pos] == s[pos + 1] || pos == n))
        {
            t.modify(pos, -1);
        }
        else if (s[pos] != s[pos + 1] && (s[pos] == s[pos - 1] || pos == 1))
        {
            t.modify(pos, 1);
        }
        else
        {
            t.modify(pos, 1);
            t.rangeAdd(pos + 1, n + 1, 2);
        }
        int u = s[pos] - '0';
        cnt[u]--;
        u ^= 1;
        cnt[u]++;
        s[pos] = char('0' + u);
        // for (int i = 1; i <= n; i++)
        // {
        //     cerr << t.query(i, i + 1).sum << " \n"[i == n];
        // }
        // cerr << s << '\n';
        cout << calc() << ' ';
    }
    cout << '\n';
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