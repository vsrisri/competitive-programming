#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
int main() {
    int n, x;
    scanf("%d %d", &n, &x);
    vector<int> t(n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &t[i]);
    }

    sort(t.begin(), t.end());
    vector<vector<int>> curr(n + 2, vector<int>(x + 1, 0)), next(n + 2, vector<int>(x + 1, 0));
    curr[0][0] = 1;
    for (int i = 0; i < n; i++) {
        int diff = i == 0 ? 0 : t[i] - t[i - 1];
        for (int j = 0; j <= n + 1; j++) {
            fill(next[j].begin(), next[j].end(), 0);
        }

        for (int j = 0; j <= i; j++) {
            for (int s = 0; s <= x; s++) {
                int v = curr[j][s];
                if (v == 0) {
                    continue;
                }

                long long ns = s + (long long) j * diff;
                if (ns > x) {
                    continue;
                }

                int c = (int) ns;
                next[j][c] = (next[j][c] + v) % MOD;
                next[j + 1][c] = (next[j + 1][c] + v) % MOD;
                if (j > 0) {
                    next[j][c] = (int) ((next[j][c] + (long long) v * j) % MOD);
                    next[j - 1][c] = (int) ((next[j - 1][c] + (long long) v * j) % MOD);
                }
            }
        }
        swap(curr, next);
    }

    long long ans = 0;
    for (int s = 0; s <= x; s++) {
        ans += curr[0][s];
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
