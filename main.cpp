#include<iostream>
#include<GL/glew.h>
#include<GLFW/glfw3.h> 
#include "Libs/Render.h"
#include "Physics/Physics.h"

int  main (){
    Engine Env ;
    Platform  plat ; 
    Cube cube ;
    Physics phy ; 
    Env.Ps() ;
    
    const float fixedDt = 1.0f / 60.0f;
    double accumulator = 0.0;
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(Env.window)){
    
    double now = glfwGetTime();
    double frameTime = now - lastTime;
    lastTime = now;
    if (frameTime > 0.25) frameTime = 0.25;
    accumulator += frameTime;

    while (accumulator >= fixedDt) {
        phy.physics.Update(fixedDt, 1, &phy.temp_Allocator, &phy.jobsystem); // i need help  
        accumulator -= fixedDt;
    }

    
    
    
    
    
        Env.draw();
        cube.draw(Env.ps);
        cam.Move(Env.window ,Env.ps ) ;
        plat.draw(Env.ps) ; // draw platform 
        
        


        glfwSwapBuffers(Env.window);
        glfwPollEvents();
    }
}