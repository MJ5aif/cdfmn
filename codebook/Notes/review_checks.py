#!/usr/bin/env python3
"""Reproduce the targeted DS review against its pinned Git revision."""
import argparse
import concurrent.futures
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import time

COMMIT = 'b3b9d10760c306b90e2f139b07d33750b0ec8faf'
HEADER = r'''
#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
using ll = long long;
using vi = vector<int>;
#define pb push_back
#define all(x) (x).begin(), (x).end()
template <class T>
using ordered_set =
    tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
const ll INF = (1LL << 60);
mt19937 rng(20261202);
'''
CASES = []

def case(name, source, body='', transform=None, compile_error=None, note='Original implementation; standard headers and aliases supplied.'):
    CASES.append(dict(name=name, source=source, body=body, transform=transform,
                      compile_error=compile_error, note=note))

case('01 Fenwick: sums, selection, difference mode', 'fenwick.cpp', r'''
int main() {
  for (int n = 1; n <= 25; n++) {
    BIT b(n);
    vector<int> a(n);
    for (int z = 0; z < 150; z++) {
      int i = rng() % n, v = int(rng() % 21) - 10;
      a[i] += v;
      b.update(i, v);
      int l = rng() % n, r = rng() % n;
      if (l > r) swap(l, r);
      assert(b.query(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0));
    }
    BIT f(n);
    int total = 0;
    vector<int> p(n);
    for (int i = 0; i < n; i++) {
      int v = rng() % 5;
      f.update(i, v);
      total += v;
      p[i] = total;
    }
    for (int k = 0; k <= total + 1; k++) {
      int want = k <= 0 ? 0 : int(lower_bound(p.begin(), p.end(), k) - p.begin());
      assert(f.lower_bound(k) == want);
    }
    BIT d(n);
    fill(a.begin(), a.end(), 0);
    for (int z = 0; z < 100; z++) {
      int l = rng() % n, r = rng() % n;
      if (l > r) swap(l, r);
      int v = int(rng() % 11) - 5;
      d.update(l, r, v);
      for (int i = l; i <= r; i++) a[i] += v;
      for (int i = 0; i < n; i++) assert(d.sum(i) == a[i]);
    }
  }
  cout << "random point/range sums, lower_bound sentinel, and separate difference mode "
          "agree";
}
''')
case('02 BIT2D: rectangles in both supported modes', 'bit2d.cpp', r'''
int main() {
  BIT2D<ll> b(7, 6);
  ll a[8][7] = {};
  for (int z = 0; z < 300; z++) {
    int x = rng() % 7 + 1, y = rng() % 6 + 1, v = int(rng() % 21) - 10;
    b.update(x, y, v);
    a[x][y] += v;
    int x1 = rng() % 7 + 1, x2 = rng() % 7 + 1, y1 = rng() % 6 + 1, y2 = rng() % 6 + 1;
    if (x1 > x2) swap(x1, x2);
    if (y1 > y2) swap(y1, y2);
    ll want = 0;
    for (int i = x1; i <= x2; i++)
      for (int j = y1; j <= y2; j++) want += a[i][j];
    assert(b.query(x1, y1, x2, y2) == want);
  }
  b.reset();
  memset(a, 0, sizeof(a));
  for (int z = 0; z < 100; z++) {
    int x1 = rng() % 7 + 1, x2 = rng() % 7 + 1, y1 = rng() % 6 + 1, y2 = rng() % 6 + 1,
        v = int(rng() % 9) - 4;
    if (x1 > x2) swap(x1, x2);
    if (y1 > y2) swap(y1, y2);
    b.range_update(x1, y1, x2, y2, v);
    for (int i = x1; i <= x2; i++)
      for (int j = y1; j <= y2; j++) a[i][j] += v;
    for (int i = 1; i <= 7; i++)
      for (int j = 1; j <= 6; j++) assert(b.query(i, j) == a[i][j]);
  }
  cout << "point-add/rectangle-sum and rectangle-add/point-query agree";
}
''')
case('03 Segment tree: unfinished combine reproduced', 'segtree.cpp', r'''
int main() {
  segTree<ll> s(3, 0);
  s.update(0, 5);
  assert(s.query(0, 0) == 0);
  cout << "update(0,5) then query(0,0) returns 0, not the intended sum 5";
}
''')
case('03 Segment tree: sum customization', 'segtree.cpp', r'''
int main() {
  segTree<ll> s(11, 0);
  vector<ll> a(11);
  for (int z = 0; z < 400; z++) {
    int i = rng() % 11, v = int(rng() % 21) - 10;
    s.update(i, v);
    a[i] += v;
    int l = rng() % 11, r = rng() % 11;
    if (l > r) swap(l, r);
    assert(s.query(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
  }
  cout << "point-add/range-sum works after setting combine";
}
''',
     transform='segment_sum',note='Adapted: only combine now returns left + right; original updates remain additions.')
