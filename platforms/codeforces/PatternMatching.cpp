#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<int> idx(531441, -1);
    vector<string> pat(n);
    for (int i = 0; i < n; i++) {
        char temp[8];
        scanf("%s", temp);
        pat[i] = temp;
        int code = 0;
        for (int j = 0; j < k; j++) {
            int val = temp[j] == '_' ? 26 : temp[j] - 'a';
            code = code * 27 + val;
        }
        idx[code] = i;
    }

    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0);
    bool isPos = true;
    for (int q = 0; q < m; q++) {
        char temp[8];
        int mt;
        scanf("%s %d", temp, &mt);
        mt--;
        for (int j = 0; j < k; j++) {
            if (pat[mt][j] != '_' && pat[mt][j] != temp[j]) {
                isPos = false;
            }
        }

        if (!isPos) {
            continue;
        }

        for (int mask = 0; mask < (1 << k); mask++) {
            int code = 0;
            for (int j = 0; j < k; j++) {
                int val = (mask >> j & 1) ? 26 : temp[j] - 'a';
                code = code * 27 + val;
            }

            int p = idx[code];
            if (p != -1 && p != mt) {
                adj[mt].push_back(p);
                indeg[p]++;
            }
        }
    }
    if (!isPos) {
        puts("NO");
        return 0;
    }

    vector<int> order;
    order.reserve(n);
    for (int v = 0; v < n; v++) {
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
        return 0;
    }

    puts("YES");
    for (int i = 0; i < n; i++) {
        printf("%d ", order[i] + 1);
    }

    printf("\n");
    return 0;
}
