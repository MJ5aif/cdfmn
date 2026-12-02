int is_point_in_polygon(vector<PT> &p, const PT& z) {
    int k = winding_number(p, z);
    return k == 1e9 ? 0 : k == 0 ? 1 : -1;
}
