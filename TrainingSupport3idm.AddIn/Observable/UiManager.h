#pragma once

#include "ObservableModelImpl_CH.h"
#include "ObservableModelCommandImpl_CH.h"
#include "IUiManager.h"
#include "PartItem.h"
#include "PartItemCollection.h"

namespace TrainingSupport3idm::AddIn::Observable {

/// <summary> Concrete implementation of the IUiManager interface. </summary>
class UiManager : public ObservableModelImpl<IUiManager>
{
#pragma region Construction

public:
	/// <summary> Constructor. </summary>
	UiManager();

#pragma endregion

#pragma region Properties

public:
	/// <summary> Gets or sets the PartsFolder property. </summary>
	OBSERVABLE_AUTO_STRING_PROPERTY(PartsFolder);

	/// <summary> Gets or sets the StatusText property. </summary>
	OBSERVABLE_AUTO_STRING_PROPERTY(StatusText);

	/// <summary> Gets or sets the IsLoading property. </summary>
	OBSERVABLE_AUTO_PROPERTY(IsLoading, bool);

	/// <summary> Gets or sets the SelectedFilter property. </summary>
	OBSERVABLE_AUTO_STRING_PROPERTY(SelectedFilter);

	/// <summary> Gets the Parts collection. </summary>
	OBSERVABLE_COLLECTION_AUTO_PROPERTY(Parts, PartItem);

#pragma endregion

#pragma region Commands

public:
	/// <summary> Gets or sets the OpenCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY(Open);

	/// <summary> Gets or sets the ImportCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY(Import);

	/// <summary> Gets or sets the RefreshCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY(Refresh);

	/// <summary> Gets or sets the BrowseFolderCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY(BrowseFolder);

	/// <summary> Gets or sets the CloseCommand property. </summary>
	OBSERVABLE_COMMAND_PROPERTY(Close);

#pragma endregion
};

using UiManagerPtr = std::shared_ptr<UiManager>;

}
