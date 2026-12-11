#include <bits/stdc++.h>
#define double long double
#define int long long
using namespace std;

const int inf = 2e9;
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 2, inf);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    int mid = 0;
    for (int i = 2; i < n; i++)
    {
        if (a[i] < a[i - 1] && a[i] < a[i + 1])
        {
            mid = i;
            break;
        }
    }
    vector<int> pre(n + 1);
    for (int i = 1; i <= n; i++)
    {
        pre[i] = pre[i - 1] + a[i];
    }
    double res = 0;
    for (int i = mid + 1; i <= n; i++)
    {
        res = max(res, (double)pre[i] / i);
    }
    for (int i = mid - 1; i >= 1; i--)
    {
        res = max(res, (double)(pre[n] - pre[i - 1]) / (n - i + 1));
    }
    cout << fixed << setprecision(20) << res << '\n';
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