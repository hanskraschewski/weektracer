#include "rtweekend.h"

#include "bvh.h"
#include "camera.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"
#include "quad.h"
#include "texture.h"
#include "constant_medium.h"

//#include "curves/bezier_hair_curve.h"
#include "curves/curve_segment.h"


void spheres() {
    hittable_list world;
    auto checker = make_shared<checker_texture>(0.32, color(.2, .3, .1), color(.9, .9, .9));
    world.add(make_shared<sphere>(point3(0,-1000,0), 1000, make_shared<lambertian>(checker)));

    for (int a = -14; a < 14; a++) {
        for (int b = -14; b < 14; b++) {
            auto choose_mat = random_double();
            point3 center(a + 0.9*random_double(), 0.2, b + 0.9*random_double());

            if ((center - point3(4, 0.2, 0)).length() > 0.9) {
                shared_ptr<material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = color::random() * color::random();
                    sphere_material = make_shared<lambertian>(albedo);
                    //auto center2 = center + vec3(0, random_double(0,.5), 0);
                    auto center2 = center;
                    world.add(make_shared<sphere>(center, center2, 0.2, sphere_material));
                } else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = color::random(0.5, 1);
                    auto fuzz = random_double(0, 0.5);
                    sphere_material = make_shared<metal>(albedo, fuzz);
                    world.add(make_shared<sphere>(center, 0.2, sphere_material));
                } else {
                    // glass
                    sphere_material = make_shared<dielectric>(1.5);
                    world.add(make_shared<sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = make_shared<dielectric>(1.5);
    world.add(make_shared<sphere>(point3(0, 1, 0), 1.0, material1));

    auto material2 = make_shared<lambertian>(color(0.4, 0.2, 0.1));
    world.add(make_shared<sphere>(point3(-4, 1, 0), 1.0, material2));

    auto material3 = make_shared<metal>(color(0.7, 0.6, 0.5), 0.0);
    world.add(make_shared<sphere>(point3(4, 1, 0), 1.0, material3));

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 1200;
    cam.samples_per_pixel = 50;
    cam.max_depth         = 20;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 20;
    cam.lookfrom = point3(13,2,3);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0.8;
    cam.focus_dist    = 10.0;

    cam.render(world);
}

void checkered_spheres() {
    hittable_list world;

    auto checker = make_shared<checker_texture>(0.32, color(.2, .3, .1), color(.9, .9, .9));

    world.add(make_shared<sphere>(point3(0,-10, 0), 10, make_shared<lambertian>(checker)));
    world.add(make_shared<sphere>(point3(0, 10, 0), 10, make_shared<lambertian>(checker)));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 20;
    cam.lookfrom = point3(13,2,3);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void perlin_spheres() {
    hittable_list world;

    auto pertext = make_shared<noise_texture>(4);
    world.add(make_shared<sphere>(point3(0,-1000,0), 1000, make_shared<lambertian>(pertext)));
    world.add(make_shared<sphere>(point3(0,2,0), 2, make_shared<lambertian>(pertext)));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 1200;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 20;
    cam.lookfrom = point3(13,2,3);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void quads() {
    hittable_list world;

    // Materials
    auto left_red     = make_shared<lambertian>(color(1.0, 0.2, 0.2));
    auto back_green   = make_shared<lambertian>(color(0.2, 1.0, 0.2));
    auto right_blue   = make_shared<lambertian>(color(0.2, 0.2, 1.0));
    auto upper_orange = make_shared<lambertian>(color(1.0, 0.5, 0.0));
    auto lower_teal   = make_shared<lambertian>(color(0.2, 0.8, 0.8));

    // Quads
    world.add(make_shared<triangle>(point3(-3,-2, 5), vec3(0, 0,-4), vec3(0, 4, 0), left_red));
    world.add(make_shared<disc>(point3(0,0, 0), vec3(4, 0, 0), vec3(0, 4, 0), 2.0, back_green));
    world.add(make_shared<quad>(point3( 3,-2, 1), vec3(0, 0, 4), vec3(0, 4, 0), right_blue));
    world.add(make_shared<disc>(point3(0, 3, 3), vec3(4, 0, 0), vec3(0, 0, 4), 2.0, upper_orange));
    world.add(make_shared<triangle>(point3(-2,-3, 5), vec3(4, 0, 0), vec3(0, 0,-4), lower_teal));

    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 1000;
    cam.samples_per_pixel = 150;
    cam.max_depth         = 70;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 80;
    cam.lookfrom = point3(0,0,9);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void simple_light() {
    hittable_list world;

    auto pertext = make_shared<noise_texture>(4);
    world.add(make_shared<sphere>(point3(0,-1000,0), 1000, make_shared<lambertian>(pertext)));
    world.add(make_shared<sphere>(point3(0,2,0), 2, make_shared<lambertian>(pertext)));

    auto difflight = make_shared<diffuse_light>(color(4,4,4));
    auto redlight = make_shared<diffuse_light>(color(6,0,0));
    auto greenlight = make_shared<diffuse_light>(color(0,6,0));

    world.add(make_shared<sphere>(point3(-1,2,-3), 1.0, redlight));
    world.add(make_shared<sphere>(point3(-1,2,3), 1.0, greenlight));
    //world.add(make_shared<quad>(point3(3,1,-2), vec3(2,0,0), vec3(0,2,0), difflight));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 800;
    cam.samples_per_pixel = 1500;
    cam.max_depth         = 50;
    cam.background        = color(0,0,0);

    cam.vfov     = 20;
    cam.lookfrom = point3(26,3,6);
    cam.lookat   = point3(0,2,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    world = hittable_list(make_shared<bvh_node>(world));

    cam.render(world);
}

void cornell_box() {
    hittable_list world;

    auto red   = make_shared<lambertian>(color(.65, .05, .05));
    auto white = make_shared<lambertian>(color(.73, .73, .73));
    auto green = make_shared<lambertian>(color(.12, .45, .15));
    auto light = make_shared<diffuse_light>(color(15, 15, 15));

    world.add(make_shared<quad>(point3(555,0,0), vec3(0,555,0), vec3(0,0,555), green));
    world.add(make_shared<quad>(point3(0,0,0), vec3(0,555,0), vec3(0,0,555), red));
    world.add(make_shared<quad>(point3(343, 554, 332), vec3(-130,0,0), vec3(0,0,-105), light));
    world.add(make_shared<quad>(point3(0,0,0), vec3(555,0,0), vec3(0,0,555), white));
    world.add(make_shared<quad>(point3(555,555,555), vec3(-555,0,0), vec3(0,0,-555), white));
    world.add(make_shared<quad>(point3(0,0,555), vec3(555,0,0), vec3(0,555,0), white));

    shared_ptr<hittable> box1 = box(point3(0,0,0), point3(165,330,165), white);
    box1 = make_shared<rotate_y>(box1, 15);
    box1 = make_shared<translate>(box1, vec3(265,0,295));
    world.add(box1);

    shared_ptr<hittable> box2 = box(point3(0,0,0), point3(165,165,165), white);
    box2 = make_shared<rotate_y>(box2, -18);
    box2 = make_shared<translate>(box2, vec3(130,0,65));
    world.add(box2);

    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 600;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0,0,0);

    cam.vfov     = 40;
    cam.lookfrom = point3(278, 278, -800);
    cam.lookat   = point3(278, 278, 0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    //world = hittable_list(make_shared<bvh_node>(world));

    cam.render(world);
}

void cornell_smoke() {
    hittable_list world;

    auto red   = make_shared<lambertian>(color(.65, .05, .05));
    auto white = make_shared<lambertian>(color(.73, .73, .73));
    auto green = make_shared<lambertian>(color(.12, .45, .15));
    auto light = make_shared<diffuse_light>(color(7, 7, 7));

    world.add(make_shared<quad>(point3(555,0,0), vec3(0,555,0), vec3(0,0,555), green));
    world.add(make_shared<quad>(point3(0,0,0), vec3(0,555,0), vec3(0,0,555), red));
    world.add(make_shared<quad>(point3(113,554,127), vec3(330,0,0), vec3(0,0,305), light));
    world.add(make_shared<quad>(point3(0,555,0), vec3(555,0,0), vec3(0,0,555), white));
    world.add(make_shared<quad>(point3(0,0,0), vec3(555,0,0), vec3(0,0,555), white));
    world.add(make_shared<quad>(point3(0,0,555), vec3(555,0,0), vec3(0,555,0), white));

    shared_ptr<hittable> box1 = box(point3(0,0,0), point3(165,330,165), white);
    box1 = make_shared<rotate_y>(box1, 15);
    box1 = make_shared<translate>(box1, vec3(265,0,295));

    shared_ptr<hittable> box2 = box(point3(0,0,0), point3(165,165,165), white);
    box2 = make_shared<rotate_y>(box2, -18);
    box2 = make_shared<translate>(box2, vec3(130,0,65));

    world.add(make_shared<constant_medium>(box1, 0.01, color(0,0,0)));
    world.add(make_shared<constant_medium>(box2, 0.01, color(1,1,1)));

    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 600;
    cam.samples_per_pixel = 300;
    cam.max_depth         = 75;
    cam.background        = color(0,0,0);

    cam.vfov     = 40;
    cam.lookfrom = point3(278, 278, -800);
    cam.lookat   = point3(278, 278, 0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void book2_final(int image_width, int samples_per_pixel, int max_depth) {
    hittable_list boxes1;
    auto ground = make_shared<lambertian>(color(0.48, 0.83, 0.53));

    int boxes_per_side = 20;
    for (int i = 0; i < boxes_per_side; i++) {
        for (int j = 0; j < boxes_per_side; j++) {
            auto w = 100.0;
            auto x0 = -1000.0 + i*w;
            auto z0 = -1000.0 + j*w;
            auto y0 = 0.0;
            auto x1 = x0 + w;
            auto y1 = random_double(1,101);
            auto z1 = z0 + w;

            boxes1.add(box(point3(x0,y0,z0), point3(x1,y1,z1), ground));
        }
    }

    hittable_list world;

    world.add(make_shared<bvh_node>(boxes1));

    auto light = make_shared<diffuse_light>(color(7, 7, 7));
    world.add(make_shared<quad>(point3(123,554,147), vec3(300,0,0), vec3(0,0,265), light));

    auto center1 = point3(400, 400, 200);
    auto center2 = center1 + vec3(30,0,0);
    auto sphere_material = make_shared<lambertian>(color(0.7, 0.3, 0.1));
    world.add(make_shared<sphere>(center1, center2, 50, sphere_material));

    world.add(make_shared<sphere>(point3(260, 150, 45), 50, make_shared<dielectric>(1.5)));
    world.add(make_shared<sphere>(
        point3(0, 150, 145), 50, make_shared<metal>(color(0.8, 0.8, 0.9), 1.0)
    ));

    auto boundary = make_shared<sphere>(point3(360,150,145), 70, make_shared<dielectric>(1.5));
    world.add(boundary);
    world.add(make_shared<constant_medium>(boundary, 0.2, color(0.2, 0.4, 0.9)));
    boundary = make_shared<sphere>(point3(0,0,0), 5000, make_shared<dielectric>(1.5));
    world.add(make_shared<constant_medium>(boundary, .0001, color(1,1,1)));

    auto emat = make_shared<lambertian>(make_shared<image_texture>("../textures/2k_earth_daymap.jpg"));
    world.add(make_shared<sphere>(point3(400,200,400), 100, emat));
    auto pertext = make_shared<noise_texture>(0.2);
    world.add(make_shared<sphere>(point3(220,280,300), 80, make_shared<lambertian>(pertext)));

    hittable_list boxes2;
    auto white = make_shared<lambertian>(color(.73, .73, .73));
    int ns = 1000;
    for (int j = 0; j < ns; j++) {
        boxes2.add(make_shared<sphere>(point3::random(0,165), 10, white));
    }

    world.add(make_shared<translate>(
        make_shared<rotate_y>(
            make_shared<bvh_node>(boxes2), 15),
            vec3(-100,270,395)
        )
    );

    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = image_width;
    cam.samples_per_pixel = samples_per_pixel;
    cam.max_depth         = max_depth;
    cam.background        = color(0,0,0);

    cam.vfov     = 40;
    cam.lookfrom = point3(478, 278, -600);
    cam.lookat   = point3(278, 278, 0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void earth() {
    auto earth_texture = make_shared<image_texture>("../textures/2k_earth_daymap.jpg");
    auto earth_surface = make_shared<lambertian>(earth_texture);
    auto globe = make_shared<sphere>(point3(0,0,0), 2, earth_surface);

    
    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 1200;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 20;
    cam.lookfrom = point3(12,0,-3);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(hittable_list(globe));
}

void strands() {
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
    cam.render(world);
}
void bezier_test() {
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
    cam.render(world);
}

void elliptic_sweep_test() {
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
    cam.render(world);
}

void circular_sweep_test() {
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
    cam.render(world);
}

void circular_ellipse_sweep_test() {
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
    cam.render(world);
}

void constant_circular_ellipse_sweep_test() {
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
    cam.render(world);
}

void elliptic_strand_caps_test() {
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

            shared_ptr<EllipseSweep> sweep;
            if (curve_index == 0) {
                sweep = make_shared<EllipseSweep>(
                    control_points, strand_material,
                    a_start, a_end, b_start, b_end);
            } else {
                sweep = make_shared<EllipseSweep>(
                    control_points, strand_material,
                    a_start, a_end, b_start, b_end, frame);
            }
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
        auto sweep = make_shared<EllipseSweep>(
            control_points, curve_material, 0.18, 0.065, 0.17, 0.06);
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
    cam.render(world);
}

void elliptic_rotation_debug() {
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
    cam.render(world);
}

void circle_rotation_debug() {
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
    cam.render(world);
}

void curly_strands_showcase() {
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
    cam.render(world);
}

void curly_sphere() {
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
    cam.render(world);
}


int main() {
    int i = 20;
    switch (i) {
        case 1: spheres();                  break;
        case 2: checkered_spheres();        break;
        case 3: strands();                  break;
        case 4: bezier_test();              break;
        case 5: curly_sphere();             break;
        case 6: earth();                    break;    
        case 7: perlin_spheres();           break;
        case 8: quads();                    break;
        case 9: simple_light();             break;
        case 10: cornell_box();             break;
        case 11: cornell_smoke();           break;
        case 12: book2_final(1000, 10000, 50); break;
        case 13: curly_strands_showcase();  break;
        case 14: elliptic_sweep_test();      break;
        case 15: elliptic_rotation_debug();  break;
        case 16: circle_rotation_debug();    break;
        case 17: circular_sweep_test();      break;
        case 18: circular_ellipse_sweep_test(); break;
        case 19: constant_circular_ellipse_sweep_test(); break;
        case 20: elliptic_strand_caps_test(); break;

    }
}