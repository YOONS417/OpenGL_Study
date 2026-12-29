# 🎮 OpenGL Rendering PipeLine

C++와 OpenGL을 사용하여 그래픽스 렌더링의 기초를 다지는 프로젝트 및 학습.
외부 설정 없이 바로 빌드하여 실행할 수 있도록 정적 라이브러리 구조로 설계.
* Vertex Data -> Buffer -> Shader -> Draw

## 🪜 학습 루트
1. 기본 렌더링
2. Shader + Color
3. Texture
4. Transform
5. Coordinate system
6. Camera
7. Lighting
8. Model Loading
9. Advanced OpenGL
   - Depth testing
   - Stencil testing
   - Blending
   - Framebuffers


## 📺 실행 화면

| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **01. Testing** | ![Testing](./images/01_Testing_result.png) | 프로젝트 설정 및 라이브러리 로드 테스트, OpenGL Window 생성 |
<details>
<summary><b> Ch 2 . 기본 렌더링 및 도형 출력 </b></summary>
<div id="ch1-table" markdown="1">
<br>
  
| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **02. Triangle** | ![Triangle](./images/02_Triangle_result.png) | 기본적인 VAO/VBO를 이용한 삼각형 렌더링 (EBO X) |
| **02-1. Rectangle** | ![Rectangle](./images/02_Rectangle_result.png) | 기본적인 VAO/VBO/EBO를 이용한 사각형 렌더링 |
| **02-2. Wireframe Mode** | ![Wireframe Mode](./images/02_Rectangle_Wireframe_result.png) | glPolygonMode를 사용한 Wireframe Mode |

</div>
</details>
<details>
<summary><b> Ch 3 . Shaders </b></summary>
<div id="ch1-table" markdown="1">
<br>

| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **03. Shader_GLSL** | ![Shader_GLSL(in&out)](./images/03_Shader_GLSL_in&out_result.png) | GLSL에서 in&out을 사용해 shader에서 shader로 데이터 전달  |
| **03-1. Shader_uniform** | ![Shader_uniform](./images/03_Shader_uniform_blinkingtriangle_result.gif) | GLSL에서 uniform을 사용해 GPU shader로 데이터 전달 & 삼각형의 밝기 조절  |
| **03-2. Shader_vertices+edgecolor** | ![vertices+color](./images/03_Shader_Coloredge_result.png) | vertices Data에 color값을 넣고 각 모서리를 서로 다른 색 표현 / GLSL 분리  |

</div>
</details>
<details>
<summary><b> Ch 4. Texture 렌더링  </b></summary>
<div id="ch1-table" markdown="1">
<br>

| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **04. Texture** | ![Texture](./images/04_Texture_Blend_result.png) | 사각형에 Texture 입히기 & Mipmap, Filtering ,Blend로 투명화 |
| **04-1. Tex_Mix** | ![Tex_Mix](./images/04_Texture_mix_result.png) | Blend 대신 Mix로 사각형에 Texture 2개 입히기  |
| **04-2. Mix_independent** | ![Tex_Mix](./images/04_Texture_mix_independent.png) |  Textrue 2개를 독립적으로 mix, 한개는 좌표를 2배+Color, 각 이미지의 nrChannel 확인 |

</div>
</details>
<details>
<summary><b> Ch 5. Transformation  </b></summary>   
<div id="ch1-table" markdown="1">
<br>

| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **05. Transformation** | ![Trans](./images/05_Transformation_rotate_result.png) | 렌더링된 사각형을 glm을 이용해 rotate |
| **05-1. Trans_rotateing** | ![Trans_rotate](./images/05_Transformation_translate_rotating.gif) | 사각형을 translate+scale+rotateing |
| **05-2. Trans_Orbit** | ![Trans_orbit](./images/05_Transformation_Orbit.gif) | translate한 사각형을 공전(orbit) |
| **05-3. Orbit with depth** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/83e75564-c5e7-4ba1-96e8-79d2d8336695" autoplay loop muted playsinline controls width="250"></video> | 사각형을 깊이감 있게 공전(orbit) 및 수평 유지 자전 구현 |

</div>
</details>
<details>
<summary><b> Ch 6. Coordinate System | Going 3D  </b></summary>   
<div id="ch1-table" markdown="1">
<br>

| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **06. Coordinate system** | ![Coord](./images/06_Coordinate_sys_Going3D.png) | model,view,projection(perspective)을 이용한 3D : -z방향으로 기울이기 |
| **06-1. Rotating Cube** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/ae3bec5a-2b09-4aaa-b186-8c909de0f18d" autoplay loop muted playsinline controls width="250"></video> | 24개의 정점+색+텍스쳐 좌표를 렌더링한 큐브 |
| **06-2. Orbit Cube** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/41ea6143-bb2b-4b73-89cd-33df6c6b47c2" autoplay loop muted playsinline controls width="250"></video> | 태양을 중심으로 transformation을 이용한 Orbit |
| **06-3. Sun-Earth-Moon** | ![Solar]<video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/b764d792-5a09-4c0d-8174-49bd9855b774" autoplay loop muted playsinline controls width="250"></video> | Earth 시스템를 상속받은 Moon 구현 |

