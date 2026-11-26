#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int n;
    cin >> n;
    string s;
    cin >> s;
    vector<int> score(n);
    int pos = 0;
    int game = 1;
    int m = s.size();
    vector<int> cnt(m);
    for (int i = 0; i < m; i++)
    {
        if (s[i] == 'X')
            cnt[i] = 10;
        else if (s[i] == '/')
            cnt[i] = 10 - cnt[i - 1];
        else
            cnt[i] = s[i] - '0';
    }
    for (int i = 0; i < m; i++)
    {
        if (game == 10)
        {
            int res = 0;
            if (s[i] == 'X')
            {
                res += 10;
                i++;
                res += cnt[i];
                i++;
                res += cnt[i];
            }
            else
            {
                res += cnt[i];
                i++;
                res += cnt[i];
                if (s[i] == '/')
                {
                    res += cnt[i + 1];
                    i++;
                }
            }
            score[pos] += res;
            game = 1;
            pos++;
        }
        else
        {
            int res = 0;
            if (s[i] == 'X')
            {
                res = 10;
                res += cnt[i + 1] + cnt[i + 2];
            }
            else
            {
                res += cnt[i];
                res += cnt[i + 1];
                i++;
                if (s[i] == '/')
                    res += cnt[i + 1];
            }
            game++;
            score[pos] += res;
        }
    }
    for (int i = 0; i < n; i++)
    {
        cout << score[i] << " \n"[i == n - 1];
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