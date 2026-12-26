#include "util.h"

#include "hittable.h"
#include "sphere.h"

color ray_color(const ray& r, const hittable& world) {
    hit_record rec;

    if (world.hit(r, interval(0, infinity), rec)) {
        return 0.5 * (rec.normal + color(1,1,1));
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

    hittable_list world;
    world.add(make_shared<sphere>(point3(0,0,-1), 0.5));
    world.add(make_shared<sphere>(point3(0,-100.5,-1), 100));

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

            color pixel_color = ray_color(r, world);

            write_color(std::cout, pixel_color);
        }
    }

    std::clog << "\rDone.                   \n";

    return 0;
}
