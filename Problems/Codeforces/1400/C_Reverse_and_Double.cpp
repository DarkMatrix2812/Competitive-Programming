/*
 * ██████╗  █████╗ ██████╗ ██╗  ██╗███╗   ███╗ █████╗ ████████╗██████╗ ██╗██╗  ██╗
 * ██╔══██╗██╔══██╗██╔══██╗██║ ██╔╝████╗ ████║██╔══██╗╚══██╔══╝██╔══██╗██║╚██╗██╔╝
 * ██║  ██║███████║██████╔╝█████╔╝ ██╔████╔██║███████║   ██║   ██████╔╝██║ ╚███╔╝ 
 * ██║  ██║██╔══██║██╔══██╗██╔═██╗ ██║╚██╔╝██║██╔══██║   ██║   ██╔══██╗██║ ██╔██╗ 
 * ██████╔╝██║  ██║██║  ██║██║  ██╗██║ ╚═╝ ██║██║  ██║   ██║   ██║  ██║██║██╔╝ ██╗
 * ╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝     ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝╚═╝  ╚═╝
 */
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#define int long long
using namespace std;
#define MOD 1000000007
#define MOD2 998244353

// --- MATH ---
vector<int> fact, invfact;
int binExp(int base, int exp, int M) 
{
    int result = 1;
    while (exp > 0) 
    {
        if (exp % 2 == 1) result = (result * base) % M;
        base = (base * base) % M;
        exp /= 2;
    }
    return result;
}
void build_fact(int N, int M) 
{
    fact = vector<int>(N + 1, 0);
    invfact = vector<int>(N + 1, 0);
    fact[0] = 1;
    for (int i = 1; i <= N; i++)
    {
        fact[i] = fact[i - 1] * i % M;
    }
    invfact[N] = binExp(fact[N], M - 2, M);
    for (int i = N - 1; i >= 0; i--)
    {
        invfact[i] = invfact[i + 1] * (i + 1) % M;
    }
}
int nCr(int n, int r, int M) 
{
    if (r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % M * invfact[n - r] % M;
}
int nPr(int n, int r, int M) 
{
    if (r < 0 || r > n) return 0;
    return fact[n] * invfact[n - r] % M;
}
int modinv(int a, int M) 
{
    int b = M, u = 1, v = 0;
    while (b) 
    {
        int t = a / b;
        a -= t * b; swap(a, b);
        u -= t * v; swap(u, v);
    }
    if (a != 1) return -1;
    u %= M;
    if (u < 0) u += M;
    return u;
}
int getPhi(int n) 
{
    int result = n;
    for (int i = 2; i * i <= n; i++) 
    {
        if (n % i == 0) 
        {
            while (n % i == 0)
                n /= i;
            result -= result / i;
        }
    }
    if (n > 1) result -= result / n;
    return result;
}
vector<int> phi_arr;
void buildPhi(int N) 
{
    phi_arr.resize(N + 1);
    for (int i = 0; i <= N; i++) 
    {
        phi_arr[i] = i;
    }
    for (int i = 2; i <= N; i++) 
    {
        if (phi_arr[i] == i) 
        {
            // i is a prime number
            for (int j = i; j <= N; j += i)
            {
                phi_arr[j] -= phi_arr[j] / i;
            }
        }
    }
}
vector<bool> sieve(int n) 
{
    vector<bool> prime(n + 1, true);
    prime[0] = prime[1] = false;
    for (int p = 2; p * p <= n; ++p) 
    {
        if (prime[p] == true) 
        {
            for (int i = p * p; i <= n; i += p)
                prime[i] = false;
        }
    }
    return prime;
}
int getRoot(int x, int y) //y-th root of x
{
    int l = 0, h = x, ans = 0;
    while (l <= h) 
    {
        int m = l + (h - l) / 2;
        __int128 cur = 1;
        bool ok = true;
        for (int i = 0; i < y; i ++) 
        {
            cur *= m;
            if (cur > x) 
            {
                ok = false;
                break;
            }
        }
        if (ok) 
        {
            ans = m;
            l = m + 1;
        } 
        else 
        {
            h = m - 1;
        }
    }
    return ans;
}
bool isPerfectSquare(int n) 
{
    if (n < 0) return false;
    int r = getRoot(n, 2);
    return r * r == n;
}
vector<int> factors(int n) 
{
    vector<int> f;
    for (int i = 1; i * i <= n; i++) 
    {
        if (n % i == 0) 
        {
            f.push_back(i);
            if (i != n / i)
                f.push_back(n / i);
        }
    }
    return f; 
}
vector<int> spf;
void buildSPF(int N)
{
    spf.resize(N + 1);
    for (int i = 0; i <= N; i++)
    {
        spf[i] = i;
    }
    for (int i = 2; i * i <= N; i++)
    {
        if (spf[i] == i)
        {
            for (int j = i * i; j <= N; j += i)
            {
                if (spf[j] == j)
                {
                    spf[j] = i;
                }
            }
        }
    }
}
vector<int> primeFactors(int n)
{
    vector<int> pf;
    while (n > 1)
    {
        int p = spf[n];
        pf.push_back(p);
        while (n % p == 0)
        {
            n /= p;
        }
    }
    return pf;
}
vector<int> prefixArr(vector<int>& arr) 
{
    int n = arr.size();
    vector<int> pref(n + 1, 0);
    for (int i = 1; i <= n; i ++) 
    {
        pref[i] = pref[i - 1] + arr[i - 1];
    }
    return pref;
}
vector<int> suffixArr(const vector<int>& arr) 
{
    int n = arr.size();
    vector<int> suff(n + 1, 0);
    for (int i = 1; i <= n; i ++) 
    {
        suff[i] = suff[i - 1] + arr[n - i];
    }
    return suff;
}
int gcd(int a, int b)
{
    return (!b ? a : gcd(b, a % b));
}
int lcm(int a, int b)
{
    return a / gcd(a, b) * b;
}

// --- GRAPHS ---
vector<vector<int>> adj;
vector<int> d, p;
vector<bool> vis;
vector<int> subtree_sz;
// d.assign(n + 1, -1);
// p.assign(n + 1, -1);
// vis.assign(n + 1, false);
// subtree_sz.assign(n + 1, false);
void bfs(int s)
{
    queue<int> q;
    vector<int> order;    
    q.push(s);
    vis[s] = true;
    d[s] = 0;
    p[s] = -1;
    while(!q.empty())
    {
        int v = q.front();
        q.pop();
        order.push_back(v);
        subtree_sz[v] = 1;    
        for(int u : adj[v])
        {
            if (!vis[u])
            {
                vis[u] = true;
                d[u] = d[v] + 1;
                p[u] = v;
                q.push(u);
            }
        }
    }
    for(int i = order.size() - 1; i > 0; i --)
    {
        int v = order[i];
        subtree_sz[p[v]] += subtree_sz[v];
    }
}
vector<int> color, tin, tout;
int timer;
// color.assign(n + 1, 0);
// tin.assign(n + 1, -1);
// tout.assign(n + 1, -1);
void iterative_dfs(int root)
{
    timer = 0;
    stack<pair<int,int>> st;
    st.push({root, 0}); // 0 = enter, 1 = exit
    while (!st.empty())
    {
        auto [v, state] = st.top();
        st.pop();
        if (state == 0)
        {
            tin[v] = timer++;
            color[v] = 1;
            st.push({v, 1});
            for (int i = (int)adj[v].size() - 1; i >= 0; i--)
            {
                int u = adj[v][i];
                if (color[u] == 0) st.push({u, 0});
            }
        }
        else
        {
            color[v] = 2;
            tout[v] = timer++;
        }
    }
}
void recursive_dfs(int v)
{
    vis[v] = 1;
    for (int u : adj[v])
    {
        if (vis[u]) continue;
        recursive_dfs(u);
    }
}
vector<int> in_deg;
vector<int> topo;
// in_deg.assign(n + 1, 0);
void topological_sort(int n) 
{
    for (int u = 1; u <= n; u++) 
    {
        for (int v : adj[u]) 
        {
            in_deg[v]++;
        }
    }
    queue<int> q; // Swap to priority_queue<int, vector<int>, greater<int>> for lexicographically smallest order
    for (int i = 1; i <= n; i++) 
    {
        if (in_deg[i] == 0) 
        {
            q.push(i);
        }
    }
    while (!q.empty()) 
    {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (int v : adj[u]) 
        {
            in_deg[v]--;
            if (in_deg[v] == 0) 
            {
                q.push(v);
            }
        }
    }
    // if (topo.size() < n) to check if topo sort is even possible (can also be used for cycle detection)
}
vector<vector<pair<int,int>>> adjd;
vector<int> dist;
// dist.assign(n + 1, LLONG_MAX);
void dijkstra(int s)
{
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while(!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();
        if(d != dist[u]) continue;
        for(auto [v, w] : adjd[u])
        {
            if(dist[v] > d + w)
            {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
}
// dist.assign(n + 1, LLONG_MAX);
// p.assign(n + 1, -1);
void bfs01(int s) // basically dijkstra but optimized because we have weights only as 0-1
{
    deque<int> q;
    dist[s] = 0;
    q.push_front(s);
    while(!q.empty())
    {
        int v = q.front();
        q.pop_front();
        for(auto [u, w] : adjd[v])
        {
            if(dist[v] + w < dist[u])
            {
                dist[u] = dist[v] + w;
                p[u] = v;
                if(w == 1)
                {
                    q.push_back(u);
                }
                else
                {
                    q.push_front(u);
                }
            }
        }
    }
}
vector<vector<pair<int,int>>> adjbf;
vector<int> bellman_dist;
// adjbf.assign(n + 1, {});
// bellman_dist.assign(n + 1, LLONG_MAX);
void bellmanFord(int n, int s)
{
    bellman_dist.assign(n + 1, LLONG_MAX);
    bellman_dist[s] = 0;
    for (int i = 1; i <= n - 1; i++)
    {
        for(int u = 1; u <= n; u++)
        {
            if (bellman_dist[u] == LLONG_MAX) continue;
            for (auto [v, w] : adjbf[u])
            {
                if (bellman_dist[v] > bellman_dist[u] + w)
                {
                    bellman_dist[v] = bellman_dist[u] + w;
                }
            }
        }
    }
}
// for (int u = 1; u <= n; u++)
// {
//     if (bellman_dist[u] == LLONG_MAX) continue;
//     for (auto [v, w] : adjbf[u])
//     {
//         if (bellman_dist[v] > bellman_dist[u] + w)
//         {
//             // Negative cycle detected.
//             // Handle according to the problem.
//         }
//     }
// }
vector<int> side;
//side.assign(n + 1, -1);
bool bipartite(int n)
{
    bool is_bipartite = true;
    queue<int> q;
    for (int st = 1; st <= n; ++st)
    {
        if (side[st] == -1) 
        {
            q.push(st);
            side[st] = 0;
            while (!q.empty()) 
            {
                int v = q.front();
                q.pop();
                for (int u : adj[v]) 
                {
                    if (side[u] == -1) 
                    {
                        side[u] = side[v] ^ 1;
                        q.push(u);
                    } 
                    else 
                    {
                        is_bipartite &= side[u] != side[v];
                    }
                }
            }
        }
    }
    return is_bipartite;
}
vector<int> scc_stk;  
vector<int> scc_root;
vector<int> scc_in; 
vector<int> scc_low; 
vector<vector<int>> scc_comps;
vector<vector<int>> scc_adj;  
int scc_timer;
// scc_root.assign(n + 1, -1);
// scc_in.assign(n + 1, -1);
// scc_low.assign(n + 1, -1);
// scc_adj.assign(n + 1, {});
void scc_dfs(int u)
{
    scc_low[u] = scc_in[u] = scc_timer++;
    scc_stk.push_back(u);
    for (int v : adj[u])
    {
        if (scc_in[v] == -1) // tree edge
        {
            scc_dfs(v);
            scc_low[u] = min(scc_low[u], scc_low[v]);
        }
        else if (scc_root[v] == -1) // back/cross/forward edge to an unclaimed vertex
        {
            scc_low[u] = min(scc_low[u], scc_in[v]);
        }
    }
    if (scc_low[u] == scc_in[u]) // u is a root
    {
        scc_comps.push_back({u});
        while (true)
        {
            int v = scc_stk.back();
            scc_stk.pop_back();
            scc_root[v] = u;
            if (v == u) break;
            scc_comps.back().push_back(v);
        }
    }
}
void tarjan(int n)
{
    scc_stk.clear();
    scc_comps.clear();
    scc_timer = 0;
    for (int u = 1; u <= n; u ++)
    {
        if (scc_in[u] == -1) scc_dfs(u);
    }
    for (int u = 1; u <= n; u ++)
    {
        for (int v : adj[u])
        {
            if (scc_root[u] != scc_root[v]) scc_adj[scc_root[u]].push_back(scc_root[v]);
        }
    }
}

vector<int> mst_parent;
vector<bool> in_tree;
int mst_cost;
bool mst_connected;
// mst_parent.assign(n + 1, -1);
// in_tree.assign(n + 1, false);
void prim(int n)
{
    mst_cost = 0;
    mst_connected = false;
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    pq.push({0, {1, -1}}); // {weight, {vertex, parent}}
    int taken = 0;
    while (!pq.empty())
    {
        auto [w, info] = pq.top();
        pq.pop();
        auto [v, from] = info;
        if (in_tree[v]) continue;
        in_tree[v] = true;
        mst_parent[v] = from;
        mst_cost += w;
        taken++;
        for (auto [u, weight] : adjd[v])
        {
            if (!in_tree[u])
            {
                pq.push({weight, {u, v}});
            }
        }
    }
    mst_connected = (taken == n);
}

// --- DSU ---
vector<int> parent;
vector<int> sz; 
void make_set(int v) 
{
    parent[v] = v;
    sz[v] = 1;
}
int find_set(int v) 
{
    if (v == parent[v]) return v;
    return parent[v] = find_set(parent[v]);
}
void union_sets(int a, int b) 
{
    a = find_set(a);
    b = find_set(b);
    if (a != b) 
    {
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }
}

// --- FENWICK TREE (BIT) ---
int bit_n;
vector<int> bit_arr;
// bit_n = n;
// bit_arr.assign(bit_n + 1, 0);
void fenwick_update(int i, int val) 
{
    for (; i <= bit_n; i += i & -i) bit_arr[i] += val;
}
int fenwick_query(int i) 
{
    int sum = 0;
    for (; i > 0; i -= i & -i) sum += bit_arr[i];
    return sum;
}

// --- SEGMENT TREE ---
int seg_n;
vector<int> t, lazy;
// seg_n = n;
// t.assign(seg_n + 1, 0);
// lazy.assign(seg_n + 1, 0);
void build(int v, int tl, int tr, const vector<int>& a) 
{
    if (tl == tr) 
    {
        t[v] = a[tl];
    } 
    else 
    {
        int tm = (tl + tr) / 2;
        build(v * 2, tl, tm, a);
        build(v * 2 + 1, tm + 1, tr, a);
        t[v] = t[v * 2] + t[v * 2 + 1];
    }
}
void push(int v, int tl, int tr) 
{
    if (lazy[v]) 
    {
        int tm = (tl + tr) / 2;
        t[v * 2] += lazy[v] * (tm - tl + 1);
        lazy[v * 2] += lazy[v];
        t[v * 2 + 1] += lazy[v] * (tr - tm);
        lazy[v * 2 + 1] += lazy[v];
        lazy[v] = 0;
    }
}
void update(int v, int tl, int tr, int l, int r, int addend) 
{
    if (l > r) 
        return;
    if (l == tl && r == tr) 
    {
        t[v] += addend * (tr - tl + 1);
        lazy[v] += addend;
    } 
    else 
    {
        push(v, tl, tr);
        int tm = (tl + tr) / 2;
        update(v * 2, tl, tm, l, min(r, tm), addend);
        update(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r, addend);
        t[v] = t[v * 2] + t[v * 2 + 1];
    }
}
int seg_sum(int v, int tl, int tr, int l, int r) 
{
    if (l > r)  return 0;
    if (l == tl && r == tr) 
    {
        return t[v];
    }
    push(v, tl, tr);
    int tm = (tl + tr) / 2;
    return seg_sum(v * 2, tl, tm, l, min(r, tm)) + seg_sum(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r);
}
void buildSegTree(const vector<int>& a) 
{
    seg_n = a.size();
    t.assign(4 * seg_n, 0);
    lazy.assign(4 * seg_n, 0);
    if (seg_n > 0) build(1, 0, seg_n - 1, a);
}
void seg_add(int l, int r, int val) 
{
    if (seg_n > 0) update(1, 0, seg_n - 1, l, r, val);
}
int query_sum(int l, int r) 
{
    if (seg_n == 0) return 0;
    return seg_sum(1, 0, seg_n - 1, l, r);
}

// --- MATRIX OPERATIONS ---
vector<vector<int>> identityMatrix(int n) 
{
    vector<vector<int>> I(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) I[i][i] = 1;
    return I;
}
vector<vector<int>> matrixMultiply(vector<vector<int>> &A, vector<vector<int>> &B) 
{
    int n = A.size(), m = B[0].size(), K = A[0].size();
    vector<vector<int>> product(n, vector<int>(m, 0));
    for (int i = 0; i < n; i++) 
    {
        for (int k = 0; k < K; k++) 
        {
            if (A[i][k] == 0) continue;
            for (int j = 0; j < m; j++) 
            {
                product[i][j] = (product[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return product;
}
vector<vector<int>> matrixExp(vector<vector<int>> base, int exp) 
{
    vector<vector<int>> result = identityMatrix(base.size());
    while (exp > 0) 
    {
        if (exp & 1) result = matrixMultiply(result, base);
        base = matrixMultiply(base, base);
        exp >>= 1;
    }
    return result;
}

// --- STRING OPERATIONS ---
vector<int> prefix_function(string s) 
{
    int n = s.length();
    vector<int> pi(n, 0); 
    for (int i = 1; i < n; i++) 
    {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j])
        {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}
vector<int> kmp(string substr, string parent) 
{
    vector<int> matches;
    if (substr.empty() || parent.empty() || substr.length() > parent.length()) return matches;
    vector<int> pi = prefix_function(substr);
    int j = 0;
    for (int i = 0; i < parent.length(); i++) 
    {
        while (j > 0 && parent[i] != substr[j]) 
        {
            j = pi[j - 1];
        }
        if (parent[i] == substr[j]) j++;
        if (j == substr.length()) 
        {
            matches.push_back(i - j + 1);
            j = pi[j - 1]; 
        }
    }
    return matches;
}
vector<int> manacher(string s) 
{
    if (s.empty()) return {};    
    string t = "^";
    for (char c : s) 
    {
        t += "#";
        t += c;
    }
    t += "#$";
    int n = t.length();
    vector<int> p(n, 0); 
    int C = 0, R = 0;
    for (int i = 1; i < n - 1; i++) 
    {
        int i_mirror = 2 * C - i;
        if (R > i) 
        {
            p[i] = min(R - i, p[i_mirror]);
        }        
        while (t[i + 1 + p[i]] == t[i - 1 - p[i]]) 
        {
            p[i]++;
        }        
        if (i + p[i] > R) 
        {
            C = i;
            R = i + p[i];
        }
    }
    return p;
}

// --- SPARSE TABLE ---
int st_n, max_log;
vector<vector<int>> st_min, st_max;
vector<int> log_table;
void buildSparseTable(vector<int>& a) 
{
    st_n = a.size();
    log_table.assign(st_n + 1, 0);
    for (int i = 2; i <= st_n; i++) log_table[i] = log_table[i / 2] + 1;
    max_log = log_table[st_n] + 1; 
    st_min.assign(st_n, vector<int>(max_log));
    st_max.assign(st_n, vector<int>(max_log));
    for (int i = 0; i < st_n; i++) 
    {
        st_min[i][0] = a[i];
        st_max[i][0] = a[i];
    }
    for (int j = 1; j < max_log; j++) 
    {
        for (int i = 0; i + (1 << j) <= st_n; i++) 
        {
            st_min[i][j] = min(st_min[i][j - 1], st_min[i + (1 << (j - 1))][j - 1]);
            st_max[i][j] = max(st_max[i][j - 1], st_max[i + (1 << (j - 1))][j - 1]);
        }
    }
}
int query_min(int L, int R) 
{
    int j = log_table[R - L + 1];
    return min(st_min[L][j], st_min[R - (1 << j) + 1][j]);
}
int query_max(int L, int R) 
{
    int j = log_table[R - L + 1];
    return max(st_max[L][j], st_max[R - (1 << j) + 1][j]);
}
// number of 1-bits in x
// __builtin_popcountll(x);
// // 1 if popcount is odd, 0 if even
// __builtin_parityll(x);
// // count leading zeros in 64-bit
// __builtin_clzll(x);   // x != 0
// // count trailing zeros (use: lowest set bit, bit iteration)
// __builtin_ctzll(x);   // x != 0
// // index of highest 1-bit (use: power of 2 ≤ x)
// int msb = 63 - __builtin_clzll(x);
// // index of lowest 1-bit
// int lsb = __builtin_ctzll(x);
// // check if power of two
// (x > 0 && (x & (x - 1)) == 0);
// // check k-th bit
// (x >> k) & 1;
// // set k-th bit
// x | (1LL << k);
// // toggle k-th bit
// x ^ (1LL << k);
// // clear k-th bit
// x & ~(1LL << k);

bool check(int x, vector<int> &a)
{
    int n = a.size() - 1;
    int cnt = 0;
    for (int i = 2; i <= n; i ++)
    {
        if (abs(a[i] - a[i - 1]) > x) cnt += 1;
    }
    if (cnt == 0) return true;
    if (cnt == 2) // choose [l, r] accordingly
    {
        int l = 0; int r = 0;
        for (int i = 2; i <= n; i ++)
        {
            if (abs(a[i] - a[i - 1]) > x) 
            {
                l = i;
                break;
            }
        }
        for (int i = 2; i <= n; i ++)
        {
            if (abs(a[i] - a[i - 1]) > x) 
            {
                r = i - 1;
            }
        }
        for (int i = l + 1; i <= r; i ++)
        {
            if (2 * abs(a[i] - a[i - 1]) <= x) continue;
            else return false;
        }
        if ((l > 1 && abs(2 * a[r] - a[l - 1]) > x) || (r < n && abs(2 * a[l] - a[r + 1]) > x)) return false;
        return true;
    }
    if (cnt == 1) // check all possible intervals
    {
        int r = 0;
        for (int i = 2; i <= n; i ++)
        {
            if (abs(a[i] - a[i - 1]) > x) 
            {
                r = i - 1;
            }
        }
        for (int l = r; l >= 1; l --)
        {
            if (l < r && 2 * abs(a[l + 1] - a[l]) > x) break;
            if ((l > 1 && abs(2 * a[r] - a[l - 1]) > x) || (r < n && abs(2 * a[l] - a[r + 1]) > x)) continue;
            return true;
        }
        int l = 0;
        for (int i = 2; i <= n; i ++)
        {
            if (abs(a[i] - a[i - 1]) > x) 
            {
                l = i;
            }
        }
        for (int r = l; r <= n; r ++)
        {
            if (r > l && 2 * abs(a[r] - a[r - 1]) > x) break;
            if ((l > 1 && abs(2 * a[r] - a[l - 1]) > x) || (r < n && abs(2 * a[l] - a[r + 1]) > x)) continue;
            return true;
        }
        return false;
    }
    if (cnt >= 3) return false; // we can't fix 3 bad gaps in 1 move
}
void solve()
{
    // REMEMBER TO ASSIGN IF NEEDED!!!!!!
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i ++)
    {
        cin >> a[i];
    }
    // minimum of a maximum: good old binary search
    int low = 0; int high = 1e9; int ans = 0;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (check(mid, a))
        {
            ans = mid;
            high = mid - 1;
        }
        else low = mid + 1;
    }
    cout << ans << endl;
}
int32_t main() 
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt = 1;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
}