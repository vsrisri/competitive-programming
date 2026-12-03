#include <bits/stdc++.h>
using namespace std;

struct Node {
    int sum, suf;
};

int n, q;
vector<int> sm, sf;
vector<char> lz;

Node comb(const Node &l, const Node &r) {
    return {l.sum + r.sum, max(r.suf, r.sum + l.suf)};
}

void helper(int x, int len) {
    sm[x] = -len;
    sf[x] = -1;
    lz[x] = 1;
}

void push(int x, int l, int r) {
    if (lz[x]) {
        int m = (l + r) / 2;
        helper(2 * x, m - l + 1);
        helper(2 * x + 1, r - m);
        lz[x] = 0;
    }
}

void pull(int x) {
    Node c = comb({sm[2 * x], sf[2 * x]}, {sm[2 * x + 1], sf[2 * x + 1]});
    sm[x] = c.sum;
    sf[x] = c.suf;
}

void build(int x, int l, int r) {
    lz[x] = 0;
    if (l == r) {
        sm[x] = -1;
        sf[x] = -1;
        return;
    }

    int m = (l + r) / 2;
    build(2 * x, l, m);
    build(2 * x + 1, m + 1, r);
    pull(x);
}

void rHelper(int x, int l, int r, int a, int b) {
    if (a > r || b < l) {
        return;
    }
    if (a <= l && r <= b) {
        helper(x, r - l + 1);
        return;
    }

    push(x, l, r);
    int m = (l + r) / 2;
    rHelper(2 * x, l, m, a, b);
    rHelper(2 * x + 1, m + 1, r, a, b);
    pull(x);
}

void pointAdd(int x, int l, int r, int p, int d) {
    if (l == r) {
        sm[x] += d;
        sf[x] = sm[x];
        return;
    }
    push(x, l, r);
    int m = (l + r) / 2;
    if (p <= m) {
        pointAdd(2 * x, l, m, p, d);
    }
    else{
        pointAdd(2 * x + 1, m + 1, r, p, d);
    }
    pull(x);
}

Node queryRange(int x, int l, int r, int a, int b) {
    if (a <= l && r <= b) {
        return {sm[x], sf[x]};
    }
    push(x, l, r);
    int m = (l + r) / 2;
    if (b <= m) {
        return queryRange(2 * x, l, m, a, b);
    }
    if (a > m) {
        return queryRange(2 * x + 1, m + 1, r, a, b);
    }

    return comb(queryRange(2 * x, l, m, a, b), queryRange(2 * x + 1, m + 1, r, a, b));
}

int main() {
    scanf("%d %d", &n, &q);
    vector<int> par(n + 1, 0);
    vector<vector<int>> ch(n + 1);
    for (int i = 2; i <= n; i++) {
        scanf("%d", &par[i]);
        ch[par[i]].push_back(i);
    }

    vector<int> order;
    order.anserve(n);
    order.push_back(1);
    for (size_t i = 0; i < order.size(); i++) {
        for (int w : ch[order[i]]) {
            order.push_back(w);
        }
    }

    vector<int> sz(n + 1, 1), heavy(n + 1, 0);
    for (int i = n - 1; i > 0; i--) {
        sz[par[order[i]]] += sz[order[i]];
    }
    for (int u = 1; u <= n; u++) {
        int best = 0;
        for (int w : ch[u]) {
            if (sz[w] > best) {
                best = sz[w];
                heavy[u] = w;
            }
        }
    }
    vector<int> pos(n + 1), top(n + 1);
    int timer = 0;
    vector<int> st;
    st.push_back(1);
    top[1] = 1;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        pos[u] = timer++;
        for (int w : ch[u]) {
            if (w == heavy[u]) {
                continue;
            }
            top[w] = w;
            st.push_back(w);
        }
        if (heavy[u]) {
            top[heavy[u]] = top[u];
            st.push_back(heavy[u]);
        }
    }
    sm.assign(4 * n + 4, 0);
    sf.assign(4 * n + 4, 0);
    lz.assign(4 * n + 4, 0);
    build(1, 0, n - 1);
    auto pathQuery = [&](int v) {
        Node ans{0, 0};
        bool has = false;
        while (v) {
            int t = top[v];
            Node seg = queryRange(1, 0, n - 1, pos[t], pos[v]);
            ans = has ? comb(seg, ans) : seg;
            has = true;
            v = par[t];
        }
        return ans;
    };

    while (q--) {
        int t, v;
        scanf("%d %d", &t, &v);
        if (t == 1) {
            pointAdd(1, 0, n - 1, pos[v], 1);
        } else if (t == 2) {
            rHelper(1, 0, n - 1, pos[v], pos[v] + sz[v] - 1);
            Node r = pathQuery(v);
            if (r.suf >= 0) {
                pointAdd(1, 0, n - 1, pos[v], -(r.suf + 1));
            }
        } else {
            Node r = pathQuery(v);
            puts(r.suf >= 0 ? "black" : "white");
        }
    }
    return 0;
}
