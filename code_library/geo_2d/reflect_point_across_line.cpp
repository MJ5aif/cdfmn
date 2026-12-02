// Needs: 1, 7
// Returns the reflection of point c across line ab.
PT reflection_from_point_to_line(PT a, PT b, PT c) {
    PT p = project_from_point_to_line(a,b,c);
    return p + p - c;
}
