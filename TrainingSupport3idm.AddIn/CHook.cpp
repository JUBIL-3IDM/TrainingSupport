#include "pch.h"
#include <afxdllx.h>
#include "WindowsCoreUtilities/ResourceDllLoader_CH.h"
#include <CGui_ch.h>

// The name of the DLL that contains the resources for this add-in.
// Empty string = use resources embedded in AddIn.dll
LPCTSTR resourceDll = _T("");
LPCTSTR fallBackLanguage = _T("");

/// <summary> Handle to the resources of the C-Hook Add-In. </summary>
HINSTANCE resHandle = nullptr;

static AFX_EXTENSION_MODULE CHookDLL = { NULL, nullptr };

HINSTANCE GetAddInResourceHandle()
{
	return resHandle;
}

HINSTANCE GetAddInModuleHandle()
{
	return CHookDLL.hModule;
}

extern "C" int APIENTRY DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE("TrainingSupport3idm.AddIn.DLL Initializing!\n");

		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(CHookDLL, hInstance))
			return 0;

		if (!resourceDll || resourceDll[0] == 0)
		{
			resHandle = hInstance;
		}
		else
		{
			ResourceDllLoader resourceDllLoader;
			resHandle = resourceDllLoader.GetResourceDllHandle(resourceDll);

			if (!resHandle)
			{
				TCHAR modulePath[MAX_PATH] = { 0 };
				HMODULE hm = NULL;
				GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, resourceDll, &hm);
				GetModuleFileName(hm, modulePath, _countof(modulePath));
				PathRemoveFileSpec(modulePath);

				auto useFallBack = fallBackLanguage && fallBackLanguage[0] != 0;
				if (useFallBack)
				{
					_tcscat_s(modulePath, _countof(modulePath), _T("\\"));
					_tcscat_s(modulePath, _countof(modulePath), fallBackLanguage);
				}

				_tcscat_s(modulePath, _countof(modulePath), _T("\\"));
				_tcscat_s(modulePath, _countof(modulePath), resourceDll);
				resHandle = AfxLoadLibrary(modulePath);
			}

			if (!resHandle)
			{
				resHandle = hInstance;
			}
		}

		CHookDLL.hResource = resHandle;
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE("TrainingSupport3idm.AddIn.DLL Terminating!\n");

		if (resHandle)
			AfxFreeLibrary(resHandle);

		AfxTermExtensionModule(CHookDLL);
	}

	return 1;
}
