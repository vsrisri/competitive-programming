#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
    }

    vector<long long> cnt(n + 2, 0);
    for (int i = 0; i < q; i++) {
        int l, r;
        scanf("%d %d", &l, &r);
        cnt[l - 1]++;
        cnt[r]--;
    }

    for (int i = 1; i < n; i++) {
        cnt[i] += cnt[i - 1];
    }

    cnt.resize(n);
    sort(a.begin(), a.end());
    sort(cnt.begin(), cnt.end());
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        ans += a[i] * cnt[i];
    }

    printf("%lld\n", ans);
    return 0;
}
