#ifndef CUBIC_BEZIER_H
#define CUBIC_BEZIER_H

#include "intersectors.h"
#include "cubic_bezier.h"
#include <array>
#include <optional>


class RaySpace {
    public:
        RaySpace(const ray& r) {
            origin = r.origin();
            basis = ortho_basis_from_vec(r.direction());
        }
        
        point3 to_local_point(const point3& p) const {
            return to_basis(basis, p - origin);
        }
        vec3 to_local_vec(const vec3& v) const {
            return to_basis(basis, v);
        }
    
    private:
        point3 origin;
        ortho_basis basis;
};

class CubicBezier {
    public:
        CubicBezier(const std::array<point3, 4>& control_points){
            u0 = control_points[0];
            u1 = 3*(control_points[1] - control_points[0]);
            u2 = 3*(control_points[0]-2*control_points[1]+control_points[2]);
            u3 = -control_points[0]+3*control_points[1]-3*control_points[2]+control_points[3];
        }

        point3 curve_point(double t) const {
            return ((u3 * t + u2) * t + u1) * t + u0;
        }

        point3 curve_point(double t, const point3& u0, const vec3& u1, const vec3& u2, const vec3&  u3) const {
            return ((u3 * t + u2) * t + u1) * t + u0;
        }

        point3 tangent(double t) const {
            return (3 * u3 * t + 2 * u2) * t + u1;
        }

        point3 tangent(double t,  const point3& u0, const vec3& u1, const vec3& u2, const vec3&  u3) const {
            return (3 * u3 * t + 2 * u2) * t + u1;
        }

        void to_rcc(RaySpace ray_space, point3& u0_rcc, vec3& u1_rcc, vec3& u2_rcc, vec3& u3_rcc) const {
            u0_rcc = ray_space.to_local_point(u0);
            u1_rcc = ray_space.to_local_vec(u1);
            u2_rcc = ray_space.to_local_vec(u2);
            u3_rcc = ray_space.to_local_vec(u3); 
        }

    private:
        vec3 u0, u1, u2, u3;
};


class ArcLengthMap {
    public: 
        ArcLengthMap(const CubicBezier& curve, int n_samples = 200) {
            n_samples = std::max(n_samples, 2);
            samples.resize(n_samples);
            step = 1.0 / (n_samples - 1);
            samples[0] = 0.0;
            vec3 prev_point = curve.curve_point(0.0);
            for (int i = 1; i < n_samples; ++i) {
                double t = i * step;
                vec3 current_point = curve.curve_point(t);
                samples[i] = samples[i - 1] + (current_point - prev_point).length();
                prev_point = current_point;
            }
            length = samples.back();
        }

        double get_s(double t) const {
            t = std::clamp(t, 0.0, 1.0);
            double u = t / step;
            int last = int(samples.size()) - 2;
            int lower = std::clamp(int(std::floor(u)), 0, last);
            double k = u - lower;    

            return samples[lower] * (1.0 - k) + samples[lower + 1] * k;
        }

        double get_s_normalized(double t) const {
            return length > 0.0 ? get_s(t) / length : t;  // degenerate curve: fall back to t
        }

        double get_length() const {
            return length;
        }
    private:
        std::vector<double> samples;
        double step;
        double length;

};
#endif