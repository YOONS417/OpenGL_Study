#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <map>
#include <random>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <Windows.h>
#include "ShaderClass.h"
#include "stb_image.h"
#include "Camera.h"
#include "Texture.h"
// 외장그래픽 사용
extern "C" {
    _declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void mouse_Callback(GLFWwindow* window, double xPos, double yPos);
void scroll_Callback(GLFWwindow* window, double xoffset, double yoffset);
void tutorial_light(Shader& LightingCube_Shader, const Camera& camera);
void multiplelight(Shader& Multiplelight_Shader, const Camera& camera, bool isFlashlightOn);

unsigned int Screen_Width = 1200;
unsigned int Screen_Height = 900;

Camera camera(glm::vec3(0.0f, 0.0f, 10.0f));   //카메라 생성, 위치:(0,0,10)

float DeltaTime = 0.0f, LastFrame = 0.0f; //카메라 이동 하드웨어 제한 방지(고정된 속도)
bool isMouseOn, isMpressed = false; // M키 설정
bool isFlashlightOn, isFpressed = false; // F키 설정
bool isWireframemodeOn, isWpressed = false;  // W키 설정
float NearPlane = 0.1f, FarPlane = 100.0f; // near, far plane
const int Grass_count = 40;     // grass 개수
const int Window_count = 3;     // window 개수

glm::vec3 Light_Direction(0.2f, -0.8f, 0.2f); // 평행광 방향(Directional Light)
glm::vec3 Pointlight_Pos(7.0f, 0.0f, 0.0f);   // Lighting cube 위치
glm::vec3 Terrain_Pos(0.0f, -5.0f, 0.0f);     // Terrain 위치  
glm::vec3 Terrain_Scale(50.0f, 1.0f, 50.0f);  // Terrain Scale

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_COMPAT_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(Screen_Width, Screen_Height, "Project_Framebuffer", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return  -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "GPU Vendor: " << glGetString(GL_VENDOR) << std::endl;
        std::cout << " Failed to initialze GLAD" << std::endl;
    }
    // Depth & Stencil Test
    glEnable(GL_DEPTH_TEST);   // 깊이 테스트 활성화
    glDepthFunc(GL_LESS);      // fragment의 깊이 값이 저장된 값보다 작을 경우만 통과
    glEnable(GL_STENCIL_TEST); // 스텐실 테스트 활성화
    // 같지 않을 때 테스트를 통과, 비교의 기준이 되는 숫자, 비교 전 값에 AND연산을 취할 마스크
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE); // 기본 Stencil 연산 정의 : stencil test 통과 시 stencil buffer에 1로 변경
    glEnable(GL_CULL_FACE);    // Face culling 활성화
    glCullFace(GL_BACK);       // 기본 컬링 모드 

    std::cout << "Current linked GPU Vendor: " << glGetString(GL_VENDOR) << "\n" << std::endl;
    std::cout << "=================Linked Shaders=================" << std::endl;
    Shader PointLight_Shader("Shaders/pointlight.vert", "Shaders/pointlight.frag");// Point Light Shader 
    Shader WoodBox_Shader("Shaders/woodbox.vert", "Shaders/MultipleLight.frag");   // Cube Shader
    Shader ReflectionBox_Shader("Shaders/reflection.vert", "Shaders/reflection.frag"); // reflection box shader
	Shader RefractionBox_Shader("Shaders/reflection.vert", "Shaders/refraction.frag"); // refraction box shader (vert는 reflection과 동일)
    Shader Terrain_Shader("Shaders/woodbox.vert", "Shaders/MultipleLight.frag");   // Terrain Shader, Box와 같은 shader를 사용하지만, 다른 texture를 사용하기 때문에 shader를 따로 생성
    Shader Outline_Shader("Shaders/outline.vert", "Shaders/outline.frag");         // outline Shader
    Shader Grass_Shader("Shaders/grass.vert", "Shaders/grass.frag");               // grass Shader
    Shader Windows_Shader("Shaders/grass.vert", "Shaders/window.frag");            // grass Shader와 같은 shader를 사용하지만, 다른 texture를 사용하기 때문에 shader를 따로 생성
    // 화면 출력(pass 2)를 위한 간단한 quad shader
    Shader ScreenQuad_Shader("Shaders/screenquad.vert", "Shaders/screenquad.frag");// screen quad shader
	Shader Skybox_Shader("Shaders/skybox.vert", "Shaders/skybox.frag");            // skybox Shader

    float cube_vert[] = {  // each point : 0 ~ 7
        // Fornt surface      //법선                                                   index
       -0.5f, -0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,  // left  bottom     = 0   0
        0.5f, -0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,  // right  bottom    = 1   1   
        0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,  // right  top       = 2   2
       -0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,  // left  top        = 3   3
       // Right surface
       0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,  // left  bottom     = 1   4
       0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,  // right  bottom    = 5   5
       0.5f,  0.5f, -0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,  // right  top       = 6   6
       0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f,  // left  top        = 2   7
       // Left surface
      -0.5f, -0.5f, -0.5f,  -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,  // left  bottom     = 4   8
      -0.5f, -0.5f,  0.5f,  -1.0f, 0.0f, 0.0f,   1.0f, 0.0f,  // right  bottom    = 0   9
      -0.5f,  0.5f,  0.5f,  -1.0f, 0.0f, 0.0f,   1.0f, 1.0f,  // right  top       = 3  10
      -0.5f,  0.5f, -0.5f,  -1.0f, 0.0f, 0.0f,   0.0f, 1.0f,  // left  top        = 7  11
      // Top surface   
      -0.5f,  0.5f,  0.5f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,  // left  bottom     = 3  12
       0.5f,  0.5f,  0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,  // right  bottom    = 2  13
       0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,  // right  top       = 6  14
      -0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,   0.0f, 1.0f,  // left  top        = 7  15
      // Bottom surface
      -0.5f, -0.5f, -0.5f,   0.0f,-1.0f, 0.0f,   0.0f, 0.0f,  // left  bottom     = 4  16
       0.5f, -0.5f, -0.5f,   0.0f,-1.0f, 0.0f,   1.0f, 0.0f,  // right  bottom    = 5  17
       0.5f, -0.5f,  0.5f,   0.0f,-1.0f, 0.0f,   1.0f, 1.0f,  // right  top       = 1  18
      -0.5f, -0.5f,  0.5f,   0.0f,-1.0f, 0.0f,   0.0f, 1.0f,  // left  top        = 0  19
      // Back surface  
       0.5f, -0.5f, -0.5f,   0.0f, 0.0f,-1.0f,   0.0f, 0.0f,  // left  bottom     = 5  20
      -0.5f, -0.5f, -0.5f,   0.0f, 0.0f,-1.0f,   1.0f, 0.0f,  // right  bottom    = 4  21
      -0.5f,  0.5f, -0.5f,   0.0f, 0.0f,-1.0f,   1.0f, 1.0f,  // right  top       = 7  22
       0.5f,  0.5f, -0.5f,   0.0f, 0.0f,-1.0f,   0.0f, 1.0f   // left  top        = 6  23
    };
    unsigned int cube_indices[] = {  // indices : 정점 데이터 배열의 행 번호(0~23)
         0, 1, 2,  0, 2, 3,       // Fornt surface
         4, 5, 6,  4, 6, 7,       // Right surface
         8, 9,10,  8,10,11,       // Left surface  
        12,13,14, 12,14,15,       // Top surface
        16,17,18, 16,18,19,       // Bottom surface       
        20,21,22, 20,22,23        // Back surface
    };
    float terrain[] = {       //normal            //texcoord
       -1.0f, -1.0f,  1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,  // left  bottom     = 0
        1.0f, -1.0f,  1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,  // right  bottom    = 1
        1.0f, -1.0f, -1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,  // right  top       = 2
       -1.0f, -1.0f, -1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 1.0f   // left  top        = 3
    };
    unsigned int terrain_indices[] = {
        0, 1, 2,
        0, 2, 3
    };
    float grass[] = {
        -0.5f, -0.5f,  0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,  // left  bottom     = 0   0
         0.5f, -0.5f,  0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,  // right  bottom    = 1   1   
         0.5f,  0.5f,  0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,  // right  top       = 2   2
        -0.5f,  0.5f,  0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f   // left  top        = 3   3
    };
    unsigned int grass_indices[] = {
        0, 1, 2,
        0, 2, 3
    };
    float windows[] = {
        -0.5f, -0.5f,  0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,  // left  bottom     = 0   0
         0.5f, -0.5f,  0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,  // right  bottom    = 1   1   
         0.5f,  0.5f,  0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,  // right  top       = 2   2
        -0.5f,  0.5f,  0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f   // left  top        = 3   3
    };
    unsigned int window_indices[] = {
        0, 1, 2,
        0, 2, 3
    };
    float screenquad[] = {
        -1.0f, -1.0f,  0.0f,   0.0f, 0.0f,  // left  bottom     = 0   0
         1.0f, -1.0f,  0.0f,   1.0f, 0.0f,  // right  bottom    = 1   1   
         1.0f,  1.0f,  0.0f,   1.0f, 1.0f,  // right  top       = 2   2
        -1.0f,  1.0f,  0.0f,   0.0f, 1.0f   // left  top        = 3   3
    };
    unsigned int screenquad_indices[] = {
        0, 1, 2,
        0, 2, 3
    };

    // --cube--
    unsigned int cubeVBO, cubeVAO, cubeEBO;
    glGenBuffers(1, &cubeVBO);
    glGenBuffers(1, &cubeEBO);
    glGenVertexArrays(1, &cubeVAO);

    glBindVertexArray(cubeVAO); // VAO에 바인딩 시작

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO); //CPU 메로리에 있던 cube_vert를 GPU의 VBO메모리에 복사
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vert), cube_vert, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO); // VAO가 EBO를 기억아도록 바인딩
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cube_indices), cube_indices, GL_STATIC_DRAW);
    // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    // normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    // texture coordinate
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

    // --point light--
    unsigned int pointlightVAO;
    glGenVertexArrays(1, &pointlightVAO);
    glBindVertexArray(pointlightVAO);

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    // --Terrain --
    unsigned int terrainVBO, terrainVAO, terrainEBO;
    glGenBuffers(1, &terrainVBO);
    glGenBuffers(1, &terrainEBO);
    glGenVertexArrays(1, &terrainVAO);

    glBindVertexArray(terrainVAO);

    glBindBuffer(GL_ARRAY_BUFFER, terrainVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(terrain), terrain, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, terrainEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(terrain_indices), terrain_indices, GL_STATIC_DRAW);
    // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    // normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    // texture coordinate
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

    // --Grass--
    unsigned  int grassVBO, grassVAO, grassEBO;
    glGenBuffers(1, &grassVBO);
    glGenBuffers(1, &grassEBO);
    glGenVertexArrays(1, &grassVAO);

    glBindVertexArray(grassVAO);

    glBindBuffer(GL_ARRAY_BUFFER, grassVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(grass), grass, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, grassEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(grass_indices), grass_indices, GL_STATIC_DRAW);
    // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    // texture coordinate
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

    //--window--
    unsigned int windowVAO, windowVBO, windowEBO;
    glGenBuffers(1, &windowVBO);
    glGenBuffers(1, &windowEBO);
    glGenVertexArrays(1, &windowVAO);

    glBindVertexArray(windowVAO);

    glBindBuffer(GL_ARRAY_BUFFER, windowVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(windows), windows, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, windowEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(window_indices), window_indices, GL_STATIC_DRAW);
    // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    // texture coordinate
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

    // --skybox--
    unsigned int  skyboxVAO;
    glGenVertexArrays(1, &skyboxVAO);
    glBindVertexArray(skyboxVAO);

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

	// -- dynamic reflection box --
	const unsigned int DYNAMIC_ENV_SIZE = 512; // 반사 해상도 

	unsigned int dynamicEnvFBO, dynamicEnvRBO, dynamicEnvCubeMap;
	glGenFramebuffers(1, &dynamicEnvFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, dynamicEnvFBO);
      





    //--screen quad--
    unsigned int screenquadVBO, screenquadVAO, screenquadEBO;
    glGenBuffers(1, &screenquadVBO);
    glGenBuffers(1, &screenquadEBO);
    glGenVertexArrays(1, &screenquadVAO);

    glBindVertexArray(screenquadVAO);

    glBindBuffer(GL_ARRAY_BUFFER, screenquadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(screenquad), screenquad, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, screenquadEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(screenquad_indices), screenquad_indices, GL_STATIC_DRAW);
    // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    // texture coordinate
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

    // initalize FBO, custom framebuffer 생성
    unsigned int FBO;
    glGenFramebuffers(1, &FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);

    // color texture attachment 생성
    unsigned int textureColorBuffer;
    glGenTextures(1, &textureColorBuffer);
    glBindTexture(GL_TEXTURE_2D, textureColorBuffer);
    // 텍스처의 크기를 스크린 크기, 텍스쳐이 data 파라미터를 NULL로 초기화 : 메모리만 할당하고 실제 데이터는 없음
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, Screen_Width, Screen_Height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // 텍스쳐를 첨부할 target : GL_FRAMEBUFFER, 첨부할attachment의 유형 : GL_COLOR_ATTACHMENT0, 첨부하기 원하는 텍스처의 유형 : GL_TEXTURE_2D, 실제 텍스처 ID : textureColorBuffer, mipmap level : 0
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureColorBuffer, 0);  // FBO에 color texture buffer를 결합

    // Depth & Stencil Renderbuffer 생성
    unsigned int RBO;
    glGenRenderbuffers(1, &RBO);
    glBindRenderbuffer(GL_RENDERBUFFER, RBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, Screen_Width, Screen_Height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, RBO);

    // error check : FBO가 제대로 생성되었는지 확인
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0); // FBO 바인딩 해제

    // load texture & Lighting Maps
    std::cout << "=================Loaded Texture=================" << std::endl;
    unsigned int Cube_DiffuseMap = LoadTexture("Cube/woodbox.png");
    unsigned int Cube_SpecualrMap = LoadTexture("Cube/metaledge.png"); //specular image
    WoodBox_Shader.use();
    WoodBox_Shader.setInt("material.texture_diffuse1", 0);  //texture unit
    WoodBox_Shader.setInt("material.texture_specular1", 1); //빛의 세기를 조절하는 가이드라인으로만 사용s

    unsigned int Terrain_DiffuseMap = LoadTexture("Terrain/Rock058_2K-PNG_Color.png");
    unsigned int Terrain_SpecularMap = LoadTexture("Terrain/Rock058_2K-PNG_Roughness.png");
    Terrain_Shader.use();
    Terrain_Shader.setInt("material.texture_diffuse1", 0);  // 독립적인 shader이므로 0번부터 다시 사용 가능
    Terrain_Shader.setInt("material.texture_specular1", 1);

    unsigned  int Grass_DiffuseMap = LoadTexture("grass.png");
    Grass_Shader.use();
    Grass_Shader.setInt("texture_diffuse", 0);

    unsigned int Windows_DiffuseMap = LoadTexture("window.png");
    Windows_Shader.use();
    Windows_Shader.setInt("texture_diffuse", 0);

    std::vector<std::string> faces
    {
        "Skybox/mountain/Maskonaive3/posx.jpg",
        "Skybox/mountain/Maskonaive3/negx.jpg",
        "Skybox/mountain/Maskonaive3/posy.jpg",
        "Skybox/mountain/Maskonaive3/negy.jpg",
        "Skybox/mountain/Maskonaive3/posz.jpg",
        "Skybox/mountain/Maskonaive3/negz.jpg"
    };

    unsigned int CubemapTexture = LoadCubemap(faces);

    // --Instruction-- 
    std::cout << "\n" << "=================Camera Control=================" << std::endl;
    std::string key[] = { "KEY_UP", "KEY_DOWN", "KEY_RIGHT", "KEY_LEFT", "SPACE_BAR", "CONTROL" ,"M", "F", "W", "Scroll" };
    std::string move[] = { "Forword", "Back", "Right", "Left", "Up" , "Down" ,"Mouse Camera On/Off", "Flashlight","Wireframe Mode", "Zoom in/out" };
    for (int i = 0; i < std::size(move); i++) {
        std::cout << key[i] << " : " << move[i] << std::endl;
    }
    std::cout << "\n" << "Press Esc to exit" << std::endl;

    // Random Position Cubes for Grass
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> disX(-Terrain_Scale.x / 2.0f, Terrain_Scale.x / 2.0f);
    float disY = Terrain_Pos.y;     // y = -5.0f
    std::uniform_real_distribution<float> disZ(-Terrain_Scale.z / 2.0f, Terrain_Scale.z / 2.0f);
    //std::uniform_real_distribution<float> disAngle(0.0f, 360.0f);
    std::vector<glm::vec3> randomPos, windowPos;
    for (int i = 0; i < Grass_count; i++) {
        randomPos.push_back(glm::vec3(disX(gen), disY, disZ(gen)));
    }
    for (int i = 0; i < Window_count; i++) {
        windowPos.push_back(glm::vec3(disX(gen) * 1.1f, 0, disZ(gen)));
    }

    //카메라와의 거리를 계산 -> map에 저장(key:거리, value:windowPos)
    std::map<float, glm::vec3> sortedWindows;
    for (unsigned int i = 0; i < windowPos.size(); i++) {
        float distance = glm::length(camera.CamPosition - windowPos[i]);
        sortedWindows[distance] = windowPos[i];     // 오름차순으로 정렬
    }

    // ================================Render Loop=================================
    while (!glfwWindowShouldClose(window))
    {
        float CurrentTime = (float)glfwGetTime();
        DeltaTime = CurrentTime - LastFrame;    // 현재 프레임과 마지막 프레임 사이의 시간
        LastFrame = CurrentTime;
        float RealTime = (float)glfwGetTime();

        processInput(window);   // input

        // ===============================Pass 1 : Render to Custom Framebuffer=================================
        glBindFramebuffer(GL_FRAMEBUFFER, FBO);  // Custom Framebuffer 바인딩
        glViewport(0, 0, Screen_Width, Screen_Height); // FBO의 크기와 동일하게 viewport 설정)
        glClearColor(0.3f, 0.3f, 0.3f, 1.0f);    //BG Color

        glStencilMask(0xFF);     // 안하면 잔상(스텐실 : 1)이 남아 다음 프레임에 영향 -> 0
        glDepthMask(GL_TRUE);    // 투명 오브젝트를 다 그린 후 depth buffer 기록 허용
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        // =============================Uniform shader==============================
        multiplelight(WoodBox_Shader, camera, isFlashlightOn);
        multiplelight(Terrain_Shader, camera, isFlashlightOn);

        glm::mat4 view = camera.ViewMatrix();  // View matrix(Dynamic Camera)  
        glm::mat4 projection = glm::perspective(glm::radians(camera.CamFov()), (float)Screen_Width / (float)Screen_Height, NearPlane, FarPlane);
        // near가 0에 너무 가까우면 depth buffer의 정밀도가 떨어짐
        // far가 너무 멀면 이세한 z차이를 구분 못함(Z-fighting 발생)
    
        // =============================Terrain==============================
        // 깊이 비교를 정상 수행, 스텐실버퍼에는 아무것도 기록하지 않음
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glStencilMask(0x00);      // stencil 차단 : 지형이 스텐실버퍼를 오염시키지 않음 -> 0

        Terrain_Shader.use();
        Terrain_Shader.setMat4("View", view);
        Terrain_Shader.setMat4("Projection", projection);
        glm::mat4 terrain_model = glm::mat4(1.0f);
        terrain_model = glm::translate(terrain_model, Terrain_Pos);
        terrain_model = glm::scale(terrain_model, Terrain_Scale);
        Terrain_Shader.setMat4("Model", terrain_model);
        // Bind Texture
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, Terrain_DiffuseMap);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, Terrain_SpecularMap);
        // draw
        glBindVertexArray(terrainVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        // ==============================Grass==============================
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);    // 뒤쪽에서도 볼 수 있게 cull 비활성화
        glStencilMask(0x00);        // stencil 차단, 스텐실 버퍼에 기록하지 않음 : 0 

        Grass_Shader.use();
        Grass_Shader.setMat4("View", view);
        Grass_Shader.setMat4("Projection", projection);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, Grass_DiffuseMap);

        // draw random position & X-shape grass
        glBindVertexArray(grassVAO);
        for (unsigned int i = 0; i < Grass_count; i++) {
            glm::mat4 grass_model = glm::mat4(1.0f);
            float angle = 20.0f * i;
            grass_model = glm::translate(grass_model, randomPos[i]);
            grass_model = glm::rotate(grass_model, glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f));
            grass_model = glm::scale(grass_model, glm::vec3(2.0f, 2.0f, 1.0f));
            Grass_Shader.setMat4("Model", grass_model);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

            glm::mat4 grass_model2 = glm::mat4(1.0f);
            grass_model2 = glm::translate(grass_model2, randomPos[i]);
            grass_model2 = glm::rotate(grass_model2, glm::radians(angle + 90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            grass_model2 = glm::scale(grass_model2, glm::vec3(2.0f, 2.0f, 1.0f));
            Grass_Shader.setMat4("Model", grass_model2);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        // =============================Wood Box============================== 
        // 깊이 테스트까지 통과한 상자 픽셀에 1을 기록, 상자가 보이는 픽셀은 0 → 1
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glStencilMask(0xFF);  // buffer 쓰기 허용
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE); // depth + stencil 테스트를 모두 통과한 픽셀의 스텐실 값을 새 값으로 교체
        glStencilFunc(GL_ALWAYS, 1, 0xFF); // 스텐실 테스트를 항상 통과, 기록할 기준값을 1로 지정

        WoodBox_Shader.use();
        WoodBox_Shader.setMat4("View", view);
        WoodBox_Shader.setMat4("Projection", projection);

        // --box1--
        glm::mat4 box_model = glm::mat4(1.0f);
        box_model = glm::scale(box_model, glm::vec3(2.0f, 2.0f, 2.0f));
        WoodBox_Shader.setMat4("Model", box_model);

        // Bind Texture
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, Cube_DiffuseMap);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, Cube_SpecualrMap);
        // draw
        glBindVertexArray(cubeVAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

		// --box2-- 반사율이 있는 상자(ReflectionBox_Shader)
		glStencilMask(0x00);  // stencil buffer에 기록하지 않음 : 외곽선 필요 없음
        ReflectionBox_Shader.use();
		ReflectionBox_Shader.setInt("Skybox", 0);
		ReflectionBox_Shader.setMat4("View", view);
		ReflectionBox_Shader.setMat4("Projection", projection);
		ReflectionBox_Shader.setVec3("CameraPos", camera.CamPosition);  // 카메라 위치를 shader로 전달

        glm::mat4 box_model2 = glm::translate(box_model, glm::vec3(2.0f, 0.0f, 0.0f));
        ReflectionBox_Shader.setMat4("Model", box_model2);

        glBindVertexArray(cubeVAO);
		glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, CubemapTexture);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

		// -box3-- 굴절율이 있는 상자(RefractionBox_Shader)
        RefractionBox_Shader.use();
		RefractionBox_Shader.setInt("Skybox", 0);
		RefractionBox_Shader.setMat4("View", view);
		RefractionBox_Shader.setMat4("Projection", projection);
		RefractionBox_Shader.setVec3("CameraPos", camera.CamPosition);  // 카메라 위치를 shader로 전달

		glm::mat4 box_model3 = glm::translate(box_model, glm::vec3(-2.0f, 0.0f, 0.0f));
		RefractionBox_Shader.setMat4("Model", box_model3);

		glBindVertexArray(cubeVAO);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_CUBE_MAP, CubemapTexture);
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // =============================Out Line==============================
        // 본체가 그려진 영역(스텐실 1)을 제외한 테두리 부분만 외곽선 색 출력
        glStencilFunc(GL_NOTEQUAL, 1, 0xFF);  // 스텐실 값이 1이 아닌 영역(테두리)만 통과 -> 상자 본체 영역은 버려짐
        glStencilMask(0x00);        // 외곽선을 그리는 동안 스텐실 버퍼 보호
        glEnable(GL_DEPTH_TEST);   // depth를 꺼서 terrain,poinlight에 외곽선이 묻힘 방지
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);

        Outline_Shader.use();
        Outline_Shader.setMat4("View", view);
        Outline_Shader.setMat4("Projection", projection);

        float outline_scale = 1.06f;
        glm::mat4 box1_outline = glm::scale(box_model, glm::vec3(outline_scale));
        Outline_Shader.setMat4("Model", box1_outline);

        glBindVertexArray(cubeVAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // =============================Point Light==============================
        glStencilFunc(GL_ALWAYS, 0, 0xFF);      // 통과 기준 복구
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP); // 스텐실 연산 변경 안 함
        glEnable(GL_DEPTH_TEST);                // Depth를 다시 활성화
        glDisable(GL_CULL_FACE);                // culling 비활성화
        glStencilMask(0x00);          // pointlight,terrain은 스텐실 버퍼에 저장하지 않도록 잠금

        PointLight_Shader.use();
        PointLight_Shader.setMat4("View", view);  // Vertex Shader로 전달  
        PointLight_Shader.setMat4("Projection", projection);
        glm::mat4 pointligh_model = glm::mat4(1.0f);
        glm::mat4 Sun = glm::translate(pointligh_model, Pointlight_Pos);
        Sun = glm::rotate(Sun, glm::radians(30.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        Sun = glm::rotate(Sun, RealTime * glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));  //자전축
        Sun = glm::scale(Sun, glm::vec3(0.5f, 0.5f, 0.5f));
        PointLight_Shader.setMat4("Model", Sun);
        // draw
        glBindVertexArray(pointlightVAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

       // =============================Skybox==============================
       // skybox는 카메라를 원점으로 하는 cube이므로, view matrix에서 translation을 제거해야 함
       // skybox의 깊이 값을 1(최댓값)로 설정하여, 다른 오브젝트보다 항상 뒤에 그려지도록 함
       // 불투명 오브젝트를 모두 그린 후, 투명 오브젝트를 그리기 전에 skybox를 그려야 함
        glDepthFunc(GL_LEQUAL);     // skybox는 depth buffer의 far plane에 그려지므로, depth test를 less-equal로 설정
        glDisable(GL_CULL_FACE);    // skybox는 상자 안에서 보이므로 cull 비활성화
        Skybox_Shader.use();
        glm::mat4 Skybox_View = glm::mat4(glm::mat3(view));
        Skybox_Shader.setMat4("View", Skybox_View);
        Skybox_Shader.setMat4("Projection", projection);

        glBindVertexArray(skyboxVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, CubemapTexture);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        glEnable(GL_CULL_FACE);
        glDepthFunc(GL_LESS);

        // =============================Windows============================== 
        // 모든 불투명 오브젝트를 그린 후, 투명 오브젝트를 그리기
        // 투명 오브젝트는 거리순으로 정렬 후, 먼 것부터 그려야함
        glEnable(GL_BLEND);        // Blending 활성화
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // 기본 Blending 모드)
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);     // 투명 오브젝트를 그리는 동안 depth buffer에 기록하지 않음; 
        glDisable(GL_CULL_FACE);   // 창문 뒷면도 보이도록 culling 비활성화
        glStencilMask(0x00);

        Windows_Shader.use();
        Windows_Shader.setMat4("View", view);
        Windows_Shader.setMat4("Projection", projection);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, Windows_DiffuseMap);

        glBindVertexArray(windowVAO);
        for (std::map<float, glm::vec3>::reverse_iterator it = sortedWindows.rbegin(); it != sortedWindows.rend(); ++it) {
            glm::mat4 window_model = glm::mat4(1.0f);
            window_model = glm::translate(window_model, it->second);
            window_model = glm::scale(window_model, glm::vec3(5.0f, 5.0f, 1.0f));
            Windows_Shader.setMat4("Model", window_model);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        // ============================= Pass 2 : FBO 텍스쳐를 화면에 출력==============================
        glBindFramebuffer(GL_FRAMEBUFFER, 0); // Default Framebuffer 바인딩 : 기본화면으로 복귀
        glViewport(0, 0, Screen_Width, Screen_Height); // Default Framebuffer의 크기와 동일하게 viewport 설정)
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT); // 화면 버퍼 초기화

        ScreenQuad_Shader.use();
        ScreenQuad_Shader.setInt("screenTexture", 0);
        ScreenQuad_Shader.setFloat("xoffset", 1.0f / (float)Screen_Width);
        ScreenQuad_Shader.setFloat("yoffset", 1.0f / (float)Screen_Height);
        glBindVertexArray(screenquadVAO);
        glDisable(GL_DEPTH_TEST);       // 2D 화면에 출력할 때 depth test는 필요 없음
        glActiveTexture(GL_TEXTURE0);   // Pass 1 에서 완성된 FBO texture를 바인딩
        glBindTexture(GL_TEXTURE_2D, textureColorBuffer);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0); // 화면에 출력

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteFramebuffers(1, &FBO);
    glDeleteTextures(1, &textureColorBuffer);
    glDeleteRenderbuffers(1, &RBO);
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteVertexArrays(1, &pointlightVAO);
    glDeleteVertexArrays(1, &terrainVAO);
    glDeleteBuffers(1, &cubeEBO);
    glDeleteBuffers(1, &cubeVBO);
    glDeleteBuffers(1, &terrainEBO);

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    if (width == 0 || height == 0)      // 창 크기가 0이 되었을 때, projection에서 0으로 나눔 방지
        return;
    glViewport(0, 0, width, height);
    Screen_Width = width;               // 변경된 창의 크기를 전역변수에 저장 
    Screen_Height = height;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    // Mouse On/Off -> M | isMouseOn & isKeypressed = false
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) {
        //이전 frame이 off & M키가 눌렸을 때만 진입
        if (!isMpressed) {
            isMouseOn = !isMouseOn;
            if (isMouseOn) {            //이전 frame On & 현재 frame On
                glfwSetCursorPosCallback(window, mouse_Callback);   //마우스 카메라 활성화  
                glfwSetScrollCallback(window, scroll_Callback);
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //커서가 창의 중심에 유지(FPS)
            }
            else {
                glfwSetCursorPosCallback(window, NULL);     //마우스 카메라 비활성화
                glfwSetScrollCallback(window, NULL);
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            }
            isMpressed = true; // M키가 눌려있는 동안 이전frame은 true
        }                        //설정을 키거나 끌 때 항상 키는 눌려있음
    }
    else {
        isMpressed = false; //떼는 순간 false로 리셋
    }
    //Flash on/off
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
        if (!isFpressed) {
            isFlashlightOn = !isFlashlightOn; //false -> true
            isFpressed = true;
        }
    }
    else {
        isFpressed = false;
    }
    //WireFramgeMode on/off
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        if (!isWpressed) {  //true : on
            isWireframemodeOn = !isWireframemodeOn;
            if (isWireframemodeOn) {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            }
            else {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            }
            isWpressed = true;
        }
    }
    else {
        isWpressed = false;
    }
    // Camera Move(방향키)
    int keys[] = { GLFW_KEY_UP, GLFW_KEY_DOWN, GLFW_KEY_RIGHT, GLFW_KEY_LEFT, GLFW_KEY_SPACE, GLFW_KEY_LEFT_CONTROL };
    for (int key : keys) {
        if (glfwGetKey(window, key) == GLFW_PRESS) {
            camera.KeyboardControl(key, DeltaTime);
        }
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        camera.Rotate_Cam();
    }

    if (glfwGetKey(window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS) {

    }
}

