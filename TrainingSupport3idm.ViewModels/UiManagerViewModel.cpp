#include "pch.h"
#include "UiManagerViewModel.h"

namespace TrainingSupport3idm::AddIn::ViewModels {

#pragma region Construction

UiManagerViewModel::UiManagerViewModel(IUiManagerPtr spNativeModel)
	: ViewModelImpl(spNativeModel)
{
	VIEWMODEL_COMMAND_PROPERTY_FACTORY_CAN(Open);
	VIEWMODEL_COMMAND_PROPERTY_FACTORY_CAN(Import);
	VIEWMODEL_COMMAND_PROPERTY_FACTORY_CAN(Refresh);
	VIEWMODEL_COMMAND_PROPERTY_FACTORY_CAN(BrowseFolder);
	VIEWMODEL_COMMAND_PROPERTY_FACTORY_CAN(Close);

	VIEWMODEL_COLLECTION_PROPERTY_FACTORY(Parts);
}

#pragma endregion

}
