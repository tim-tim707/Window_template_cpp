#include "geometry.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "types.h"

#include "shaders.h"

float cube_vertices[120] = {
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,// A 0
    0.5f,  -0.5f, -0.5f, 1.0f, 0.0f,// B 1
    0.5f,  0.5f,  -0.5f, 1.0f, 1.0f,// C 2
    -0.5f, 0.5f,  -0.5f, 0.0f, 1.0f,// D 3
    -0.5f, -0.5f, 0.5f,  0.0f, 0.0f,// E 4
    0.5f,  -0.5f, 0.5f,  1.0f, 0.0f,// F 5
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f,// G 6
    -0.5f, 0.5f,  0.5f,  0.0f, 1.0f,// H 7

    -0.5f, 0.5f,  -0.5f, 0.0f, 0.0f,// D 8
    -0.5f, -0.5f, -0.5f, 1.0f, 0.0f,// A 9
    -0.5f, -0.5f, 0.5f,  1.0f, 1.0f,// E 10
    -0.5f, 0.5f,  0.5f,  0.0f, 1.0f,// H 11
    0.5f,  -0.5f, -0.5f, 0.0f, 0.0f,// B 12
    0.5f,  0.5f,  -0.5f, 1.0f, 0.0f,// C 13
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f,// G 14
    0.5f,  -0.5f, 0.5f,  0.0f, 1.0f,// F 15

    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,// A 16
    0.5f,  -0.5f, -0.5f, 1.0f, 0.0f,// B 17
    0.5f,  -0.5f, 0.5f,  1.0f, 1.0f,// F 18
    -0.5f, -0.5f, 0.5f,  0.0f, 1.0f,// E 19
    0.5f,  0.5f,  -0.5f, 0.0f, 0.0f,// C 20
    -0.5f, 0.5f,  -0.5f, 1.0f, 0.0f,// D 21
    -0.5f, 0.5f,  0.5f,  1.0f, 1.0f,// H 22
    0.5f,  0.5f,  0.5f,  0.0f, 1.0f,// G 23
};

unsigned int cube_indices[36] = {
    // front and back
    0, 3, 2, 2, 1, 0, 4, 5, 6, 6, 7, 4,
    // left and right
    11, 8, 9, 9, 10, 11, 12, 13, 14, 14, 15, 12,
    // bottom and top
    16, 17, 18, 18, 19, 16, 20, 21, 22, 22, 23, 20,//
};

namespace geometry {
    Geometry_gl init() {
        GLuint vao;
        GLuint vbo;
        GLuint ebo;

        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glGenBuffers(1, &ebo);

        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_DYNAMIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cube_indices), cube_indices, GL_DYNAMIC_DRAW);

        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) 0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                              (void *) (3 * sizeof(float)));

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        return {
            .shader = shaders::compileCube(),
            .VAO = vao,
            .VBO = vbo,
            .nb_indices = std::size(cube_indices),
            .EBO = ebo,
        };
    }
}// namespace geometry
