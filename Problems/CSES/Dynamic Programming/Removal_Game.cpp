#include <bits/stdc++.h>
#define int long long
using namespace std;
#define MOD 1000000007
#define MOD2 998244353
vector<int> prefixArr(vector<int>& arr) 
{
    int n = arr.size();
    vector<int> pref(n + 1, 0);
    for (int i = 1; i <= n; i ++) 
    {
        pref[i] = pref[i - 1] + arr[i - 1];
    }
    return pref;
}
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i ++)
    {
        cin >> a[i];
    }
    vector<int> pref = prefixArr(a);
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int len = 1; len <= n; len ++)
    {
        for (int l = 0; l <= n - len; l ++)
        {
            int r = len + l - 1;
            if (len == 1) dp[l][r] = a[l];
            else dp[l][r] = max(a[l] + pref[r + 1] - pref[l + 1] - dp[l + 1][r], a[r] + pref[r] - pref[l] - dp[l][r - 1]);
        }
    }
    cout << dp[0][n - 1] << endl;
}
int32_t main() 
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt = 1;
    while (tt--)
    {
        solve();
    }
}