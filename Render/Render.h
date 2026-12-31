#pragma  once 
#include<GL/glew.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
/*
Would probably move to classes 
*/

constexpr float FLOOR_HALF= 25.0f ; 
constexpr float FLOOR_TOP = 1.4f ;
constexpr float CUBE_HALF  = 1.0f; 

struct Engine {
    static const GLuint W = 800  ; 
    static const GLuint H = 600  ; 
    GLFWwindow *window = nullptr ;
    GLuint ps ;
    const char *vertex_shader = R"(
        #version 330 core 
        layout(location = 0) in vec3 Pos ;
        // layout(location = 1) in vec3 Normal ; 
        // out vec3 
        uniform mat4 model , proj , view ;
        void main (){        
            gl_Position = proj*view*model*vec4(Pos,1.0f) ;
        }
    )" ;
    const char *frag_shader = R"(
        #version 330 core 
        out vec4 Color ;
        uniform vec4 grid_color ; // using uniform wont kill me 

        void main (){
            Color = grid_color ;
        }
    )" ;

    Engine() ;
    // GLuint Ps() ; // compilin of all shaders from program shader to vertex and frag shader 
    void draw() ;
    
} ;

struct Platform {
    GLuint VAO, VBO;
    int vertexCount;
    GLuint lineVAO, lineVBO;
    int lineVertexCount;

    Platform() ;
    void draw(GLuint ps) ;
} ;

struct Cube {
/*
Sample Cube to the physx test in the env 
*/
    GLuint vbo , vao , ebo  ;
    // glm::mat4 model = glm::mat4(1.0f) ; 
    Cube () ;
    void draw(GLuint ps ,double pos_x ,double pos_y ,double pos_z) ;

} ;


struct Camera {
 /*
Everythin with movement  
So currently i dont really like the mouse and the movement around the env 
SO when am cracked enough i would change it 
    */
    glm::vec3 camPos = glm::vec3(0.0f,5.0f,5.0f) ;
    glm::vec3 camFront = glm::vec3(0.0f,0.0f,-1.0f);
    glm::vec3 camUp = glm::vec3(0.0f,1.f,0.0f);
    
    glm::mat4 view = glm::mat4(1.0f);

    GLfloat deltaTime = 0.0f ;
    GLfloat lastFrame = 0.0f ;

    bool firstMouse = true ;
    float yaw = -90.0f ;
    float pitch = 0.f ;
    float lastX = static_cast<float>(Engine::W) / 2.0 ;
    float lastY = static_cast<float>(Engine::H)/2.0f ;
    float fov = 75.0f ; 

    
    void Move(GLFWwindow *window , GLuint ps ) ;
    static void Pan(GLFWwindow* window, double xpos, double ypos);
    static void Scroll(GLFWwindow* window, double xoffset, double yoffset); // brute force not doin some complex shit 


} ;

extern Camera cam ;