case('04 Lazy propagation: randomized range-add/sum', 'segtree_lazy.cpp', r'''
int main() {
  for (int n = 1; n <= 25; n++) {
    segTree<ll> s(n);
    vector<ll> a(n);
    for (int z = 0; z < 150; z++) {
      int l = rng() % n, r = rng() % n;
      if (l > r) swap(l, r);
      if (rng() % 2) {
        ll v = int(rng() % 21) - 10;
        s.update(l, r, v);
        for (int i = l; i <= r; i++) a[i] += v;
      } else
        assert(s.query(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
    }
  }
  cout << "random updates and sums agree, including non-power-of-two sizes";
}
''')
case('05 PST: branching versions and prefix kth', 'persistent_segtree.cpp', r'''
int main() {
  vector<ll> a = {3, 1, 4, 1, 5};
  PST<ll> s(a.size());
  s.init(a);
  vector<vector<ll>> vs = {a};
  for (int z = 0; z < 150; z++) {
    int ver = rng() % vs.size(), p = rng() % a.size();
    ll val = int(rng() % 21) - 10;
    bool add = rng() % 2;
    auto b = vs[ver];
    if (add)
      b[p] += val;
    else
      b[p] = val;
    int v = s.update(ver, p, val, add);
    vs.push_back(b);
    assert(v == int(vs.size()) - 1);
    for (int k = 0; k < 10; k++) {
      int q = rng() % vs.size(), l = rng() % a.size(), r = rng() % a.size();
      if (l > r) swap(l, r);
      assert(s.query(q, l, r) ==
             accumulate(vs[q].begin() + l, vs[q].begin() + r + 1, 0LL));
    }
  }
  PST<int> f(6);
  vector<int> vals = {4, 1, 4, 0, 2};
  vector<int> roots = {0};
  for (int x : vals) roots.push_back(f.update(roots.back(), x, 1, true));
  for (int l = 0; l < 5; l++)
    for (int r = l; r < 5; r++) {
      vector<int> b(vals.begin() + l, vals.begin() + r + 1);
      sort(all(b));
      for (int k = 1; k <= int(b.size()); k++)
        assert(f.query_kth(l, r + 1, k) == b[k - 1]);
    }
  cout << "branching assignment/addition versions stay unchanged; prefix frequency kth "
          "agrees";
}
''')
case('06 Persistent lazy: ambiguous query compilation', 'persistent_lazy_propagation.cpp',
     transform='pool',compile_error='ambiguous')
case('06 Persistent lazy: non-propagating-only repair', 'persistent_lazy_propagation.cpp', r'''
static PST s;
int main() {
  int n = 8, root = s.build(0, n - 1);
  vector<int> roots = {root};
  vector<vector<ll>> a(1, vector<ll>(n));
  for (int z = 0; z < 180; z++) {
    int v = rng() % roots.size(), l = rng() % n, r = rng() % n;
    if (l > r) swap(l, r);
    ll x = int(rng() % 13) - 6;
    roots.push_back(s.upd(roots[v], 0, n - 1, l, r, x));
    auto b = a[v];
    for (int i = l; i <= r; i++) b[i] += x;
    a.push_back(b);
    int saved = s.T;
    for (int k = 0; k < 20; k++) {
      int ver = rng() % roots.size(), ql = rng() % n, qr = rng() % n;
      if (ql > qr) swap(ql, qr);
      assert(s.query(roots[ver], 0, n - 1, ql, qr, 0) ==
             accumulate(a[ver].begin() + ql, a[ver].begin() + qr + 1, 0LL));
    }
    assert(saved == s.T);
  }
  cout << "branching versions agree after removing ambiguous propagating overload; reads "
          "allocate no nodes";
}
''',
     transform='persistent_lazy',note='Adapted: supplied N=1000 and ll; removed the six-argument propagating overload.')
case('07 ST2D: top-level usage compilation', 'segtree_2D.cpp',compile_error='ST2D')
case('07 ST2D: negative maximum counterexample', 'segtree_2D.cpp', r'''
int main() {
  ST2D s(2, 2);
  for (int i = 1; i <= 2; i++)
    for (int j = 1; j <= 2; j++) s.upd(1, 1, 2, i, j, -5);
  auto got = s.query(1, 1, 2, 1, 1, 1, 1);
  assert(got == 0);
  cout << "after filling a 2x2 grid with -5, one-cell maximum returns 0 instead of -5";
}
''',
     transform='st2d',note='Context repair only: moved illustrative usage out of namespace scope by omitting the four-line preamble.')
