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
    EllipseData data;
    data.a1 = a; data.a2 = a; data.b1 = b; data.b2 = b;
    data.rotation = radians;
    auto sweep = make_shared<EllipseSweep>(control_points, mat, data);  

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
    EllipseData data;
    data.a1 = a1; data.a2 = a2; data.b1 = b1; data.b2 = b2;
    data.rotation = radians;
    auto sweep = make_shared<EllipseSweep>(control_points, mat, data);  

    double step_size = 1.0/double(n_segments);
    for (int i = 0; i < n_segments; i++) {
        auto t_min = (i == 0) ? 0.0 : i*step_size;
        auto t_max = (i == n_segments-1) ? 1.0 : (i+1)*step_size;
        world.add(make_shared<CurveSegment<EllipseSweep>>(sweep, t_min, t_max));
    }
};

inline void add_ellipse_strand(hittable_list& world, std::size_t length, const std::vector<std::array<point3, 4>>& control_points,
                 double a1, double a2, double b1, double b2, shared_ptr<material> mat, 
                 double rotation = 0, int n_segments = 8, vec3 initial_frame = vec3()) {
    vec3 v1, v2;
    double step_size = 1.0/double(n_segments);
    
    double strand_arc_length = 0.0;
    std::vector<ArcLengthMap> arc_length_maps;
    for (std::size_t i = 0; i < length; i++)
    {
        CubicBezier curve(control_points[i]);
        ArcLengthMap arc_length_mapp(curve);

        strand_arc_length += arc_length_mapp.get_length();
        arc_length_maps.push_back(arc_length_mapp);
    }
    double rotation_rate = strand_arc_length > 0 ? rotation / strand_arc_length : 0.0;
    

    for (std::size_t curve_index = 0; curve_index < length; ++curve_index) {
        double curve_start = double(curve_index) / length;
        double curve_end = double(curve_index + 1) / length;
        double curve_a1 = a1 * (1 - curve_start) + a2 * curve_start;
        double curve_a2 = a1 * (1 - curve_end) + a2 * curve_end;
        double curve_b1 = b1 * (1 - curve_start) + b2 * curve_start;
        double curve_b2 = b1 * (1 - curve_end) + b2 * curve_end;

        double rotation_amount = rotation_rate * arc_length_maps[curve_index].get_length();
        EllipseData data;
        data.a1 = curve_a1; data.a2 = curve_a2; data.b1 = curve_b1; data.b2 = curve_b2;
        data.rotation = rotation_amount;
        data.arc_map = &arc_length_maps[curve_index];
        if (curve_index != 0) data.initial_frame = v1;
        else if (!initial_frame.near_zero()) data.initial_frame = initial_frame;

        auto sweep = make_shared<EllipseSweep>(control_points[curve_index], mat, data);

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
