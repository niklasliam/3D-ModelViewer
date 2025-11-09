#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>
#include <vector>
#include <cstdint>

#pragma once
class CTexture
{
public:
	int32_t Initialize(void);
	void Run(void);
	void Finalize(void);
	int32_t LoadSkybox(void);

private:
	uint32_t m_iFirstTexture = 0;
	uint32_t m_iSecondTexture = 0;
	uint32_t m_iSkyboxTexture = 0;
	int32_t m_iWidth = 0;
	int32_t m_iHeight = 0;
	int32_t m_iChannels = 0;
	unsigned char* m_cFirstTextureData = { 0 };
	unsigned char* m_cSecondTextureData = { 0 };
	unsigned char* m_cSkyboxTextureData = { 0 };
	std::vector<std::string> m_faces;
};


#endif // !TEXTURE_H