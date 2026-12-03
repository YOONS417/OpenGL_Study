#include <glad/glad.h>
#include <iostream>
#include <filesystem>
#include "Texture.h"
#include "stb_image.h"

unsigned int LoadTexture(const std::string& path, const std::string& directory, bool flip) {
	std::string fullpath;
	if (directory.empty()) {	// directory가 빈 문자열("")인지 검사
		fullpath = path;		// directory가 없음 -> path(~.png)만 사용
	}
	else {		// directory가 존재 -> dir + path 사용
		fullpath = (std::filesystem::path(directory) / path).string();
	}

	unsigned int TextureID;
	glGenTextures(1, &TextureID);

	stbi_set_flip_vertically_on_load(flip); // 이미지 상하 반전 설정

	int width, height, nrComponents;
	// CPU 메모리로 이미지 로드
	unsigned char* data = stbi_load(fullpath.c_str(), &width, &height, &nrComponents, 0);
	if (data) {
		GLenum format = GL_RGB;						   // 기본값은 RGB	
		if (nrComponents == 1) format = GL_RED;		   // 흑백 이미지인 경우
		else if (nrComponents == 3) format = GL_RGB;   // RGB 채널만 있는 경우
		else if (nrComponents == 4) format = GL_RGBA;  // 알파 채널이 있는 경우

		glBindTexture(GL_TEXTURE_2D, TextureID);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // 텍스쳐 데이터 정렬 설정(1바이트 단위)
		// GPU 메모리(VRAM)로 정송 및 바인딩
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		// 텍스쳐 옵선 설정(repeat & filter) 
		if (nrComponents == 4) {
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		}
		else {
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		}
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);

		std::cout << "Texture successfully loaded at path : " << fullpath << std::endl;
		std::cout << "Texture Image nrComponents : " << nrComponents << std::endl;
	}               
	else {
		std::cout << "Texture failed to load at path : " << fullpath << std::endl;
		stbi_image_free(data);
	}
	return TextureID;
}

unsigned int LoadCubemap(std::vector<std::string> skybox_faces)
{
	unsigned int skyboxtextureID;
	glGenTextures(1, &skyboxtextureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxtextureID);

	std::cout << "\n" << "==============Loaded Cubemap Texture==============" << std::endl; 
	stbi_set_flip_vertically_on_load(false); // 이미지 상하 반전 설정

	int width, height, nrComponents;
	for (unsigned i = 0; i < skybox_faces.size(); i++) 
	{
		unsigned char* data = stbi_load(skybox_faces[i].c_str(), &width, &height, &nrComponents, 0);
		if (data)
		{
			glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
			stbi_image_free(data);

			std::cout << "Texture successfully loaded at path : " << skybox_faces[i] << std::endl;
			std::cout << "Texture Image nrComponents : " << nrComponents << std::endl;
		}
		else
		{
			std::cout << "Cubemap texture failed to load at path : " << skybox_faces[i] << std::endl;
			stbi_image_free(data);
		}

	}
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);	
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	return skyboxtextureID;
}