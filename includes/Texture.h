#ifndef TEXTURE_H
#define TEXTURE_H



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


#endif // !TEXTURE_H