case('07 ST2D: negative identity repair', 'segtree_2D.cpp', r'''
int main() {
  ST2D s(5, 4);
  ll a[6][5] = {};
  for (int z = 0; z < 200; z++) {
    int x = rng() % 5 + 1, y = rng() % 4 + 1;
    ll v = int(rng() % 31) - 15;
    s.upd(1, 1, 5, x, y, v);
    a[x][y] = v;
    int x1 = rng() % 5 + 1, x2 = rng() % 5 + 1, y1 = rng() % 4 + 1, y2 = rng() % 4 + 1;
    if (x1 > x2) swap(x1, x2);
    if (y1 > y2) swap(y1, y2);
    ll want = LLONG_MIN;
    for (int i = x1; i <= x2; i++)
      for (int j = y1; j <= y2; j++) want = max(want, a[i][j]);
    assert(s.query(1, 1, 5, x1, x2, y1, y2) == want);
  }
  cout << "random signed point assignments and rectangle maxima agree after identity "
          "repair";
}
''',
     transform='st2d_negative',note='Adapted: moved usage to main and changed both disjoint-query returns to LLONG_MIN; initial cells remain zero.')
case('08 Merge sort tree: static counts', 'mst.cpp', r'''
int main() {
  vector<int> a(33);
  for (int& x : a) x = int(rng() % 13) - 6;
  MST<int> s(a);
  for (int l = 0; l < 33; l++)
    for (int r = l; r < 33; r++)
      for (int x = -8; x <= 8; x++)
        assert(s.query(l, r, x) ==
               count_if(a.begin() + l, a.begin() + r + 1, [&](int v) { return v < x; }));
  cout << "strict less-than counts agree, including duplicates and negative values";
}
''')
case('09 Merge sort tree with updates: PBDS counts', 'mst_with_update.cpp', r'''
int main() {
  vector<int> a(31);
  for (int& x : a) x = int(rng() % 13) - 6;
  MST<int> s(a);
  for (int z = 0; z < 400; z++) {
    int i = rng() % 31, v = int(rng() % 19) - 9;
    s.update(i, v);
    a[i] = v;
    int l = rng() % 31, r = rng() % 31, x = int(rng() % 21) - 10;
    if (l > r) swap(l, r);
    assert(s.query(l, r, x) ==
           count_if(a.begin() + l, a.begin() + r + 1, [&](int v) { return v < x; }));
  }
  cout << "GNU PBDS variant agrees after repeated assignments, including duplicates";
}
''')
case('10 Treap: missing split_by_key compilation', 'treap.cpp',compile_error='split_by_key')
case('10 Treap: implicit-sequence subset repair', 'treap.cpp', r'''
int main() {
  rnd.seed(2026);
  Node* root = nullptr;
  vector<int> a;
  for (int z = 0; z < 250; z++) {
    if (a.empty() || rng() % 3 == 0) {
      int p = rng() % (a.size() + 1);
      int v = int(rng() % 11) - 5;
      root = insert(root, v, p + 1);
      a.insert(a.begin() + p, v);
    } else if (rng() % 3 == 0) {
      int p = rng() % a.size();
      root = erase(root, p + 1);
      a.erase(a.begin() + p);
    } else {
      int l = rng() % a.size(), r = rng() % a.size();
      if (l > r) swap(l, r);
      int v = int(rng() % 7) - 3;
      auto [ab, c] = split(root, r + 1);
      auto [aa, b] = split(ab, l);
      apply(b, v);
      root = merge(merge(aa, b), c);
      for (int i = l; i <= r; i++) a[i] += v;
    }
    assert(sz(root) == int(a.size()));
    assert(sum(root) == accumulate(all(a), 0));
    for (int i = 0; i < int(a.size()); i++) assert(get(i + 1, root) == a[i]);
  }
  clear(root);
  cout << "sequence insertion, erasure, lazy addition, and sums agree after dropping "
          "undefined meld helper";
}
''',
     transform='treap',note='Adapted: removed unused key-based meld only. Tests use small int values and valid 1-based indices.')
