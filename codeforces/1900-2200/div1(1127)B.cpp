#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> ans;
    for (int r = 0; r < 3; r++)
    {
        int t = ans.size();
        int s = 2 * n;
        while (s % 3 != (r + t) % 3)
            s--;
        for (; s >= 2; s -= 2)
            ans.push_back(s);
    }
    cout << ans.size() << '\n';
    for (auto v : ans)
        cout << v << ' ';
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