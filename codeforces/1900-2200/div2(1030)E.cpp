#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n, m;
    cin >> n >> m;
    string a, b;
    cin >> a >> b;
    a = ' ' + a, b = ' ' + b;
    auto init = [&](string &a) -> vector<int>
    {
        int n = a.size();
        vector<int> la(n + 1);
        for (int i = 1; i <= n; i++)
            if (a[i - 1] == 'W')
                la[i] = i - 1;
            else
                la[i] = la[i - 1];
        return la;
    };
    auto la = init(a), lb = init(b);
    vector<int> cnta(n + 1), cntb(n + 1);
    int lsta = 0, lstb = 0;
    int bea = n + 1, beb = n + 1;
    for (int i = 1; i <= n; i++)
        if (a[i] == 'W')
        {
            lsta = i;
            bea = min(bea, i);
        }
    for (int i = 1; i <= m; i++)
        if (b[i] == 'W')
        {
            lstb = i;
            beb = min(i, beb);
        }
    for (int i = 1; i <= n; i++)
    {
        if (a[i] == 'R')
        {
            
        }
    }
    for (int i = 1; i <= m; i++)
    {
        if (b[i] == 'R')
        {
            
        }
    }
    for (int i = 1; i <= n; i++)
    {
        if (cnta[i] != -1)
            cout << cnta[i] << " ";
    }
    cout << '\n';
    for (int i = 1; i <= m; i++)
    {
        if (cntb[i] != -1)
            cout << cntb[i] << " ";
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