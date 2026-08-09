#ifndef MESH_H
#define MESH_H

#include <cmath>
#include <glad/glad.h>
#include "glm/ext/vector_float3.hpp"
#include "shader_s.h"
#include "stb_image.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "vectorHelpers.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Vertex {
  glm::vec3 Position;
  glm::vec3 Normal;
  glm::vec2 TexCoords;
};

struct Texture {
  unsigned int id;
  std::string type;
};

class Mesh {
public:
  std::vector<Vertex> vertices;
  std::vector<unsigned int> indices;
  std::vector<Texture> textures;
  Mesh();
  Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
       std::vector<Texture> textures);
  Mesh(std::string objFile, std::string textureName);
  void Draw(Shader &shader);
  Mesh(Mesh &&) = default;
  Mesh(const Mesh &) = default;
  void readObj(std::string filename);
  std::vector<std::vector<float>> getBoundingBox();

  Mesh &operator=(Mesh &&) = default;
  Mesh &operator=(const Mesh &) = default;

  ~Mesh();

private:
  unsigned int VAO, VBO, EBO;
  void setupMesh();
};

Mesh::Mesh() {
  this->vertices = {};
  this->indices = {};
  this->textures = {};
  // setupMesh();
}

Mesh::Mesh(std::string objFile, std::string textureName) {
  readObj(objFile);
  size_t vertexNum = this->vertices.size();
  std::cout << vertexNum << '\n';
  for (unsigned int i = 0; i < vertexNum; ++i) {
    this->indices.push_back(i);
  }
  Texture tempTexture;
  unsigned int texture;
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);
  // set the texture wrapping/filtering options (on currently bound texture)
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  // load and generate the texture
  int width, height, nrChannels;
  unsigned char *data =
      stbi_load(textureName.c_str(), &width, &height, &nrChannels, 0);
  if (data) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  } else {
    std::cout << "Failed to load texture" << std::endl;
  }
  tempTexture.id = texture;
  tempTexture.type = textureName;
  this->textures.push_back(tempTexture);
  setupMesh();
}
Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
           std::vector<Texture> textures) {
  this->vertices = vertices;
  this->indices = indices;
  this->textures = textures;
  setupMesh();
}

Mesh::~Mesh() {}

void Mesh::setupMesh() {
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);
  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0],
               GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
               &indices[0], GL_STATIC_DRAW);
  // vertex positions
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);
  // vertex normals
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, Normal));
  // vertex texture coords
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, TexCoords));
  glBindVertexArray(0);
}
void Mesh::Draw(Shader &shader) {

  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  shader.use();
  shader.setInt("ourTexture", 0); // if your Shader class has setInt
  glBindTexture(GL_TEXTURE_2D, this->textures[0].id);
  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, this->vertices.size(), GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}

void Mesh::readObj(std::string filename) {
  std::ifstream file(filename); // Open the file
  std::vector<std::vector<float>> positionData;
  std::vector<std::vector<float>> texturesData;
  std::vector<std::vector<float>> normalsData;
  std::vector<std::vector<std::vector<int>>> facesData;
  std::string line;
  std::getline(file, line);
  std::getline(file, line);
  // Read file line-by-line
  while (std::getline(file, line)) {
    std::vector<float> row;
    std::vector<int> intRow;
    std::stringstream ss(line);
    std::string cell;

    // Split line by commas
    std::getline(ss, cell, ' ');
    if (cell == "v") {
      while (std::getline(ss, cell, ' ')) {
        row.push_back(std::stof(cell));
      }
      positionData.push_back(row);
    } else if (cell == "vt") {
      while (std::getline(ss, cell, ' ')) {
        row.push_back(std::stof(cell));
      }
      texturesData.push_back(row);
    } else if (cell == "vn") {
      while (std::getline(ss, cell, ' ')) {
        row.push_back(std::stof(cell));
      }
      normalsData.push_back(row);
    } else if (cell == "f") {
      std::vector<std::vector<int>> face;
      while (std::getline(ss, cell, ' ')) {
        std::stringstream ss1(cell);
        while (std::getline(ss1, cell, '/')) {
          intRow.push_back(std::stoi(cell) - 1);
        }
        face.push_back(intRow);
        intRow = {};
      }
      facesData.push_back(face);
    }
    // verticesData.push_back(row);
  }

  Vertex currentVertex;
  for (std::vector<std::vector<int>> face : facesData) {
    for (std::vector<int> vertexIdx : face) {
      const auto &pos = positionData[vertexIdx[0]];
      currentVertex.Position = glm::vec3(pos[0], pos[1], pos[2]);
      const auto &tex = texturesData[vertexIdx[1]];
      currentVertex.TexCoords = glm::vec2(tex[0], tex[1]);
      const auto &norm = normalsData[vertexIdx[2]];
      currentVertex.Normal = glm::vec3(norm[0], norm[1], norm[2]);
      this->vertices.push_back(currentVertex);
    }
  }
  file.close();
}

std::vector<std::vector<float>> Mesh::getBoundingBox() {
  std::vector<std::vector<float>> boundingBox;
  std::vector<float> minCoordinates;
  float minX = INFINITY;
  float minY = INFINITY;
  float minZ = INFINITY;
  std::vector<float> maxCoordinates;
  float maxX = -INFINITY;
  float maxY = -INFINITY;
  float maxZ = -INFINITY;
  glm::vec3 currentPosition;
  for (Vertex vertex : this->vertices) {
    currentPosition = vertex.Position;
    if (currentPosition.x < minX) {
      minX = currentPosition.x;
    }
    if (currentPosition.y < minY) {
      minY = currentPosition.y;
    }
    if (currentPosition.z < minZ) {
      minZ = currentPosition.z;
    }
    if (currentPosition.x > maxX) {
      maxX = currentPosition.x;
    }
    if (currentPosition.y > maxY) {
      maxY = currentPosition.y;
    }
    if (currentPosition.z > maxZ) {
      maxZ = currentPosition.z;
    }
  }
  minCoordinates = {minX, minY, minZ};
  maxCoordinates = {maxX, maxY, maxZ};
  boundingBox.push_back(minCoordinates);
  boundingBox.push_back(maxCoordinates);
  return boundingBox;
}
#endif
