// #include <cmath>
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
#include <iostream>
#include <string>
#include <vector>
#define STB_IMAGE_IMPLEMENTATION
#include <cmath>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader_s.h"
#include "mesh.h"

#define PI 3.1415

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window, float *br, float *xOff, float *yOff,
                  float *anglePtr, float *anglePtr1, float *anglePtr2) {
  if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);

  if (glfwGetKey(window, GLFW_KEY_1)) {
    *br += 0.01;
  }
  if (glfwGetKey(window, GLFW_KEY_2)) {
    *br -= 0.01;
  }
  if (glfwGetKey(window, GLFW_KEY_W)) {
    *yOff += 0.01;
  }
  if (glfwGetKey(window, GLFW_KEY_S)) {
    *yOff -= 0.01;
  }
  if (glfwGetKey(window, GLFW_KEY_D)) {
    *xOff += 0.01;
  }
  if (glfwGetKey(window, GLFW_KEY_A)) {
    *xOff -= 0.01;
  }
  if (glfwGetKey(window, GLFW_KEY_R)) {
    *anglePtr += 1;
  }

  if (glfwGetKey(window, GLFW_KEY_T)) {
    *anglePtr -= 1;
  }

  if (glfwGetKey(window, GLFW_KEY_F)) {
    *anglePtr1 += 1;
  }

  if (glfwGetKey(window, GLFW_KEY_G)) {
    *anglePtr1 -= 1;
  }
  if (glfwGetKey(window, GLFW_KEY_V)) {
    *anglePtr2 += 1;
  }

  if (glfwGetKey(window, GLFW_KEY_B)) {
    *anglePtr2 -= 1;
  }
}
std::vector<float> RegPolygon(float xCenter, float yCenter, float radius,
                              int num_of_pts) {
  float angle = 0;
  float angle_step = 2 * PI / num_of_pts;
  std::vector<float> points;
  for (int i = 0; i < num_of_pts; i++) {
    points.push_back(radius * std::cos(angle) + xCenter);
    points.push_back(radius * std::sin(angle) + yCenter);
    points.push_back(0);
    angle += angle_step;
  }
  return points;
}

int main() {

  int success;
  char infoLog[512];

  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  std::cout << "a\n";

  GLFWwindow *window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  glViewport(0, 0, 800, 600);

  glEnable(GL_DEPTH_TEST);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  Shader ourShader("shaders/3.3.shader.vs", "shaders/3.3.shader.fs");

  std::string filename = "models/obj/angel.obj";
  Mesh testMesh(filename, "img/container.jpg");
  std::vector<std::vector<float>> boundingBox = testMesh.getBoundingBox();
  std::cout << testMesh.vertices.size() << " - test size\n";
  std::cout << testMesh.indices.size() << " - indices size\n";
  std::cout << testMesh.textures.size() << " - textures size\n";
  std::cout << boundingBox << " - bounding box\n";
  std::vector<float> boundingBoxSize = {boundingBox[1][0] - boundingBox[0][0],
                                        boundingBox[1][1] - boundingBox[0][1],
                                        boundingBox[1][2] - boundingBox[0][2]};
  std::cout << boundingBoxSize << " - bounding box size\n";
  // for (Vertex vert : testMesh.vertices) {
  //   std::cout << vert.Position << vert.Normal << vert.TexCoords << '\n';
  // }
  float br = 0;
  float xOff = 0;
  float yOff = 0;
  float angleX = 0;
  float angleY = 0;
  float angleZ = 0;
  glm::vec3 lightSource = {0.0, 1.0, -1.0};

  const glm::mat4 idMatr = glm::mat4(1.0f);
  glm::mat4 trans;
  glm::mat4 projection =
      glm::perspective(glm::radians(60.0f), 16.0f / 9.0f, 0.1f, 100.0f);
  glm::mat4 view =
      glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -5.0f));

  // projection = idMatr;
  // view = idMatr;
  while (!glfwWindowShouldClose(window)) {
    // input processing
    processInput(window, &br, &xOff, &yOff, &angleZ, &angleX, &angleY);
    glm::mat4 trans = glm::translate(
        idMatr, glm::vec3(-boundingBox[0][0] - boundingBoxSize[0] / 2,
                          -boundingBox[0][1] - boundingBoxSize[1] / 2,
                          -boundingBox[0][2] - boundingBoxSize[2] / 2));

    // trans = glm::scale(trans, glm::vec3(0.5, 0.5, 0.5));

    glm::mat4 rotation = idMatr;
    rotation =
        glm::rotate(rotation, glm::radians(angleZ), glm::vec3(0.0, 0.0, 1.0));
    rotation =
        glm::rotate(rotation, glm::radians(angleX), glm::vec3(1.0, 0.0, 0.0));
    rotation =
        glm::rotate(rotation, glm::radians(angleY), glm::vec3(0.0, 1.0, 0.0));

    glm::mat4 model = rotation * trans; // your existing transform
    glm::mat4 mvp = projection * view * model;

    unsigned int transformLoc = glGetUniformLocation(ourShader.ID, "transform");
    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(mvp));
    ourShader.setFloat("brightness", br);
    ourShader.setFloat("xOffset", xOff);
    ourShader.setFloat("yOffset", yOff);
    ourShader.setFloat3("lightSource", lightSource);
    // render commands
    testMesh.Draw(ourShader);

    // boilerplate
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  std::cout << "Terminated\n";
  glfwTerminate();
  return 0;
}
