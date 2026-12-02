double dist_from_polygon_to_line(vector<PT> &p, PT a, PT b, int top) {
	PT orth = (b - a).perp();
	if (orientation(a, b, p[0]) > 0) orth = (a - b).perp();
	int id = extreme_vertex(p, orth, top);
	if (dot(p[id] - a, orth) > 0) return 0.0;
	return dist_from_point_to_line(a, b, p[id]);
}
