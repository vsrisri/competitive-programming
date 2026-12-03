#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<int>> g;
vector<int> d, wt, dist_, par_, sz_;
vector<char> removed;
vector<long long> ans;

void process(const vector<int> &lArr, int sign) {
    int mx = 0;
    for (int a : lArr) {
        mx = max(mx, dist_[a]);
    }
    int L = mx + 1;
    vector<long long> cnt(L + 1, 0);
    for (int a : lArr) {
        int k = max(0, d[a] - dist_[a]);
        if (k <= L) {
            cnt[k] += wt[a];
        }
    }
    for (int i = 1; i <= L; i++) {
        cnt[i] += cnt[i - 1];
    }
    for (int r : lArr) {
        ans[r] += sign * cnt[min(dist_[r], L)];
    }
}

int main() {
    freopen("atlarge.in", "r", stdin);
    freopen("atlarge.out", "w", stdout);
    scanf("%d", &n);
    g.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }

    d.assign(n + 1, -1);
    wt.assign(n + 1, 0);
    dist_.assign(n + 1, 0);
    par_.assign(n + 1, 0);
    sz_.assign(n + 1, 0);
    removed.assign(n + 1, 0);
    ans.assign(n + 1, 0);
    {
        vector<int> q;
        for (int v = 1; v <= n; v++) {
            wt[v] = 2 - (int) g[v].size();
            if (g[v].size() == 1) {
                d[v] = 0;
                q.push_back(v);
            }
        }
        for (size_t i = 0; i < q.size(); i++) {
            int u = q[i];
            for (int w : g[u])
                if (d[w] < 0) {
                    d[w] = d[u] + 1;
                    q.push_back(w);
                }
        }
    }

    vector<int> st;
    st.push_back(1);
    while (!st.empty()) {
        int s = st.back();
        st.pop_back();
        vector<int> order;
        order.push_back(s);
        par_[s] = 0;
        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            for (int w : g[u]) {
                if (removed[w] || w == par_[u]) {
                    continue;
                }
                par_[w] = u;
                order.push_back(w);
            }
        }
        for (int u : order) {
            sz_[u] = 1;
        }
        for (int i = (int) order.size() - 1; i > 0; i--) {
            sz_[par_[order[i]]] += sz_[order[i]];
        }

        int total = order.size();
        int c = s;
        while (true) {
            bool moved = false;
            for (int w : g[c]) {
                if (removed[w] || w == par_[c]) {
                    continue;
                }

                if (sz_[w] * 2 > total) {
                    c = w;
                    moved = true;
                    break;
                }
            }
            if (!moved) {
                break;
            }
        }
        vector<int> all;
        all.push_back(c);
        dist_[c] = 0;
        vector<vector<int>> groups;
        for (int w : g[c]) {
            if (removed[w]) {
                continue;
            }
            vector<int> lArr;
            lArr.push_back(w);
            par_[w] = c;
            dist_[w] = 1;
            for (size_t i = 0; i < lArr.size(); i++) {
                int u = lArr[i];
                for (int z : g[u]) {
                    if (removed[z] || z == par_[u]) {
                        continue;
                    }
                    par_[z] = u;
                    dist_[z] = dist_[u] + 1;
                    lArr.push_back(z);
                }
            }

            for (int u : lArr) {
                all.push_back(u);
            }
            groups.push_back(lArr);
        }

        process(all, 1);
        for (auto &lArr : groups) {
            process(lArr, -1);
        }
        removed[c] = 1;
        for (int w : g[c]) {
            if (!removed[w]) i{
                st.push_back(w);
            }
        }
    }

    for (int v = 1; v <= n; v++) {
        if (g[v].size() == 1) {
            printf("1\n");
        }
        else {
            printf("%lld\n", ans[v]);
        }
    }
    
    return 0;
}
