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
	unsigned int texture1, texture2;
};

unsigned int loadCubemap(std::vector<std::string> faces);

#endif // !TEXTURE_H