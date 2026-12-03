#include <bits/stdc++.h>
using namespace std;

int n, m, q;
vector<int> bit;
void add(int i, int v) {
    for (; i <= n + 1; i += i & -i) bit[i] += v;
}

void rangeAdd(int l, int r, int v) {
    add(l, v);
    add(r + 1, -v);
}

int query(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    scanf("%d %d %d", &n, &m, &q);
    vector<int> ea(n - 1), eb(n - 1);
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; i++) {
        scanf("%d %d", &ea[i], &eb[i]);
        g[ea[i]].push_back(eb[i]);
        g[eb[i]].push_back(ea[i]);
    }

    const int LOG = 17;
    vector<vector<int>> up(LOG + 1, vector<int>(n + 1, 1));
    vector<int> par(n + 1, 0), tin(n + 1, 0), sz(n + 1, 1), order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    par[1] = 1;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        tin[u] = order.size() + 1;
        order.push_back(u);
        for (int w : g[u]) {
            if (w == par[u]) {
                continue;
            }
            par[w] = u;
            st.push_back(w);
        }
    }

    for (int i = n - 1; i > 0; i--) {
        sz[par[order[i]]] += sz[order[i]];
    }

    for (int v = 1; v <= n; v++) {
        up[0][v] = par[v];
    }

    for (int k = 1; k <= LOG; k++) {
        for (int v = 1; v <= n; v++) {
            up[k][v] = up[k - 1][up[k - 1][v]];
        }
    }

    bit.assign(n + 3, 0);
    vector<int> child(n - 1), state(n - 1, 1);
    for (int i = 0; i < n - 1; i++) {
        child[i] = (par[eb[i]] == ea[i] && eb[i] != 1) ? eb[i] : ea[i];
    }

    vector<long long> cnt(n + 1, 1), info(n + 1, 0);
    auto find = [&](int v) {
        int d = query(tin[v]);
        for (int k = LOG; k >= 0; k--) {
            int u = up[k][v];
            if (query(tin[u]) == d) v = u;
        }
        return v;
    };

    for (int i = 0; i < m; i++) {
        int e;
        scanf("%d", &e);
        e--;
        int c = child[e];
        int p = par[c];
        int t = find(p);
        if (state[e]) {
            state[e] = 0;
            cnt[c] = cnt[t];
            info[c] = cnt[t];
            rangeAdd(tin[c], tin[c] + sz[c] - 1, 1);
        } else {
            state[e] = 1;
            rangeAdd(tin[c], tin[c] + sz[c] - 1, -1);
            cnt[t] += cnt[c] - info[c];
        }
    }

    for (int i = 0; i < q; i++) {
        int y;
        scanf("%d", &y);
        printf("%lld\n", cnt[find(y)]);
    }
    return 0;
}
