#ifndef WINDOW_H
#define WINDOW_H

#include<cstdint>

#pragma once
class CWindow
{
public:
	void Initialize(void);
	int32_t Run(void);
	int32_t Finalize(void);
};


#endif // !WINDOW_H