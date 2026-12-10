#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n, q;
        scanf("%d %d", &n, &q);
        vector<int> p(n + 1);
        for (int i = 1; i <= n; i++) {
            scanf("%d", &p[i]);
        }

        char temp[200005];
        scanf("%s", temp);
        string s = " ";
        s += temp;
        vector<char> need(n + 1, 0);
        int runMax = 0;
        for (int i = 1; i < n; i++) {
            runMax = max(runMax, p[i]);
            need[i] = runMax != i;
        }

        auto isBad = [&](int i) {
            if (i < 1 || i >= n) {
                return 0;
            }
            return (need[i] && s[i] == 'L' && s[i + 1] == 'R') ? 1 : 0;
        };

        int cnt = 0;
        for (int i = 1; i < n; i++) {
            cnt += isBad(i);
        }

        while (q--) {
            int idx;
            scanf("%d", &idx);
            cnt -= isBad(idx - 1) + isBad(idx);
            s[idx] = s[idx] == 'L' ? 'R' : 'L';
            cnt += isBad(idx - 1) + isBad(idx);
            puts(cnt == 0 ? "YES" : "NO");
        }
    }
    return 0;
}