</div>
</details>
<details>
<summary><b> Ch 7. Camera  </b></summary>   
<div id="ch1-table" markdown="1">
<br>

| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **07. Camera** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/7d316de7-63ed-47b3-8ba4-07641c388495" autoplay loop muted playsinline controls width="250"></video> | Lookat를 사용한 동적인 카메라(방향키) |
| **07-1. Camera Class** | ![CameraClass](./images/07_CameraClass.png) | Camera Class로 분리 |

</div>
</details>
<details>
<summary><b> Ch 8. Lighting  </b></summary>   
<div id="ch1-table" markdown="1">
<br>
  
| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **08. Lighting** | ![Light](./images/08_Lighting.png) | Shader 두개를 이용한 독립적인 광원(Sun) 및 빛 반사된 큐브 |
| **08-1. Ambient + Diffuse Light** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/252bf371-39e0-4537-9ee3-c488233cc02a" autoplay loop muted playsinline controls width="250"></video> | Normal matrix 및 내적을 이용한 Diffuse와 Ambient 계산 |
| **08-2. Sepuclar** |![Sepuclar](./images/08_Specular.png) | reflectDir과 viewDir(픽셀에서 카메라)벡터를 내적한 값을 pow함수 사용한 하이라이트 |
| **08-3. Materrial + Light** |  <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/ccfa93ef-6c8c-4862-987d-a3939f199a24" autoplay loop muted playsinline controls width="250"></video> | 구조체를 이용한 Light과 Material의 독립적 구조 |
| Lighting Maps | Diffuse Map + Specular Map | Phong lighting shader |
| **08-4.  Diffuse maps** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/177b996e-b0fb-426d-bd4d-430f1eacb816" autoplay loop muted playsinline controls width="250"></video> | 오브젝트의 부위별 색상을 다르게 표현하기 위한 Diffuse map : 기본 바탕색 |
| **08-5.  Specular maps** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/c2244e8a-dc16-4ce3-9fda-9f0ad15294ba" autoplay loop muted playsinline controls width="250"></video> | 2가지 텍스처의 다른 질감 표현을 위한 specular maps |
| Light Caster | Directional Light + Point Light + Spotlight | 주로 사용하는 3가지 빛 형태 |
| **08-6.  Directional Light** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/28c17901-b2e6-4ab9-bddf-1569071a945a" autoplay loop muted playsinline controls width="250"></video> | Directional light(방향:-0.2, -0.8, -0.3)를 사용 및 랜덤 위치 큐브의 빛반사 |
| **08-7.  PointLight Attenuation** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/08637afe-be25-4bbc-a0c8-f0c01c447b15" autoplay loop muted playsinline controls width="250"></video> | 빛(10,0,0)으로부터 거리별 빛의 세기가 감소, constant:1, linear:0.045, quadratic:0.0075 |
| **08-8.  SpotLight** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/703a0669-2b33-4db2-86ad-96049b165583" autoplay loop muted playsinline controls width="250"></video> | 픽셀에서의 LightDir과 SpotDir사이의 theta를 정해진 cutoff와 비교 |
| **08-9.  Spotlight Feathering** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/bd2ec57e-aa00-4152-8de9-773d99551f9c" autoplay loop muted playsinline controls width="250"></video> | 기존 spotlight의 cutoff와 outercutoff사이의 epsilon에서 빛의 세기를 감소 |
| **08-10. Mutiplelight** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/788bf164-3d73-4ec0-bc94-aca3d26a7210" autoplay loop muted playsinline controls width="250"></video> | Directional light을 기본으로 Point light을 추가 고정 및 Spotlight(Flash)을 F키로 On/Off : 각각의 빛을 개별 함수로 나누어 계산한 뒤 최종 FragColor에서 모두 더하는 방식 |

</div>
</details>
<details>
<summary><b> Ch 9. Model Loading  </b></summary>   
<div id="ch1-table" markdown="1">
<br>

| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **09. Assimp** | Libraries폴더 참고 | Libraries폴더에 assimp폴더 추가 및 vcpkg,라이브러리 추가 |
| **09-1. Mesh Class** | Commons폴더 참고 | Vertex, Texture struct 설정, Mesh 생성자에게 정점, 인덱스, 텍스쳐 정도 전달, setupMesh 함수에서 버퍼 초기화 : offsetof으로 각 변수가 몇 바이트 떨어져 있는지 자동으로 계산, Draw함수로 텍스쳐 바바인딩 및 렌더링 |
| **09-2. Model Class** | Commons폴더 참고 | loaded texture 중복 로딩을 방지하기 위한 모든 텍스쳐의 정보를 보관하는 중앙 cache 역할 / loadModel : importer 객체로 데이터 통일, aiScene으로 모델 전체 정보를 한곳에 저장한 최상위 데이터 포인터, processNode에서 최상위 mRootNode를 넘겨주며 모든 mesh를 꺼내옴,   |
| **09-3. Load 3D Model** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/559867fa-ddec-4be5-add6-157cf49103e2" autoplay loop muted playsinline controls width="250"></video> | 3D Model Load |

