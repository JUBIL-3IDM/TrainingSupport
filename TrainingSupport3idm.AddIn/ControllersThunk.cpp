#include "pch.h"
#include <string>
#include "ControllersThunk.h"
#include <TFunc.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace TrainingSupport3idm::AddIn {

#pragma region Construction

ControllersThunk::ControllersThunk(HMODULE hModule)
	: m_pNullController(nullptr)
	, m_State(InitializationState::Uninitialized)
	, m_ModulePath(_T(""))
{
	std::wstring moduleFileName(MAX_PATH, 0);
	const auto size = ::GetModuleFileName(hModule, moduleFileName.data(), MAX_PATH);
	moduleFileName.resize(size);

	std::filesystem::path moduleFilePath{ moduleFileName };
	auto interopFilePath = moduleFilePath.replace_filename(L"TrainingSupport3idm.Controllers.dll");

	SetModuleName(interopFilePath);

	Initialize();
}

ControllersThunk::~ControllersThunk()
{
	Uninitialize();
}

#pragma endregion

#pragma region Interop API

void ControllersThunk::SetupMastercamConfiguration(bool isMetric, double systemTolerance)
{
	ThunkFunction<void(bool, double)>(_A("SetupMastercamConfiguration"))(isMetric, systemTolerance);
}

IManagedViewController* ControllersThunk::ViewControllerFactory(const std::type_info& modelType)
{
	return ThunkFunction<IManagedViewController* (const std::type_info&)>(_A("ViewControllerFactory"), m_pNullController)(modelType);
}

ControllersThunk::InitializationState ControllersThunk::GetInitializationState() const
{
	return m_State;
}

std::wstring ControllersThunk::GetModulePath() const
{
	return m_ModulePath;
}

#pragma endregion

#pragma region UtDllThunk overrides

void ControllersThunk::ErrorHandler()
{
	m_State = InitializationState::ErrorLoadingModuleOrExport;
}

#pragma endregion

#pragma region Private Methods

void ControllersThunk::Initialize()
{

	try
	{
		ThunkFunction<void()>(_A("Initialize"))();
	}

	catch (...)
	{
		// This will handle the EEFileLoadException that comes out on the Debugger Output window
		// but strangely there seem to be no Type you can use in a catch block for it.
		// This is probably not terrible since any time LoadLibrary is throwing exceptions
		// we want to bail. But ideally, it would be great to know exactly why.
		m_State = InitializationState::ErrorLoadingModuleOrExport;
	}

	if (m_State != InitializationState::ErrorLoadingModuleOrExport)
	{
		m_State = InitializationState::Initialized;
	}
}

void ControllersThunk::Uninitialize()
{
	ThunkFunction<void()>(_A("Uninitialize"))();

	if (m_State != InitializationState::ErrorLoadingModuleOrExport)
	{
		m_State = InitializationState::Uninitialized;
	}
}

#pragma endregion

}
