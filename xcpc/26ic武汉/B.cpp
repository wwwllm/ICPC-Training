#include <bits/stdc++.h>

#define int long long
using namespace std;

const int inf = 1e9;
void solve()
{
    int n = 1e5;
    vector<int> a(n);
    int c = 0;
    for (int i = 1; i <= 1000; i++)
    {
        if (n == 2)
            break;
        map<array<int, 2>, int> cnt;
        for (int j = 1; j + 1 < n; j++)
        {
            cnt[{a[j], a[j + 1]}]++;
        }
        int mx = 0;
        array<int, 2> token = {inf, inf};

        for (auto [t, c] : cnt)
        {
            if (mx < c)
            {
                token = t;
                mx = c;
            }
            else if (mx == c && t < token)
            {
                token = t;
            }
        }

        vector<int> na(1);
        for (int j = 1; j < n; j++)
        {
            if (j + 1 < n && array<int, 2>{a[j], a[j + 1]} == token)
                na.push_back(i), j++;
            else
                na.push_back(a[j]);
        }
        a.swap(na);
        n = a.size();
        c++;
        // for (int i = 1; i < n; i++)
        // {
        //     cout << a[i] << " \n"[i == n - 1];
        // }
    }
}
signed main()
{
    // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    while (t--)
        solve();
    return 0;
}