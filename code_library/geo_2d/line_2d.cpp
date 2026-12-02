struct line {
    PT a, b;
    PT v; double c;
    line() {}

	line(PT v, double c) : v(v), c(c) {
        auto p = get_points();
        a = p.first; b = p.second;
	}

	line(double _a, double _b, double _c) : v({_b, -_a}), c(-_c) {
		auto p = get_points();
        a = p.first; b = p.second;
	}

	line(PT p, PT q) : v(q - p), c(cross(v, p)), a(p), b(q) {}
    	pair<PT, PT> get_points() {
		PT p, q; double a = -v.y, b = v.x;
		if (sign(a) == 0) {
		    p = PT(0, c / b);
		    q = PT(1, c / b);
		}
		else if (sign(b) == 0) {
		    p = PT(c / a, 0);
		    q = PT(c / a, 1);
		}
		else {
		    p = PT(0, c / b);
		    q = PT(1, (c - a) / b);
		}
		return {p, q};
    	}

    array<double, 3> get_abc() {
        double a = -v.y, b = v.x;
        return {a, b, -c};
    }

    int side(PT p) { return sign(cross(v, p) - c); }

    line perpendicular_through(PT p) { return {p, p + perp(v)}; }

    line translate(PT t) { return {v, c + cross(v, t)}; }


    bool cmp_by_projection(PT p, PT q) { return dot(v, p) < dot(v, q); }
	line shift_left(double d) {
		PT z = v.perp().truncate(d);
		return line(a + z, b + z);
	}
};
