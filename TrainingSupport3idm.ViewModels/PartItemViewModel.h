#pragma once

#include "../TrainingSupport3idm.AddIn/Observable/IPartItem.h"
#include "ViewModelImpl_CH.h"
#include "ViewModelMacros_CH.h"

using namespace TrainingSupport3idm::AddIn::Observable;

namespace TrainingSupport3idm::AddIn::ViewModels {

/// <summary> ViewModel for IPartItem. </summary>
VIEWMODEL_CLASS(PartItem, ManagedUI::Interop::ViewModelImpl)
{
#pragma region Construction

public:
	/// <summary> Constructor and Destructor. </summary>
	VIEWMODEL_CONSTRUCTOR_DESTRUCTOR_IMPL(PartItemViewModel);

	/// <summary> Proxy Constructor for external Assembly references. </summary>
	VIEWMODEL_PROXY_CONSTRUCTOR_IMPL(PartItemViewModel);

#pragma endregion

#pragma region Properties

public:
	/// <summary> Gets or sets the FileName property. </summary>
	VIEWMODEL_STRING_PROPERTY(FileName);

	/// <summary> Gets or sets the FilePath property. </summary>
	VIEWMODEL_STRING_PROPERTY(FilePath);

	/// <summary> Gets or sets the FileType property. </summary>
	VIEWMODEL_STRING_PROPERTY(FileType);

	/// <summary> Gets or sets the IsSelected property. </summary>
	VIEWMODEL_PROPERTY(IsSelected, bool);

#pragma endregion
};

}
