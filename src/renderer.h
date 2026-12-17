#ifndef RENDERER_H
#define RENDERER_H

#include "camera.h"
#include "framebuffer.h"
#include "color.h"
#include <cstddef>
#include <chrono>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

class renderer {
    public:

        renderer() {}

        void render(camera& cam, const hittable& world, framebuffer& output) const {
            const int width = output.get_width();
            const int height = output.get_height();
            const int sqrt_spp = (int)std::sqrt(std::max(cam.samples_per_pixel, 1));
            const int sample_count = sqrt_spp * sqrt_spp;
            const double inv_sqrt_spp = 1.0 / sqrt_spp;

            cam.prepare(width, height);
            output.reset();

            std::clog << "Start Rendering" << std::endl;
            const auto start = std::chrono::high_resolution_clock::now();

            #pragma omp parallel for schedule(dynamic, 4)
            for (int j = 0; j < height; j++) {
                for (int i = 0; i < width; i++) {
                    color pixel_color(0,0,0);

                    for (int s_j = 0; s_j < sqrt_spp; s_j++) {
                        for (int s_i = 0; s_i < sqrt_spp; s_i++) {
                            double offset_x =
                                (s_i + random_double()) * inv_sqrt_spp - 0.5;
                            double offset_y =
                                (s_j + random_double()) * inv_sqrt_spp - 0.5;

                            ray r = cam.get_ray(i, j, offset_x, offset_y);
                            pixel_color += ray_color(r, cam.max_depth, world, cam.background);
                        }
                        
                    }
                    

                    output.add_sample(i, j, pixel_color / sample_count);
                }
            }

            const auto end = std::chrono::high_resolution_clock::now();
            const auto duration_render =
                std::chrono::duration_cast<std::chrono::milliseconds>(end - start) / 1000.0;
            std::clog << "\nRender time: " << duration_render.count() << " s\n";
        }

        void render_pass(camera& cam, const hittable& world, framebuffer& output, bool diagnostics = false) const {
            const int width = output.get_width();
            const int height = output.get_height();

            
            cam.prepare(width, height);

            #pragma omp parallel for schedule(dynamic, 16)
            for (int j = 0; j < height; j++) {
                for (int i = 0; i < width; i++) {
                    color pixel_color(0,0,0);

                    
                    double offset_x = random_double() - 0.5;
                    double offset_y = random_double() - 0.5;

                    ray r = cam.get_ray(i, j, offset_x, offset_y);
                    pixel_color += diagnostics_color(r, cam.max_depth, world, cam.background);
                

                    output.add_sample(i, j, pixel_color);
                }
            }

        }


        void write_ppm(const framebuffer& output) const {
            std::clog << "\nStart Writing" << std::endl;
            const auto start = std::chrono::high_resolution_clock::now();

            const int width = output.get_width();
            const int height = output.get_height();
            std::vector<unsigned char> bytes(
                std::size_t(width) * height * 3);

            #pragma omp parallel for
            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {
                    const std::size_t pixel_index = std::size_t(y) * width + x;
                    color_to_bytes(
                        output.pixel(x, y),
                        &bytes[3 * pixel_index]);
                }
            }

            std::ofstream file("image.ppm", std::ios::binary);
            if (!file)
                throw std::runtime_error("Could not open PPM output file");

            file << "P6\n" << width << ' ' << height << "\n255\n";
            file.write(
                reinterpret_cast<const char*>(bytes.data()),
                static_cast<std::streamsize>(bytes.size()));

            const auto end = std::chrono::high_resolution_clock::now();
            const auto duration_print =
                std::chrono::duration_cast<std::chrono::milliseconds>(end - start) / 1000.0;
            std::clog << "Print time: " << duration_print.count() << " s\n";
        }

    private:
        color ray_color(const ray& r, int depth, const hittable& world, const color& background) const {
            if (depth <= 0) return color(0,0,0); 

            hit_record rec;

            if (!world.hit(r, interval(0.001, infinity), rec))
                return background;
            
            ray scattered;
            color attenuation;
            color color_from_emission = rec.mat->emitted(rec.u, rec.v, rec.p);

            if (!rec.mat->scatter(r, rec, attenuation, scattered))
                return color_from_emission;
            
            double scattering_pdf = rec.mat->scattering_pdf(r, rec, scattered);
            double pdf_value = 1 / (2 * pi);

            color color_from_scatter = 
                (attenuation * scattering_pdf * ray_color(scattered, depth - 1, world, background)) / pdf_value;

            return color_from_emission + color_from_scatter;
        }

        color diagnostics_color(const ray& r, int depth, const hittable& world, const color& background) const {
                        if (depth <= 0) return color(0,0,0); 

            hit_record rec;

            if (!world.hit(r, interval(0.001, infinity), rec))
                return background;
            
            int iterations = rec.diagnostics_iteration;
            if (iterations != -1)
                return color(1.0 - ((double)iterations / 50.0), (double)iterations / 50.0, 0);
            else
                return color(0,0,1);
            
            
        }

};

#endif