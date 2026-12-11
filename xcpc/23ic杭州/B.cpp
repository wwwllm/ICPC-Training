#include <bits/stdc++.h>

#define int long long
using namespace std;

const int N = 5e5;
void solve()
{
    int n, q;
    cin >> n >> q;
    vector<int> pos(n + 1);
    pos[1] = 1;
    for (int i = 1; i <= n; i++)
    {
        pos[i] = pos[i / 2] + 1;
    }
    int mx = pos[n];
    bitset<N> st;
    vector col(n + 1, vector<int>());
    vector<int> X(n + 1);
    for (int i = 1; i <= n; i++)
    {
        int x, c;
        cin >> x >> c;
        st.set(x);
        X[i] = x;
        col[c].push_back(i);
    }
    vector ans(mx + 1, bitset<N>());
    for (int c = 1; c <= n; c++)
    {
        if (col[c].empty())
            continue;
        bitset<N> tmp;
        for (auto idx : col[c])
            tmp.set(X[idx]);
        auto bit = tmp ^ st;
        for (auto idx : col[c])
        {
            ans[pos[idx]] |= bit >> X[idx];
        }
    }
    while (q--)
    {
        int d;
        cin >> d;
        int res = 0;
        for (int i = 1; i <= mx; i++)
        {
            if (ans[i].test(d))
            {
                res = 1LL << (i - 1);
                break;
            }
        }
        cout << res << '\n';
    }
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