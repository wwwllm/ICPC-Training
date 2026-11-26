#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    auto query = [&](int l, int r) -> int
    {
        cout << "? " << l << ' ' << r << endl;
        int cnt;
        cin >> cnt;
        return cnt;
    };
    int res1 = query(1, n);
    if (res1 <= n - 1 && res1 > 0)
    {
        int cnt0 = n - res1;
        int res2 = query(1, n - cnt0);
        if (res2 == res1)
        {
            cout << "! NO" << endl;
        }
        else
        {
            cout << "! YES" << endl;
        }
    }
    else
    {
        cout << "! NO" << endl;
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