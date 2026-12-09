#ifndef CURVE_SEGMENT_H
#define CURVE_SEGMENT_H


#include "../hittable.h"
#include "bezier_sweep.h"
#include <array>
#include <vector>
#include <optional>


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

template<class Sweep>
void add_sweep_segments(
    hittable_list& world,
    shared_ptr<Sweep> sweep,
    int n_segments)
{
    n_segments = std::max(n_segments, 1);

    const double step = 1.0 / n_segments;

    for (int i = 0; i < n_segments; ++i) {
        double t_min = i == 0 ? 0.0 : i * step;
        double t_max = i + 1 == n_segments ? 1.0 : (i + 1) * step;

        world.add(make_shared<CurveSegment<Sweep>>(
            sweep, t_min, t_max));
    }
}

inline void add_circle_sweep(hittable_list& world, const std::array<point3, 4>& control_points, 
                    double r1, double r2, shared_ptr<material> mat, int n_segments = 8) {
    auto sweep = make_shared<CircleSweep>(control_points, mat, r1, r2);  

    add_sweep_segments(world, sweep, n_segments);
};

inline void add_ellipse_sweep(hittable_list& world, const std::array<point3, 4>& control_points, 
                    double a, double b, shared_ptr<material> mat, double radians = 0, int n_segments = 8) {
    EllipseData data;
    data.a1 = a; data.a2 = a; data.b1 = b; data.b2 = b;
    data.rotation = radians;
    auto sweep = make_shared<EllipseSweep>(control_points, mat, data);  

    add_sweep_segments(world, sweep, n_segments);
};

inline void add_ellipse_sweep(hittable_list& world, const std::array<point3, 4>& control_points, 
                    double a1, double a2, double b1, double b2, shared_ptr<material> mat,
                    double radians = 0, int n_segments = 8) {
    EllipseData data;
    data.a1 = a1; data.a2 = a2; data.b1 = b1; data.b2 = b2;
    data.rotation = radians;
    auto sweep = make_shared<EllipseSweep>(control_points, mat, data);  

    add_sweep_segments(world, sweep, n_segments);
};

inline void add_ellipse_strand(hittable_list& world, std::size_t length, const std::vector<std::array<point3, 4>>& control_points,
                 double a1, double a2, double b1, double b2, shared_ptr<material> mat, 
                 double rotation = 0, int n_segments = 8, vec3 initial_frame = vec3()) {
    vec3 v1, v2;
    double step_size = 1.0/double(n_segments);
    std::vector<double> arc_lengths(length);
    double strand_arc_length = 0.0;

    for (std::size_t i = 0; i < length; i++)
    {
        CubicBezier curve(control_points[i]);
        ArcLengthMap map(curve);

        arc_lengths[i] = map.get_length();
        strand_arc_length += arc_lengths[i];
    }
    double rotation_rate = strand_arc_length > 0 ? rotation / strand_arc_length : 0.0;
    

    for (std::size_t curve_index = 0; curve_index < length; ++curve_index) {
        double curve_start = double(curve_index) / length;
        double curve_end = double(curve_index + 1) / length;
        double curve_a1 = a1 * (1 - curve_start) + a2 * curve_start;
        double curve_a2 = a1 * (1 - curve_end) + a2 * curve_end;
        double curve_b1 = b1 * (1 - curve_start) + b2 * curve_start;
        double curve_b2 = b1 * (1 - curve_end) + b2 * curve_end;

        double rotation_amount = rotation_rate * arc_lengths[curve_index];
        EllipseData data;
        data.a1 = curve_a1; data.a2 = curve_a2; data.b1 = curve_b1; data.b2 = curve_b2;
        data.rotation = rotation_amount;
        if (curve_index != 0) data.initial_frame = v1;
        else if (!initial_frame.near_zero()) data.initial_frame = initial_frame;

        auto sweep = make_shared<EllipseSweep>(control_points[curve_index], mat, data);

        add_sweep_segments(world, sweep, n_segments);

        if (curve_index + 1 < length)
            sweep->axes(1.0, v1, v2);
    }
};

#endif
