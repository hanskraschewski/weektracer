#ifndef SWEEPTEST_H
#define SWEEPTEST_H

#include "../rtweekend.h"
#include "../bvh.h"
#include "../camera.h"
#include "../framebuffer.h"
#include "../renderer.h"
#include "../sphere.h"
#include "curve_segment.h"
inline void strands() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.8, 0.8, 0.0));
    world.add(make_shared<sphere>(point3(0, -100.5, -1.0), 100.0, ground_material));

    auto metallic = make_shared<metal>(color(0.6, 0.6, 0.6), 0.0);
    std::array<point3, 4> control_points1 = {
        point3(0.8, 0.95, -1.2),
        point3(1.05, 1.75, -1.0),
        point3(1.55, 0.8, 0.6),
        point3(1.8, 1.25, 0.9)
    };

    auto glass = make_shared<dielectric>(1.5);
    std::array<point3, 4> control_points2 = {
        point3(1.9, 0.35, -0.75),
        point3(1.55, 0.35, -0.75),
        point3(1.1, 0.6, -0.65),
        point3(0.7, 0.45, -0.55)
    };

    auto lambert = make_shared<lambertian>(color(0.8, 0.2, 1.0));
    std::array<point3, 4> control_points3 = {
        point3(1.9, 0.3, 0.5),
        point3(1.55, 0.3, 0.5),
        point3(1.0, 0.5, 1.0),
        point3(0.6, 0.35, 1.2)
    };

    add_circle_sweep(world, control_points1, 0.06, 0.01, metallic);
    add_circle_sweep(world, control_points2, 0.06, 0.01, glass);
    add_circle_sweep(world, control_points3, 0.06, 0.01, lambert);
    //world.add(make_shared<bezier_hair_curve>(control_points1, 0.06, 0.01, metallic));
    //world.add(make_shared<bezier_hair_curve>(control_points2, 0.06, 0.01, metallic));
    //world.add(make_shared<bezier_hair_curve>(control_points3, 0.06, 0.01, lambert));
    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1920;
    cam.samples_per_pixel = 100;
    cam.max_depth = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov = 30;
    cam.lookfrom = point3(4, 0.7, 0);
    cam.lookat   = point3(0, 0.7, 0);
    cam.vup      = vec3(0,1,0);
    cam.defocus_angle = 0;
    cam.focus_dist = 4.0;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}