case('11 DSU: random unions, roots, reinitialization', 'disjoint_set.cpp', r'''
int main() {
  for (int n = 1; n <= 30; n++) {
    DSU d(n);
    vector<int> a(n);
    iota(all(a), 0);
    for (int z = 0; z < 150; z++) {
      int u = rng() % n, v = rng() % n, x = a[u], y = a[v];
      assert(d.merge(u, v) == (x != y));
      for (int& i : a)
        if (i == y) i = x;
      for (int i = 0; i < n; i++) {
        assert(d.sz[d.find(i)] == count(all(a), a[i]));
        for (int j = 0; j < n; j++) assert((d.find(i) == d.find(j)) == (a[i] == a[j]));
      }
    }
    d.init(n);
    for (int i = 0; i < n; i++) assert(d.find(i) == i && d.sz[i] == 1);
  }
  cout << "connectivity, component sizes, and init agree";
}
''')
case('12 Persistent DSU: historical queries', 'dsu.cpp', r'''
int main() {
  int n = 10;
  DSU d(n);
  vector<vector<int>> a(1, vector<int>(n + 1));
  iota(all(a[0]), 0);
  for (int z = 0; z < 70; z++) {
    int u = rng() % n + 1, v = rng() % n + 1;
    auto b = a.back();
    int x = b[u], y = b[v];
    assert(d.merge(u, v) == (x != y));
    for (int& i : b)
      if (i == y) i = x;
    a.push_back(b);
    assert(d.time == z + 1);
    for (int t = 0; t <= z + 1; t++)
      for (int i = 1; i <= n; i++) {
        assert(d.size(i, t) == count(a[t].begin() + 1, a[t].end(), a[t][i]));
        for (int j = 1; j <= n; j++) assert(d.same(i, j, t) == (a[t][i] == a[t][j]));
      }
  }
  cout << "historical connectivity and sizes agree; unsuccessful merge attempts also "
          "advance time";
}
''')
case('13 Mo: empty callback counterexample', 'normal_mo.cpp', r'''
int main() {
  vector<int> a = {0, 1, 1, 2};
  MO m(3, 1);
  m.add_query(1, 3, 0);
  m.get_ans(a);
  assert(m.ans[0] == 0);
  cout << "distinct-count example returns 0, expected 2: all four callbacks are empty";
}
''')
case('13 Mo: distinct-count completion', 'normal_mo.cpp', r'''
int main() {
  int n = 35, q = 150;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; i++) a[i] = rng() % n;
  MO m(n, q);
  vector<int> w;
  for (int i = 0; i < q; i++) {
    int l = rng() % n + 1, r = rng() % n + 1;
    if (l > r) swap(l, r);
    m.add_query(l, r, i);
    w.push_back(set<int>(a.begin() + l, a.begin() + r + 1).size());
  }
  m.get_ans(a);
  for (int i = 0; i < q; i++) assert(m.ans[i] == w[i]);
  cout << "distinct-count callbacks make randomized static queries agree";
}
''',
     transform='mo',note='Adapted: supplied four frequency-based callbacks for number of distinct values.')
case('14 Mo with updates: range-sum completion', 'mos_with_updates.cpp', r'''
int main() {
  mos_update m;
  int n = 20;
  vector<int> a(n + 1), initial(n + 1);
  for (int i = 1; i <= n; i++) m.a[i] = a[i] = initial[i] = rng() % 20;
  vector<vector<int>> Q, U;
  vector<ll> w;
  for (int z = 0; z < 180; z++) {
    if (rng() % 2) {
      int p = rng() % n + 1, v = rng() % 20;
      U.push_back({p, a[p], v});
      a[p] = v;
    } else {
      int l = rng() % n + 1, r = rng() % n + 1;
      if (l > r) swap(l, r);
      Q.push_back({l, r, int(U.size())});
      w.push_back(accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
    }
  }
  auto got = m.mo(Q, U, n);
  assert(got == w);
  cout << "completed range-sum callbacks agree while moving time forward and backward";
}
''',
     transform='mo_updates',note='Adapted: add/del maintain range sum; initialized a[1..n]; the original callbacks are placeholders.')
case('15 Mo on trees: distinct-count completion', 'mos_on_trees.cpp', r'''
int main() {
  int n = 25, q = 120;
  vector<vector<int>> g(n + 1);
  vector<int> pa(n + 1), dep(n + 1), a(n + 1), st(n + 1), en(n + 1), tour;
  for (int v = 2; v <= n; v++) {
    pa[v] = rng() % (v - 1) + 1;
    dep[v] = dep[pa[v]] + 1;
    g[pa[v]].push_back(v);
  }
  for (int i = 1; i <= n; i++) a[i] = rng() % n;
  function<void(int)> dfs = [&](int u) {
    st[u] = tour.size();
    tour.push_back(u);
    for (int v : g[u]) dfs(v);
    en[u] = tour.size();
    tour.push_back(u);
  };
  dfs(1);
  MO_Tree m(n, q);
  vector<int> w;
  for (int k = 0; k < q; k++) {
    int u = rng() % n + 1, v = rng() % n + 1, x = u, y = v;
    set<int> s;
    while (dep[x] > dep[y]) s.insert(a[x]), x = pa[x];
    while (dep[y] > dep[x]) s.insert(a[y]), y = pa[y];
    while (x != y) s.insert(a[x]), s.insert(a[y]), x = pa[x], y = pa[y];
    s.insert(a[x]);
    m.add_query(u, v, k, x, st, en);
    w.push_back(s.size());
  }
  m.get_ans(a, tour);
  for (int k = 0; k < q; k++) assert(m.ans[k] == w[k]);
  cout << "completed toggle callback agrees on random tree paths and LCA cases";
}
''',
     transform='mo_tree',note='Adapted: supplied a frequency-based toggle; harness supplies the required Euler tour and LCA.')
