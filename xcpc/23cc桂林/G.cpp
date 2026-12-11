#include <bits/stdc++.h>

#define int long long
using namespace std;

const int inf = 1e9;
void solve()
{
    string s;
    cin >> s;
    int n = s.size();
    queue<int> q;
    vector<int> nxt(n, inf);
    for (int i = n - 1; i >= 0; i--)
    {
        if (s[i] == ')')
            q.push(i);
        else
        {
            if (q.size())
            {
                nxt[i] = q.front();
                q.pop();
            }
            else
            {
                cout << "impossible\n";
                return;
            }
        }
    }

    cout << s << '\n';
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