inline void bezier_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.45, 0.45, 0.45));
    world.add(make_shared<sphere>(point3(0, -100.5, 0), 100.0, ground_material));

    for (int row = 0; row < 10; ++row) {
        for (int column = 0; column < 10; ++column) {
            double x = (column - 4.5) * 0.45;
            double z = (row - 4.5) * 0.45;
            double height = 0.8 + 0.08 * ((row * 3 + column * 7) % 10);
            double bend = 0.08 + 0.025 * (column % 5);
            double radius = 0.015 + 0.005 * ((row * 7 + column * 3) % 10);

            std::array<point3, 4> control_points = {
                point3(x, -0.48, z),
                point3(x + bend, -0.48 + height / 3.0, z - bend * 0.5),
                point3(x - bend, -0.48 + 2.0 * height / 3.0, z + bend * 0.5),
                point3(x + 0.04 * (row % 3 - 1), -0.48 + height, z)
            };
            auto strand_material = make_shared<lambertian>(color(
                0.18 + 0.065 * column,
                0.2 + 0.06 * row,
                0.75 - 0.035 * column));

            add_circle_sweep(world, control_points, radius, radius * 0.55, strand_material);
        }
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 1.0;
    cam.image_width = 1000;
    cam.samples_per_pixel = 50;
    cam.max_depth = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov = 25;
    cam.lookfrom = point3(7, 5, 9);
    cam.lookat = point3(0, 0.2, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 10;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void elliptic_sweep_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.42, 0.42, 0.42));
    world.add(make_shared<sphere>(point3(0, -100.0, 0), 100.0, ground_material));

    struct SweepCase {
        double a;
        double b;
        color tint;
        std::array<vec3, 4> control_offsets;
    };
    const std::array<SweepCase, 9> cases = {{
        {0.09, 0.09, color(0.85, 0.3, 0.18), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.12, 0.10, color(0.9, 0.65, 0.16), {{
            vec3(-0.7, -0.25, 0.0), vec3(-0.25, 0.3, 0.0),
            vec3(0.25, 0.3, 0.0), vec3(0.7, -0.25, 0.0)
        }}},
        {0.20, 0.04, color(0.3, 0.75, 0.32), {{
            vec3(-0.7, -0.2, 0.0), vec3(-0.25, 0.35, -0.35),
            vec3(0.25, -0.35, 0.35), vec3(0.7, 0.2, 0.0)
        }}},
        {0.22, 0.025, color(0.2, 0.55, 0.9), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.025, 0.22, color(0.7, 0.32, 0.82), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.16, 0.045, color(0.15, 0.72, 0.78), {{
            vec3(0.0, -0.55, 0.0), vec3(-0.3, -0.18, 0.05),
            vec3(0.3, 0.18, -0.05), vec3(0.0, 0.55, 0.0)
        }}},
        {0.10, 0.07, color(0.9, 0.38, 0.55), {{
            vec3(-0.65, -0.25, 0.0), vec3(-0.6, 0.55, 0.25),
            vec3(0.6, 0.55, -0.25), vec3(0.65, -0.25, 0.0)
        }}},
        {0.12, 0.035, color(0.55, 0.68, 0.22), {{
            vec3(-0.72, -0.03, 0.0), vec3(-0.24, -0.01, 0.0),
            vec3(0.24, 0.01, 0.0), vec3(0.72, 0.03, 0.0)
        }}},
        {0.10, 0.05, color(0.92, 0.52, 0.18), {{
            vec3(-0.3, 0.0, 0.0), vec3(-0.3, 0.3, 0.0),
            vec3(0.3, 0.3, 0.23), vec3(0.3, 0.3, 0.0)
        }}}
    }};

    int strand_index = 0;
    for (int i = 0; i < static_cast<int>(cases.size()); ++i) {
        int column = i % 3;
        int row = i / 3;
        point3 anchor((column - 1) * 2.5, 0.95 + row * 1.65, 0.0);
        std::array<point3, 4> control_points;
        for (int j = 0; j < static_cast<int>(control_points.size()); ++j)
            control_points[j] = anchor + cases[i].control_offsets[j];

        control_points[3][2] = anchor.z() + 0.7;
        control_points[2] = point3(control_points[3].x(), control_points[3].y(),
                                   anchor.z() + 0.23);

        if (i == 6) {
            for (auto& control_point : control_points) {
                vec3 offset = control_point - anchor;
                control_point = anchor + vec3(-offset.z(), offset.y(), offset.x());
            }
        }

        shared_ptr<material> strand_material;
        if (strand_index % 2 == 0)
            strand_material = make_shared<metal>(cases[i].tint, 0.05);
        else
            strand_material = make_shared<lambertian>(cases[i].tint);
        add_ellipse_sweep(world, control_points,
                          cases[i].a, cases[i].a * 0.45,
                          cases[i].b, cases[i].b * 1.8,
                          strand_material, 1);
        ++strand_index;
    }

    // Matching endpoint derivatives keep each three-curve strand C1-continuous.
    const std::array<std::array<point3, 4>, 3> chain_segments = {{
        {{point3(-0.8, 0.0, -0.7), point3(-0.6, 0.15, -0.45),
          point3(-0.35, 0.35, -0.2), point3(-0.1, 0.4, 0.0)}},
        {{point3(-0.1, 0.4, 0.0), point3(0.15, 0.45, 0.2),
          point3(0.35, 0.25, 0.4), point3(0.5, 0.0, 0.6)}},
        {{point3(0.5, 0.0, 0.6), point3(0.65, -0.25, 0.8),
          point3(0.7, -0.1, 1.05), point3(0.7, -0.1, 1.3)}}
    }};
    const std::array<double, 3> chain_angles = {-0.45, 0.0, 0.45};
    const std::array<double, 3> chain_scales = {0.8, 1.0, 1.2};
    for (int strand = 0; strand < 3; ++strand) {
        point3 anchor((strand - 1) * 2.5, 5.75, 0.0);
        double cos_angle = std::cos(chain_angles[strand]);
        double sin_angle = std::sin(chain_angles[strand]);
        shared_ptr<material> strand_material;
        color tint(0.25 + 0.2 * strand, 0.7 - 0.15 * strand, 0.85);
        if (strand_index % 2 == 0)
            strand_material = make_shared<metal>(tint, 0.05);
        else
            strand_material = make_shared<lambertian>(tint);

        std::vector<std::array<point3, 4>> control_points;
        control_points.reserve(chain_segments.size());
        for (const auto& segment : chain_segments) {
            std::array<point3, 4> curve_control_points;
            for (int i = 0; i < static_cast<int>(curve_control_points.size()); ++i) {
                double x = chain_scales[strand] * segment[i].x();
                double y = chain_scales[strand] * segment[i].y();
                curve_control_points[i] = anchor + vec3(
                    cos_angle * x - sin_angle * y,
                    sin_angle * x + cos_angle * y,
                    segment[i].z());
            }
            control_points.push_back(curve_control_points);
        }
        add_ellipse_strand(world, control_points.size(), control_points,
                           0.16, 0.07, 0.045, 0.14,
                           strand_material, 1);
        ++strand_index;
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 12.0 / 9.0;
    cam.image_width = 5000;
    cam.samples_per_pixel = 60;
    cam.max_depth = 40;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 30;
    cam.lookfrom = point3(0, 3.1, 14);
    cam.lookat = point3(0, 3.1, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 14.2;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void circular_sweep_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.42, 0.42, 0.42));
    world.add(make_shared<sphere>(point3(0, -100.0, 0), 100.0, ground_material));

    struct SweepCase {
        double a;
        double b;
        color tint;
        std::array<vec3, 4> control_offsets;
    };
    const std::array<SweepCase, 9> cases = {{
        {0.09, 0.09, color(0.85, 0.3, 0.18), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.12, 0.10, color(0.9, 0.65, 0.16), {{
            vec3(-0.7, -0.25, 0.0), vec3(-0.25, 0.3, 0.0),
            vec3(0.25, 0.3, 0.0), vec3(0.7, -0.25, 0.0)
        }}},
        {0.20, 0.04, color(0.3, 0.75, 0.32), {{
            vec3(-0.7, -0.2, 0.0), vec3(-0.25, 0.35, -0.35),
            vec3(0.25, -0.35, 0.35), vec3(0.7, 0.2, 0.0)
        }}},
        {0.22, 0.025, color(0.2, 0.55, 0.9), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.025, 0.22, color(0.7, 0.32, 0.82), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.16, 0.045, color(0.15, 0.72, 0.78), {{
            vec3(0.0, -0.55, 0.0), vec3(-0.3, -0.18, 0.05),
            vec3(0.3, 0.18, -0.05), vec3(0.0, 0.55, 0.0)
        }}},
        {0.10, 0.07, color(0.9, 0.38, 0.55), {{
            vec3(-0.65, -0.25, 0.0), vec3(-0.6, 0.55, 0.25),
            vec3(0.6, 0.55, -0.25), vec3(0.65, -0.25, 0.0)
        }}},
        {0.12, 0.035, color(0.55, 0.68, 0.22), {{
            vec3(-0.72, -0.03, 0.0), vec3(-0.24, -0.01, 0.0),
            vec3(0.24, 0.01, 0.0), vec3(0.72, 0.03, 0.0)
        }}},
        {0.10, 0.05, color(0.92, 0.52, 0.18), {{
            vec3(-0.3, 0.0, 0.0), vec3(-0.3, 0.3, 0.0),
            vec3(0.3, 0.3, 0.23), vec3(0.3, 0.3, 0.0)
        }}}
    }};

    int strand_index = 0;
    for (int i = 0; i < static_cast<int>(cases.size()); ++i) {
        int column = i % 3;
        int row = i / 3;
        point3 anchor((column - 1) * 2.5, 0.95 + row * 1.65, 0.0);
        std::array<point3, 4> control_points;
        for (int j = 0; j < static_cast<int>(control_points.size()); ++j)
            control_points[j] = anchor + cases[i].control_offsets[j];

        control_points[3][2] = anchor.z() + 0.7;
        control_points[2] = point3(control_points[3].x(), control_points[3].y(),
                                   anchor.z() + 0.23);

        if (i == 6) {
            for (auto& control_point : control_points) {
                vec3 offset = control_point - anchor;
                control_point = anchor + vec3(-offset.z(), offset.y(), offset.x());
            }
        }

        shared_ptr<material> strand_material;
        if (strand_index % 2 == 0)
            strand_material = make_shared<metal>(cases[i].tint, 0.05);
        else
            strand_material = make_shared<lambertian>(cases[i].tint);

        double radius_start = (cases[i].a + cases[i].b) / 2.0;
        double radius_end = (cases[i].a * 0.45 + cases[i].b * 1.8) / 2.0;
        add_circle_sweep(world, control_points, radius_start, radius_end,
                         strand_material, 1);
        ++strand_index;
    }

    const std::array<std::array<point3, 4>, 3> chain_segments = {{
        {{point3(-0.8, 0.0, -0.7), point3(-0.6, 0.15, -0.45),
          point3(-0.35, 0.35, -0.2), point3(-0.1, 0.4, 0.0)}},
        {{point3(-0.1, 0.4, 0.0), point3(0.15, 0.45, 0.2),
          point3(0.35, 0.25, 0.4), point3(0.5, 0.0, 0.6)}},
        {{point3(0.5, 0.0, 0.6), point3(0.65, -0.25, 0.8),
          point3(0.7, -0.1, 1.05), point3(0.7, -0.1, 1.3)}}
    }};
    const std::array<double, 3> chain_angles = {-0.45, 0.0, 0.45};
    const std::array<double, 3> chain_scales = {0.8, 1.0, 1.2};
    for (int strand = 0; strand < 3; ++strand) {
        point3 anchor((strand - 1) * 2.5, 5.75, 0.0);
        double cos_angle = std::cos(chain_angles[strand]);
        double sin_angle = std::sin(chain_angles[strand]);
        shared_ptr<material> strand_material;
        color tint(0.25 + 0.2 * strand, 0.7 - 0.15 * strand, 0.85);
        if (strand_index % 2 == 0)
            strand_material = make_shared<metal>(tint, 0.05);
        else
            strand_material = make_shared<lambertian>(tint);

        for (std::size_t curve_index = 0; curve_index < chain_segments.size(); ++curve_index) {
            const auto& segment = chain_segments[curve_index];
            std::array<point3, 4> control_points;
            for (int i = 0; i < static_cast<int>(control_points.size()); ++i) {
                double x = chain_scales[strand] * segment[i].x();
                double y = chain_scales[strand] * segment[i].y();
                control_points[i] = anchor + vec3(
                    cos_angle * x - sin_angle * y,
                    sin_angle * x + cos_angle * y,
                    segment[i].z());
            }

            double radius_start = 0.16 * (1.0 - double(curve_index) / chain_segments.size())
                                + 0.07 * double(curve_index) / chain_segments.size();
            double radius_end = 0.16 * (1.0 - double(curve_index + 1) / chain_segments.size())
                              + 0.07 * double(curve_index + 1) / chain_segments.size();
            add_circle_sweep(world, control_points, radius_start, radius_end,
                             strand_material, 1);
        }
        ++strand_index;
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 12.0 / 9.0;
    cam.image_width = 3200;
    cam.samples_per_pixel = 60;
    cam.max_depth = 40;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 30;
    cam.lookfrom = point3(0, 3.1, 14);
    cam.lookat = point3(0, 3.1, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 14.2;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void circular_ellipse_sweep_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.42, 0.42, 0.42));
    world.add(make_shared<sphere>(point3(0, -100.0, 0), 100.0, ground_material));

    struct SweepCase {
        double a;
        double b;
        color tint;
        std::array<vec3, 4> control_offsets;
    };
    const std::array<SweepCase, 9> cases = {{
        {0.09, 0.09, color(0.85, 0.3, 0.18), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.12, 0.10, color(0.9, 0.65, 0.16), {{
            vec3(-0.7, -0.25, 0.0), vec3(-0.25, 0.3, 0.0),
            vec3(0.25, 0.3, 0.0), vec3(0.7, -0.25, 0.0)
        }}},
        {0.20, 0.04, color(0.3, 0.75, 0.32), {{
            vec3(-0.7, -0.2, 0.0), vec3(-0.25, 0.35, -0.35),
            vec3(0.25, -0.35, 0.35), vec3(0.7, 0.2, 0.0)
        }}},
        {0.22, 0.025, color(0.2, 0.55, 0.9), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.025, 0.22, color(0.7, 0.32, 0.82), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.16, 0.045, color(0.15, 0.72, 0.78), {{
            vec3(0.0, -0.55, 0.0), vec3(-0.3, -0.18, 0.05),
            vec3(0.3, 0.18, -0.05), vec3(0.0, 0.55, 0.0)
        }}},
        {0.10, 0.07, color(0.9, 0.38, 0.55), {{
            vec3(-0.65, -0.25, 0.0), vec3(-0.6, 0.55, 0.25),
            vec3(0.6, 0.55, -0.25), vec3(0.65, -0.25, 0.0)
        }}},
        {0.12, 0.035, color(0.55, 0.68, 0.22), {{
            vec3(-0.72, -0.03, 0.0), vec3(-0.24, -0.01, 0.0),
            vec3(0.24, 0.01, 0.0), vec3(0.72, 0.03, 0.0)
        }}},
        {0.10, 0.05, color(0.92, 0.52, 0.18), {{
            vec3(-0.3, 0.0, 0.0), vec3(-0.3, 0.3, 0.0),
            vec3(0.3, 0.3, 0.23), vec3(0.3, 0.3, 0.0)
        }}}
    }};

    int strand_index = 0;
    for (int i = 0; i < static_cast<int>(cases.size()); ++i) {
        int column = i % 3;
        int row = i / 3;
        point3 anchor((column - 1) * 2.5, 0.95 + row * 1.65, 0.0);
        std::array<point3, 4> control_points;
        for (int j = 0; j < static_cast<int>(control_points.size()); ++j)
            control_points[j] = anchor + cases[i].control_offsets[j];

        control_points[3][2] = anchor.z() + 0.7;
        control_points[2] = point3(control_points[3].x(), control_points[3].y(),
                                   anchor.z() + 0.23);

        if (i == 6) {
            for (auto& control_point : control_points) {
                vec3 offset = control_point - anchor;
                control_point = anchor + vec3(-offset.z(), offset.y(), offset.x());
            }
        }

        shared_ptr<material> strand_material;
        if (strand_index % 2 == 0)
            strand_material = make_shared<metal>(cases[i].tint, 0.05);
        else
            strand_material = make_shared<lambertian>(cases[i].tint);

        double radius_start = (cases[i].a + cases[i].b) / 2.0;
        double radius_end = (cases[i].a * 0.45 + cases[i].b * 1.8) / 2.0;
        add_ellipse_sweep(world, control_points,
                          radius_start, radius_end, radius_start, radius_end,
                          strand_material, 1);
        ++strand_index;
    }

    const std::array<std::array<point3, 4>, 3> chain_segments = {{
        {{point3(-0.8, 0.0, -0.7), point3(-0.6, 0.15, -0.45),
          point3(-0.35, 0.35, -0.2), point3(-0.1, 0.4, 0.0)}},
        {{point3(-0.1, 0.4, 0.0), point3(0.15, 0.45, 0.2),
          point3(0.35, 0.25, 0.4), point3(0.5, 0.0, 0.6)}},
        {{point3(0.5, 0.0, 0.6), point3(0.65, -0.25, 0.8),
          point3(0.7, -0.1, 1.05), point3(0.7, -0.1, 1.3)}}
    }};
    const std::array<double, 3> chain_angles = {-0.45, 0.0, 0.45};
    const std::array<double, 3> chain_scales = {0.8, 1.0, 1.2};
    for (int strand = 0; strand < 3; ++strand) {
        point3 anchor((strand - 1) * 2.5, 5.75, 0.0);
        double cos_angle = std::cos(chain_angles[strand]);
        double sin_angle = std::sin(chain_angles[strand]);
        shared_ptr<material> strand_material;
        color tint(0.25 + 0.2 * strand, 0.7 - 0.15 * strand, 0.85);
        if (strand_index % 2 == 0)
            strand_material = make_shared<metal>(tint, 0.05);
        else
            strand_material = make_shared<lambertian>(tint);

        for (std::size_t curve_index = 0; curve_index < chain_segments.size(); ++curve_index) {
            const auto& segment = chain_segments[curve_index];
            std::array<point3, 4> control_points;
            for (int i = 0; i < static_cast<int>(control_points.size()); ++i) {
                double x = chain_scales[strand] * segment[i].x();
                double y = chain_scales[strand] * segment[i].y();
                control_points[i] = anchor + vec3(
                    cos_angle * x - sin_angle * y,
                    sin_angle * x + cos_angle * y,
                    segment[i].z());
            }

            double radius_start = 0.16 * (1.0 - double(curve_index) / chain_segments.size())
                                + 0.07 * double(curve_index) / chain_segments.size();
            double radius_end = 0.16 * (1.0 - double(curve_index + 1) / chain_segments.size())
                              + 0.07 * double(curve_index + 1) / chain_segments.size();
            add_ellipse_sweep(world, control_points,
                              radius_start, radius_end, radius_start, radius_end,
                              strand_material, 1);
        }
        ++strand_index;
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 12.0 / 9.0;
    cam.image_width = 5000;
    cam.samples_per_pixel = 60;
    cam.max_depth = 40;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 30;
    cam.lookfrom = point3(0, 3.1, 14);
    cam.lookat = point3(0, 3.1, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 14.2;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void constant_circular_ellipse_sweep_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.42, 0.42, 0.42));
    world.add(make_shared<sphere>(point3(0, -100.0, 0), 100.0, ground_material));

    struct SweepCase {
        double a;
        double b;
        color tint;
        std::array<vec3, 4> control_offsets;
    };
    const std::array<SweepCase, 9> cases = {{
        {0.09, 0.09, color(0.85, 0.3, 0.18), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.12, 0.10, color(0.9, 0.65, 0.16), {{
            vec3(-0.7, -0.25, 0.0), vec3(-0.25, 0.3, 0.0),
            vec3(0.25, 0.3, 0.0), vec3(0.7, -0.25, 0.0)
        }}},
        {0.20, 0.04, color(0.3, 0.75, 0.32), {{
            vec3(-0.7, -0.2, 0.0), vec3(-0.25, 0.35, -0.35),
            vec3(0.25, -0.35, 0.35), vec3(0.7, 0.2, 0.0)
        }}},
        {0.22, 0.025, color(0.2, 0.55, 0.9), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.025, 0.22, color(0.7, 0.32, 0.82), {{
            vec3(-0.7, 0.0, 0.0), vec3(-0.23, 0.0, 0.0),
            vec3(0.23, 0.0, 0.0), vec3(0.7, 0.0, 0.0)
        }}},
        {0.16, 0.045, color(0.15, 0.72, 0.78), {{
            vec3(0.0, -0.55, 0.0), vec3(-0.3, -0.18, 0.05),
            vec3(0.3, 0.18, -0.05), vec3(0.0, 0.55, 0.0)
        }}},
        {0.10, 0.07, color(0.9, 0.38, 0.55), {{
            vec3(-0.65, -0.25, 0.0), vec3(-0.6, 0.55, 0.25),
            vec3(0.6, 0.55, -0.25), vec3(0.65, -0.25, 0.0)
        }}},
        {0.12, 0.035, color(0.55, 0.68, 0.22), {{
            vec3(-0.72, -0.03, 0.0), vec3(-0.24, -0.01, 0.0),
            vec3(0.24, 0.01, 0.0), vec3(0.72, 0.03, 0.0)
        }}},
        {0.10, 0.05, color(0.92, 0.52, 0.18), {{
            vec3(-0.3, 0.0, 0.0), vec3(-0.3, 0.3, 0.0),
            vec3(0.3, 0.3, 0.23), vec3(0.3, 0.3, 0.0)
        }}}
    }};

    int strand_index = 0;
    for (int i = 0; i < static_cast<int>(cases.size()); ++i) {
        int column = i % 3;
        int row = i / 3;
        point3 anchor((column - 1) * 2.5, 0.95 + row * 1.65, 0.0);
        std::array<point3, 4> control_points;
        for (int j = 0; j < static_cast<int>(control_points.size()); ++j)
            control_points[j] = anchor + cases[i].control_offsets[j];

        control_points[3][2] = anchor.z() + 0.7;
        control_points[2] = point3(control_points[3].x(), control_points[3].y(),
                                   anchor.z() + 0.23);

        if (i == 6) {
            for (auto& control_point : control_points) {
                vec3 offset = control_point - anchor;
                control_point = anchor + vec3(-offset.z(), offset.y(), offset.x());
            }
        }

        shared_ptr<material> strand_material;
        if (strand_index % 2 == 0)
            strand_material = make_shared<metal>(cases[i].tint, 0.05);
        else
            strand_material = make_shared<lambertian>(cases[i].tint);

        double radius = (cases[i].a + cases[i].b) / 2.0;
        add_ellipse_sweep(world, control_points, radius, radius, radius, radius,
                          strand_material, 8);
        ++strand_index;
    }

    const std::array<std::array<point3, 4>, 3> chain_segments = {{
        {{point3(-0.8, 0.0, -0.7), point3(-0.6, 0.15, -0.45),
          point3(-0.35, 0.35, -0.2), point3(-0.1, 0.4, 0.0)}},
        {{point3(-0.1, 0.4, 0.0), point3(0.15, 0.45, 0.2),
          point3(0.35, 0.25, 0.4), point3(0.5, 0.0, 0.6)}},
        {{point3(0.5, 0.0, 0.6), point3(0.65, -0.25, 0.8),
          point3(0.7, -0.1, 1.05), point3(0.7, -0.1, 1.3)}}
    }};
    const std::array<double, 3> chain_angles = {-0.45, 0.0, 0.45};
    const std::array<double, 3> chain_scales = {0.8, 1.0, 1.2};
    for (int strand = 0; strand < 3; ++strand) {
        point3 anchor((strand - 1) * 2.5, 5.75, 0.0);
        double cos_angle = std::cos(chain_angles[strand]);
        double sin_angle = std::sin(chain_angles[strand]);
        shared_ptr<material> strand_material;
        color tint(0.25 + 0.2 * strand, 0.7 - 0.15 * strand, 0.85);
        if (strand_index % 2 == 0)
            strand_material = make_shared<metal>(tint, 0.05);
        else
            strand_material = make_shared<lambertian>(tint);

        for (std::size_t curve_index = 0; curve_index < chain_segments.size(); ++curve_index) {
            const auto& segment = chain_segments[curve_index];
            std::array<point3, 4> control_points;
            for (int i = 0; i < static_cast<int>(control_points.size()); ++i) {
                double x = chain_scales[strand] * segment[i].x();
                double y = chain_scales[strand] * segment[i].y();
                control_points[i] = anchor + vec3(
                    cos_angle * x - sin_angle * y,
                    sin_angle * x + cos_angle * y,
                    segment[i].z());
            }

            double radius = 0.16 * (1.0 - (double(curve_index) + 0.5) / chain_segments.size())
                          + 0.07 * (double(curve_index) + 0.5) / chain_segments.size();
            add_ellipse_sweep(world, control_points, radius, radius, radius, radius,
                              strand_material, 1);
        }
        ++strand_index;
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 12.0 / 9.0;
    cam.image_width = 5000;
    cam.samples_per_pixel = 60;
    cam.max_depth = 40;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 30;
    cam.lookfrom = point3(0, 3.1, 14);
    cam.lookat = point3(0, 3.1, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 14.2;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void elliptic_strand_caps_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.42, 0.42, 0.42));
    world.add(make_shared<sphere>(point3(0, -100.0, 0), 100.0, ground_material));

    const std::array<std::array<point3, 4>, 3> curve_shape = {{
        {{point3(-0.75, 0.0, 0.45), point3(-0.75, 0.0, 0.15),
          point3(-0.45, 0.15, -0.25), point3(-0.15, 0.25, -0.35)}},
        {{point3(-0.15, 0.25, -0.35), point3(0.15, 0.35, -0.45),
          point3(0.45, 0.4, -0.45), point3(0.65, 0.35, -0.3)}},
        {{point3(0.65, 0.35, -0.3), point3(0.85, 0.3, -0.15),
          point3(0.85, 0.05, 0.15), point3(0.85, 0.05, 0.45)}}
    }};
    const std::array<color, 6> tints = {{
        color(0.9, 0.25, 0.2), color(0.9, 0.6, 0.15),
        color(0.2, 0.7, 0.3), color(0.15, 0.55, 0.9),
        color(0.65, 0.3, 0.8), color(0.9, 0.35, 0.6)
    }};

    constexpr double round_radius = 0.14;
    constexpr double flat_radius = 0.025;
    for (int strand = 0; strand < static_cast<int>(tints.size()); ++strand) {
        point3 anchor((strand % 3 - 1) * 3.0, 1.4 + (strand / 3) * 1.4, 2.5);
        shared_ptr<material> strand_material;
        if (strand % 2 == 0)
            strand_material = make_shared<metal>(tints[strand], 0.05);
        else
            strand_material = make_shared<lambertian>(tints[strand]);

        vec3 frame;
        for (int curve_index = 0; curve_index < static_cast<int>(curve_shape.size()); ++curve_index) {
            std::array<point3, 4> control_points;
            for (int point_index = 0; point_index < static_cast<int>(control_points.size()); ++point_index)
                control_points[point_index] = anchor + curve_shape[curve_index][point_index];

            double a_start, a_end, b_start, b_end;
            if (strand < 4) {
                double start_a = (strand % 2 == 0) ? round_radius : flat_radius;
                double start_b = (strand % 2 == 0) ? flat_radius : round_radius;
                double end_a = start_b;
                double end_b = start_a;
                double t_start = double(curve_index) / curve_shape.size();
                double t_end = double(curve_index + 1) / curve_shape.size();
                a_start = start_a * (1.0 - t_start) + end_a * t_start;
                a_end = start_a * (1.0 - t_end) + end_a * t_end;
                b_start = start_b * (1.0 - t_start) + end_b * t_start;
                b_end = start_b * (1.0 - t_end) + end_b * t_end;
            } else if (strand == 4) {
                a_start = curve_index == 0 ? round_radius : flat_radius;
                a_end = curve_index == 2 ? round_radius : flat_radius;
                b_start = round_radius;
                b_end = round_radius;
            } else {
                a_start = round_radius;
                a_end = round_radius;
                b_start = curve_index == 0 ? round_radius : flat_radius;
                b_end = curve_index == 2 ? round_radius : flat_radius;
            }

            EllipseData sweep_data;
            sweep_data.a1 = a_start;
            sweep_data.a2 = a_end;
            sweep_data.b1 = b_start;
            sweep_data.b2 = b_end;
            if (curve_index != 0)
                sweep_data.initial_frame = frame;
            auto sweep = make_shared<EllipseSweep>(
                control_points, strand_material, sweep_data);
            world.add(make_shared<CurveSegment<EllipseSweep>>(sweep, 0.0, 1.0));

            if (curve_index + 1 < static_cast<int>(curve_shape.size())) {
                vec3 next_frame, unused_frame;
                sweep->axes(1.0, next_frame, unused_frame);
                frame = next_frame;
            }
        }
    }

    const std::array<std::array<point3, 4>, 3> round_taper_curves = {{
        {{point3(-0.45, 0.0, 0.6), point3(-0.45, 0.0, 0.9),
          point3(-0.15, 0.15, 0.3), point3(-0.15, 0.15, 0.6)}},
        {{point3(-0.15, 0.0, 0.6), point3(-0.15, 0.0, 0.9),
          point3(0.15, 0.15, 0.3), point3(0.15, 0.15, 0.6)}},
        {{point3(0.15, 0.0, 0.6), point3(0.15, 0.0, 0.9),
          point3(0.45, 0.15, 0.3), point3(0.45, 0.15, 0.6)}}
    }};
    for (int curve_index = 0; curve_index < static_cast<int>(round_taper_curves.size()); ++curve_index) {
        point3 anchor((curve_index - 1) * 3.0, 4.2, 2.5);
        std::array<point3, 4> control_points;
        for (int point_index = 0; point_index < static_cast<int>(control_points.size()); ++point_index)
            control_points[point_index] = anchor + round_taper_curves[curve_index][point_index];

        auto curve_material = make_shared<lambertian>(tints[curve_index]);
        EllipseData sweep_data;
        sweep_data.a1 = 0.18;
        sweep_data.a2 = 0.065;
        sweep_data.b1 = 0.17;
        sweep_data.b2 = 0.06;
        auto sweep = make_shared<EllipseSweep>(
            control_points, curve_material, sweep_data);
        world.add(make_shared<CurveSegment<EllipseSweep>>(sweep, 0.0, 1.0));
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 5000;
    cam.samples_per_pixel = 60;
    cam.max_depth = 40;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 25;
    cam.lookfrom = point3(0, 2.8, 14);
    cam.lookat = point3(0, 2.8, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 14.0;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void elliptic_rotation_debug() {
    hittable_list world;
    constexpr int copy_count = 7;
    constexpr double spacing = 1.7;
    constexpr double initial_rotation = 90.0;
    constexpr double rotation_step = 15.0;
    const color pink(0.9, 0.38, 0.55);
    auto strand_material = make_shared<metal>(pink, 0.05);

    const std::array<vec3, 4> control_offsets = {{
        vec3(-0.65, -0.25, 0.0),
        vec3(-0.6, 0.55, 0.25),
        vec3(0.6, 0.55, -0.25),
        vec3(0.65, -0.25, 0.0)
    }};

    for (int copy = 0; copy < copy_count; ++copy) {
        point3 anchor((copy - (copy_count - 1) / 2.0) * spacing, 0.0, 0.0);
        std::array<point3, 4> control_points;
        for (int i = 0; i < static_cast<int>(control_points.size()); ++i)
            control_points[i] = anchor + control_offsets[i];

        control_points[3][2] = anchor.z() + 0.7;
        control_points[2] = point3(control_points[3].x(), control_points[3].y(),
                                   anchor.z() + 0.23);

        double angle = (initial_rotation + copy * rotation_step) * pi / 180.0;
        double cos_angle = std::cos(angle);
        double sin_angle = std::sin(angle);
        for (auto& control_point : control_points) {
            vec3 offset = control_point - anchor;
            control_point = anchor + vec3(
                cos_angle * offset.x() + sin_angle * offset.z(),
                offset.y(),
                -sin_angle * offset.x() + cos_angle * offset.z());
        }

        add_ellipse_sweep(world, control_points, 0.10, 0.10,
                          strand_material, 8);
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 3200;
    cam.samples_per_pixel = 50;
    cam.max_depth = 20;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 30;
    cam.lookfrom = point3(0, 0, 14);
    cam.lookat = point3(0, 0, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 14.0;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void circle_rotation_debug() {
    hittable_list world;
    constexpr int copy_count = 7;
    constexpr double spacing = 1.7;
    constexpr double initial_rotation = 90.0;
    constexpr double rotation_step = 15.0;
    const color pink(0.9, 0.38, 0.55);
    auto strand_material = make_shared<metal>(pink, 0.05);

    const std::array<vec3, 4> control_offsets = {{
        vec3(-0.65, -0.25, 0.0),
        vec3(-0.6, 0.55, 0.25),
        vec3(0.6, 0.55, -0.25),
        vec3(0.65, -0.25, 0.0)
    }};

    for (int copy = 0; copy < copy_count; ++copy) {
        point3 anchor((copy - (copy_count - 1) / 2.0) * spacing, 0.0, 0.0);
        std::array<point3, 4> control_points;
        for (int i = 0; i < static_cast<int>(control_points.size()); ++i)
            control_points[i] = anchor + control_offsets[i];

        control_points[3][2] = anchor.z() + 0.7;
        control_points[2] = point3(control_points[3].x(), control_points[3].y(),
                                   anchor.z() + 0.23);

        double angle = (initial_rotation + copy * rotation_step) * pi / 180.0;
        double cos_angle = std::cos(angle);
        double sin_angle = std::sin(angle);
        for (auto& control_point : control_points) {
            vec3 offset = control_point - anchor;
            control_point = anchor + vec3(
                cos_angle * offset.x() + sin_angle * offset.z(),
                offset.y(),
                -sin_angle * offset.x() + cos_angle * offset.z());
        }

        add_circle_sweep(world, control_points, 0.05, 0.05,
                         strand_material, 1);
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 3200;
    cam.samples_per_pixel = 50;
    cam.max_depth = 20;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 30;
    cam.lookfrom = point3(0, 0, 14);
    cam.lookat = point3(0, 0, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 14.0;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void curly_strands_showcase() {
    hittable_list world;
    constexpr double sphere_radius = 1.0;
    constexpr int strand_count = 18;
    constexpr int curve_pieces = 5;
    constexpr double golden_angle = 2.399963229728653;

    auto ground_material = make_shared<lambertian>(color(0.42, 0.42, 0.42));
    world.add(make_shared<sphere>(point3(0, -101.0, 0), 100.0, ground_material));
    auto sphere_material = make_shared<metal>(color(0.3, 0.24, 0.2), 0.15);
    world.add(make_shared<sphere>(point3(0, 0, 0), sphere_radius, sphere_material));

    auto strand_material = make_shared<lambertian>(color(0.12, 0.42, 0.82));
    for (int i = 0; i < strand_count; ++i) {
        double y = 1.0 - 2.0 * (i + 0.5) / strand_count;
        double ring_radius = std::sqrt(1.0 - y * y);
        double azimuth = golden_angle * i;
        vec3 outward(ring_radius * std::cos(azimuth), y,
                     ring_radius * std::sin(azimuth));

        vec3 reference_axis = std::fabs(outward.y()) < 0.9
            ? vec3(0, 1, 0) : vec3(1, 0, 0);
        vec3 tangent_axis = unit_vector(cross(reference_axis, outward));
        vec3 bitangent_axis = cross(outward, tangent_axis);
        double strand_length = 1.2 + 0.45 * (i % 5) / 4.0;
        double curl_radius = 0.2 + 0.15 * (i % 4) / 3.0;
        double turns = 1.0 + 0.45 * (i % 3) / 2.0;
        double phase = golden_angle * (i % 7);
        double angular_speed = 2.0 * pi * turns;
        double strand_radius = 0.035 + 0.012 * (i % 4) / 3.0;

        auto centerline = [&](double t) {
            double angle = phase + angular_speed * t;
            vec3 swirl = std::cos(angle) * tangent_axis + std::sin(angle) * bitangent_axis;
            return outward * (sphere_radius + strand_length * t)
                 + swirl * (curl_radius * t);
        };
        auto tangent = [&](double t) {
            double angle = phase + angular_speed * t;
            vec3 swirl = std::cos(angle) * tangent_axis + std::sin(angle) * bitangent_axis;
            vec3 swirl_tangent = -std::sin(angle) * tangent_axis + std::cos(angle) * bitangent_axis;
            return outward * strand_length + swirl * curl_radius
                 + swirl_tangent * (curl_radius * t * angular_speed);
        };

        for (int piece = 0; piece < curve_pieces; ++piece) {
            double t0 = double(piece) / curve_pieces;
            double t1 = double(piece + 1) / curve_pieces;
            double dt = t1 - t0;
            point3 p0 = centerline(t0);
            point3 p1 = centerline(t1);
            vec3 d0 = tangent(t0);
            vec3 d1 = tangent(t1);
            std::array<point3, 4> control_points = {
                p0,
                p0 + d0 * (dt / 3.0),
                p1 - d1 * (dt / 3.0),
                p1
            };
            add_circle_sweep(world, control_points,
                strand_radius * (1.0 - 0.45 * t0),
                strand_radius * (1.0 - 0.45 * t1),
                strand_material, 1);
        }
    }

    auto featured_material = make_shared<lambertian>(color(0.95, 0.48, 0.08));
    constexpr double featured_radius = 0.065;
    std::array<std::array<point3, 4>, 4> featured_curves = {{
        {point3(-0.82, 0.38, 0.55), point3(-0.47, 0.78, 0.78),
         point3(-0.08, 1.08, 0.74), point3(0.22, 1.12, 0.54)},
        {point3(0.22, 1.12, 0.54), point3(0.52, 1.16, 0.34),
         point3(0.72, 0.72, 0.12), point3(0.54, 0.38, 0.28)},
        {point3(0.54, 0.38, 0.28), point3(0.36, 0.04, 0.44),
         point3(0.08, 0.12, 0.72), point3(-0.2, 0.36, 0.8)},
        {point3(-0.2, 0.36, 0.8), point3(-0.5, 0.6, 0.88),
         point3(-0.66, 0.78, 0.82), point3(-0.76, 0.64, 0.58)}
    }};
    for (auto& control_points : featured_curves) {
        for (auto& point : control_points)
            point = point + vec3(0, 0, 0.75);
        add_circle_sweep(world, control_points, featured_radius, featured_radius * 0.8,
                            featured_material, 1);
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1000;
    cam.samples_per_pixel = 20;
    cam.max_depth = 20;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 38;
    cam.lookfrom = point3(3.3, 2.6, 7.5);
    cam.lookat = point3(0, 0.5, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 8.0;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void curly_sphere() {
    hittable_list world;
    constexpr double sphere_radius = 1.0;
    constexpr int strand_count = 1000;
    constexpr int curve_pieces = 10;
    constexpr double golden_angle = 2.399963229728653;

    auto sphere_material = make_shared<metal>(color(0.28, 0.22, 0.18), 0.15);
    world.add(make_shared<sphere>(point3(0, 0, 0), sphere_radius, sphere_material));

    std::array<shared_ptr<material>, 6> strand_materials = {
        make_shared<lambertian>(color(0.8, 0.2, 0.12)),
        make_shared<lambertian>(color(0.82, 0.48, 0.12)),
        make_shared<lambertian>(color(0.48, 0.68, 0.2)),
        make_shared<lambertian>(color(0.16, 0.62, 0.68)),
        make_shared<lambertian>(color(0.24, 0.38, 0.78)),
        make_shared<lambertian>(color(0.72, 0.24, 0.58))
    };

    for (int i = 0; i < strand_count; ++i) {
        double y = 1.0 - 2.0 * (i + 0.5) / strand_count;
        double ring_radius = std::sqrt(1.0 - y * y);
        double azimuth = golden_angle * i;
        vec3 outward(ring_radius * std::cos(azimuth), y,
                     ring_radius * std::sin(azimuth));

        vec3 reference_axis = std::fabs(outward.y()) < 0.9
            ? vec3(0, 1, 0) : vec3(1, 0, 0);
        vec3 tangent_axis = unit_vector(cross(reference_axis, outward));
        vec3 bitangent_axis = cross(outward, tangent_axis);

        double strand_length = 1.7 + 0.9 * ((i * 37) % strand_count) / strand_count;
        double curl_radius = 0.18 + 0.34 * ((i * 73) % strand_count) / strand_count;
        double turns = 1.6 + 0.9 * ((i * 19) % strand_count) / strand_count;
        double phase = golden_angle * (i % 23);
        double angular_speed = 2.0 * pi * turns;
        double strand_radius = 0.008 + 0.009 * ((i * 53) % strand_count) / strand_count;

        auto centerline = [&](double t) {
            double angle = phase + angular_speed * t;
            vec3 swirl = std::cos(angle) * tangent_axis + std::sin(angle) * bitangent_axis;
            return outward * (sphere_radius + strand_length * t)
                 + swirl * (curl_radius * t);
        };
        auto tangent = [&](double t) {
            double angle = phase + angular_speed * t;
            vec3 swirl = std::cos(angle) * tangent_axis + std::sin(angle) * bitangent_axis;
            vec3 swirl_tangent = -std::sin(angle) * tangent_axis + std::cos(angle) * bitangent_axis;
            return outward * strand_length + swirl * curl_radius
                 + swirl_tangent * (curl_radius * t * angular_speed);
        };

        auto strand_material = strand_materials[i % strand_materials.size()];
        for (int piece = 0; piece < curve_pieces; ++piece) {
            double t0 = double(piece) / curve_pieces;
            double t1 = double(piece + 1) / curve_pieces;
            double dt = t1 - t0;
            point3 p0 = centerline(t0);
            point3 p1 = centerline(t1);
            vec3 d0 = tangent(t0);
            vec3 d1 = tangent(t1);
            std::array<point3, 4> control_points = {
                p0,
                p0 + d0 * (dt / 3.0),
                p1 - d1 * (dt / 3.0),
                p1
            };

            add_circle_sweep(world, control_points,
                strand_radius * (1.0 - 0.65 * t0),
                strand_radius * (1.0 - 0.65 * t1),
                strand_material, 1);
        }
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 9.0 / 9.0;
    cam.image_width = 2000;
    cam.samples_per_pixel = 1;
    cam.max_depth = 50;
    cam.background        = color(0.70, 0.80, 1.00);
    cam.vfov = 42;
    cam.lookfrom = point3(0, 2.0, 8.5);
    cam.lookat = point3(0, 0, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 8.8;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void elliptic_two_curve_rotation_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.42, 0.42, 0.42));
    world.add(make_shared<sphere>(point3(0, -103.0, 0), 100.0, ground_material));

    constexpr int strand_count = 3;
    constexpr double row_spacing = 2.0;
    constexpr double semi_axis_a = 0.28;
    constexpr double semi_axis_b = 0.025;
    const std::array<double, strand_count> total_twists = {
        3.0 * pi, 6.0 * pi, 12.0 * pi
    };

    const std::array<color, strand_count> strand_colors = {
        color(0.9, 0.3, 0.25),
        color(0.2, 0.65, 0.9),
        color(0.85, 0.55, 0.15)
    };
    const std::array<vec3, strand_count> initial_frames = {
        vec3(0.0, 1.0, 0.0),
        vec3(0.0, 0.0, 1.0),
        vec3(0.0, 1.0, 1.0)
    };

    const std::array<point3, 7> points = {{
        point3(-3.0, 0.0, 0.0), point3(-2.15, 0.62, 0.32),
        point3(-1.2, -0.22, -0.18), point3(-0.25, -0.48, -0.42),
        point3(0.65, 0.34, 0.28), point3(1.7, -0.12, 0.46),
        point3(3.0, 0.0, 0.0)
    }};
    std::array<vec3, 7> tangents;
    tangents.front() = vec3(1.1, 0.0, -0.7);
    tangents.back() = vec3(1.1, 0.0, 0.7);
    for (std::size_t i = 1; i + 1 < points.size(); ++i)
        tangents[i] = 0.65 * (points[i + 1] - points[i - 1]);

    for (int strand = 0; strand < strand_count; ++strand) {
        double row_y = (strand - (strand_count - 1) / 2.0) * row_spacing;
        std::vector<std::array<point3, 4>> control_points;
        control_points.reserve(points.size() - 1);
        for (std::size_t curve = 0; curve + 1 < points.size(); ++curve) {
            point3 p0 = points[curve] + vec3(0, row_y, 0);
            point3 p3 = points[curve + 1] + vec3(0, row_y, 0);
            control_points.push_back({
                p0,
                p0 + tangents[curve] / 3.0,
                p3 - tangents[curve + 1] / 3.0,
                p3
            });
        }

        auto strand_material = make_shared<lambertian>(strand_colors[strand]);
        add_ellipse_strand(world, control_points.size(), control_points,
                           semi_axis_a, semi_axis_a, semi_axis_b, semi_axis_b,
                           strand_material, total_twists[strand], 8, initial_frames[strand]);
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1000;
    cam.samples_per_pixel = 100;
    cam.max_depth = 40;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 38;
    cam.lookfrom = point3(0, 0.0, 11.0);
    cam.lookat = point3(0, 0.0, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 11.0;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
    //output.reset();
    //while (1) {
    //    image_renderer.render_pass(cam, world, output);
    //}
}

inline void elliptic_flow_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.38, 0.40, 0.43));
    world.add(make_shared<sphere>(point3(0, -101.0, 0), 100.0, ground_material));

    constexpr double flow_center_y = 1.65;
    constexpr double obstacle_x = -1.15;
    constexpr double obstacle_radius = 0.58;
    auto obstacle_material = make_shared<lambertian>(color(0.22, 0.24, 0.27));
    world.add(make_shared<sphere>(
        point3(obstacle_x, flow_center_y, 0.0), obstacle_radius, obstacle_material));

    constexpr int strand_count = 14;
    constexpr int curve_count = 10;
    constexpr double flow_start_x = -5.4;
    constexpr double flow_end_x = 5.4;
    double vortex_spin = 2.7 * pi;
    double wake_vortex_spin = -1.1 * pi;
    const std::array<point3, strand_count> seeds = {{
        point3(0, 0.90, 0.00), point3(0, 0.45, 0.78),
        point3(0, -0.45, 0.78), point3(0, -0.90, 0.00),
        point3(0, -0.45, -0.78), point3(0, 0.45, -0.78),
        point3(0, 1.65, 0.00), point3(0, 1.16, 1.16),
        point3(0, 0.00, 1.65), point3(0, -1.16, 1.16),
        point3(0, -1.65, 0.00), point3(0, -1.16, -1.16),
        point3(0, 0.00, -1.65), point3(0, 1.16, -1.16)
    }};
    const std::array<color, strand_count> strand_colors = {{
        color(0.95, 0.18, 0.08), color(0.98, 0.30, 0.08),
        color(1.00, 0.48, 0.10), color(0.90, 0.12, 0.19),
        color(0.95, 0.26, 0.28), color(0.85, 0.13, 0.35),
        color(0.03, 0.30, 0.78), color(0.04, 0.44, 0.88),
        color(0.02, 0.62, 0.86), color(0.08, 0.68, 0.72),
        color(0.10, 0.52, 0.65), color(0.20, 0.36, 0.78),
        color(0.28, 0.28, 0.68), color(0.07, 0.55, 0.78)
    }};
    const std::array<vec3, strand_count> initial_frames = {{
        vec3(0, 1, 0), vec3(0, 0, 1), vec3(0, 1, 0),
        vec3(0, 0, 1), vec3(0, 1, 0), vec3(0, 0, 1),
        vec3(0, 1, 0), vec3(0, 0, 1), vec3(0, 1, 0),
        vec3(0, 0, 1), vec3(0, 1, 0), vec3(0, 0, 1),
        vec3(0, 1, 0), vec3(0, 0, 1)
    }};

    auto smoothstep = [](double value, double start, double end) {
        double u = interval(0.0, 1.0).clamp((value - start) / (end - start));
        return u * u * (3.0 - 2.0 * u);
    };
    auto smoothstep_derivative = [](double value, double start, double end) {
        double u = (value - start) / (end - start);
        if (u <= 0.0 || u >= 1.0)
            return 0.0;
        return 6.0 * u * (1.0 - u) / (end - start);
    };

    for (int strand = 0; strand < strand_count; ++strand) {
        point3 seed = seeds[strand];
        auto centerline = [&](double t) {
            double x = flow_start_x + (flow_end_x - flow_start_x) * t;
            double main_progress = smoothstep(x, -1.7, 3.8);
            double main_radius_squared = seed.y() * seed.y() + seed.z() * seed.z();
            double main_angle = vortex_spin * main_progress
                * std::exp(-main_radius_squared / (2.0 * 1.65 * 1.65));
            double y = seed.y() * std::cos(main_angle) - seed.z() * std::sin(main_angle);
            double z = seed.y() * std::sin(main_angle) + seed.z() * std::cos(main_angle);

            double wake_progress = smoothstep(x, 0.15, 3.4);
            double wake_y = y - 0.48;
            double wake_z = z - 0.12;
            double wake_radius_squared = wake_y * wake_y + wake_z * wake_z;
            double wake_angle = wake_vortex_spin * wake_progress
                * std::exp(-wake_radius_squared / (2.0 * 0.62 * 0.62));
            double rotated_y = wake_y * std::cos(wake_angle) - wake_z * std::sin(wake_angle);
            double rotated_z = wake_y * std::sin(wake_angle) + wake_z * std::cos(wake_angle);
            return point3(x, flow_center_y + 1.04 * (rotated_y + 0.48),
                          1.04 * (rotated_z + 0.12));
        };

        auto tangent = [&](double t) {
            constexpr double h = 1e-5;
            double t0 = std::fmax(0.0, t - h);
            double t1 = std::fmin(1.0, t + h);
            return (centerline(t1) - centerline(t0)) / (t1 - t0);
        };

        auto strand_material = make_shared<lambertian>(strand_colors[strand]);
        vec3 previous_frame;
        for (int curve = 0; curve < curve_count; ++curve) {
            double t0 = double(curve) / curve_count;
            double t1 = double(curve + 1) / curve_count;
            double dt = t1 - t0;
            point3 p0 = centerline(t0);
            point3 p1 = centerline(t1);
            std::array<point3, 4> control_points = {
                p0,
                p0 + tangent(t0) * (dt / 3.0),
                p1 - tangent(t1) * (dt / 3.0),
                p1
            };

            double midpoint_x = (p0.x() + p1.x()) * 0.5;
            double main_radius_squared = seed.y() * seed.y() + seed.z() * seed.z();
            double main_spin_rate = vortex_spin
                * smoothstep_derivative(midpoint_x, -1.7, 3.8)
                * std::exp(-main_radius_squared / (2.0 * 1.65 * 1.65));
            point3 midpoint = centerline((t0 + t1) * 0.5);
            double wake_y = midpoint.y() - flow_center_y - 0.48;
            double wake_z = midpoint.z() - 0.12;
            double wake_radius_squared = wake_y * wake_y + wake_z * wake_z;
            double wake_spin_rate = wake_vortex_spin
                * smoothstep_derivative(midpoint_x, 0.15, 3.4)
                * std::exp(-wake_radius_squared / (2.0 * 0.62 * 0.62));
            double local_twist = (main_spin_rate + wake_spin_rate)
                * (flow_end_x - flow_start_x) * dt;

            auto width_scale = [&](const point3& p) {
                double center_radius_squared = std::pow(p.y() - flow_center_y, 2)
                                             + std::pow(p.z(), 2);
                double x = p.x();
                return 0.82
                    + 0.55 * std::exp(-center_radius_squared / (2.0 * 1.4 * 1.4))
                           * std::exp(-std::pow((x - 1.0) / 2.2, 2));
            };
            double a0 = 0.105 * width_scale(p0);
            double a1 = 0.105 * width_scale(p1);
            double b0 = 0.055 * width_scale(p0);
            double b1 = 0.055 * width_scale(p1);

            EllipseData sweep_data;
            sweep_data.a1 = a0;
            sweep_data.a2 = a1;
            sweep_data.b1 = b0;
            sweep_data.b2 = b1;
            sweep_data.rotation = local_twist;
            sweep_data.initial_frame = curve == 0
                ? initial_frames[strand]
                : previous_frame;
            auto sweep = make_shared<EllipseSweep>(
                control_points, strand_material, sweep_data);

            constexpr int sweep_segments = 8;
            for (int segment = 0; segment < sweep_segments; ++segment) {
                double segment_start = double(segment) / sweep_segments;
                double segment_end = double(segment + 1) / sweep_segments;
                world.add(make_shared<CurveSegment<EllipseSweep>>(
                    sweep, segment_start, segment_end));
            }
            if (curve + 1 < curve_count) {
                vec3 second_frame;
                sweep->axes(1.0, previous_frame, second_frame);
            }
        }
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 3000;
    cam.samples_per_pixel = 100;
    cam.max_depth = 60;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 34;
    cam.lookfrom = point3(0, 2.6, 13.0);
    cam.lookat = point3(0, 1.7, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = (cam.lookfrom - cam.lookat).length();
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}

inline void elliptic_torus_test() {
    hittable_list world;
    auto ground_material = make_shared<lambertian>(color(0.42, 0.44, 0.47));
    world.add(make_shared<sphere>(point3(0, -101.0, 0), 100.0, ground_material));

    constexpr int torus_count = 8;
    constexpr int curves_per_torus = 4;
    constexpr double bezier_circle_factor = 0.5522847498307936;
    const std::array<double, torus_count> major_radii = {
        0.72, 0.88, 1.04, 1.20, 0.78, 0.94, 1.10, 1.26
    };
    const std::array<double, torus_count> semi_axes_a = {
        0.12, 0.18, 0.24, 0.30, 0.28, 0.22, 0.16, 0.11
    };
    const std::array<double, torus_count> semi_axes_b = {
        0.20, 0.13, 0.17, 0.12, 0.10, 0.29, 0.25, 0.19
    };
    const std::array<color, torus_count> colors = {{
        color(0.85, 0.22, 0.18), color(0.95, 0.52, 0.12),
        color(0.78, 0.72, 0.16), color(0.28, 0.68, 0.30),
        color(0.10, 0.60, 0.72), color(0.18, 0.38, 0.82),
        color(0.52, 0.28, 0.78), color(0.86, 0.30, 0.56)
    }};

    for (int twist_row = 0; twist_row < 2; ++twist_row) {
        for (int torus = 0; torus < torus_count; ++torus) {
            int column = torus % 4;
            int row = torus / 4;
            double vertical_offset = twist_row == 0 ? 0.0 : 5.2;
            double stagger_offset = row == 1 ? -3.4 : 0.0;
            point3 center(-5.1 + 3.4 * column + stagger_offset,
                          1.25 + 2.6 * row + vertical_offset, 0.0);
            double major_radius = major_radii[torus];
            bool faces_camera = torus % 2 == 1;
            vec3 circle_axis_u(1.0, 0.0, 0.0);
            vec3 circle_axis_v(0.0, 0.0, 1.0);
            vec3 initial_frame(0.0, 1.0, 0.0);
            if (faces_camera) {
                vec3 toward_camera = unit_vector(vec3(0.0, 5.1, 25.0));
                circle_axis_v = unit_vector(cross(toward_camera, circle_axis_u));
                initial_frame = circle_axis_u;
            }

            std::vector<std::array<point3, 4>> control_points;
            control_points.reserve(curves_per_torus);
            for (int curve = 0; curve < curves_per_torus; ++curve) {
                double angle0 = curve * pi / 2.0;
                double angle1 = (curve + 1) * pi / 2.0;
                point3 p0 = center + major_radius
                    * (std::cos(angle0) * circle_axis_u + std::sin(angle0) * circle_axis_v);
                point3 p3 = center + major_radius
                    * (std::cos(angle1) * circle_axis_u + std::sin(angle1) * circle_axis_v);
                vec3 tangent0 = -std::sin(angle0) * circle_axis_u
                              + std::cos(angle0) * circle_axis_v;
                vec3 tangent1 = -std::sin(angle1) * circle_axis_u
                              + std::cos(angle1) * circle_axis_v;

                control_points.push_back({
                    p0,
                    p0 + tangent0 * (bezier_circle_factor * major_radius),
                    p3 - tangent1 * (bezier_circle_factor * major_radius),
                    p3
                });
            }

            auto torus_material = make_shared<lambertian>(colors[torus]);
            double twist = twist_row == 0 ? 0.0 : (torus + 1) * 2.0 * pi;
            add_ellipse_strand(world, control_points.size(), control_points,
                               semi_axes_a[torus], semi_axes_a[torus],
                               semi_axes_b[torus], semi_axes_b[torus],
                               torus_material, twist, 32, initial_frame);
        }
    }

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 3000;
    cam.samples_per_pixel = 60;
    cam.max_depth = 30;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 32;
    cam.lookfrom = point3(0, 10.1, 25.0);
    cam.lookat = point3(0, 5.0, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = (cam.lookfrom - cam.lookat).length();
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;
    image_renderer.render(cam, world, output);
    image_renderer.write_ppm(output);
}



#endif