case('16 Hilbert: bijection and adjacent cells', 'hilbert_curve.cpp', r'''
int main() {
  for (K = 1; K <= 7; K++) {
    int n = 1 << K;
    vector<pair<int, int>> p(n * n, {-1, -1});
    for (int x = 0; x < n; x++)
      for (int y = 0; y < n; y++) {
        auto h = hilbertOrder(x, y);
        assert(h < p.size() && p[h].first == -1);
        p[h] = {x, y};
      }
    for (int i = 1; i < n * n; i++)
      assert(abs(p[i].first - p[i - 1].first) + abs(p[i].second - p[i - 1].second) == 1);
  }
  K = 17;
  cout << "orders are unique and consecutive cells share an edge for complete grids "
          "K=1..7";
}
''')
case('17 Dynamic connectivity: missing integration', 'dynamic_connectivity.cpp',compile_error='query')
case('18 LCT: path-only aggregates', 'link_cut_tree.cpp', r'''
int main() {
  int n = 15;
  LCT t(n);
  vector<ll> a(n + 1);
  vector<vector<int>> g(n + 1);
  for (int i = 1; i <= n; i++) t.set_val(i, a[i] = int(rng() % 21) - 10);
  for (int i = 2; i <= n; i++) {
    int p = rng() % (i - 1) + 1;
    g[i].push_back(p);
    g[p].push_back(i);
    t.link(i, p);
  }
  for (int z = 0; z < 500; z++) {
    int u = rng() % n + 1, v = rng() % n + 1;
    vector<int> p(n + 1, -1);
    queue<int> q;
    q.push(u);
    p[u] = 0;
    while (!q.empty()) {
      int x = q.front();
      q.pop();
      for (int y : g[x])
        if (p[y] == -1) p[y] = x, q.push(y);
    }
    vector<int> path;
    for (int x = v; x; x = p[x]) path.push_back(x);
    if (rng() % 2) {
      int x = int(rng() % 9) - 4;
      t.add_path(u, v, x);
      for (int y : path) a[y] += x;
    } else {
      ll sum = 0, mn = LLONG_MAX;
      for (int y : path) sum += a[y], mn = min(mn, a[y]);
      assert(t.query_path_sum(u, v) == sum);
      auto [got, id] = t.query_min(u, v);
      assert(got == mn && a[id] == mn);
    }
  }
  cout << "path sums/minima/additions agree on a fixed random tree with finite "
          "initialized values";
}
''')
case('18 LCT: path update corrupts virtual subtree sum', 'link_cut_tree.cpp', r'''
int main() {
  LCT t(4);
  for (int i = 1; i <= 4; i++) t.set_val(i, 0);
  t.link(1, 2);
  t.link(2, 3);
  t.link(2, 4);
  assert(t.query_subtree_sum(2, 1) == 0);
  t.add_path(1, 3, 5);
  auto got = t.query_subtree_sum(2, 1);
  assert(got == 15);
  cout << "edges 1-2,2-3,2-4; add_path(1,3,5); subtree(2,root=1) returns 15, expected 10";
}
''')
case('18 LCT: virtual-subtree accounting repair', 'link_cut_tree.cpp', r'''
int main() {
  int n = 12;
  LCT t(n);
  vector<ll> a(n + 1);
  vector<set<int>> g(n + 1);
  for (int i = 1; i <= n; i++) t.set_val(i, a[i] = int(rng() % 9) - 4);
  for (int i = 2; i <= n; i++) {
    int p = rng() % (i - 1) + 1;
    g[i].insert(p);
    g[p].insert(i);
    t.link(i, p);
  }
  for (int z = 0; z < 500; z++) {
    int u = rng() % n + 1, v = rng() % n + 1;
    vector<int> pa(n + 1, -1);
    queue<int> q;
    q.push(u);
    pa[u] = 0;
    while (!q.empty()) {
      int x = q.front();
      q.pop();
      for (int y : g[x])
        if (pa[y] < 0) pa[y] = x, q.push(y);
    }
    assert(t.connected(u, v) == (pa[v] >= 0));
    int op = rng() % 5;
    if (op == 0 && pa[v] >= 0) {
      int d = int(rng() % 9) - 4;
      t.add_path(u, v, d);
      for (int x = v; x; x = pa[x]) a[x] += d;
    } else if (op == 1) {
      ll d = int(rng() % 15) - 7;
      t.set_val(u, d);
      a[u] = d;
    } else if (op == 2 && pa[v] >= 0) {
      ll sum = 0;
      for (int x = v; x; x = pa[x]) sum += a[x];
      assert(t.query_path_sum(u, v) == sum);
    } else if (op == 3 && pa[v] >= 0) {
      ll sum = 0;
      function<void(int)> dfs = [&](int x) {
        sum += a[x];
        for (int y : g[x])
          if (pa[y] == x) dfs(y);
      };
      dfs(v);
      assert(t.query_subtree_sum(v, u) == sum);
    } else if (op == 4) {
      if (g[u].count(v)) {
        t.cut(u, v);
        g[u].erase(v);
        g[v].erase(u);
      } else if (pa[v] < 0) {
        t.link(u, v);
        g[u].insert(v);
        g[v].insert(u);
      }
    }
  }
  cout << "point/path updates, rooted subtree sums, link/cut and connectivity agree "
          "after accounting repair";
}
''',
     transform='lct',note='Adapted: path add increments subsum by v*sz, and does not increment virtual vsum.')
