// Needs: 1
// Returns the distance from point c to line ab.
double dist_from_point_to_line(PT a, PT b, PT c) {
    return fabs(cross(b - a, c - a) / (b - a).norm());
}
