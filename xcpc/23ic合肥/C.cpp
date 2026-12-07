#include <bits/stdc++.h>
// #define int long long
using namespace std;

using u64 = unsigned long long;
using i64 = long long;
using u128 = __uint128_t;

constexpr u64 MOD = (1ULL << 61) - 1;

inline u64 reduce(u128 x)
{
    u64 res = (x >> 61) + (x & MOD);
    return res >= MOD ? res - MOD : res;
}

u64 base = (chrono::steady_clock::now().time_since_epoch().count() % (MOD / 2) + MOD / 4) | 1;

struct Hash
{
    int n;
    vector<u64> h, p;

    Hash(const string &s)
    {
        n = s.size();
        h.resize(n + 1);
        p.assign(n + 1, 1);

        for (int i = 0; i < n; i++)
        {
            h[i + 1] = reduce((u128)h[i] * base + s[i]);
            p[i + 1] = reduce((u128)p[i] * base);
        }
    }

    // 查询 [l, r) 的哈希值
    u64 get(int l, int r)
    {
        if (l < 0 || r > n || l > r)
            return 0;

        u64 res = h[r] + MOD - reduce((u128)h[l] * p[r - l]);
        return res >= MOD ? res - MOD : res;
    }
};

struct Manacher
{
    int n;
    string s;
    vector<int> r;

    Manacher(const string &_s)
    {
        s.reserve(2 * _s.size() + 1);
        s = '#';

        for (auto c : _s)
        {
            s += c, s += '#';
        }

        n = s.size();
        r.resize(n);
        init();
    }

    void init()
    {
        for (int i = 0, c = 0; i < n; i++)
        {
            if (2 * c - i >= 0 && c + r[c] > i)
            {
                r[i] = min<int>(r[2 * c - i], c + r[c] - i);
            }

            while (i - r[i] >= 0 && i + r[i] < n &&
                   s[i - r[i]] == s[i + r[i]])
            {
                r[i]++;
            }

            if (i + r[i] > c + r[c])
                c = i;
        }
    }

    int get_max()
    {
        int res = 0;
        for (int l : r)
        {
            res = max(res, l - 1);
        }
        return res;
    }

    bool check(int x, int y)
    {
        int nl = x * 2 + 1;
        int nr = y * 2 + 1;
        int mid = (nl + nr) >> 1;
        return r[mid] - 1 >= y - x + 1;
    }
};

const i64 mod = 998244353;

void solve()
{
    int n;
    cin >> n;

    string s;
    cin >> s;

    s = s + s + s;

    Manacher man(s);
    Hash Hs(s);

    struct Info
    {
        int cnt = 0, c, r;
    };
    unordered_map<u64, Info> mp[2];
    vector len(n + 1, vector<u64>());

    int M = 0;

    for (int c = 2 * n; c < 4 * n; c++)
    {
        int l = min(man.r[c], n + 1);

        if ((c + l) % 2 == 0)
            l--;

        int k = l - 1;

        if (l > 1)
        {
            u64 H = Hs.get(c / 2, (c + l) / 2);
            if (mp[k & 1][H].cnt == 0)
            {
                len[k].push_back(H);
                mp[k & 1][H] = {mp[k & 1][H].cnt + 1, c / 2, (c + l) / 2};
            }
            else
                mp[k & 1][H].cnt++;

            M = max(M, k);
        }
    }

    i64 ans = 0;

    for (int l = M; l >= 1; l--)
    {
        for (auto H : len[l])
        {
            auto [v, c, r] = mp[l & 1][H];

            (ans += (i64)v * v % mod * l % mod) %= mod;

            if (l > 2)
            {
                auto nH = Hs.get(c, r - 1);
                if (mp[l & 1][nH].cnt == 0)
                {
                    len[l - 2].push_back(nH);
                    mp[l & 1][nH] = {mp[l & 1][nH].cnt + v, c, r - 1};
                }
                else
                {
                    mp[l & 1][nH].cnt += v;
                }
            }
        }
    }

    cout << ans << '\n';
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int t = 1;
    // cin >> t;

    while (t--)
        solve();

    return 0;
}