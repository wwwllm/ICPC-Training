#include <bits/stdc++.h>

#define int long long
using namespace std;
using u64 = unsigned long long;

const int inf = 1e9;
void solve()
{
    int n, m, k;
    cin >> n >> m >> k;
    vector tim(n, vector<int>(m));
    array<int, 2> head{-1, -1};
    for (int i = 0; i < k; i++)
    {
        int x, y;
        cin >> x >> y;
        x--, y--;
        if (head == array<int, 2>{-1, -1})
            head = {x, y};
        tim[x][y] = k - i;
    }
    vector<string> g(n);
    for (int i = 0; i < n; i++)
    {
        cin >> g[i];
    }
    vector<array<int, 2>> walk = {{-1, 0}, {1, 0}, {0, 1}, {0, -1}};
    vector dis(n, vector<int>(m, inf));
    {
        priority_queue<array<int, 3>, vector<array<int, 3>>, greater<>> pq;
        pq.push({0, head[0], head[1]});
        dis[head[0]][head[1]] = 0;
        while (pq.size())
        {
            auto [d, x, y] = pq.top();
            pq.pop();
            if (dis[x][y] != d)
                continue;
            for (auto [dx, dy] : walk)
            {
                int nx = x + dx, ny = y + dy;
                if (nx < 0 || nx >= n || ny < 0 || ny >= m || g[nx][ny] == '#')
                    continue;
                if (dis[nx][ny] > max(tim[nx][ny], d + 1))
                {
                    dis[nx][ny] = max(tim[nx][ny], d + 1);
                    pq.push({dis[nx][ny], nx, ny});
                }
            }
        }
    }
    u64 ans = 0;
    for (int x = 0; x < n; x++)
    {
        for (int y = 0; y < m; y++)
        {
            if (dis[x][y] != inf)
                ans += (u64)dis[x][y] * (u64)dis[x][y];
        }
    }
    cout << ans << '\n';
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