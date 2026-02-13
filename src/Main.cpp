#include <cstdint>
#include "../Engine.h"
#include "../ErrorHandler.h"

int32_t main(size_t a_iArgC, char* a_sArgV[])
{
	constexpr const char* ENGINE_CMD = "Couldn't initialize the Engine!";
	const int32_t M_I_VALUE_ZERO = 0;
	const static int32_t M_I_MESSAGE_ONE = 1;
	const static int32_t M_I_ERROR_ONE = -1;

	CEngine* pEngine = nullptr;

	if (pEngine == nullptr) pEngine = new CEngine();

	if (pEngine != nullptr) pEngine->Initialize();
	else
	{
		CErrorHandler::ErrorMessage(M_I_MESSAGE_ONE, ENGINE_CMD);
		return M_I_ERROR_ONE;
	}

	int iResult = pEngine->Run();
	if (iResult != M_I_VALUE_ZERO)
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