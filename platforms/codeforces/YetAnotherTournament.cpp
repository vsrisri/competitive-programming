#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        long long m;
        scanf("%d %lld", &n, &m);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &a[i]);
        }

        vector<int> b(a);
        sort(b.begin(), b.end());
        long long sum = 0;
        int k = 0;
        while (k < n && sum + b[k] <= m) {
            sum += b[k];
            k++;
        }

        if (k == n) {
            puts("1");
            continue;
        }

        int lost = 1;
        if (k > 0) {
            if (sum - b[k - 1] + a[k] <= m) {
                lost = 0;
            }
        }
        printf("%d\n", n - k + lost);
    }
    return 0;
}
