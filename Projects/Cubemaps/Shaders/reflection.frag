#version 330 core
out vec4 FragColor;

in vec3 Normal;
in vec3 TextureCoord;

uniform vec3 CameraPos;
uniform samplerCube Skybox;

void main () {
	vec3 I = normalize(TextureCoord - CameraPos);
	// reflect(I, N) = I - 2 ( dot(N, I) ) * N
	vec3 R = reflect(I, normalize(Normal)); //반사 벡터
	FragColor = vec4(texture(Skybox, R).rgb,  1.0);
}