#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("art.in", "r", stdin);
    freopen("art.out", "w", stdout);
    int n;
    scanf("%d", &n);
    int total = n * n;
    vector<vector<int>> g(n, vector<int>(n));
    vector<int> r1(total + 1, INT_MAX), r2(total + 1, -1), c1(total + 1, INT_MAX), c2(total + 1, -1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &g[i][j]);
            int c = g[i][j];
            if (c == 0) {
                continue;
            }
            r1[c] = min(r1[c], i);
            r2[c] = max(r2[c], i);
            c1[c] = min(c1[c], j);
            c2[c] = max(c2[c], j);
        }
    }

    vector<vector<int>> diff(n + 2, vector<int>(n + 2, 0));
    int dCount = 0;
    for (int c = 1; c <= total; c++) {
        if (r2[c] < 0){ 
            continue;
        }

        dCount++;
        diff[r1[c]][c1[c]]++;
        diff[r1[c]][c2[c] + 1]--;
        diff[r2[c] + 1][c1[c]]--;
        diff[r2[c] + 1][c2[c] + 1]++;
    }

    vector<char> bad(total + 1, 0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i > 0) {
                diff[i][j] += diff[i - 1][j];
            }

            if (j > 0) {
                diff[i][j] += diff[i][j - 1];
            }

            if (i > 0 && j > 0) {
                diff[i][j] -= diff[i - 1][j - 1];
            }

            if (g[i][j] != 0 && diff[i][j] >= 2) {
                bad[g[i][j]] = 1;
            }
        }
    }

    if (dCount == 1 && total > 1) {
        printf("%d\n", total - 1);
        return 0;
    }

    int ans = total - dCount;
    for (int c = 1; c <= total; c++) {
        if (r2[c] >= 0 && !bad[c]) {
            ans++;
        }
    }
    printf("%d\n", ans);
    return 0;
}
