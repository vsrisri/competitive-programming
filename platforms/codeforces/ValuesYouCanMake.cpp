#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<bitset<501>> dp(k + 1);
    dp[0][0] = 1;
    for (int i = 0; i < n; i++) {
        int c;
        scanf("%d", &c);
        for (int j = k; j >= c; j--) {
            dp[j] |= dp[j - c] | (dp[j - c] << c);
        }
    }

    vector<int> ans;
    for (int x = 0; x <= k; x++) {
        if (dp[k][x]) {
            ans.push_back(x);
        }
    }
    printf("%d\n", (int)ans.size());
    for (int x : ans) {
        printf("%d ", x);
    }
    printf("\n");
    return 0;
}
