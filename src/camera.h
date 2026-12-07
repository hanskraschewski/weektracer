#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"
#include <vector>
#include <chrono>
#include <fstream>
class camera {
    public:
        double aspect_ratio = 1.0;
        int image_width = 100;
        int samples_per_pixel = 10;
        int max_depth = 10;
        color background;

        double vfov = 90; // Vertical view angle
        point3 lookfrom = point3(0,0,0);
        point3 lookat = point3(0,0,-1);
        vec3 vup = vec3(0,1,0);

        double defocus_angle = 0;
        double focus_dist = 10;

        void render(const hittable& world) {
            initialize();

            std::vector<color> image(image_width * image_height);

            std::clog << "Start Rendering" << std::endl;

            auto start = std::chrono::high_resolution_clock::now();
            int done = 0;
            #pragma omp parallel for schedule(dynamic, 4)
            for (int j = 0; j < image_height; j++) {
                //std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
                //#pragma omp parallel for
                for (int i = 0; i < image_width; i++) {
                    color pixel_color(0,0,0);
                    for (int s_j = 0; s_j < sqrt_spp; s_j++)
                    {
                        for (int s_i = 0; s_i < sqrt_spp; s_i++)
                        {
                            ray r = get_ray(i, j, s_i, s_j);
                            pixel_color +=ray_color(r, max_depth, world);
                        }
                        
                    }
                    

                    image[j * image_width + i] = pixel_samples_scale * pixel_color;
                }
            }
            auto mid = std::chrono::high_resolution_clock::now();
            std::clog << "\nStart Writing" << std::endl;
            
            write_P6(image);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration_render = std::chrono::duration_cast<std::chrono::milliseconds>(mid - start) / 1000.0;
            auto duration_print = std::chrono::duration_cast<std::chrono::milliseconds>(end - mid) / 1000.0;

            std::clog << "\nRender time: " << duration_render.count() << " s\n" ;
            std::clog << "\nPrint time: " << duration_print.count() << " s\n" ;
    }

    private:
        int    image_height;   // Rendered image height
        double pixel_samples_scale; // color scale factor for a sum of pixel samples
        int sqrt_spp;
        double recip_sqrt_spp;
        point3 center;         // Camera center
        point3 pixel00_loc;    // Location of pixel 0, 0
        vec3   pixel_delta_u;  // Offset to pixel to the right
        vec3   pixel_delta_v;  // Offset to pixel below
        vec3   u,v,w;
        vec3   defocus_disk_u;
        vec3   defocus_disk_v;

        void initialize() {
            image_height = int(image_width / aspect_ratio);
            image_height = (image_height < 1) ? 1 : image_height;

            sqrt_spp = int(std::sqrt(samples_per_pixel));
            pixel_samples_scale = 1.0 / (sqrt_spp * sqrt_spp);
            recip_sqrt_spp = 1.0 / sqrt_spp;

            center = lookfrom;

            // Determine viewport dimensions.
            auto theta = degrees_to_radians(vfov);
            auto h = std::tan(theta/2);
            auto viewport_height = 2.0 * h * focus_dist;
            auto viewport_width = viewport_height * (double(image_width)/image_height);

            // calc basis for camera orientation
            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(vup, w));
            v = cross(w,u);

            // Calculate the vectors across the horizontal and down the vertical viewport edges.
            auto viewport_u = viewport_width * u;
            auto viewport_v = viewport_height * -v;

            // Calculate the horizontal and vertical delta vectors from pixel to pixel.
            pixel_delta_u = viewport_u / image_width;
            pixel_delta_v = viewport_v / image_height;

            // Calculate the location of the upper left pixel.
            auto viewport_upper_left = center - (focus_dist * w) - viewport_u/2 - viewport_v/2;
            pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

             // Calculate the camera defocus disk basis vectors.
             auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
             defocus_disk_u = u * defocus_radius;
             defocus_disk_v = v * defocus_radius;
        }

        ray get_ray(int i, int j, int s_i, int s_j) const {
             // Construct a camera ray originating from the defocus disk and directed at a randomly
            // sampled point around the pixel location i, j for stratified sample square s_i, s_j.


            auto offset = sample_square_stratified(s_i, s_j);
            auto pixel_sample = pixel00_loc
                                + ((i + offset.x()) * pixel_delta_u)
                                + ((j + offset.y()) * pixel_delta_v);
            auto ray_origin = (defocus_angle <= 0) ? center: defocus_disk_sample();
            auto ray_direction = pixel_sample - ray_origin;
            auto ray_time = random_double();


            return ray(ray_origin, ray_direction, ray_time);
        }

        point3 defocus_disk_sample() const {
            // Returns a random point in the camera defocus disk.
            auto p = random_in_unit_disk();
            return center + (p[0] * defocus_disk_u + (p[1] * defocus_disk_v));
        }

        vec3 sample_square_stratified(int s_i, int s_j) const {
            // Returns the vector to a random point in the square sub-pixel specified by grid
            // indices s_i and s_j, for an idealized unit square pixel [-.5,-.5] to [+.5,+.5].
            auto px = ((s_i + random_double()) * recip_sqrt_spp) - 0.5;
            auto py = ((s_j + random_double()) * recip_sqrt_spp) - 0.5;

            return vec3(px, py, 0);
        }
        vec3 sample_square() const {
            return vec3(random_double() - 0.5, random_double() - 0.5, 0);
        }

        color ray_color(const ray& r, int depth, const hittable& world) {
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
                (attenuation * scattering_pdf * ray_color(scattered, depth - 1, world)) / pdf_value;

            return color_from_emission + color_from_scatter;
        }

        color ao_ray_color(const ray& r, const hittable& world) {
            hit_record rec;
            
            if (world.hit(r, interval(0.001, infinity), rec)) {
                interval ao_interval(0.0, 5.0);
                color attenuation;

                hit_record records[4] = {};
                double occlusion = 1.0;
                for (int i = 0; i < 4; i++)
                {
                    auto scatter_direction = random_on_hemisphere(rec.normal);

                    if (scatter_direction.near_zero()) 
                        scatter_direction = unit_vector(rec.normal);
                    ray ao_ray = ray(rec.p, scatter_direction, r.time());
                    if (world.hit(ao_ray, interval(0.001, infinity), records[i])) {
                        occlusion -= (1.0 - (ao_interval.clamp(records[i].t)/ 5.0)) * 0.25;
                    }    
                }
                attenuation = rec.mat->get_albedo(rec);
                return attenuation * occlusion;
                
            }

            // set sky color
            vec3 unit_direction = unit_vector(r.direction());
            auto a = 0.5*(unit_direction.y() + 1.0);
            return (1.0 - a) * color(1.0, 1.0, 1.0) + a*color(0.5, 0.7, 1.0);


        }

        void write_P3(std::vector<color>& image) {
            std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
            for (int j = 0; j < image_height; ++j) {
                for (int i = 0; i < image_width; ++i) {
                    write_color(std::cout, image[j * image_width + i]);
                }
            }
        }

        void write_P6(std::vector<color>& image) {
            std::vector<unsigned char> bytes(size_t(image_width) * image_height * 3);

            #pragma omp parallel for
            for (int p = 0; p < image_width * image_height; p++) {
                color_to_bytes(image[p], &bytes[3 * p]);
            }

            std::ofstream file("image.ppm", std::ios::binary);
            file << "P6\n" << image_width << ' ' << image_height << "\n255\n";
            file.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
            file.close();
        }
};

#endif