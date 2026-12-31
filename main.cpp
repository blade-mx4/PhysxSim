#include<iostream>
#include<GL/glew.h>
#include<future>
#include<GLFW/glfw3.h> 
#include <Jolt/Jolt.h>
#include "Render/Render.h"
#include "Physics/Physics.h"


int  main (){
    Engine Env ;
    Platform  plat ; 
    Cube cube ; 
    Physics *phy = new Physics ;
    // for Cube // 
    OBJect obj  ;

    obj.Pos = JPH::Vec3(0.0 ,20.0 ,0.0) ;
    // obj.OBJ_Velocity = JPH::Vec3(0.0 ,10.0f ,0.0) ; since movement isnt based on kinematics 
    obj.OBJ_Restitution = 1.0f ; // this restitution seems good 
    obj.OBJ_Friction = 0.0f ;
    obj.OBJ_LinearDamp = 0.3f ;

    obj.CreateOBJ();
    obj.SimBody(phy) ; // would create a single func to call this like spawn Obj 

    constexpr float dt = 1.0f / 60.0f;
    float accumulator = 0.0f;
    
    while (!glfwWindowShouldClose(Env.window)){
        Env.draw() ;
        cam.Move(Env.window,Env.ps) ;
        plat.draw(Env.ps) ;

        accumulator += glm::min(cam.deltaTime, 0.25f);   // clamp long stalls
        while (accumulator >= dt) {
            phy->physics.Update(dt, 1, &phy->temp_allocator, &phy->job_system);
            accumulator -= dt;
        }       
        JPH::RVec3 pos = phy->body_interface.GetCenterOfMassPosition(obj.OBJ_ID);
        cube.draw(Env.ps, static_cast<double>(pos.GetX()), static_cast<double>(pos.GetY()), static_cast<double>(pos.GetZ()));

        glfwSwapBuffers(Env.window);
        glfwPollEvents();
    }



}