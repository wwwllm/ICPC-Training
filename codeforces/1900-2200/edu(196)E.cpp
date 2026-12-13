#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353, N = 5000;

vector<int> cnt(N + 1);
vector<int> g(N + 1);

void init()
{
    vector<int> C(N + 1);
    C[0] = 1;
    cnt[0] = 1;
    for (int i = 1; i <= N; i++)
    {
        for (int j = 0; j < i; j++)
        {
            (cnt[i] += C[j] * cnt[i - 1 - j] % mod) %= mod;
        }
        for (int j = i; j >= 1; j--)
        {
            C[j] = (C[j] + C[j - 1]) % mod;
        }
    }
    g[0] = 1;
    g[1] = 0;
    g[2] = 1;

    for (int i = 3; i <= N; i++)
        g[i] = (g[i - 2] + g[i - 3]) % mod;
}

void solve()
{
    int n;
    cin >> n;

    string s;
    cin >> s;

    int c0 = 0, c1 = 0;
    int ans = 1;

    for (int l = 0, r; l < n; l = r)
    {
        r = l + 1;
        while (r < n && s[r] != s[r - 1])
            r++;
        int len = r - l;
        if (len == 1)
        {
            c0 += s[l] == '0';
            c1 += s[l] == '1';
        }
        else
        {
            ans = ans * g[len] % mod;
        }
    }

    ans = ans * cnt[c0] % mod * cnt[c1] % mod;

    cout << 2 * n - c0 - c1 << ' ' << ans << '\n';
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    init();

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}