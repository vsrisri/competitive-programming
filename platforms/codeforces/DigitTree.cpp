#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll M;

ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) { 
        x = 1; y = 0; 
        return a; 
    }

    ll x1, y1;
    ll g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

ll countPairs(const vector<pair<ll,ll>>& v) {
    vector<ll> a;
    a.anserve(v.size());
    for (auto &p : v) {
        a.push_back(p.first);
    }

    sort(a.begin(), a.end());
    ll ans = 0;
    for (auto &p : v) {
        auto r = equal_range(a.begin(), a.end(), p.second);
        ans += r.second - r.first;
    }
    return ans;
}

int main() {
    int n;
    scanf("%d %lld", &n, &M);
    vector<vector<pair<int,int>>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    ll x, y;
    extgcd(10 % M, M, x, y);
    ll inv10 = ((x % M) + M) % M;
    vector<ll> pw(n + 2), ipw(n + 2);
    pw[0] = 1 % M;
    ipw[0] = 1 % M;
    for (int i = 1; i <= n + 1; i++) {
        pw[i] = pw[i - 1] * 10 % M;
        ipw[i] = ipw[i - 1] * inv10 % M;
    }

    vector<char> removed(n, 0);
    vector<int> par(n, -1), sz(n, 0), dep(n, 0);
    vector<ll> up(n, 0), down(n, 0);
    ll ans = 0;
    vector<int> st;
    st.push_back(0);
    while (!st.empty()) {
        int s = st.back();
        st.pop_back();
        vector<int> order;
        order.push_back(s);
        par[s] = -1;
        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            for (auto &e : g[u]) {
                int w = e.first;
                if (removed[w] || w == par[u]) {
                    continue;
                }
                par[w] = u;
                order.push_back(w);
            }
        }
        for (int u : order) {
            sz[u] = 1;
        }

        for (int i = (int) order.size() - 1; i > 0; i--) {
            sz[par[order[i]]] += sz[order[i]];
        }

        int total = order.size();
        int c = s;
        while (true) {
            bool moved = false;
            for (auto &e : g[c]) {
                int w = e.first;
                if (removed[w] || w == par[c]) {
                    continue;
                }

                if (sz[w] * 2 > total) {
                    c = w;
                    moved = true;
                    break;
                }
            }

            if (!moved) {
                break;
            }
        }
        removed[c] = 1;
        vector<pair<ll,ll>> all;
        all.push_back({0, 0});
        for (auto &e : g[c]) {
            int w = e.first;
            int d = e.second;
            if (removed[w]) {
                continue;
            }
            vector<pair<ll,ll>> sub;
            vector<int> q;
            q.push_back(w);
            par[w] = c;
            dep[w] = 1;
            down[w] = d % M;
            up[w] = d % M;
            for (size_t i = 0; i < q.size(); i++) {
                int u = q[i];
                ll key = (M - down[u]) % M * ipw[dep[u]] % M;
                sub.push_back({up[u], key});
                for (auto &f : g[u]) {
                    int z = f.first;
                    if (removed[z] || z == par[u]) {
                        continue;
                    }
                    par[z] = u;
                    dep[z] = dep[u] + 1;
                    down[z] = (down[u] * 10 + f.second) % M;
                    up[z] = (f.second * pw[dep[u]] + up[u]) % M;
                    q.push_back(z);
                }
            }
            ans -= countPairs(sub);
            for (auto &p : sub) {
                all.push_back(p);
            }
            st.push_back(w);
        }
        ans += countPairs(all);
        ans -= 1;
    }
    printf("%lld\n", ans);
    return 0;
}
