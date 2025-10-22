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

private:
	unsigned int texture1 = 0; 
	unsigned int texture2 = 0;
	int width = 0;
	int height = 0;
	int nrChannels = 0;
	unsigned char* data1;
	unsigned char* data2;
};

unsigned int loadCubemap(std::vector<std::string> faces);

#endif // !TEXTURE_H