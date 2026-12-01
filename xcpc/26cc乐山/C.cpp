#include <bits/stdc++.h>

#define int long long
using namespace std;

vector<int> a = {1};
void init()
{
    for (int i = 0; i < 10; i++)
    {
        auto aa = a;
        for (auto x : a)
            aa.push_back(x ^ 1);
        a.swap(aa);
    }
}
void solve()
{
    // auto Alice = [&](auto &&alice, auto &&bob, int n, int k, int pos) -> bool
    // {
    //     if (n == 0)
    //         return 0;
    //     if (n <= k)
    //         return 1;
    //     bool ok = 0;
    //     for (int i = 1; i <= k; i++)
    //     {
    //         if (a[pos + 1] == 1)
    //         {
    //             ok |= alice(alice, bob, n - i, k, pos + 1);
    //         }
    //         else
    //         {
    //             ok |= bob(alice, bob, n - i, k, pos + 1) ^ 1;
    //         }
    //     }
    //     return ok;
    // };
    // auto Bob = [&](auto &&alice, auto &&bob, int n, int k, int pos) -> bool
    // {
    //     if (n == 0)
    //         return 0;
    //     if (n <= k)
    //         return 1;
    //     bool ok = 0;
    //     for (int i = 1; i <= k; i++)
    //     {
    //         if (a[pos + 1] == 1)
    //         {
    //             ok |= alice(alice, bob, n - i, k, pos + 1) ^ 1;
    //         }
    //         else
    //         {
    //             ok |= bob(alice, bob, n - i, k, pos + 1);
    //         }
    //     }
    //     return ok;
    // };
    // for (int k = 2; k <= 2; k++)
    // {
    //     cout << k << ":\n";
    //     for (int n = 1; n <= 30; n++)
    //     {
    //         cout << Alice(Alice, Bob, n, k, 0) << " \n"[30 == n];
    //     }
    // }
    int n, k;
    cin >> n >> k;

    int x = (k == 1 ? n - 1 : n / (k + 1));

    cout << (__builtin_popcountll(x) & 1
                 ? "dog"
                 : "cat")
         << '\n';
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 1;
    cin >> t;
    // init();
    while (t--)
        solve();
    return 0;
}