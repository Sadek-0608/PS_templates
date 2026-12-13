#include <bits/stdc++.h>
#define all(name) name.begin(),name.end()

using namespace std;

struct DSU {
    vector<int> parent, sz;
    vector<int> head, tail, next;
    int cc;

    DSU(int n) {
        cc = n;
        parent.assign(n + 1, 0);
        sz.assign(n + 1, 0);
        head.assign(n + 1, 0);
        tail.assign(n + 1, 0);
        next.assign(n + 1, -1);

        for (int i = 1; i <= n; ++i) {
            sz[i] = 1;
            parent[i] = i;
            head[i] = i;
            tail[i] = i;
        }
    }

    int get_leader(int u) {
        if(parent[u] == u)
            return u;
        return parent[u] = get_leader(parent[u]);
    }

    bool is_connected(int u, int v) {
        u = get_leader(u);
        v = get_leader(v);
        return u == v;
    }

    int get_size(int u) {
        u = get_leader(u);
        return sz[u];
    }

    vector<int> get_comp(int u) {
        u = get_leader(u);
        vector<int> nodes;
        nodes.reserve(sz[u]);
        for (int i = head[u]; i != -1 ; i = next[i]) {
            nodes.push_back(i);
        }
        return nodes;
    }

    bool merge(int u, int v) {
        u = get_leader(u);
        v = get_leader(v);

        if(u == v) return 0;

        if(sz[u] < sz[v])
            swap(u, v);

        parent[v] = u;
        sz[u] += sz[v];
        --cc;

        next[tail[u]] = head[v];
        tail[u] = tail[v];

        return 1;
    }
};


int MST(int n, vector<array<int,3>> &edges) {
    sort(all(edges));

    int ans = 0;
    DSU dsu(n);
    for (auto [w,u,v] : edges) {
        if (dsu.merge(u, v)) ans += w;
    }
    return ans;
}