#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<pair<int,int>> d(m);
    for (auto &p : d) {
        scanf("%d %d", &p.first, &p.second);
        if (p.first > p.second) {
            swap(p.first, p.second);
        }
    }
    sort(d.begin(), d.end(), [](const pair<int,int>& x, const pair<int,int>& y) {
        return x.second - x.first < y.second - y.first;
    });

    int k = m + 1;
    vector<int> next(n + 2), reg(n + 2, -1);
    for (int i = 1; i <= n; i++) {
        next[i] = i + 1;
    }

    vector<vector<int>> verts(k);
    vector<vector<int>> g(k);
    for (int i = 0; i < m; i++) {
        int a = d[i].first, b = d[i].second;
        int v = a;
        while (v != b) {
            verts[i].push_back(v);
            if (reg[v] != -1) {
                g[i].push_back(reg[v]);
                g[reg[v]].push_back(i);
            }
            v = next[v];
        }
        verts[i].push_back(b);
        next[a] = b;
        reg[a] = i;
    }
    {
        int id = m;
        int v = 1;
        while (v != n) {
            verts[id].push_back(v);
            if (reg[v] != -1) {
                g[id].push_back(reg[v]);
                g[reg[v]].push_back(id);
            }
            v = next[v];
        }
        verts[id].push_back(n);
    }

    for (auto &x : verts) {
        sort(x.rbegin(), x.rend());
    }

    vector<int> ord(k);}
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) {
        return verts[x] < verts[y];
    });

    vector<int> color(k, 0), par(k, -1), sz(k, 0);
    vector<char> removed(k, 0);
    vector<pair<int,int>> st;
    st.push_back({0, 1});
    while (!st.empty()) {
        auto [s, lvl] = st.back();
        st.pop_back();
        vector<int> order;
        order.push_back(s);
        par[s] = -1;
        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            for (int w : g[u]) {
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
            for (int w : g[c]) {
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
        color[c] = lvl;
        removed[c] = 1;
        for (int w : g[c]) {
            if (!removed[w]) {
                st.push_back({w, lvl + 1});
            }
        }
    }
    for (int i = 0; i < k; i++) {
        printf("%d%c", color[ord[i]], i + 1 == k ? '\n' : ' ');
    }
    return 0;
}
