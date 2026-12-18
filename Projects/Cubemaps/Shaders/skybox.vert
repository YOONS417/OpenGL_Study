#version 330 core
layout ( location = 0 ) in vec3 aPos;

out vec3 TextureCoord;

uniform mat4 View;
uniform mat4 Projection;

void main() {
	// 정육면체가 원점을 중심으로 배치 
	// -> 정점 위치 자체가 중심에서 바깥을 향하는 3D 방향 벡터 : UV좌표 필요 없음
	TextureCoord = aPos;	
	vec4 pos = Projection * View *vec4(aPos, 1.0);
	gl_Position = pos.xyww;  
	// w를 z에 복사하여 깊이값을 1로 설정 (깊이 버퍼에 항상 가장 먼 값으로 기록)
}