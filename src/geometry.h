#pragma once

#include "types.h"

extern float cube_vertices[120];
extern unsigned int cube_indices[36];

namespace geometry {
    Geometry_gl init();
}
