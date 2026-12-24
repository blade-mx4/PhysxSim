#include<iostream>
#include<GL/glew.h>
#include<GLFW/glfw3.h> 
#include "Render/Render.h"
#include "Physics/Physics.h"


int  main (){
    Engine Env ;
    Platform  plat ; 
    Cube cube ; 
    Physics phy ;
    

    phy.simBox() ; // box Creation outside the loop obviously
    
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

        
        JPH::RVec3 pos = phy.body_interface.GetCenterOfMassPosition(phy.cube_id);
        cube.draw(Env.ps, float(pos.GetX()), float(pos.GetY()), float(pos.GetZ()));



        glfwSwapBuffers(Env.window);
        glfwPollEvents();
    }



}