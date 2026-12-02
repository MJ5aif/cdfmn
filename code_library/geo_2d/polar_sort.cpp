bool half(PT p) {
    return p.y > 0.0 || (p.y == 0.0 && p.x < 0.0);
}

void polar_sort(vector<PT> &v) {
    sort(v.begin(), v.end(), [](PT a,PT b) {
        return make_tuple(half(a), 0.0, a.norm2()) < make_tuple(half(b), cross(a, b), b.norm2());
    });
}

void polar_sort(vector<PT> &v, PT o) {
    sort(v.begin(), v.end(), [&](PT a,PT b) {
        return make_tuple(half(a - o), 0.0, (a - o).norm2()) < make_tuple(half(b - o), cross(a - o, b - o), (b - o).norm2());
    });
}
