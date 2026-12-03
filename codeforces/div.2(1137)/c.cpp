#include <bits/stdc++.h>
#define int long long
using namespace std;

const int inf = 1e9;
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 2);
    a[0] = a[n + 1] = inf;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    vector<int> l(n + 2), r(n + 2, n + 1);
    {
        vector<int> stk;
        for (int i = 1; i <= n; i++)
        {
            while (stk.size() && a[stk.back()] > a[i])
            {
                stk.pop_back();
            }
            if (stk.size())
                l[i] = stk.back();
            stk.push_back(i);
        }
        stk.clear();
        for (int i = n; i >= 1; i--)
        {
            while (stk.size() && a[stk.back()] > a[i])
            {
                stk.pop_back();
            }
            if (stk.size())
                r[i] = stk.back();
            stk.push_back(i);
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; i++)
    {
        int ll = l[i] + 1, rr = r[i] - 1;
        if (ll == i)
            ans += rr - i + 1;
        else if (rr == i)
            ans += i - ll + 1;
        else
            ans += 2;
    }
    cout << ans << '\n';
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