#ifndef VIEWPORT_H
#define VIEWPORT_H


#pragma once
class CViewport
{
public:
	void Initialize(void);
	int Run(void);
	int Finalize(void);

private:
	bool m_bIsRunning = false;
	int m_iCheck = 0;
};

#endif // !VIEWPORT_H
