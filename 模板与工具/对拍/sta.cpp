#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <cstring>
#include <map>
#include <set>
#include <functional>
#include <array>
#include <cmath>
#include <iomanip>

using namespace std;
using i64 = long long;
using PII = pair<int, int>;

vector<pair<array<int, 6>, int>>
    D = {
        {{3, 0, 0, 0, 0, 0}, 1000},
        {{0, 3, 0, 0, 0, 0}, 200},
        {{0, 0, 3, 0, 0, 0}, 300},
        {{0, 0, 0, 3, 0, 0}, 400},
        {{0, 0, 0, 0, 3, 0}, 500},
        {{0, 0, 0, 0, 0, 3}, 600},
        {{1, 1, 1, 1, 1, 1}, 1500},
        {{0, 1, 1, 1, 1, 1}, 750},
        {{1, 1, 1, 1, 1, 0}, 500},
        {{1, 0, 0, 0, 0, 0}, 100},
        {{0, 0, 0, 0, 1, 0}, 50}};
void solve()
{
    array<int, 6> a;
    for (int i = 0; i < 6; i++)
    {
        cin >> a[i];
    }
    map<array<int, 6>, int> mp;
    auto dfs = [&](auto &&self, array<int, 6> &a) -> int
    {
        if (mp.count(a))
            return mp[a];
        int res = 0;
        for (auto [d, val] : D)
        {
            bool ok = 1;
            for (int i = 0; i < 6 && ok; i++)
            {
                if (a[i] < d[i])
                    ok = 0;
            }
            if (!ok)
                continue;
            for (int i = 0; i < 6; i++)
            {
                a[i] -= d[i];
            }
            res = max(res, self(self, a) + val);
            for (int i = 0; i < 6; i++)
                a[i] += d[i];
        }
        return mp[a] = res;
    };
    cout << dfs(dfs, a) << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    cin >> T;
    while (T--)
    {
        solve();
    }
    return 0;
}
