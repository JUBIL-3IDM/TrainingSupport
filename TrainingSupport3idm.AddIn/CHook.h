#pragma once

// Include these "main" Mastercam header files.
#include "m_core.h"
#include "m_mastercam.h"
#include "m_corebase.h"
#include "m_guibase.h"

/// <summary> Retrieves the handle to the resources for this C-Hook DLL </summary>
///
///<remarks>  You MUST call -> ChangeResCl res (GetAddInResourceHandle());
///           PRIOR to accessing any "resources" in your C-Hook! </remarks>
///
/// <returns> The C-Hook's resource handle. </returns>
HINSTANCE GetAddInResourceHandle();

/// <summary> Retrieves the Handle to the Module for this DLL. </summary>
///
/// <returns> This C-Hook's Module handle. </returns>
HINSTANCE GetAddInModuleHandle();
