#include <bits/stdc++.h>
using namespace std;

int find(vector<int> &p, int x) {
    while (p[x] != x) {
        p[x] = p[p[x]];
        x = p[x];
    }
    return x;
}

int main() {
    int n, a, b;
    scanf("%d %d %d", &n, &a, &b);
    vector<int> p(n);
    unordered_map<int, int> pos;
    pos.reserve(n * 2);
    for (int i = 0; i < n; i++) {
        scanf("%d", &p[i]);
        pos[p[i]] = i;
    }

    vector<int> par(n + 2);
    for (int i = 0; i < n + 2; i++) {
        par[i] = i;
    }

    int A = n;
    int B = n + 1;
    for (int i = 0; i < n; i++) {
        auto ia = pos.find(a - p[i]);
        if (ia != pos.end()) {
            par[find(par, i)] = find(par, ia->second);
        } else {
            par[find(par, i)] = find(par, B);
        }

        auto ib = pos.find(b - p[i]);
        if (ib != pos.end()) {
            par[find(par, i)] = find(par, ib->second);
        } else {
            par[find(par, i)] = find(par, A);
        }
    }

    if (find(par, A) == find(par, B)) {
        puts("NO");
        return 0;
    }

    puts("YES");
    int rb = find(par, B);
    for (int i = 0; i < n; i++) {
        printf("%d%c", find(par, i) == rb ? 1 : 0, i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
