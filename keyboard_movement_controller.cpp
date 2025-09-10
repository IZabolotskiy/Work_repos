#include "keyboard_movement_controller.hpp"

// std
#include <limits>

namespace lve {

void KeyboardMovementController::moveInPlaneXZ(
    GLFWwindow* window, float dt, LveGameObject& gameObject) {
  // --- Mouse look (yaw/pitch) ---
  double xpos, ypos;
  glfwGetCursorPos(window, &xpos, &ypos);

  if (firstMouse) {
    lastX = xpos;
    lastY = ypos;
    firstMouse = false;
  }

  float xoffset = static_cast<float>(xpos - lastX);
  float yoffset = static_cast<float>(lastY - ypos);  // inverted
  lastX = xpos;
  lastY = ypos;

  gameObject.transform.rotation.y += xoffset * lookSpeed;  // yaw
  gameObject.transform.rotation.x += yoffset * lookSpeed;  // pitch

  // Clamp pitch to avoid gimbal lock
  gameObject.transform.rotation.x = glm::clamp(gameObject.transform.rotation.x, -1.5f, 1.5f);
  gameObject.transform.rotation.y = glm::mod(gameObject.transform.rotation.y, glm::two_pi<float>());

  // --- Movement vectors ---
  float yaw = gameObject.transform.rotation.y;
  float pitch = gameObject.transform.rotation.x;

  // Forward vector depends on yaw + pitch
  glm::vec3 forwardDir{cos(pitch) * sin(yaw), sin(-pitch), cos(pitch) * cos(yaw)};

  // Right vector is perpendicular to forward
  glm::vec3 rightDir{sin(yaw - glm::half_pi<float>()), 0.f, cos(yaw - glm::half_pi<float>())};

  // True up vector (world-space, not camera tilt)
  glm::vec3 upDir{0.f, 1.f, 0.f};

  glm::vec3 moveDir{0.f};
  if (glfwGetKey(window, keys.moveForward) == GLFW_PRESS) moveDir += forwardDir;
  if (glfwGetKey(window, keys.moveBackward) == GLFW_PRESS) moveDir -= forwardDir;
  if (glfwGetKey(window, keys.moveRight) == GLFW_PRESS) moveDir -= rightDir;
  if (glfwGetKey(window, keys.moveLeft) == GLFW_PRESS) moveDir += rightDir;
  if (glfwGetKey(window, keys.moveUp) == GLFW_PRESS) moveDir += upDir;
  if (glfwGetKey(window, keys.moveDown) == GLFW_PRESS) moveDir -= upDir;

  if (glm::length(moveDir) > std::numeric_limits<float>::epsilon()) {
    gameObject.transform.translation += moveSpeed * dt * glm::normalize(moveDir);
  }
}
}  // namespace lve