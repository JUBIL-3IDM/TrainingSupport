#include "pch.h"
#include <assert.h>
#include <unordered_map>
#include <typeindex>

#include "InteropAPI.h"

#include "ManagedUI.Controllers/ManagedViewController_CH.h"
#include "ManagedUI.Controllers/ViewControllerFactory_CH.h"

#include "../TrainingSupport3idm.AddIn/Observable/IUiManager.h"

using namespace System;
using namespace System::IO;
using namespace System::Reflection;

namespace TrainingSupport3idm::AddIn::Interop {

/// <summary> Handler for the AppDomain::AssemblyResolve Event. </summary>
static Assembly^ OnAssemblyResolve(System::Object^ sender, System::ResolveEventArgs^ args)
{
	sender;
	auto directory = Path::GetDirectoryName(Assembly::GetExecutingAssembly()->Location);
	auto assemblyName = gcnew AssemblyName(args->Name);
	auto assemblyFilePath = Path::Combine(directory, assemblyName->Name);
	assemblyFilePath += _T(".dll");
	if (File::Exists(assemblyFilePath))
	{
		return Assembly::LoadFrom(assemblyFilePath);
	}

	return nullptr;
}

}

static int initializedCount = 0;

void Initialize()
{
	if (initializedCount == 0)
	{
		AppDomain::CurrentDomain->AssemblyResolve += gcnew System::ResolveEventHandler(&TrainingSupport3idm::AddIn::Interop::OnAssemblyResolve);
	}

	initializedCount++;
}

void Uninitialize()
{
	initializedCount--;
	if (initializedCount == 0)
	{
		AppDomain::CurrentDomain->AssemblyResolve -= gcnew System::ResolveEventHandler(&TrainingSupport3idm::AddIn::Interop::OnAssemblyResolve);
	}
}

void SetupMastercamConfiguration(bool isMetric, double systemTolerance)
{
	// Initialize() MUST be called before this.
	auto application = System::Windows::Application::Current;
	assert(application != nullptr);

	if (application != nullptr)
	{
		application->Resources[_T("SystemTolerance_Value")] = systemTolerance;
		application->Resources[_T("MastercamConfiguration_IsMetric")] = isMetric;
	}
}

IManagedViewController* ViewControllerFactory(const std::type_info& type)
{
#define LOCAL_FACTORY_PAIR(MODEL) \
	{ \
	std::type_index(typeid(TrainingSupport3idm::AddIn::Observable::I##MODEL)), \
	[]() \
		{ \
		using ModelType = TrainingSupport3idm::AddIn::Observable::I##MODEL; \
		using ViewModelType = TrainingSupport3idm::AddIn::ViewModels::MODEL##ViewModel; \
		using ViewType = TrainingSupport3idm::UI::MODEL##View; \
		return ManagedUI::Controllers::InternalViewControllerFactory<ModelType, ViewType, ViewModelType>(); \
		} \
	}
	static std::unordered_map<std::type_index, std::function<IManagedViewController* ()>> typeToFactory =
	{
		LOCAL_FACTORY_PAIR(UiManager),
	};

	// Verify the factory exists in the map and assert when it does not.
	auto iter = typeToFactory.find(type);
	assert(iter != typeToFactory.end());

	return iter->second();
}
