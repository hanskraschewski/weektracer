#ifndef CURVE_SEGMENT_H
#define CURVE_SEGMENT_H


#include "../hittable.h"
#include "bezier_sweep.h"
#include <array>
#include <vector>


template<class Sweep>
class CurveSegment : public hittable {
    public:
        CurveSegment(shared_ptr<const Sweep> sweep, double t_min, double t_max) 
                : sweep(sweep), t_min(t_min), t_max(t_max) {
            bbox = sweep->get_bounding_box(t_min, t_max);
        }

        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            return sweep->hit_segment(r, ray_t, t_min, t_max, rec);
        }

        aabb bounding_box() const override { return bbox; }

    private:
        shared_ptr<const Sweep> sweep;
        double t_min, t_max;
        aabb bbox;
};

inline void add_circle_sweep(hittable_list& world, const std::array<point3, 4>& control_points, 
                    double r1, double r2, shared_ptr<material> mat, int n_segments = 8) {
    auto sweep = make_shared<CircleSweep>(control_points, mat, r1, r2);  

    double step_size = 1.0/double(n_segments);
    for (int i = 0; i < n_segments; i++) {
        auto t_min = (i == 0) ? 0.0 : i*step_size;
        auto t_max = (i == n_segments-1) ? 1.0 : (i+1)*step_size;
        world.add(make_shared<CurveSegment<CircleSweep>>(sweep, t_min, t_max));
    }
};

inline void add_ellipse_sweep(hittable_list& world, const std::array<point3, 4>& control_points, 
                    double a, double b, shared_ptr<material> mat, double radians = 0, int n_segments = 8) {
    auto sweep = make_shared<EllipseSweep>(control_points, mat, a, b, radians);  

    double step_size = 1.0/double(n_segments);
    for (int i = 0; i < n_segments; i++) {
        auto t_min = (i == 0) ? 0.0 : i*step_size;
        auto t_max = (i == n_segments-1) ? 1.0 : (i+1)*step_size;
        world.add(make_shared<CurveSegment<EllipseSweep>>(sweep, t_min, t_max));
    }
};

inline void add_ellipse_sweep(hittable_list& world, const std::array<point3, 4>& control_points, 
                    double a1, double a2, double b1, double b2, shared_ptr<material> mat,
                    double radians = 0, int n_segments = 8) {
    auto sweep = make_shared<EllipseSweep>(control_points, mat, a1, a2, b1, b2, radians);  

    double step_size = 1.0/double(n_segments);
    for (int i = 0; i < n_segments; i++) {
        auto t_min = (i == 0) ? 0.0 : i*step_size;
        auto t_max = (i == n_segments-1) ? 1.0 : (i+1)*step_size;
        world.add(make_shared<CurveSegment<EllipseSweep>>(sweep, t_min, t_max));
    }
};

inline void add_ellipse_strand(hittable_list& world, std::size_t length, const std::vector<std::array<point3, 4>>& control_points,
                 double a1, double a2, double b1, double b2, shared_ptr<material> mat, 
                 double radians = 0, int n_segments = 8, vec3 initial_frame = vec3()) {
    vec3 v1, v2;
    double step_size = 1.0/double(n_segments);

    for (std::size_t curve_index = 0; curve_index < length; ++curve_index) {
        double curve_start = double(curve_index) / length;
        double curve_end = double(curve_index + 1) / length;
        double curve_a1 = a1 * (1 - curve_start) + a2 * curve_start;
        double curve_a2 = a1 * (1 - curve_end) + a2 * curve_end;
        double curve_b1 = b1 * (1 - curve_start) + b2 * curve_start;
        double curve_b2 = b1 * (1 - curve_end) + b2 * curve_end;
        auto sweep = curve_index == 0
            ? (initial_frame.near_zero()
                ? make_shared<EllipseSweep>(control_points[curve_index], mat,
                                            curve_a1, curve_a2, curve_b1, curve_b2, radians/length)
                : make_shared<EllipseSweep>(control_points[curve_index], mat,
                                            curve_a1, curve_a2, curve_b1, curve_b2,
                                            initial_frame, radians/length))
            : make_shared<EllipseSweep>(control_points[curve_index], mat,
                                        curve_a1, curve_a2, curve_b1, curve_b2,
                                        v1, radians/length);

        for (int i = 0; i < n_segments; i++) {
            auto t_min = (i == 0) ? 0.0 : i*step_size;
            auto t_max = (i == n_segments-1) ? 1.0 : (i+1)*step_size;
            world.add(make_shared<CurveSegment<EllipseSweep>>(sweep, t_min, t_max));
        }

        if (curve_index + 1 < length)
            sweep->axes(1.0, v1, v2);
    }
};

#endif
