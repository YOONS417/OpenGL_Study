#version 330 core
out vec4 FragColor;

in vec3 Normal;
in vec3 TextureCoord;

uniform vec3 CameraPos;
uniform samplerCube Skybox;

void main () {
	float ratio = 1.00 / 1.52; // 공기와 물의 굴절률
	vec3 I = normalize(TextureCoord - CameraPos);
	// refract(I, N, ratio) = I - ratio * ( dot(N, I) * N + sqrt(1 - ratio^2 * (1 - dot(N, I)^2)) * N )
	vec3 N = normalize(Normal);
	vec3 R = refract(I, N, ratio); // 굴절 벡터
	FragColor = vec4(texture(Skybox, R).rgb,  1.0);
}

/* 유리/수정 같은 실사감 : 프레넬 효과(반사+굴절 혼합) + 색수차/분산
vec3 V = normalize(cameraPos - Position); // 표면 -> 카메라 (내적용)
vec3 I = -V;                              // 카메라 -> 표면 (입사 벡터)
vec3 N = normalize(Normal);

vec3 R = reflect(I, N);
vec3 T = refract(I, N, 1.00 / 1.52);

vec3 reflectColor = texture(skybox, R).rgb;
vec3 refractColor = texture(skybox, T).rgb;

// Schlick's Fresnel 근사
float F0 = 0.04;
float fresnel = F0 + (1.0 - F0) * pow(1.0 - max(dot(N, V), 0.0), 5.0);

// 굴절과 반사 혼합
vec3 finalColor = mix(refractColor, reflectColor, fresnel);
FragColor = vec4(finalColor, 1.0);
=============================================================
vec3 rDir = refract(I, N, 1.00 / 1.50); // 빨강: 덜 꺾임
vec3 gDir = refract(I, N, 1.00 / 1.52); // 초록: 기준
vec3 bDir = refract(I, N, 1.00 / 1.55); // 파랑: 더 많이 꺾임

vec3 refractColor;
refractColor.r = texture(skybox, rDir).r;
refractColor.g = texture(skybox, gDir).g;
refractColor.b = texture(skybox, bDir).b;
*/