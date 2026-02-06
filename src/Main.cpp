#include <cstdint>
#include "../Engine.h"
#include "../ErrorHandler.h"

int32_t main(size_t a_iArgC, char* a_sArgV[])
{
	constexpr const char* ENGINE_CMD = "Couldn't initialize the Engine!";

	CEngine* pEngine = nullptr;

	if (pEngine == nullptr) pEngine = new CEngine();

	if (pEngine != nullptr) pEngine->Initialize();
	else
	{
		CErrorHandler::ErrorMessage(1, ENGINE_CMD);
		return -1;
	}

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