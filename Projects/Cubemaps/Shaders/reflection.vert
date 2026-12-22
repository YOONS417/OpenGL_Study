#version 330 core
layout ( location = 0 ) in vec3 aPos;
layout ( location = 1 ) in vec3 aNormal;

out vec3 TextureCoord;
out vec3 Normal;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

void main() 
{
	// frag shader에서 반사 벡터를 구할 때 사용하는 좌표계가 모두 월드 공간
	// Moel를 곱하지 않으면, 상자가 항상 원점에 공정된 채 반사
	Normal = mat3(transpose(inverse(Model))) * aNormal; 
	// mat3() : 법선은 위치가 아닌 방향 벡터 -> 4열의 이동 성분 제거
	// transpose(inverse(Model)) : 법선 벡터를 월드 좌표계로 변환하는 행렬
	// 로컬 공간의 법선 벡터를 월드 좌표계로 변환
	TextureCoord = vec3(Model * vec4(aPos,1.0)); // 정점(aPos) 위치 -> 월드 공간 
	gl_Position = Projection * View * vec4(TextureCoord, 1.0f);
}