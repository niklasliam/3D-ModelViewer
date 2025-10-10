#include <cstdint>
#include "../Viewport.h"

int32_t main(size_t a_iArgC, char* a_sArgV[])
{
	CViewport* pViewport = nullptr;

	if (pViewport == nullptr) pViewport = new CViewport();

	if (pViewport != nullptr) pViewport->Initialize();

	int iResult = pViewport->Run();
	if (iResult != 0)
	{
		return iResult;
	}

	if (pViewport != nullptr) pViewport->Finalize();

	if (pViewport != nullptr)
	{
		delete pViewport;
		pViewport = nullptr;
	}
}