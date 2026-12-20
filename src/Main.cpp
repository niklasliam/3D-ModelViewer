#define WIN32_LEAN_AND_ME
#define NOMINMAX
#include <Windows.h>
#undef CreateWindow
#include <filesystem>
#include <cstdint>
#include "../Engine.h"
#include "../ErrorHandler.h"

// Asset paths in the renderer are relative to a directory one level below
// the resource root. Support both bin/ and Visual Studio's x64/Release layout.
static bool SelectAssetDirectory()
{
    namespace fs = std::filesystem;
    wchar_t path[32768];
    const DWORD length = GetModuleFileNameW(nullptr, path, 32768);
    if (!length || length >= 32768) return false;
    auto dir = fs::path(path).parent_path();
    std::error_code ec;
    for (int level = 0; level < 2; ++level, dir = dir.parent_path())
    {
        const auto root = dir.parent_path();
        if (fs::is_directory(root / "shaders", ec) && fs::is_directory(root / "textures", ec))
        {
            fs::current_path(dir, ec);
            return !ec;
        }
    }
    return false;
}

int main(int argc, char** argv)
{
    if (!SelectAssetDirectory())
    {
        std::cerr << "Cannot locate shaders and textures. Extract the entire ZIP and keep bin, shaders and textures together.\n";
        return 1;
    }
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

	int iResult = pEngine->Run(argc == 2 && std::string(argv[1]) == "--test-frame");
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