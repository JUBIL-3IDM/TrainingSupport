#include "pch.h"

#include "Applet.h"
#include "resource.h"
#include "CHook.h"
#include "../TrainingSupport3idm.Res/resource.h"

#include <CGui_ch.h>
#include "ChangeResCl_CH.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#pragma region Ribbon Creation

/// <summary> Inserts the 3IDM Ribbon tab with Training Support group. </summary>
/// <returns> True if it succeeds, false if it fails. </returns>
static bool DoInsertThirdPartyRibbonTabs()
{
	const auto pXml = L"<?xml version=\"1.0\" encoding=\"utf-8\"?>"
		"<Ribbon>"
		"  <Tabs>"
		"    <Tab Label=\"3IDM\" KeyTip=\"3\" >"
		"      <Groups>"
		"        <Group FTCommand=\"TrainingSupport3idm.Group\" KeyTip=\"T\" >"
		"          <Elements>"
		"            <Button FTCommand=\"TrainingSupport3idm.ShowPanel\" KeyTip=\"B\" LargeMode=\"Always\" />"
		"          </Elements>"
		"        </Group>"
		"      </Groups>"
		"    </Tab>"
		"  </Tabs>"
		"</Ribbon>";

	return ::InsertThirdPartyRibbonTabs(pXml);
}

#pragma endregion

#pragma region Optional Methods

/// <summary> This OPTIONAL function is called by Mastercam when it loads your C-Hook Add-In. </summary>
extern "C" __declspec(dllexport) int m_open(int)
{
	// Must call this prior to accessing any Resources in the C-Hook DLL!
	ChangeResCl res(GetAddInResourceHandle());

	// Insert our Ribbon tab
	DoInsertThirdPartyRibbonTabs();

	return MC_NOERROR;
}

/// <summary> This OPTIONAL function is called by Mastercam when your C-Hook Add-In DLL is about to be unloaded. </summary>
extern "C" __declspec(dllexport) int m_close(int)
{
	return MC_NOERROR;
}

/// <summary> This OPTIONAL function is used to receive notification messages from Mastercam. </summary>
extern "C" __declspec(dllexport) int m_notify(int notify_code)
{
	switch (notify_code)
	{
		case MCEVENT_REPAINT:
			break;
		case MCEVENT_FIT:
			break;
	}

	return MC_NOERROR;
}

#pragma endregion

#pragma region Exported Entry Points

/// <summary> Group function required for Ribbon - does nothing but must exist. </summary>
extern "C" __declspec(dllexport) int Group(int)
{
	return MC_NOERROR;
}

/// <summary> Shows the Training Support panel. </summary>
extern "C" __declspec(dllexport) int ShowPanel()
{
	TrainingSupport3idm::AddIn::Applet applet{};
	applet.Run();

	return MC_NOERROR;
}

#pragma endregion

#pragma region Required Methods

/// <summary> The REQUIRED m_version function. </summary>
extern "C" __declspec(dllexport) int m_version(int version)
{
	int ret = C_H_VERSION;

	// Allow this C-Hook to run in any version of Mastercam
	// that has the same major version.
	if ((version / 100) == (C_H_VERSION / 100))
		ret = version;

	return ret;
}

/// <summary> The REQUIRED m_main entry point function. </summary>
extern "C" __declspec(dllexport) int m_main(int)
{
	return ShowPanel();
}

#pragma endregion
