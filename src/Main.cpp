#include <cstdint>
#include "../Engine.h"

int32_t main(size_t a_iArgC, char* a_sArgV[])
{
	
	CEngine* pEngine = nullptr;

	if (pEngine == nullptr) pEngine = new CEngine();

	if (pEngine != nullptr) pEngine->Initialize();

	int iResult = pEngine->Run();
	if (iResult != 0)
	{
		return iResult;
	}

	if (pEngine != nullptr) pEngine->Finalize();

	if (pEngine != nullptr)
	{
		delete pEngine;
		pEngine = nullptr;
	}
}