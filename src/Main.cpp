#include <cstdint>
#include "../Viewport.h"

int32_t main(size_t a_iArgC, char* a_sArgV[])
{
	CViewport* pViewport = nullptr;

	if (pViewport == nullptr) pViewport = new CViewport();

	if (pViewport != nullptr) pViewport->Initialize();
	int result = pViewport->Run();
	if (result != 0)
	{
		return result;
	}
	if (pViewport != nullptr) pViewport->Finalize();

	if (pViewport != nullptr)
	{
		delete pViewport;
		pViewport = nullptr;
	}
}