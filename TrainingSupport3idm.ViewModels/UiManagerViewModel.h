#pragma once

#include "../TrainingSupport3idm.AddIn/Observable/IUiManager.h"
#include "ViewModelImpl_CH.h"
#include "ViewModelMacros_CH.h"
#include "ManagedWrapperCollection_CH.h"
#include "PartItemViewModel.h"

using namespace TrainingSupport3idm::AddIn::Observable;

namespace TrainingSupport3idm::AddIn::ViewModels {

/// <summary> ViewModel for IUiManager. </summary>
VIEWMODEL_CLASS(UiManager, ManagedUI::Interop::ViewModelImpl)
{
#pragma region Construction

public:
	/// <summary> Constructor and Destructor. </summary>
	VIEWMODEL_CONSTRUCTOR_DESTRUCTOR_IMPL(UiManagerViewModel);

	/// <summary> Proxy Constructor for external Assembly references. </summary>
	VIEWMODEL_PROXY_CONSTRUCTOR_IMPL(UiManagerViewModel);

#pragma endregion

#pragma region Properties

public:
	/// <summary> Gets or sets the PartsFolder property. </summary>
	VIEWMODEL_STRING_PROPERTY(PartsFolder);

	/// <summary> Gets or sets the StatusText property. </summary>
	VIEWMODEL_STRING_PROPERTY(StatusText);

	/// <summary> Gets or sets the IsLoading property. </summary>
	VIEWMODEL_PROPERTY(IsLoading, bool);

	/// <summary> Gets or sets the SelectedFilter property. </summary>
	VIEWMODEL_STRING_PROPERTY(SelectedFilter);

	/// <summary> The PartItem collection wrapper. </summary>
	using PartItemViewModelCollection = ManagedUI::Interop::ManagedWrapperCollection<IPartItem, PartItemViewModel>;

	/// <summary> Gets the Parts collection. </summary>
	VIEWMODEL_COLLECTION_PROPERTY(Parts, PartItemViewModelCollection);

#pragma endregion

#pragma region Commands

public:
	/// <summary> Gets or sets the OpenCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY(Open);

	/// <summary> Gets or sets the ImportCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY(Import);

	/// <summary> Gets or sets the RefreshCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY(Refresh);

	/// <summary> Gets or sets the BrowseFolderCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY(BrowseFolder);

	/// <summary> Gets or sets the CloseCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY(Close);

#pragma endregion

#pragma region Command handlers

private:
	/// <summary> Handler for the OpenCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY_HANDLER_IMPL(Open);

	/// <summary> Handler for the ImportCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY_HANDLER_IMPL(Import);

	/// <summary> Handler for the RefreshCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY_HANDLER_IMPL(Refresh);

	/// <summary> Handler for the BrowseFolderCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY_HANDLER_IMPL(BrowseFolder);

	/// <summary> Handler for the CloseCommand property. </summary>
	VIEWMODEL_COMMAND_PROPERTY_HANDLER_IMPL(Close);

#pragma endregion
};

}
