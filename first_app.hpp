#pragma once

#include "lve_descriptors.hpp"
#include "lve_device.hpp"
#include "lve_game_object.hpp"
#include "lve_renderer.hpp"
#include "lve_window.hpp"

// std
#include <memory>
#include <vector>

#include <bullet/btBulletDynamicsCommon.h>
#include <bullet/LinearMath/btVector3.h>


namespace lve {
class FirstApp {
 public:
  static constexpr int WIDTH = 1280;
  static constexpr int HEIGHT = 720;

  FirstApp();
  ~FirstApp();

  FirstApp(const FirstApp &) = delete;
  FirstApp &operator=(const FirstApp &) = delete;

  void run();
  // Bullet physics world
  btDefaultCollisionConfiguration* collisionConfig{nullptr};

  btBroadphaseInterface* broadphase{nullptr};

 btVector3 btv2;

  btRigidBody* body;
  btRigidBody* body2;
  btRigidBody* body3;

      ///collision configuration contains default setup for memory, collision setup. Advanced users can create their own configuration.
      btDefaultCollisionConfiguration* collisionConfiguration;

      ///use the default collision dispatcher. For parallel processing you can use a diffent dispatcher (see Extras/BulletMultiThreaded)
      btCollisionDispatcher* dispatcher;
  
      ///btDbvtBroadphase is a good general purpose broadphase. You can also try out btAxis3Sweep.
      btBroadphaseInterface* overlappingPairCache;
  
      ///the default constraint solver. For parallel processing you can use a different solver (see Extras/BulletMultiThreaded)
      btSequentialImpulseConstraintSolver* solver;
  
      btDiscreteDynamicsWorld* dynamicsWorld ;
  
      ///-----initialization_end-----
  
      //keep track of the shapes, we release memory at exit.
      //make sure to re-use collision shapes among rigid bodies whenever possible!
      btAlignedObjectArray<btCollisionShape*> collisionShapes;


 private:
  void loadGameObjects();

  LveWindow lveWindow{WIDTH, HEIGHT, "Vulkan Tutorial"};
  LveDevice lveDevice{lveWindow};
  LveRenderer lveRenderer{lveWindow, lveDevice};

  // note: order of declarations matters
  std::unique_ptr<LveDescriptorPool> globalPool{};
  LveGameObject::Map gameObjects;
};
}  // namespace lve
