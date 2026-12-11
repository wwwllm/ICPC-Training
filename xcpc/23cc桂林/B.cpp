#include <bits/stdc++.h>

#define int long long
using namespace std;

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    for (int i = 0; i < m; i++)
        cin >> b[i];
    ranges::sort(a, greater<>());
    ranges::sort(b, greater<>());
    vector<int> op;
    int cnt = 0;
    for (int i = 0; i < m; i++)
    {
        if (a[i] < b[i])
        {
            cnt += b[i] - a[i];
        }
        else if (a[i] > b[i])
        {
            cout << -1 << '\n';
            return;
        }
    }
    if (cnt > n - m)
    {
        cout << -1 << '\n';
    }
    else
    {
        priority_queue<int, vector<int>, greater<>> pq1;
        priority_queue<int, vector<int>, greater<>> pq2;
        for (int i = 0; i < m; i++)
        {
            pq2.push(a[i]);
        }
        for (int i = m; i < n; i++)
            pq1.push(a[i]);
        int cur = cnt;
        for (int i = m - 1; i >= 0; i--)
        {
            while (pq1.size() > cur && pq1.top() + 1 <= min(pq2.top(), b[m - 1]))
            {
                int u = pq1.top();
                pq1.pop();
                op.push_back(u);
                pq1.push(u + 1);
                pq1.pop();
            }
            while (pq2.top() != b[i] && pq1.size())
            {
                auto u = pq2.top();
                pq2.pop();
                pq1.pop();
                op.push_back(u);
                pq2.push(u + 1);
                cur--;
                while (pq1.size() > cur && pq1.top() + 1 <= min(pq2.top(), b[m - 1]))
                {
                    int u = pq1.top();
                    pq1.pop();
                    op.push_back(u);
                    pq1.push(u + 1);
                    pq1.pop();
                }
            }
            if (pq2.top() != b[i])
            {
                cout << -1 << '\n';
                return;
            }
            pq2.pop();
        }
        while (pq1.size() > cur && pq1.top() + 1 <= b[m - 1])
        {
            int u = pq1.top();
            pq1.pop();
            op.push_back(u);
            pq1.push(u + 1);
            pq1.pop();
        }
        if (pq1.size())
        {
            cout << -1 << '\n';
            return;
        }
        cout << n - m << '\n';
        for (auto x : op)
            cout << x << ' ';
        cout << '\n';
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