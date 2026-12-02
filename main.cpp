#include<iostream>
#include<GL/glew.h>
#include<GLFW/glfw3.h> 
#include "Libs/Render.h"


int  main (){
    Engine Env ;
    Platform  plat ; 
    Cube cube ;

    Env.Ps() ;
    while (!glfwWindowShouldClose(Env.window)){
        Env.draw();
        cube.draw(Env.ps);
        cam.Move(Env.window ,Env.ps ) ;
        plat.draw(Env.ps) ;
            
        glfwSwapBuffers(Env.window);
        glfwPollEvents();
    }
}