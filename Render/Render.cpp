#include<iostream>
#include<vector>
#include<GL/glew.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp> 
#include "Render.h"

Camera cam;
// ==================== Engine ================== //

Engine::Engine(){
    glfwInit(); 
    glfwWindowHint(GLFW_SAMPLES ,4); // enabling msaa 
    window = glfwCreateWindow(W,H,"SIM WINDOW ",NULL,NULL);

    if (window == nullptr || !window){
        std::cerr<<"Window Init "<<"\n" ;
        glfwTerminate();
    }
    glfwMakeContextCurrent(window);
    glfwSetCursorPosCallback(window,&cam.Pan); //<- finally put it in here after all the rucus 
    glfwSetScrollCallback(window,&cam.Scroll);
    
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSwapInterval(0); // not sure if this is vsync 
    if (glewInit()!=GLEW_OK){
        std::cout<<"GLEW INIT ERROR"<<"\n" ;
        glfwTerminate();
    }
    bool foward = false ; 
    glViewport(0,0,W,H) ;
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE) ; //enabling msaa 
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    std::cout<<"Window SuccessFull Init "<<"\n" ;
    foward = true ;
    if (foward == true ){
        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs,1,&vertex_shader,NULL);
        glCompileShader(vs);

        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs,1,&frag_shader,NULL);
        glCompileShader(fs);
        
        
        ps = glCreateProgram() ;
        glAttachShader(ps,vs);
        glAttachShader(ps,fs) ;
        glLinkProgram(ps);
    }    
    // return ps ;
}

// GLuint Engine::Ps(){
// }

void Engine::draw(){
    glClearColor(.8f,1.f,1.f,1.f); // the teal or cyan color has good lighi 
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
    glUseProgram(ps);
    glm::mat4 proj = glm::mat4(1.0f) ;
    proj = glm::perspective(glm::radians(cam.fov) ,static_cast<float>(Engine::W)  / static_cast<float>(Engine::H), 0.1f,100.0f);
    glUniformMatrix4fv(glGetUniformLocation(ps,"proj"),1,GL_FALSE,glm::value_ptr(proj)) ;
    
}

// ================== Platform / Ground ================== //

Platform::Platform() {
        float size = 2.0f * FLOOR_HALF ;  // this code was stolen not me 
        int divisions = static_cast<int>(size * 2.0f) ;
        float half = size / 2.0f;
        std::vector<float> vertices = {
            -half, 0, -half,   half, 0, -half,   half, 0, half,
            -half, 0, -half,   half, 0, half,    -half, 0, half,
        };
        // engine.createVAO(VAO, VBO, vertices.data(), vertices.size());
        vertexCount = vertices.size() / 3 ;
        glGenBuffers(1,&VBO);
        glGenVertexArrays(1,&VAO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER,VBO) ;
        glBufferData(GL_ARRAY_BUFFER ,vertices.size()*sizeof(float),vertices.data(),GL_STATIC_DRAW);

        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
        glEnableVertexAttribArray(0);

        std::vector<float> lines;
        float step = size / divisions;
        for (int i = 0; i <= divisions; ++i) {
            float x = -half + i * step, z = -half + i * step;
            lines.insert(lines.end(), {x, 0, -half, x, 0, half});
            lines.insert(lines.end(), {-half, 0, z, half, 0, z});
        }
        lineVertexCount = lines.size() / 3;
        // engine.createVAO(lineVAO, lineVBO, lines.data(), lines.size());
        glGenBuffers(1,&lineVBO);
        glGenVertexArrays(1,&lineVAO);

        glBindVertexArray(lineVAO);

        glBindBuffer(GL_ARRAY_BUFFER ,lineVBO);
        glBufferData(GL_ARRAY_BUFFER,lines.size()*sizeof(float),lines.data(),GL_STATIC_DRAW);

        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
        glEnableVertexAttribArray(0); 

}

void Platform::draw(GLuint ps){
    glm::mat4 model = glm::mat4(1.0f) ;
    model = glm::translate(model,glm::vec3(0.0,FLOOR_TOP,0.0)) ; // this matches the same cord in the physics ground
    model = glm::scale(model,glm::vec3(2.0f * CUBE_HALF )) ;
    glUniformMatrix4fv(glGetUniformLocation(ps,"model"),1,GL_FALSE,glm::value_ptr(model)) ;
    glDepthMask(GL_FALSE);

    glUniform4f(glGetUniformLocation(ps,"grid_color"),0.05f, 0.05f, 0.05f, 0.7f);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);

    glUniform4f(glGetUniformLocation(ps,"grid_color"), 1.0f, 1.0f, 1.0f, 0.15f);
    glBindVertexArray(lineVAO);
    glDrawArrays(GL_LINES, 0, lineVertexCount);

    glDepthMask(GL_TRUE);
}

// ================ Cammera Based Function ================ //

