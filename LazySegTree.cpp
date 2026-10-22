#include <bits/stdc++.h>
#define ll long long
#define int ll
using namespace std;

struct Node {
    long long sum;
    long long lazy;
    bool is_lazy;
 
    Node() : sum(0), lazy(0), is_lazy(0){}
    Node(int x) : sum(x), lazy(0), is_lazy(0){}
 
    void update(int val, int lx, int rx) {
        sum += val * (rx - lx);
        lazy += val;
        is_lazy = 1;
    }
};
 
struct LazySegTree {
    int tree_size;
    vector<Node> SegData;
 
    LazySegTree(int n) {
        tree_size = 1;
        while (tree_size < n) tree_size <<= 1;
        SegData.assign(2 * tree_size, Node());
    }
 
    Node merge(const Node &lf, const Node &ri) {
        Node ans = Node();
        ans.sum = lf.sum + ri.sum;
        return ans;
    }
 
    void build(const vector<int> & arr, int node, int lx, int rx) {
        if(rx - lx == 1) {
            if(lx < arr.size())
                SegData[node] = Node(arr[lx]);
            return;
        }
 
        int mid = (lx + rx) >> 1;
        build(arr, 2 * node + 1, lx, mid);
        build(arr, 2 * node + 2, mid, rx);
 
        SegData[node] = merge(SegData[2 * node + 1], SegData[2 * node + 2]);
    }
    void build(const vector<int> & arr) {
        build(arr, 0, 0, tree_size);
    }
 
    void propagate(int node, int lx, int rx) {
        if(rx - lx == 1 || SegData[node].is_lazy == 0)
            return;
 
        int mid = (lx + rx) >> 1;
        SegData[2 * node + 1].update(SegData[node].lazy, lx, mid);
        SegData[2 * node + 2].update(SegData[node].lazy, mid, rx);
 
        SegData[node].lazy = 0;
        SegData[node].is_lazy = 0;
    }
    void update(int l, int r, int val, int node, int lx, int rx) {
        propagate(node, lx, rx);
        if(lx >= r || rx <= l)
            return;
        if(lx >= l && rx <= r) {
            SegData[node].update(val, lx, rx);
            return;
        }
 
        int mid = (lx + rx) >> 1;
        update(l, r, val, 2 * node + 1, lx, mid);
        update(l, r, val, 2 * node + 2, mid, rx);
        SegData[node] = merge(SegData[2 * node + 1], SegData[2 * node + 2]);
    }
    void update(int l, int r, int val) {
        update(l, r, val, 0, 0, tree_size);
    }
 
    Node get_range(int l, int r, int node, int lx, int rx) {
        propagate(node, lx, rx);
        if(lx >= r || rx <= l)
            return Node();
        if(lx >= l && rx <= r)
            return SegData[node];
 
        int mid = (lx + rx) >> 1;
        Node lf = get_range(l, r, 2 * node + 1, lx, mid);
        Node ri = get_range(l, r, 2 * node + 2, mid, rx);
 
        return merge(lf, ri);
    }
 
    long long get_range(int l, int r) {
        return get_range(l, r, 0, 0, tree_size).sum;
    }
};