void mouse_Callback(GLFWwindow* window, double xPos, double yPos)
{
    camera.MouseControl((float)xPos, (float)yPos);
}

void scroll_Callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.MouseScroll((float)yoffset);
}

void multiplelight(Shader& Multiplelight_Shader, const Camera& camera, bool isFlashlightOn)
{
    Multiplelight_Shader.use();
    Multiplelight_Shader.setVec3("ViewPos", camera.CamPosition);
    Multiplelight_Shader.setFloat("material.shininess", 64.0f);  // 하이라이트 조절
    //Directional Light
    Multiplelight_Shader.setVec3("dirlight.direction", Light_Direction);
    Multiplelight_Shader.setVec3("dirlight.ambient", glm::vec3(0.1f, 0.1f, 0.1f));
    Multiplelight_Shader.setVec3("dirlight.diffuse", glm::vec3(0.4f, 0.4f, 0.4f));
    Multiplelight_Shader.setVec3("dirlight.specular", glm::vec3(0.5f, 0.5f, 0.5f));
    //Point Light 
    Multiplelight_Shader.setVec3("pointlight.position", Pointlight_Pos);
    Multiplelight_Shader.setVec3("pointlight.ambient", glm::vec3(0.1f, 0.1f, 0.1f));
    Multiplelight_Shader.setVec3("pointlight.diffuse", glm::vec3(0.8f, 0.8f, 0.8f));
    Multiplelight_Shader.setVec3("pointlight.specular", glm::vec3(1.0f, 1.0f, 1.0f));
    Multiplelight_Shader.setFloat("pointlight.constant", 1.0f); //Distance setting(100)
    Multiplelight_Shader.setFloat("pointlight.linear", 0.045f);
    Multiplelight_Shader.setFloat("pointlight.quadratic", 0.0075f);
    //Spotlight
    Multiplelight_Shader.setBool("isFlashlightOn", isFlashlightOn);
    if (isFlashlightOn) {
        Multiplelight_Shader.setVec3("spotlight.position", camera.CamPosition);
        Multiplelight_Shader.setVec3("spotlight.direction", camera.CamFront);
        Multiplelight_Shader.setVec3("spotlight.ambient", glm::vec3(0.0f, 0.0f, 0.0f));
        Multiplelight_Shader.setVec3("spotlight.diffuse", glm::vec3(1.0f, 1.0f, 1.0f));
        Multiplelight_Shader.setVec3("spotlight.specular", glm::vec3(1.0f, 1.0f, 1.0f));
        Multiplelight_Shader.setFloat("spotlight.constant", 1.0f); //Distance setting(100)
        Multiplelight_Shader.setFloat("spotlight.linear", 0.045f);
        Multiplelight_Shader.setFloat("spotlight.quadratic", 0.0075f);
        Multiplelight_Shader.setFloat("spotlight.cutoff", glm::cos(glm::radians(7.0f))); //Spotlight의 반지름
        Multiplelight_Shader.setFloat("spotlight.outercutoff", glm::cos(glm::radians(10.0f))); //Spotlight의 부드러운 경계
    }
}