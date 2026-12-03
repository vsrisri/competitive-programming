#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> radj(n + 1);
    vector<int> outdeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        radj[b].push_back(a);
        outdeg[a]++;
    }

    priority_queue<int> pq;
    for (int v = 1; v <= n; v++) {
        if (outdeg[v] == 0) {
            pq.push(v);
        }
    }

    vector<int> ans;
    ans.reserve(n);
    while (!pq.empty()) {
        int v = pq.top();
        pq.pop();
        ans.push_back(v);
        for (int a : radj[v]) {
            outdeg[a]--;
            if (outdeg[a] == 0) {
                pq.push(a);
            }
        }
    }

    reverse(ans.begin(), ans.end());
    for (int i = 0; i < n; i++) {
        printf("%d%c", ans[i], i + 1 == n ? '\n' : ' ');
    }

    return 0;
}
