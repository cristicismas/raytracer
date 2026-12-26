#ifndef COLOR_H
#define COLOR_H

#include "vec3.h"

using color = vec3;

void write_color(std::ostream& out, const color& pixel_color) {
    double r = pixel_color.x();
    double g = pixel_color.y();
    double b = pixel_color.z();

    static const interval intensity(0.0, 0.999);

    int ir = int(255.999 * intensity.clamp(r));
    int ig = int(255.999 * intensity.clamp(g));
    int ib = int(255.999 * intensity.clamp(b));

    out << ir << ' ' << ig << ' ' << ib << '\n';
}

#endif
