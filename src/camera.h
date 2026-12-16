#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"
#include <fstream>

struct CameraState {
    point3 position;
    point3 target;
    vec3 up;
    double vfov;
    double aspect_ratio;
};

enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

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

        double movement_speed = 8.0;
        double MouseSensitivity = 0.1;
        double yaw;
        double pitch;

        ray get_ray(int i, int j, double offset_x, double offset_y) const {
            
            auto pixel_sample = pixel00_loc
                                + ((i + offset_x) * pixel_delta_u)
                                + ((j + offset_y) * pixel_delta_v);
            auto ray_origin = (defocus_angle <= 0) ? center: defocus_disk_sample();
            auto ray_direction = pixel_sample - ray_origin;
            auto ray_time = random_double();

            return ray(ray_origin, ray_direction, ray_time);
        }

        void prepare(int width, int height) {
            center = lookfrom;

            
            // Determine viewport dimensions.
            auto theta = degrees_to_radians(vfov);
            auto h = std::tan(theta/2);
            auto viewport_height = 2.0 * h * focus_dist;
            auto viewport_width = viewport_height * (double(width)/height);

            
            // calc basis for camera orientation
            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(vup, w));
            v = cross(w,u);

            
            // Calculate the vectors across the horizontal and down the vertical viewport edges.
            auto viewport_u = viewport_width * u;
            auto viewport_v = viewport_height * -v;

            // Calculate the horizontal and vertical delta vectors from pixel to pixel.
            pixel_delta_u = viewport_u / width;
            pixel_delta_v = viewport_v / height;

            
            // Calculate the location of the upper left pixel.
            auto viewport_upper_left = center - (focus_dist * w) - viewport_u/2 - viewport_v/2;
            pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

            // Calculate the camera defocus disk basis vectors.
             auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
             defocus_disk_u = u * defocus_radius;
             defocus_disk_v = v * defocus_radius;
        }

        bool process_keyboard(Camera_Movement direction, float delta_time) {
            const vec3 forward = unit_vector(lookat - lookfrom);
            const vec3 right = unit_vector(cross(forward, vup));
            const vec3 up = unit_vector(cross(right, forward));

            vec3 movement(0, 0, 0);

            switch (direction) {
                case FORWARD:
                    movement = forward;
                    break;
                case BACKWARD:
                    movement = -forward;
                    break;
                case LEFT:
                    movement = -right;
                    break;
                case RIGHT:
                    movement = right;
                    break;
                case UP:
                    movement = up;
                    break;
                case DOWN:
                    movement = -up;
                    break;
            }
            const vec3 offset = movement_speed * delta_time * movement;
            lookfrom += offset;
            lookat += offset;
            return (movement.length_squared() > 0);
        }

        void process_mouse_movement(double xoffset, double yoffset) {
            xoffset *= MouseSensitivity;
            yoffset *= -MouseSensitivity;

            yaw += xoffset;
            pitch += yoffset;

            if (pitch > 89.0f) pitch = 89.0f;
            if (pitch < -89.0f) pitch = -89.0f;

            update_camera_vectors();
        }
    private:
        point3 center;         // Camera center
        point3 pixel00_loc;    // Location of pixel 0, 0
        vec3   pixel_delta_u;  // Offset to pixel to the right
        vec3   pixel_delta_v;  // Offset to pixel below
        vec3   u,v,w;
        vec3   defocus_disk_u;
        vec3   defocus_disk_v;

        void update_camera_vectors() {
            vec3 front;
            double radpitch = degrees_to_radians(pitch);
            double radyaw = degrees_to_radians(yaw);
            front = vec3(
                std::cos(radyaw) * std::cos(radpitch),
                std::sin(radpitch),
                std::sin(radyaw) * std::cos(radpitch)
            );
            front = normalize(front);
            double lookdist = (lookat - lookfrom).length();
            lookat = lookfrom + lookdist * front;
        }

        point3 defocus_disk_sample() const {
            // Returns a random point in the camera defocus disk.
            auto p = random_in_unit_disk();
            return center + (p[0] * defocus_disk_u + (p[1] * defocus_disk_v));
        }

        /*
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
        */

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
};

#endif