#include <bits/stdc++.h>
#define int long long
#define double long double
using namespace std;

const int inf = 1e9;
void solve()
{
    array<int, 2> siz;
    cin >> siz[0] >> siz[1];
    vector hp(2, vector<int>()), atk(2, vector<int>()), cnt(2, vector<int>());
    for (int i = 0; i < 2; i++)
    {
        hp[i].assign(siz[i], 0);
        atk[i].assign(siz[i], 0);
        cnt[i].assign(siz[i], 0);
    }
    for (int i = 0; i < siz[0]; i++)
    {
        cin >> hp[0][i];
        atk[0][i] = hp[0][i];
    }
    for (int i = 0; i < siz[1]; i++)
    {
        cin >> hp[1][i];
        atk[1][i] = hp[1][i];
    }
    auto dfs1 = [&](auto &&dfs1, auto &&dfs2, int op) -> double
    {
        if (ranges::count(hp[op], 0) == siz[op])
            return 0.0;
        if (ranges::count(hp[op ^ 1], 0) == siz[op ^ 1])
            return 1;
        int mn = inf;
        for (int i = 0; i < siz[op]; i++)
        {
            if (hp[op][i] > 0)
                mn = min(cnt[op][i], mn);
        }
        int pos = -1;
        for (int i = 0; i < siz[op]; i++)
        {
            if (cnt[op][i] == mn && hp[op][i] > 0)
            {
                pos = i;
                break;
            }
        }
        cnt[op][pos]++;
        double res = 0;
        int c = 0;
        int hp_old1 = hp[op][pos];
        int hp_old2 = -1;
        for (int i = 0; i < siz[op ^ 1]; i++)
        {
            if (hp[op ^ 1][i] > 0)
            {
                c++;
                hp_old2 = hp[op ^ 1][i];
                hp[op ^ 1][i] -= atk[op][pos];
                hp[op ^ 1][i] = max(0LL, hp[op ^ 1][i]);

                hp[op][pos] -= atk[op ^ 1][i];
                hp[op][pos] = max(hp[op][pos], 0LL);

                auto tmp = dfs2(dfs1, dfs2, op ^ 1);
                res += 1.0 - tmp;
                hp[op][pos] = hp_old1;
                hp[op ^ 1][i] = hp_old2;
            }
        }
        cnt[op][pos]--;
        return res / c;
    };

    auto dfs2 = [&](auto &&dfs1, auto &&dfs2, int op) -> double
    {
        if (ranges::count(hp[op ^ 1], 0) == siz[op ^ 1])
            return 1;
        if (ranges::count(hp[op], 0) == siz[op])
            return 0;

        int mn = inf;
        for (int i = 0; i < siz[op]; i++)
        {
            if (hp[op][i] > 0)
                mn = min(cnt[op][i], mn);
        }
        int pos = -1;
        for (int i = 0; i < siz[op]; i++)
        {
            if (cnt[op][i] == mn && hp[op][i] > 0)
            {
                pos = i;
                break;
            }
        }
        cnt[op][pos]++;
        double res = 0;
        int c = 0;
        int hp_old1 = hp[op][pos];
        int hp_old2 = -1;
        for (int i = 0; i < siz[op ^ 1]; i++)
        {
            if (hp[op ^ 1][i] > 0)
            {
                c++;
                hp_old2 = hp[op ^ 1][i];
                hp[op ^ 1][i] -= atk[op][pos];
                hp[op ^ 1][i] = max(0LL, hp[op ^ 1][i]);

                hp[op][pos] -= atk[op ^ 1][i];
                hp[op][pos] = max(hp[op][pos], 0LL);

                auto tmp = dfs1(dfs1, dfs2, op ^ 1);
                res += 1.0 - tmp;

                hp[op][pos] = hp_old1;
                hp[op ^ 1][i] = hp_old2;
            }
        }
        cnt[op][pos]--;
        return res / c;
    };

    // dfs1(dfs1, dfs2, 0);
    double Alice, Bob;
    if (siz[0] == siz[1])
    {
        Alice = 0.5 * dfs1(dfs1, dfs2, 0) + 0.5 * (1 - dfs2(dfs1, dfs2, 1));
        Bob = 0.5 * dfs1(dfs1, dfs2, 1) + 0.5 * (1 - dfs2(dfs1, dfs2, 0));
    }
    else if (siz[0] > siz[1])
    {
        Alice = dfs1(dfs1, dfs2, 0);
        Bob = 1 - dfs2(dfs1, dfs2, 0);
    }
    else
    {
        Alice = 1 - dfs2(dfs1, dfs2, 1);
        Bob = dfs1(dfs1, dfs2, 1);
    }
    cout << fixed << setprecision(15) << Alice << '\n'
         << Bob << '\n'
         << (1.0 - Alice - Bob) << '\n';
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