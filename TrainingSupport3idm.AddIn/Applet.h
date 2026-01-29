#pragma once

#include <filesystem>
#include "FunctionPanelApp_CH.h"
#include "DelegatingCommandHandler_CH.h"
#include "Observable/IUiManager.h"

// Include these "main" Mastercam header files.
#include "m_core.h"
#include "m_mastercam.h"
#include "m_corebase.h"
#include "m_guibase.h"

class FunctionPanelDialog;

namespace TrainingSupport3idm::AddIn {

/// <summary> Applet for TrainingSupport3idm Add-In. </summary>
class Applet : public FunctionPanelApp
{
#pragma region Enumerations

public:

	/// <summary> Event Loop states for the Applet. </summary>
	enum class AppletState
	{
		Continue,   //!< Continue the event loop
		Exit,       //!< Exit the event loop
	};

	/// <summary> FunctionPanel Messages. </summary>
	enum class PanelMessage
	{
		Command,        //!< Command Executed
		PropertyChanged //!< Property Changed
	};

#pragma endregion

#pragma region Construction

public:
	/// <summary> Constructor. </summary>
	explicit Applet();

	/// <summary> Destructor. </summary>
	virtual ~Applet() override;

#pragma endregion

#pragma region Public Methods

public:
	/// <summary> Runs the Applet. </summary>
	/// <returns> MC_RETURN value. </returns>
	int Run();

#pragma endregion

#pragma region Command & Event Handlers

private:
	/// <summary> Handler for OpenCommand. </summary>
	void OnOpenCommand();

	/// <summary> Handler for ImportCommand. </summary>
	void OnImportCommand();

	/// <summary> Handler for RefreshCommand. </summary>
	void OnRefreshCommand();

	/// <summary> Handler for BrowseFolderCommand. </summary>
	void OnBrowseFolderCommand();

	/// <summary> Handler for CloseCommand. </summary>
	void OnCloseCommand();

#pragma endregion

#pragma region Private Methods

private:
	void PostPanelMessage(PanelMessage message) const;

	/// <summary> Create UiManager and initialize all models, command handlers. </summary>
	/// <returns> An Observable::IUiManagerPtr. </returns>
	Observable::IUiManagerPtr UiManagerFactory();

	/// <summary> Load parts from the configured folder. </summary>
	void LoadParts();

#pragma endregion

#pragma region Fields

private:
	AppletState m_State;                                    //!< Current State of the Applet event loop.
	std::unique_ptr<FunctionPanelDialog> m_spDialog;        //!< Host Dialog for the Applet.
	DelegatingCommandHandler m_CommandHandler;              //!< Command Handler for IObservableModelCommand properties.
	Observable::IUiManagerPtr m_spManager;                  //!< The UI Manager.
	std::wstring m_PartsFolder;                             //!< Current parts folder path.

#pragma endregion
};

}
