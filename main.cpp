#include <cmath>
#include <iostream>

#include "color.h"
#include "ray.h"
#include "vec3.h"

double hit_sphere(const point3& center, double radius, const ray& r) {
    vec3 oc = center - r.origin();

    auto a = r.direction().length_squared();
    auto h = dot(r.direction(), oc);
    auto c = oc.length_squared() - radius * radius;

    double discriminant = h * h - a * c;

    if (discriminant < 0) {
        return -1.0;
    } else {
        return (h - std::sqrt(discriminant)) / a;
    }
}

color ray_color(const ray& r) {
    auto t = hit_sphere(point3(0,0,-1), 0.5, r);
    if (t > 0.0) {
        vec3 N = unit_vector(r.at(t) - vec3(0,0,-1));
        return 0.5 * color(N.x() + 1, N.y() + 1, N.z() + 1);
    }

    vec3 unit_direction = unit_vector(r.direction());

    double interp = 0.5 * (unit_direction.y() + 1.0);

    return (1.0 - interp) * color(1.0, 1.0, 1.0) + interp * color(0.5, 0.7, 1.0);
}

int main() {
    double aspect_ratio = 16.0 / 9.0;
    int image_width = 400;

    int image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    double focal_length = 1.0;
    double viewport_height = 2.0;
    double viewport_width = viewport_height * (double(image_width) / image_height);
    point3 camera_center = point3(0,0,0);

    vec3 viewport_x = vec3(viewport_width, 0, 0);
    // y is inverted on the viewport (pos y is going down)
    vec3 viewport_y = vec3(0, -viewport_height, 0);

    vec3 pixel_delta_x = viewport_x / image_width;
    vec3 pixel_delta_y = viewport_y / image_height;

    vec3 viewport_upper_left = camera_center - vec3(0,0,focal_length) - viewport_x / 2 - viewport_y / 2;
    vec3 pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_x + pixel_delta_y);

    double w = image_width;
    double h = image_height;

    std::cout << "P3\n" << w << ' ' << h << "\n255\n";


    for (int j = 0; j < h; j++) {
        std::clog << "\nRows remaining: " << (h - j) << ' ' << std::flush;

        for (int i = 0; i < w; i++) {
            vec3 pixel_center = pixel00_loc + (i * pixel_delta_x) + (j * pixel_delta_y);
            vec3 ray_direction = pixel_center - camera_center;
            ray r(camera_center, ray_direction);

            color pixel_color = ray_color(r);

            write_color(std::cout, pixel_color);
        }
    }

    std::clog << "\rDone.                   \n";

    return 0;
}
