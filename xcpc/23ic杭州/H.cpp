#include <bits/stdc++.h>

#define int long long
using namespace std;

const int N = 5e5, mod = 1e9 + 7, inf = 1e18;
int exp(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1)
            (res *= a) %= mod;
        (a *= a) %= mod;
        b >>= 1;
    }
    return res;
}
int inv(int x) { return exp(x, mod - 2); };
vector<int> p(N + 1, 1), ivp(N + 1, 1);
void init()
{
    for (int i = 1; i <= N; i++)
        p[i] = p[i - 1] * i % mod;
    ivp[N] = inv(p[N]);
    for (int i = N - 1; i >= 1; i--)
    {
        ivp[i] = ivp[i + 1] * (i + 1) % mod;
    }
}
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1), b(n + 1), w(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
        cin >> b[i];
    for (int i = 1; i <= n; i++)
        cin >> w[i];
    vector<int> p(n + 1, -1);
    vector adj(n + 1, vector<int>());
    for (int i = 1; i <= n; i++)
    {
        if (a[i] < a[b[i]])
            p[i] = 1;
        else if (a[i] < a[b[i]] + w[b[i]])
            adj[b[i]].push_back(i);
        else
            p[i] = 0;
    }
    vector<int> dis(n + 1, inf);
    {
        queue<int> q;
        for (int i = 1; i <= n; i++)
        {
            if (p[i] == 1)
                q.push(i), dis[i] = 1;
        }
        while (q.size())
        {
            auto u = q.front();
            q.pop();
            for (auto v : adj[u])
            {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= n; i++)
    {
        if (p[i] == -1)
        {
            if (dis[i] != inf)
                p[i] = ivp[dis[i]];
            else
                p[i] = 0;
        }
    }

    for (int i = 1; i <= n; i++)
    {
        cout << (a[i] + w[i] * p[i]) % mod << " \n"[i == n];
    }
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    init();
    while (t--)
        solve();
    return 0;
}