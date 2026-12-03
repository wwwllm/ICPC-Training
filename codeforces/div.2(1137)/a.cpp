#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int x;
    cin >> x;
    if (x % 2 == 0 && x % 4 != 0)
    {
        cout << "No\n";
    }
    else
    {
        cout << "Yes\n";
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