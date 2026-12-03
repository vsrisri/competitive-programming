#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> tp(m), x(m), y(m);
        vector<vector<int>> adj(n + 1);
        vector<int> indeg(n + 1, 0);
        for (int i = 0; i < m; i++) {
            scanf("%d %d %d", &tp[i], &x[i], &y[i]);
            if (tp[i] == 1) {
                adj[x[i]].push_back(y[i]);
                indeg[y[i]]++;
            }
        }
        vector<int> order;
        order.reserve(n);
        for (int v = 1; v <= n; v++) {
            if (indeg[v] == 0) {
                order.push_back(v);
            }
        }

        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            for (int w : adj[u]) {
                indeg[w]--;
                if (indeg[w] == 0) {
                    order.push_back(w);
                }
            }
        }
        if ((int) order.size() < n) {
            puts("NO");
            continue;
        }

        vector<int> pos(n + 1);
        for (int i = 0; i < n; i++) {
            pos[order[i]] = i;
        }

        puts("YES");
        for (int i = 0; i < m; i++) {
            if (tp[i] == 1 || pos[x[i]] < pos[y[i]]) {
                printf("%d %d\n", x[i], y[i]);
            } else {
                printf("%d %d\n", y[i], x[i]);
            }
        }
    }

    return 0;
}
