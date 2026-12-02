// Needs: 1
// Returns the area of triangle abc.
double area_of_triangle(PT a, PT b, PT c) {
    return fabs(cross(b - a, c - a) * 0.5);
}
