#ifndef VEC3_H
#define VEC3_H


class vec3 {
    public:
        double e[3];

        vec3() : e{0, 0, 0} {}
        vec3(double e0, double e1, double e2) : e{e0, e1, e2} {};

        double x() const { return e[0]; }
        double y() const { return e[1]; }
        double z() const { return e[2]; }

        vec3 operator-() const { return vec3(-e[0], -e[1], -e[2]); }
        double operator[](int i) const { return e[i]; }
        double& operator[](int i) {return e[i]; }

        vec3& operator+=(const vec3& v) {
            e[0] += v.e[0];
            e[1] += v.e[1];
            e[2] += v.e[2];
            return *this;
        }

        vec3& operator*=(const double t) {
            e[0] *= t;
            e[1] *= t;
            e[2] *= t;
            return *this;
        }

        vec3& operator/=(const double t) {
            return *this *= 1/t;
        }

        double length() const {
            return std::sqrt(length_squared());
        }

        double length_squared() const {
            return e[0]*e[0] + e[1]*e[1] + e[2]*e[2];
        }

        bool near_zero() const {
            // Return true if the vector is close to zero in all dimensions
            auto s = 1e-8;
            return (std::fabs(e[0]) < s) && (std::fabs(e[1]) < s) && (std::fabs(e[2]) < s);
        }

        static vec3 random() {
            return vec3(random_double(), random_double(), random_double());
        }

        static vec3 random(double min, double max) {
            return vec3(random_double(min, max), random_double(min, max), random_double(min, max));
        }
};

// point3 as an alias for vec3, just for clarity
using point3 = vec3;

// vector utility functions

inline std::ostream& operator<<(std::ostream& out, const vec3& v) {
    return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

inline vec3 operator+(const vec3& u, const vec3& v) {
    return vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

inline vec3 operator-(const vec3& u, const vec3& v) {
    return vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

inline vec3 operator*(const vec3& u, const vec3& v) {
    return vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline vec3 operator*(double t, const vec3& v) {
    return vec3(t * v.e[0], t * v.e[1], t * v.e[2]);
}

inline vec3 operator*(const vec3& v, double t) {
    return t * v;
}

inline vec3 operator/(const vec3& v, double t) {
    return (1/t) * v;
}

inline double dot(const vec3& u, const vec3& v) {
    return u.e[0] * v.e[0]
        + u.e[1] * v.e[1]
        + u.e[2] * v.e[2];
}

inline vec3 cross(const vec3& u, const vec3& v) {
    return vec3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
                u.e[2] * v.e[0] - u.e[0] * v.e[2],
                u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}

inline vec3 unit_vector(const vec3& v) {
    return v / v.length();
}

inline vec3 random_in_unit_disk() {
    while (true) {
        auto p = vec3(random_double(-1, 1), random_double(-1, 1), 0);
        if (p.length_squared() < 1)
        return p;
    }
}

inline vec3 random_unit_vector() {
    /* transformation sampling, actually a bit slower due to sin/cos
    double z = random_double(-1, 1);
    double phi = random_double(0, 2*pi);
    double r = sqrt(1 - z*z);
    
    return vec3(r * std::cos(phi), r * std::sin(phi), z);
    */
    while (true) {
        auto p = vec3::random(-1, 1);
        auto lensq = p.length_squared();
        if (1e-12 < lensq && lensq <= 1) return p / sqrt(lensq);
    }
}

inline vec3 random_ortho_vector(const vec3& v1) {
    vec3 tangent = unit_vector(v1);

    while (true) {
        vec3 candidate = random_unit_vector();
        vec3 perpendicular = cross(tangent, candidate);

        if (perpendicular.length_squared() > 1e-12) {
            return unit_vector(perpendicular);
        }
    }
}

inline vec3 random_on_hemisphere(const vec3& normal) {
    vec3 on_unit_sphere = random_unit_vector();
    if (dot(normal, on_unit_sphere) > 0) 
        return on_unit_sphere;
    else 
        return -on_unit_sphere;
    
}

inline vec3 reflect(const vec3& v, const vec3& n) {
    return v - 2*dot(v,n)*n;
}

inline vec3 refract(const vec3& uv, const vec3& n, double etai_over_etat) {
    auto cos_theta =  std::fmin(dot(-uv, n), 1.0);
    vec3 r_out_perp = etai_over_etat * (uv + cos_theta*n);
    vec3 r_out_parallel = -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * n;
    return r_out_perp + r_out_parallel;
}

inline vec3 normalize(const vec3& v) {
    return unit_vector(v);
}

struct ortho_basis {
    vec3 b0;
    vec3 b1;
    vec3 b2;
};

inline ortho_basis ortho_basis_from_vec(const vec3& v) {
    vec3 b0, b1, b2;
    b0 = unit_vector(v);
    double sign = copysignf(1.0f, float(b0.z()));
    const double a = -1.0f / (sign + b0.z());
    const double b = b0.x() * b0.y() * a;
    b1 = vec3(1.0f + sign * b0.x() * b0.x() * a, sign * b, -sign * b0.x());
    b2 = vec3(b, sign + b0.y() * b0.y() * a, -b0.y()); 
    ortho_basis basis;
    basis.b0 = b0; basis.b1 = b1; basis.b2 = b2;
    return basis;
}

inline vec3 to_basis(const ortho_basis& basis, const vec3& v) {
    return vec3(dot(v, basis.b1), dot(v, basis.b2), dot(v, basis.b0));
}

inline vec3 rotate(const vec3& v, const vec3& axis, double angle) {
    double cos_theta = std::cos(angle);
    double sin_theta = std::sin(angle);
    return unit_vector(v * cos_theta + cross(axis, v) * sin_theta + axis * dot(axis, v) * (1 - cos_theta));
}



#endif