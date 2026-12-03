#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> two(n), five(n);
    int maxFive = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        scanf("%lld", &x);
        while (x % 2 == 0) {
            x /= 2;
            two[i]++;
        }
        while (x % 5 == 0) {
            x /= 5;
            five[i]++;
        }
        maxFive += five[i];
    }

    vector<vector<int>> dp(k + 1, vector<int>(maxFive + 1, -1));
    dp[0][0] = 0;
    int currFive = 0;
    for (int i = 0; i < n; i++) {
        currFive += five[i];
        for (int j = min(k, i + 1); j >= 1; j--) {
            for (int f = currFive; f >= five[i]; f--) {
                if (dp[j - 1][f - five[i]] >= 0) {
                    dp[j][f] = max(dp[j][f], dp[j - 1][f - five[i]] + two[i]);
                }
            }
        }
    }

    int ans = 0;
    for (int f = 0; f <= maxFive; f++) {
        if (dp[k][f] >= 0) {
            ans = max(ans, min(f, dp[k][f]));
        }
    }
    printf("%d\n", ans);
    return 0;
}

