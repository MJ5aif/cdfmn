// Needs: None
const double inf = 1e100;
const double eps = 1e-9;
const double PI = acos((double)-1.0);
// Returns the sign of x using the global epsilon.
int sign(double x) { return (x > eps) - (x < -eps); }
// Represents a 2D point or vector with arithmetic and norm helpers.
struct PT {
    double x, y;
    PT() { x = 0, y = 0; }
    PT(double x, double y) : x(x), y(y) {}
    PT(const PT &p) : x(p.x), y(p.y)    {}
    PT operator + (const PT &a) const { return PT(x + a.x, y + a.y); }
    PT operator - (const PT &a) const { return PT(x - a.x, y - a.y); }
    PT operator * (const double a) const { return PT(x * a, y * a); }
    friend PT operator * (const double &a, const PT &b) { return PT(a * b.x, a * b.y); }
    PT operator / (const double a) const { return PT(x / a, y / a); }
    bool operator == (PT a) const { return sign(a.x - x) == 0 && sign(a.y - y) == 0; }
    bool operator != (PT a) const { return !(*this == a); }
    bool operator < (PT a) const { return sign(a.x - x) == 0 ? y < a.y : x < a.x; }
    bool operator > (PT a) const { return sign(a.x - x) == 0 ? y > a.y : x > a.x; }
    double norm() { return sqrt(x * x + y * y); }
    double norm2() { return x * x + y * y; }
    PT perp() { return PT(-y, x); }
    double arg() { return atan2(y, x); }
    PT truncate(double r) { // returns a vector with norm r and having same direction
        double k = norm();
        if (!sign(k)) return *this;
        r /= k;
        return PT(x * r, y * r);
    }
};
// Reads the x and y coordinates of point p.
istream &operator >> (istream &in, PT &p) { return in >> p.x >> p.y; }
// Writes point p as an (x,y) pair.
ostream &operator << (ostream &out, PT &p) { return out << "(" << p.x << "," << p.y << ")"; }
// Returns the dot product of vectors a and b.
inline double dot(PT a, PT b) { return a.x * b.x + a.y * b.y; }
// Returns the squared distance between points a and b.
inline double dist2(PT a, PT b) { return dot(a - b, a - b); }
// Returns the Euclidean distance between points a and b.
inline double dist(PT a, PT b) { return sqrt(dot(a - b, a - b)); }
// Returns the 2D cross product of vectors a and b.
inline double cross(PT a, PT b) { return a.x * b.y - a.y * b.x; }
// Returns the cross product of vectors ab and ac.
inline double cross2(PT a, PT b, PT c) { return cross(b - a, c - a); }
// Returns the orientation of points a, b, and c.
inline int orientation(PT a, PT b, PT c) { return sign(cross(b - a, c - a)); }
// Returns a vector perpendicular to a.
PT perp(PT a) { return PT(-a.y, a.x); }
// Rotates vector a 90 degrees counterclockwise.
PT rotateccw90(PT a) { return PT(-a.y, a.x); }
// Rotates vector a 90 degrees clockwise.
PT rotatecw90(PT a) { return PT(a.y, -a.x); }
// Rotates vector a counterclockwise by angle t in radians.
PT rotateccw(PT a, double t) { return PT(a.x * cos(t) - a.y * sin(t), a.x * sin(t) + a.y * cos(t)); }
// Rotates vector a clockwise by angle t in radians.
PT rotatecw(PT a, double t) { return PT(a.x * cos(t) + a.y * sin(t), -a.x * sin(t) + a.y * cos(t)); }
// Returns the square of x.
double SQ(double x) { return x * x; }
// Converts angle r from radians to degrees.
double rad_to_deg(double r) { return (r * 180.0 / PI); }
// Converts angle d from degrees to radians.
double deg_to_rad(double d) { return (d * PI / 180.0); }