case('19 Wavelet: child pointers shadowed by parameters', 'wavelet_tree.cpp',compile_error='not a pointer')
case('19 Wavelet: kth, frequencies, threshold sums', 'wavelet_tree.cpp', r'''
int main() {
  for (int n = 1; n <= 30; n++) {
    vector<int> a(n);
    for (int& x : a) x = int(rng() % 17) - 8;
    auto work = a;
    wavelet_tree w;
    w.init(work.data(), work.data() + n, -8, 8);
    for (int l = 1; l <= n; l++)
      for (int r = l; r <= n; r++) {
        vector<int> b(a.begin() + l - 1, a.begin() + r);
        sort(all(b));
        for (int k = 1; k <= int(b.size()); k++) assert(w.kth(l, r, k) == b[k - 1]);
        for (int x = -10; x <= 10; x++) {
          int le = 0, eq = 0, sum = 0;
          for (int v : b)
            if (v <= x) le++, sum += v;
          for (int v : b) eq += v == x;
          assert(w.LTE(l, r, x) == le && w.count(l, r, x) == eq && w.sum(l, r, x) == sum);
        }
      }
  }
  cout << "all four query types agree after qualifying child pointers; tested small "
          "signed values and one init per object";
}
''',
     transform='wavelet',note='Adapted: qualified child pointers as this->l and this->r in LTE/count/sum; original integer sums unchanged.')
