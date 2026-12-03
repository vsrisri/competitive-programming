#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n), b(n);
    int total = 0;
    int sumA = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &a[i], &b[i]);
        total += b[i];
        sumA += a[i];
    }

    vector<vector<int>> dp(n + 1, vector<int>(sumA + 1, -1));
    dp[0][0] = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j >= 1; j--) {
            for (int s = sumA; s >= a[i]; s--) {
                if (dp[j - 1][s - a[i]] >= 0) {
                    dp[j][s] = max(dp[j][s], dp[j - 1][s - a[i]] + b[i]);
                }
            }
        }
    }
    for (int k = 1; k <= n; k++) {
        double ans = 0;
        for (int s = 0; s <= sumA; s++) {
            if (dp[k][s] >= 0) {
                ans = max(ans, min((double) s, (dp[k][s] + total) / 2.0));
            }
        }
        printf("%.10f%c", ans, k == n ? '\n' : ' ');
    }
    return 0;
}
