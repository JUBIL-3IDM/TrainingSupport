#pragma once

#include "IObservableModel_CH.h"
#include "ObservableProperty_CH.h"
#include "IObservableModelCommand_CH.h"
#include "IPartItem.h"
#include "IPartItemCollection.h"

namespace TrainingSupport3idm::AddIn::Observable {

/// <summary> Interface for TrainingSupport3idm AddIn User Interface. </summary>
class IUiManager : public IObservableModel
{
#pragma region Construction

public:
	virtual ~IUiManager() = default;

#pragma endregion

#pragma region Properties

public:
	/// <summary> Gets or sets the PartsFolder property. </summary>
	OBSERVABLE_PROPERTY_DECL(PartsFolder, LPCTSTR);

	/// <summary> Gets or sets the StatusText property. </summary>
	OBSERVABLE_PROPERTY_DECL(StatusText, LPCTSTR);

	/// <summary> Gets or sets the IsLoading property. </summary>
	OBSERVABLE_PROPERTY_DECL(IsLoading, bool);

	/// <summary> Gets or sets the SelectedFilter property. </summary>
	OBSERVABLE_PROPERTY_DECL(SelectedFilter, LPCTSTR);

	/// <summary> Gets the Parts collection. </summary>
	OBSERVABLE_COLLECTION_PROPERTY_DECL(Parts, IPartItem);

#pragma endregion

#pragma region Commands

public:
	/// <summary> Gets or sets the OpenCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY_DECL(Open);

	/// <summary> Gets or sets the ImportCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY_DECL(Import);

	/// <summary> Gets or sets the RefreshCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY_DECL(Refresh);

	/// <summary> Gets or sets the BrowseFolderCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY_DECL(BrowseFolder);

	/// <summary> Gets or sets the CloseCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY_DECL(Close);

#pragma endregion
};

/// <summary> A smart pointer alias for IUiManager. </summary>
using IUiManagerPtr = std::shared_ptr<IUiManager>;

OBSERVABLE_MODEL_PROXY_CLASS(IUiManager);
}

OBSERVABLE_MODEL_PROXY_FUNCTIONS(TrainingSupport3idm::AddIn::Observable::IUiManager);

#pragma make_public(TrainingSupport3idm::AddIn::Observable::IUiManager)
#pragma make_public(TrainingSupport3idm::AddIn::Observable::IUiManagerProxy)