case('20 Prefix XOR: all subset oracles', 'prefix_xor_basis.cpp', r'''
int main() {
  for (int trial = 0; trial < 45; trial++) {
    PrefixXorBasis b;
    vector<ll> a(7);
    for (int r = 0; r < 7; r++) {
      b.add(a[r] = trial == 0 ? 0 : rng() % 32, r);
      for (int l = 0; l <= r + 1; l++) {
        int len = r - l + 1;
        map<ll, ll> f;
        for (int m = 0; m < (1 << len); m++) {
          ll x = 0;
          for (int j = 0; j < len; j++)
            if (m >> j & 1) x ^= a[l + j];
          f[x]++;
        }
        assert((1ULL << b.size(l)) == f.size());
        ll sum = 0;
        for (auto [x, c] : f) sum += x * c;
        assert(b.sumOfAll(l, len) == sum);
        for (ll x = 0; x < 64; x++) {
          auto it = f.find(x);
          assert(b.possible(x, l) == (it != f.end()));
          assert(b.cntxor(x, l, len) == (it == f.end() ? 0 : it->second));
          ll lo = x, hi = x;
          for (auto [v, c] : f) lo = min(lo, x ^ v), hi = max(hi, x ^ v);
          assert(b.minxor(x, l) == lo && b.maxxor(x, l) == hi);
        }
      }
    }
  }
  PrefixXorBasis b;
  b.add(1LL << 59, 0);
  assert(b.maxxor(0, 0) == (1LL << 59));
  cout << "rank, membership, min/max, multiplicity and subset sum agree for all short "
          "suffixes, including empty ones";
}
''')
case('21 Sparse table: static minima', 'sparse_table.cpp', r'''
int main() {
  SparseTable<int> s;
  int n = 100;
  s.a.resize(n + 1);
  for (int i = 1; i <= n; i++) s.a[i] = int(rng() % 101) - 50;
  s.build(n);
  for (int l = 1; l <= n; l++)
    for (int r = l; r <= n; r++)
      assert(s.query(l, r) == *min_element(s.a.begin() + l, s.a.begin() + r + 1));
  cout << "all small static minimum queries agree; hardcoded 18-level limit reviewed "
          "separately";
}
''')
case('22 PrefixSum2D: all rectangles', 'pref_sum_2D.cpp', r'''
int main() {
  vector<vector<ll>> a(6, vector<ll>(5));
  for (auto& r : a)
    for (auto& v : r) v = int(rng() % 21) - 10;
  PrefixSum2D<ll> s;
  s.build(a);
  for (int x1 = 1; x1 <= 6; x1++)
    for (int x2 = x1; x2 <= 6; x2++)
      for (int y1 = 1; y1 <= 5; y1++)
        for (int y2 = y1; y2 <= 5; y2++) {
          ll w = 0;
          for (int i = x1; i <= x2; i++)
            for (int j = y1; j <= y2; j++) w += a[i - 1][j - 1];
          assert(s.query(x1, y1, x2, y2) == w);
        }
  cout << "all rectangles agree on a signed grid";
}
''')
case('23 PrefixSum3D: all cuboids', 'pref_sum_3D.cpp', r'''
int main() {
  vector<vector<vector<ll>>> a(4, vector<vector<ll>>(3, vector<ll>(3)));
  for (auto& p : a)
    for (auto& r : p)
      for (auto& v : r) v = int(rng() % 21) - 10;
  PrefixSum3D<ll> s;
  s.build(a);
  for (int x1 = 1; x1 <= 4; x1++)
    for (int x2 = x1; x2 <= 4; x2++)
      for (int y1 = 1; y1 <= 3; y1++)
        for (int y2 = y1; y2 <= 3; y2++)
          for (int z1 = 1; z1 <= 3; z1++)
            for (int z2 = z1; z2 <= 3; z2++) {
              ll w = 0;
              for (int i = x1; i <= x2; i++)
                for (int j = y1; j <= y2; j++)
                  for (int k = z1; k <= z2; k++) w += a[i - 1][j - 1][k - 1];
              assert(s.query(x1, y1, z1, x2, y2, z2) == w);
            }
  cout << "all cuboids agree on a signed 3D grid";
}
''')
case('24 Sqrt decomposition: uninitialized storage reproduced', 'sqrt_decomposition.cpp', r'''
int main() {
  vi a = {2, 1, 2};
  SqrtDecomp s(3, a);
  assert(s.a.empty() && s.b.empty());
  cout << "constructor leaves data and block maps empty; updater and combining functions "
          "are unfinished";
}
''')
case('24 Sqrt decomposition: equality-count completion', 'sqrt_decomposition.cpp', r'''
int main() {
  vi a(70);
  for (int& v : a) v = rng() % 12;
  SqrtDecomp s(a.size(), a);
  for (int z = 0; z < 400; z++) {
    int i = rng() % a.size(), v = rng() % 12;
    a[i] = v;
    s.upd(i, v);
    int l = rng() % a.size(), r = rng() % a.size();
    if (l > r) swap(l, r);
    r++;
    int x = rng() % 12;
    assert(s.query(l, r, x) == count(a.begin() + l, a.begin() + r, x));
  }
  assert(s.query(0, 0, 2) == 0);
  cout << "completed map-backed equality counts agree with updates and half-open ranges";
}
''',
     transform='sqrt',note='Adapted: filled constructor/upd/combine/combineBlock for frequency of a chosen int value.')

