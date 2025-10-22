#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>
#include <vector>

#pragma once
class CTexture
{
public:
	void Initialize(void);
	void Run(void);
	void Finalize(void);
	unsigned int LoadSkybox();

private:
	unsigned int m_iFirstTexture = 0; 
	unsigned int m_iSecondTexture = 0;
	unsigned int m_iSkyboxTexture = 0;
	int m_iWidth = 0;
	int m_iHeight = 0;
	int m_iChannels = 0;
	unsigned char* m_cFirstTextureData;
	unsigned char* m_cSecondTextureData;
	unsigned char* m_cSkyboxTextureData;
	std::vector<std::string> m_faces;
};


#endif // !TEXTURE_H