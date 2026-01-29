#pragma once

#include "UtDllThunk_CH.h"

class IManagedViewController;

namespace TrainingSupport3idm::AddIn {

/// <summary> Thunk for TrainingSupport3idm.Controllers.dll. </summary>
class ControllersThunk : public UtDllThunk
{
#pragma region Public enum classes

public:
	/// <summary> Values that represent the InitializationState of the Thunk. </summary>
	enum class InitializationState
	{
		/// <summary> Uninitialized state. </summary>
		Uninitialized,

		/// <summary> Initialized state. </summary>
		Initialized,

		/// <summary> Error state. Could be missing Module or Export. </summary>
		ErrorLoadingModuleOrExport,
	};

#pragma endregion

#pragma region Construction

public:
	/// <summary> Constructor. </summary>
	/// <param name="hModule"> Mastercam Module Handle. </param>
	explicit ControllersThunk(HMODULE hModule);

	/// <summary> Destructor. </summary>
	virtual ~ControllersThunk();

#pragma endregion

#pragma region Interop API

public:
	/// <summary> Sets up the MastercamConfiguration. </summary>
	/// <param name="isMetric"> true if this object is metric. </param>
	/// <param name="systemTolerance"> The Mastercam system tolerance. </param>
	virtual void SetupMastercamConfiguration(bool isMetric, double systemTolerance);

	/// <summary> Creates an IManagedViewController for the given Model Type. </summary>
	/// <param name="modelType"> Type of the Model. </param>
	/// <returns> New instance as an IManagedViewController </returns>
	virtual IManagedViewController* ViewControllerFactory(const std::type_info& modelType);

	/// <summary> Gets initialization state. </summary>
	/// <returns> The initialization state. </returns>
	virtual InitializationState GetInitializationState() const;

	/// <summary> Gets the Module path. </summary>
	/// <returns> The module path. </returns>
	virtual std::wstring GetModulePath() const;

#pragma endregion

#pragma region UtDllThunk overrides

protected:
	/// <summary> Virtual function called when a DLL load fails. </summary>
	virtual void ErrorHandler() override;

#pragma endregion

#pragma region Private methods

private:
	/// <summary> Initializes this object. </summary>
	virtual void Initialize();

	/// <summary> Uninitializes this object. </summary>
	virtual void Uninitialize();

#pragma endregion

#pragma region Fields

private:
	/// <summary> Null controller used to indicate failure. </summary>
	IManagedViewController* m_pNullController;

	/// <summary> Full path of the Controllers DLL. </summary>
	std::wstring m_ModulePath;

	/// <summary> The Initialization state. </summary>
	InitializationState m_State;

#pragma endregion
};

/// <summary> Smart Pointer to ControllersThunk. </summary>
using ControllersThunkPtr = std::shared_ptr<ControllersThunk>;

}