def adapt(text, name):
    if name is None:
        return text
    if name == 'segment_sum':
        old='T tm=neutral;\n      // tm=(left+right);\n      return tm;'
        assert old in text
        return text.replace(old, 'return left + right;')
    if name in ('pool','persistent_lazy'):
        text='const int N=1000;\n'+text
        if name == 'persistent_lazy':
            start=text.index('  // Propagating query')
            end=text.index('  // Non-propagating query')
            text=text[:start]+text[end:]
        return text
    if name.startswith('st2d'):
        text=text[text.index('struct ST2D'):]
        if name == 'st2d_negative':
            assert text.count('return 0;')==2
            text=text.replace('return 0;', 'return LLONG_MIN;')
        return text
    if name == 'treap':
        start=text.index('// Merges two OVERLAPPING')
        end=text.index('void clear(',start)
        return text[:start]+text[end:]
    if name == 'mo':
        for direction in ('left','right'):
            text=text.replace(f'void add_{direction}(int id,const vector<int>& a){{}}',
                              f'void add_{direction}(int id,const vector<int>& a){{if(cnt[a[id]]++==0)res++;}}')
            text=text.replace(f'void rem_{direction}(int id,const vector<int>& a){{}}',
                              f'void rem_{direction}(int id,const vector<int>& a){{if(--cnt[a[id]]==0)res--;}}')
        return text
    if name == 'mo_updates':
        text=text.replace('void add(int ind, int end, int L, int R) { /* ... */ }', 'void add(int ind, int end, int L, int R) { ans += a[ind]; }')
        return text.replace('void del(int ind, int end, int L, int R) { /* ... */ }', 'void del(int ind, int end, int L, int R) { ans -= a[ind]; }')
    if name == 'mo_tree':
        old='if (vis[node]) {\n\n      } else {\n\n      }'
        assert old in text
        return text.replace(old,'if (vis[node]) { if(--cnt[a[node]]==0)res--; } else { if(cnt[a[node]]++==0)res++; }')
    if name == 'lct':
        old='t[x].subsum += v * t[x].ssz; t[x].vsum += v * t[x].vsz;'
        assert old in text
        return text.replace(old,'t[x].subsum += v * t[x].sz;')
    if name == 'wavelet':
        return text.replace('return l->','return this->l->').replace('return r->','return this->r->').replace(' + r->',' + this->r->')
    if name == 'sqrt':
        text=text.replace('        /*...*/', '        a.assign(arr.begin(),arr.end()); b.resize((n+sz-1)/sz); for(int i=0;i<n;i++)b[i/sz][a[i]]++;',1)
        text=text.replace('        /*...*/', '        auto &blk=b[i/sz]; if(--blk[int(a[i])]==0)blk.erase(int(a[i])); a[i]=v; blk[int(v)]++;',1)
        text=text.replace('ll combine(ll s, ll elem, int v) { /*...*/ }','ll combine(ll s, ll elem, int v) { return s + (elem==v); }')
        text=text.replace('        /*...*/', '        auto it=blk.find(v); return s+(it==blk.end()?0:it->second);',1)
        return text
    raise AssertionError(name)

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--compiler',default=shutil.which('g++-15') or shutil.which('g++'))
    parser.add_argument('--output',type=Path,default=Path(__file__).with_name('review_results.json'))
    args=parser.parse_args()
    assert args.compiler, 'GNU C++17 compiler with PBDS is required'
    source={}
    for item in CASES:
        p='code_library/ds/'+item['source']
        if p not in source:
            source[p]=subprocess.check_output(['git','-C',str(args.repo),'show',COMMIT+':'+p],text=True)
    def run(pair):
        i,item=pair
        original=source['code_library/ds/'+item['source']]
        cpp=HEADER+adapt(original,item['transform'])+'\n'+item['body']+'\n'
        with tempfile.TemporaryDirectory(prefix='cdfmn-ds-') as d:
            path=Path(d);(path/'test.cpp').write_text(cpp)
            start=time.monotonic()
            result=subprocess.run([args.compiler,'-std=c++17','-O1','-Wall','-Wextra',str(path/'test.cpp'),'-o',str(path/'test')],capture_output=True,text=True,timeout=75)
            if item['compile_error']:
                ok=result.returncode!=0 and item['compile_error'] in result.stderr
                outcome='expected compile failure reproduced' if ok else 'unexpected compiler result'
                detail='\n'.join(line for line in result.stderr.splitlines() if 'error:' in line)[:3000]
            elif result.returncode:
                ok=False;outcome='unexpected compile failure';detail=result.stderr[-4000:]
            else:
                execution=subprocess.run([str(path/'test')],capture_output=True,text=True,timeout=30)
                ok=execution.returncode==0
                outcome='check passed' if ok else 'unexpected runtime failure'
                detail=(execution.stdout+execution.stderr)[-4000:]
            detail=detail.replace(str(path), '<temporary>')
            return dict(name=item['name'],source='ds/'+item['source'],ok=ok,outcome=outcome,
                        detail=detail,note=item['note'],adaptation=item['transform'],
                        seconds=round(time.monotonic()-start,3))
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        results=list(pool.map(run,enumerate(CASES)))
    report=dict(source_commit=COMMIT,compiler=subprocess.check_output([args.compiler,'--version'],text=True).splitlines()[0],
                source_sha256={p:hashlib.sha256(s.encode()).hexdigest() for p,s in sorted(source.items())},
                tests=results)
    args.output.parent.mkdir(parents=True,exist_ok=True)
    args.output.write_text(json.dumps(report,indent=2)+'\n')
    for result in results:
        print(('OK ' if result['ok'] else 'FAIL ')+result['name']+': '+result['outcome'],flush=True)
        if not result['ok']: print(result['detail'],flush=True)
    assert all(r['ok'] for r in results), 'Unexpected results; inspect '+str(args.output)
    assert len({r['source'] for r in results})==24, 'Every topic must have a check'
    print(f'{len(results)} targeted checks covered all 24 DS files; expected failures are not correctness passes.')

if __name__=='__main__':
    main()
