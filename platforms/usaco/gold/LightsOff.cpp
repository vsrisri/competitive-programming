#include <bits/stdc++.h>
using namespace std;

int main() {
    int T, N;
    scanf("%d %d", &T, &N);
    int full = (1 << N) - 1;
    vector<int> l(T), s(T), ans(T, -1);
    int rem = T;
    for (int i = 0; i < T; i++) {
        char a[32], b[32];
        scanf("%s %s", a, b);
        int x = 0;
        int y = 0;
        for (int j = 0; j < N; j++) {
            if (a[j] == '1') {
                x |= 1 << j;
            }
            if (b[j] == '1') {
                y |= 1 << j;
            }
        }
        l[i] = x;
        s[i] = y;
        if (x == 0) {
            ans[i] = 0;
            rem--;
        }
    }

    int lim = 2 * N + 2;
    vector<int> A(T, 0), currS(s);
    vector<char> curr(1 << N, 0), next(1 << N, 0);
    curr[0] = 1;
    for (int M = 1; M <= lim && rem > 0; M++) {
        vector<int> masks;
        for (int st = 0; st < N; st++) {
            int m = 0;
            for (int k = 0; k < M; k++) {
                m ^= 1 << ((st + k) % N);
            }
            masks.push_back(m);
        }

        sort(masks.begin(), masks.end());
        masks.erase(unique(masks.begin(), masks.end()), masks.end());
        fill(next.begin(), next.end(), 0);
        for (int x = 0; x <= full; x++) {
            if (!curr[x]) {
                continue;
            }

            for (int m : masks) {
                next[x ^ m] = 1;
            }
        }

        swap(curr, next);
        for (int i = 0; i < T; i++) {
            A[i] ^= currS[i];
            currS[i] = ((currS[i] << 1) | (currS[i] >> (N - 1))) & full;
            if (ans[i] == -1) {
                int num = l[i] ^ A[i];
                if (curr[num]) {
                    ans[i] = M;
                    rem--;
                }
            }
        }
    }

    for (int i = 0; i < T; i++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}
