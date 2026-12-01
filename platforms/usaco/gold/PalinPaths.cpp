#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
int main() {
    freopen("palpath.in", "r", stdin);
    freopen("palpath.out", "w", stdout);
    int n;
    scanf("%d", &n);
    vector<string> g(n);
    for (int i = 0; i < n; i++) {
        char buf[600];
        scanf("%s", buf);
        g[i] = buf;
    }

    vector<vector<int>> curr(n, vector<int>(n, 0)), next(n, vector<int>(n, 0));
    if (g[0][0] == g[n - 1][n - 1]) {
        curr[0][n - 1] = 1;
    }

    for (int s = 0; s < n - 1; s++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                next[i][j] = 0;
            }
        }

        for (int r1 = 0; r1 < n; r1++) {
            int c1 = s - r1;
            if (c1 < 0 || c1 >= n) {
                continue;
            }
            for (int r2 = 0; r2 < n; r2++) {
                int c2 = (n - 1 - s) - (r2 - (n - 1));
                c2 = 2 * (n - 1) - s - r2;
                if (c2 < 0 || c2 >= n) {
                    continue;
                }
                int v = curr[r1][r2];
                if (!v) {
                    continue;
                }
                for (int a = 0; a < 2; a++) {
                    int nr1 = r1 + a, nc1 = c1 + (1 - a);
                    if (nr1 >= n || nc1 >= n) {
                        continue;
                    }
                    for (int b = 0; b < 2; b++) {
                        int nr2 = r2 - b, nc2 = c2 - (1 - b);
                        if (nr2 < 0 || nc2 < 0) {
                            continue;
                        }
                        if (g[nr1][nc1] != g[nr2][nc2]) {
                            continue;
                        }
                        next[nr1][nr2] += v;
                        if (next[nr1][nr2] >= MOD) {
                            next[nr1][nr2] -= MOD;
                        }
                    }
                }
            }
        }
        swap(curr, next);
    }
    long long ans = 0;
    for (int r = 0; r < n; r++) {
        ans += curr[r][r];
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
