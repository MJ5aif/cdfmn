const double inf = 1e100;
const double eps = 1e-9;
const double PI = acos((double)-1.0);

int sign(double x) { return (x > eps) - (x < -eps); }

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
    PT truncate(double r) {
        double k = norm();
        if (!sign(k)) return *this;
        r /= k;
        return PT(x * r, y * r);
    }
};

istream &operator >> (istream &in, PT &p) { return in >> p.x >> p.y; }

ostream &operator << (ostream &out, PT &p) { return out << "(" << p.x << "," << p.y << ")"; }

inline double dot(PT a, PT b) { return a.x * b.x + a.y * b.y; }

inline double dist2(PT a, PT b) { return dot(a - b, a - b); }

inline double dist(PT a, PT b) { return sqrt(dot(a - b, a - b)); }

inline double cross(PT a, PT b) { return a.x * b.y - a.y * b.x; }

inline double cross2(PT a, PT b, PT c) { return cross(b - a, c - a); }

inline int orientation(PT a, PT b, PT c) { return sign(cross(b - a, c - a)); }

PT perp(PT a) { return PT(-a.y, a.x); }

PT rotateccw90(PT a) { return PT(-a.y, a.x); }

PT rotatecw90(PT a) { return PT(a.y, -a.x); }

PT rotateccw(PT a, double t) { return PT(a.x * cos(t) - a.y * sin(t), a.x * sin(t) + a.y * cos(t)); }

PT rotatecw(PT a, double t) { return PT(a.x * cos(t) + a.y * sin(t), -a.x * sin(t) + a.y * cos(t)); }

double SQ(double x) { return x * x; }

double rad_to_deg(double r) { return (r * 180.0 / PI); }

double deg_to_rad(double d) { return (d * PI / 180.0); }
