#pragma once

#include "lve_game_object.hpp"
#include "lve_window.hpp"
#include <GLFW/glfw3.h>

namespace lve {

class KeyboardMovementController {
 public:
  struct KeyMappings {
    int moveLeft     = GLFW_KEY_A;
    int moveRight    = GLFW_KEY_D;
    int moveForward  = GLFW_KEY_W;
    int moveBackward = GLFW_KEY_S;
    int moveUp       = GLFW_KEY_E;
    int moveDown     = GLFW_KEY_Q;
  };

  void moveInPlaneXZ(GLFWwindow* window, float dt, LveGameObject& gameObject);

  KeyMappings keys{};
  float moveSpeed{3.f};
  float lookSpeed{0.0025f};   // sensitivity

 private:
  bool firstMouse{true};
  double lastX{0.0}, lastY{0.0};
};

}  // namespace lve