</div>
</details>
<details>
<summary><b> Ch 10. Advanced OpenGL  </b></summary>   
<div id="ch1-table" markdown="1">
<br>

| 프로젝트명 | 실행 결과 | 설명 |
| :--- | :---: | :--- |
| **10-1. Depth testing** | ![Testing](./images/10_Depth.png) | fragment의 깊이 값(Z)을 테스트, depth buffer에 통과된 값으로 수정, 실패된 fragment는 폐기 : glEnable(GL_DEPTH_TEST) |
| **10-2. Stencil testing** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/16f0dc73-abb2-4223-aa05-1013579fb3ba" autoplay loop muted playsinline controls width="250"></video> | 루프 초기에 이전 프레임의 잔상 (스텐실 1)을 0으로 초기화, 나무 상자를 제외한 나머지 오브젝트에서 스텐실을 비활성화(0x00)하여 오염 방지, 상자에서 glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE)로 depth + stencil를 모두 통과한 픽셀의 스텐실 값을 새 값으로 교체, outline에서 glStencilFunc(GL_NOTEQUAL, 1, 0xFF)을 주어 스텐실 값이 1이 아닌 영역(테두리)만 통과 -> 상자 내부는 버림, pointlight에서는 스텐실 연산을 변경하지 않음 |
| **10-3. Face culling** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/f4ccdc5e-2db6-44dd-b2a2-f41f4193661a" autoplay loop muted playsinline controls width="250"></video> | 오브젝트 정점의 인덱스를 counter-clockwise방향으로 설정하여 view(camera)에서 상자의 보이지 않는 부분을 그리지 않아 GPU의 부하를 줄여 렌더링 성능을 최적화, 덕분에 texture,lighting등 복잡한 fragment shader연산이 실행되지 않음 |
| **10-4. Blending** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/f4392b6c-9710-4584-8c51-05a23c5bc8c7" autoplay loop muted playsinline controls width="250"></video> |  shader에서 텍스쳐의 알파값이 일정 기준 미만이면 해당 픽셀을 페기함, 픽셀을 버리는 것은 반 투면 이미지를 렌더링할 수 있는 유연성이 없어 이미지를 서로 다른 투명도로 Blending함, 깊이 테스트는 픽셀이 투명성을 가지는지 상관하지 않고 계산하므로 투명 오브젝트를 그리는 동안 깊이를 활성화를 하지만 buffer에 기록하지 않음, 투명 오브젝트 뒤에 오브젝트를 표시하려면 가장 먼 오브젝트를 먼저 그린 후 투명 오브젝트를 그려야 함 |
| **11. Frame Buffer** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/079851c4-d05d-41ac-a549-fce4145b9a2d" autoplay loop muted playsinline controls width="250"></video> | Framebuffer는 GPU가 렌더링의 최종 결과물을 기록하는 출력대상의 묶음. FBO자체는 픽셀 데이터를 담는 메모리가 아님. 기본 Framebuffer는 윈도우 창을 생성할 떄 GLFW가 자동으로 생성함. Custom FBO(직접 만드는 Off-Screen 렌더링으로 모니터 화면에는 아무것도 나타나지 않고 GPU메모리에만 저장)를 사용하기에는 필수 조건으로 "최소한 하나의 buffer(color,depth,stencil 등)를 첨부, 최소한 하나의 color 첨부가 존재, 각 buffer들은 샘플 갯수가 같아야 한다" 등이 있음. 첨부물로 끼울 수 있는 GPU객체는 Texture와 Renderbuffer(RBO) 두 가지. Texture 첨부물은 텍스쳐를 FBO에 첨부할 때 모든 렌더링 명령들은  일반적인 color,depth,stencil처럼 텍스쳐에 작성함. 여기서 텍스쳐의 크기를 스크린 크기로 설정하고 메모리만 할당하고 실제로 채워넣진 않음.    | 
| **12. CubeMap** | <video src="https://github.com/user-attachments/assets/https://github.com/user-attachments/assets/3766485d-6b3d-4ae0-9a45-da7054d9764d" autoplay loop muted playsinline controls width="250"></video> |  |





</div>
</details>

## ✨ 주요 기능
- **GLFW/Glad**를 이용한 OpenGL 컨텍스트 설정
- **정적 라이브러리(.lib)** 포함을 통한 이식성 확보
- **Commons/Libraries/Projects** 구조화를 통한 깔끔한 프로젝트 관리

## 🛠 빌드 방법
1. 이 저장소를 복제합니다. `git clone https://github.com/YOONS417/OpenGL_Study.git`
2. `OpenGL_Study.sln` 파일을 Visual Studio로 엽니다.
3. `x64 / Debug` 또는 `Release` 모드에서 `F5`를 눌러 실행합니다.

## 📚 학습 내용
- OpenGL 파이프라인 이해
- 버퍼 객체(VBO, VAO) 관리 방법 학습
- 깃허브를 활용한 협업 및 버전 관리 기초 습득
- c++ 학습 및 포트폴리오

## 🚩최종 목표
* DirectX 12
