#include<iostream>
#include<GL/glew.h>
#include<GLFW/glfw3.h> 
#include <Jolt/Jolt.h>
#include "Render/Render.h"
#include "Physics/Physics.h"


int  main (){
    Engine Env ;
    Platform  plat ; 
    Cube cube ; 
    Physics phy ;
// for Cube // 
    OBJect obj  ;

    obj.Pos = JPH::Vec3(0.0 ,11.0 ,0.0) ;
    obj.OBJ_Velocity = JPH::Vec3(0.0 ,2.0 ,0.0) ;
    
    obj.CreateOBJ();
    obj.SimBody(phy) ;

    constexpr float dt = 1.0f / 60.0f;
    float accumulator = 0.0f;


    while (!glfwWindowShouldClose(Env.window)){
        Env.draw() ;
        cam.Move(Env.window,Env.ps) ;
        plat.draw(Env.ps) ;

        accumulator += glm::min(cam.deltaTime, 0.25f);   // clamp long stalls
        while (accumulator >= dt) {
            phy.physics.Update(dt, 1, &phy.temp_allocator, &phy.job_system);
            accumulator -= dt;
        }

        
        JPH::RVec3 pos = phy.body_interface.GetCenterOfMassPosition(obj.OBJ_ID);
        cube.draw(Env.ps, static_cast<float>(pos.GetX()), static_cast<float>(pos.GetY()), static_cast<float>(pos.GetZ()));



        glfwSwapBuffers(Env.window);
        glfwPollEvents();
    }



}