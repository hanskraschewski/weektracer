#include "testscenes.h"
#include "curves/sweeptest.h"

#include <iostream>
#include <SDL.h>
#include <chrono>

using namespace std;

const int width = 600;
const double aspect_ratio = 1.0;
const int height = static_cast<int>(width / aspect_ratio);

// fps counter
int accumFrames = 0;
float accumTime = 0;

void setup_world(hittable_list& world) {
    /*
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
    */

    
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
                               torus_material, twist, 8, initial_frame);
        }
    }

    world = hittable_list(make_shared<bvh_node>(world));
	
/*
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
    */
}

void calc_and_show_fps(SDL_Window* window, float deltaTime) {
    accumFrames++;
    accumTime += deltaTime;
    if (accumTime >= 1.0) {
        float avgFrameTimeMs = (accumTime / static_cast<float>(accumFrames)) * 1000.0;
        float fps = static_cast<float>(accumFrames) / accumTime;

        accumTime = 0.0;
        accumFrames = 0;

		SDL_SetWindowTitle(
            window,
            ("Weektracer - " +
             std::to_string(static_cast<int>(fps)) +
             " fps")
                .c_str());
    }

}

int main(int argc, char** args) {
	// raytracer stuff
	hittable_list world;
	setup_world(world);

	camera cam;
    cam.aspect_ratio = 1;
    cam.image_width = width;
    cam.samples_per_pixel = 1;
    cam.max_depth = 5;
    cam.background = color(0.70, 0.80, 1.00);
    cam.vfov = 38;
    cam.lookfrom = point3(0, 0.0, 11.0);
    cam.lookat = point3(0, 0.0, 0);
    cam.vup = vec3(0, 1, 0);
    cam.defocus_angle = 0;
    cam.focus_dist = 11.0;
    framebuffer output(cam.image_width, static_cast<int>(cam.image_width / cam.aspect_ratio));
    renderer image_renderer;

    // SDL Pointers to our window and surface
	SDL_Surface* winSurface = NULL;
	SDL_Window* window = NULL;
	SDL_Renderer* renderer = NULL;
	SDL_Texture* texture = NULL;

	// Initialize SDL. SDL_Init will return -1 if it fails.
	if ( SDL_Init( SDL_INIT_VIDEO ) < 0 ) {
		cout << "Error initializing SDL: " << SDL_GetError() << endl;
		system("pause");
		// End the program
		return 1;
	} 

	// Create our window
	window = SDL_CreateWindow( "Weektracer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN );


	// Make sure creating the window succeeded
	if ( !window ) {
		cout << "Error creating window: " << SDL_GetError()  << endl;
		system("pause");
		// End the program
		return 1;
	}
    
    SDL_SetRelativeMouseMode(SDL_TRUE);
    bool mouse_captured = SDL_SetRelativeMouseMode(SDL_TRUE) == 0;

	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, width, height);
	output.reset();
	bool running = true;
	std::vector<unsigned char> pixels(size_t(width) * size_t(height) * 3);

	auto previous_time = std::chrono::steady_clock::now();
	auto title_time = previous_time;

	while (running) {
		const auto current_time = std::chrono::steady_clock::now();
    	const float delta_time =
    		std::chrono::duration<float>(current_time - previous_time).count();
    	previous_time = current_time;
		calc_and_show_fps(window, delta_time);

        bool camera_moved = false;

		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT)
				running = false;
            else if (event.type == SDL_MOUSEMOTION && mouse_captured) {
                cam.process_mouse_movement(event.motion.xrel, event.motion.yrel);
                camera_moved = true;
            } 
            if (event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE &&
                mouse_captured) {
                SDL_SetRelativeMouseMode(SDL_FALSE);
                mouse_captured = false;
            } else if (event.type == SDL_MOUSEBUTTONDOWN && !mouse_captured) {
                mouse_captured = SDL_SetRelativeMouseMode(SDL_TRUE) == 0;
            }
		}

		const Uint8* keys = SDL_GetKeyboardState(nullptr);

		if (keys[SDL_SCANCODE_W])
			camera_moved |= cam.process_keyboard(FORWARD, delta_time);
		if (keys[SDL_SCANCODE_S])
			camera_moved |= cam.process_keyboard(BACKWARD, delta_time);
		if (keys[SDL_SCANCODE_A])
			camera_moved |= cam.process_keyboard(LEFT, delta_time);
		if (keys[SDL_SCANCODE_D])
			camera_moved |= cam.process_keyboard(RIGHT, delta_time);
		if (keys[SDL_SCANCODE_E])
			camera_moved |= cam.process_keyboard(UP, delta_time);
		if (keys[SDL_SCANCODE_Q])
			camera_moved |= cam.process_keyboard(DOWN, delta_time);
        

		if (camera_moved)
			output.reset();

		image_renderer.render_pass(cam, world, output);

		for (int y = 0; y < height; ++y) {
			for (int x = 0; x < width; ++x) {
				const size_t index = size_t(y) * width + x;
				color_to_bytes(
					output.pixel(x, y),
					&pixels[index * 3]);
			}
		}

		SDL_UpdateTexture(texture, nullptr, pixels.data(), width * 3);
		SDL_RenderClear(renderer);
		SDL_RenderCopy(renderer, texture, nullptr, nullptr);
		SDL_RenderPresent(renderer);
	}

	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	
	// End the program
	return 0;


    int i = 21;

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
        case 21: elliptic_two_curve_rotation_test(); break;
        case 22: elliptic_flow_test(); break;
        case 23: elliptic_torus_test(); break;
    }
}