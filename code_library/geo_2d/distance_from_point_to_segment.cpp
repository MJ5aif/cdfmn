// Needs: 1, 11
// Returns the distance from point c to segment ab.
double dist_from_point_to_seg(PT a, PT b, PT c) {
    return dist(c, project_from_point_to_seg(a, b, c));
}
