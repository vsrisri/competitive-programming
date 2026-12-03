#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll power(ll b, ll e, ll m) {
    ll r = 1;
    b %= m;
    while (e > 0) {
        if (e & 1) {
            r = r * b % m;
        }
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

int main() {
    int n;
    scanf("%d", &n);
    const int MX = 300000;
    vector<int> freq(MX + 1, 0);
    int g = 0;
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        freq[x]++;
        g = __gcd(g, x);
    }

    if (g != 1) {
        printf("-1\n");
        return 0;
    }
    vector<int> cnt(MX + 1, 0);
    for (int d = 1; d <= MX; d++) {
        for (int m = d; m <= MX; m += d) {
            cnt[d] += freq[m];
        }
    }

    vector<int> mu(MX + 1, 1);
    vector<char> comp(MX + 1, 0);
    vector<int> primes;
    mu[1] = 1;
    for (int i = 2; i <= MX; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            mu[i] = -1;
        }
        for (int p : primes) {
            if ((ll) i * p > MX) {
                break;
            }
            comp[i * p] = 1;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            }
            mu[i * p] = -mu[i];
        }
    }

    const ll mods[2] = {1000000007LL, 998244353LL};
    ll invFact[2][8];
    for (int t = 0; t < 2; t++) {
        ll f = 1;
        invFact[t][0] = 1;
        for (int k = 1; k <= 7; k++) {
            f = f * k % mods[t];
            invFact[t][k] = power(f, mods[t] - 2, mods[t]);
        }
    }

    for (int k = 1; k <= 7; k++) {
        bool isPos = false;
        for (int t = 0; t < 2; t++) {
            ll mod = mods[t];
            ll sum = 0;
            for (int d = 1; d <= MX; d++) {
                if (mu[d] == 0 || cnt[d] < k) {
                    continue;
                }

                ll c = 1;
                for (int i = 0; i < k; i++) {
                    c = c * ((cnt[d] - i) % mod) % mod;
                }

                c = c * invFact[t][k] % mod;
                sum = (sum + mu[d] * c % mod + mod) % mod;
            }
            if (sum != 0) {
                isPos = true;
            }
        }

        if (isPos) {
            printf("%d\n", k);
            return 0;
        }
    }

    printf("-1\n");
    return 0;
}
