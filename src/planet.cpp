#include <array>
#include <planet.hpp>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <logger.hpp>
#include <numbers>
#include <shader.hpp>

constexpr float phi = static_cast<float>(std::numbers::phi);

Planet::Planet(const Shader &shader)
    : planet_shader(shader),
      icosahedron_vertices{
          {// Rectangle in the YZ plane
           {0.0, 1.0, phi},
           {0.0, 1.0, -phi},
           {0.0, -1.0, phi},
           {0.0, -1.0, -phi},

           // Rectangle in the XY plane
           {1.0, phi, 0.0},
           {1.0, -phi, 0.0},
           {-1.0, phi, 0.0},
           {-1.0, -phi, 0.0},

           // Rectangle in the XZ plane
           {phi, 0.0, 1.0},
           {-phi, 0.0, 1.0},
           {phi, 0.0, -1.0},
           {-phi, 0.0, -1.0}
          }
      } {
    unsigned int VBO, EBO;
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glGenVertexArrays(1, &this->VAO);

    glBindVertexArray(this->VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER, sizeof(icosahedron_vertices), icosahedron_vertices.data(), GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        sizeof(icosahedron_indices),
        icosahedron_indices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    info("Succesfully initialized planet");
}

void Planet::render() {
    this->planet_shader.use();
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glBindVertexArray(this->VAO);
    glDrawElements(
        GL_TRIANGLES, static_cast<GLsizei>(icosahedron_indices.size()), GL_UNSIGNED_INT, nullptr
    );
}