void Camera::Move(GLFWwindow *window ,GLuint ps ){
        GLfloat currentTime = static_cast<float>(glfwGetTime()) ;
        deltaTime = currentTime - lastFrame ;
        lastFrame = currentTime ;
        GLfloat camSpeed = static_cast<float>(3.f*deltaTime);
    
        if (glfwGetKey(window ,GLFW_KEY_ESCAPE) == GLFW_PRESS){glfwSetWindowShouldClose(window,true);} 
        if (glfwGetKey(window,GLFW_KEY_W)==GLFW_PRESS){camPos += camSpeed * camFront ; } 
        if (glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS){camPos -= camSpeed * camFront ; }
        if (glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS){ camPos-=glm::normalize(glm::cross(camFront,camUp))*camSpeed ;}
        if (glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS){ camPos+=glm::normalize(glm::cross(camFront,camUp))*camSpeed ;}
        view = glm::lookAt(camPos,camPos+camFront,camUp);
        glUniformMatrix4fv(glGetUniformLocation(ps,"view"),1,GL_FALSE,glm::value_ptr(view));
}
void Camera::Pan(GLFWwindow* window, double xposIn, double yposIn){
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (cam.firstMouse)
    {
        cam.lastX = xpos;
        cam.lastY = ypos;
        cam.firstMouse = false;
    }

    float xoffset = xpos - cam.lastX;
    float yoffset = cam.lastY - ypos; // reversed since y-coordinates go from bottom to top
    cam.lastX = xpos;
    cam.lastY = ypos;

    float sensitivity = 0.1f; // change this value to your liking
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    cam.yaw += xoffset;
    cam.pitch += yoffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (cam.pitch > 89.0f)
        cam.pitch = 89.0f;
    if (cam.pitch < -89.0f)
        cam.pitch = -89.0f;

    glm::vec3 front;
    if (glfwGetMouseButton(window,GLFW_MOUSE_BUTTON_LEFT)){
        front.x = cos(glm::radians(cam.yaw)) * cos(glm::radians(cam.pitch));
        front.y = sin(glm::radians(cam.pitch));
        front.z = sin(glm::radians(cam.yaw)) * cos(glm::radians(cam.pitch));
        cam.camFront = glm::normalize(front);

    }
}

void Camera::Scroll(GLFWwindow* window, double xoffset, double yoffset){
    cam.fov -= (float)yoffset;
    if (cam.fov < 1.0f){
        cam.fov = 1.0f;
    }
    if (cam.fov > 150.0f){ 
        cam.fov =  150.0f;}
}

// ==== Cube To Test Engine ==== // 

Cube::Cube(){
    
    GLfloat cube [] = {
        -0.5f, -0.5f, -0.5f,  // 0
         0.5f, -0.5f, -0.5f,  // 1
         0.5f,  0.5f, -0.5f,  // 2
        -0.5f,  0.5f, -0.5f,  // 3
        -0.5f, -0.5f,  0.5f,  // 4
         0.5f, -0.5f,  0.5f,  // 5
         0.5f,  0.5f,  0.5f,  // 6
        -0.5f,  0.5f,  0.5f   // 7
    } ;
    GLuint index[] ={
        4, 5, 6,   4, 6, 7,
        // back (-Z)
        1, 0, 3,   1, 3, 2,
        // left (-X)
        0, 4, 7,   0, 7, 3,
        // right (+X)
        5, 1, 2,   5, 2, 6,
        // bottom (-Y)
        0, 1, 5,   0, 5, 4,
        // top (+Y)
        3, 7, 6,   3, 6, 2
    } ;

    glGenVertexArrays(1,&vao) ;
    glGenBuffers(1,&vbo) ;
    glGenBuffers(1,&ebo) ;

    glBindVertexArray(vao) ; 
    
    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER ,sizeof(cube),cube,GL_STATIC_DRAW);

    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(index),index,GL_STATIC_DRAW);

    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0) ;
    glEnableVertexAttribArray(0) ;
    
    // glBindBuffer(GL_ARRAY_BUFFER , 0) ;
    // glBindVertexArray(0) ;
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER ,0) ;
}


void Cube::draw(GLuint ps ,double pos_x ,double  pos_y ,double pos_z ){
    glm::mat4 model = glm::mat4(1.0f) ; //the physics engine would hv to init the pos of the obj first 
    model = glm::translate(model,glm::vec3(pos_x,pos_y,pos_z)) ;
    std::cout<<pos_y<<"\n";
    glUniformMatrix4fv(glGetUniformLocation(ps,"model"),1,GL_FALSE,glm::value_ptr(model)) ;
    // glDepthMask(GL_FALSE);

    glUniform4f(glGetUniformLocation(ps,"grid_color"),.0f, .0f, .0f, 1.0f);
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES,36,GL_UNSIGNED_INT ,0);
   
}