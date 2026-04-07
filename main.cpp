#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    vector<unsigned char> r;
    void init(size_t n) {
        p.resize(n);
        r.assign(n, 0);
        iota(p.begin(), p.end(), 0);
    }
    inline int findp(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    inline void unite(int a, int b) {
        a = findp(a); b = findp(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a] = (unsigned char)(r[a] + 1);
    }
};

struct FastInput {
    static const size_t BUFSIZE = 1 << 20; // 1 MiB
    int idx, size;
    char buf[BUFSIZE];
    FastInput() : idx(0), size(0) {}
    inline char read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    template<typename T>
    bool readUInt(T &out) {
        char c;
        do {
            c = read();
            if (!c) return false;
        } while ((unsigned char)c <= 32);
        T x = 0;
        while ((unsigned char)c > 32) {
            x = x * 10 + (T)(c - '0');
            c = read();
        }
        out = x;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastInput in;
    uint32_t t;
    if (!in.readUInt(t)) return 0;

    string out;
    out.reserve((size_t)t * 4);

    for (uint32_t _case = 0; _case < t; ++_case) {
        uint32_t n;
        in.readUInt(n);
        vector<uint32_t> A; A.reserve(n);
        vector<uint32_t> B; B.reserve(n);
        vector<uint8_t> E; E.reserve(n);
        vector<uint32_t> vals; vals.reserve((size_t)2 * n);

        for (uint32_t i = 0; i < n; ++i) {
            uint32_t x, y, e;
            in.readUInt(x); in.readUInt(y); in.readUInt(e);
            A.push_back(x);
            B.push_back(y);
            E.push_back((uint8_t)e);
            vals.push_back(x);
            vals.push_back(y);
        }

        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        auto idxOf = [&](uint32_t v) -> int {
            size_t l = 0, r = vals.size();
            while (l < r) {
                size_t m = (l + r) >> 1;
                if (vals[m] < v) l = m + 1; else r = m;
            }
            return (int)l;
        };

        DSU dsu; dsu.init(vals.size());

        for (size_t i = 0; i < A.size(); ++i) {
            if (E[i] == 1) {
                int u = idxOf(A[i]);
                int v = idxOf(B[i]);
                dsu.unite(u, v);
            }
        }

        bool ok = true;
        for (size_t i = 0; i < A.size() && ok; ++i) {
            if (E[i] == 0) {
                int u = idxOf(A[i]);
                int v = idxOf(B[i]);
                if (dsu.findp(u) == dsu.findp(v)) ok = false;
            }
        }

        if (_case) out.push_back('\n');
        out += (ok ? "YES" : "NO");
    }

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
