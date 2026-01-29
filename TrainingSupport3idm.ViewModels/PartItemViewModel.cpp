#include "pch.h"
#include "PartItemViewModel.h"

namespace TrainingSupport3idm::AddIn::ViewModels {

#pragma region Construction

PartItemViewModel::PartItemViewModel(IPartItemPtr spNativeModel)
	: ViewModelImpl(spNativeModel)
{
	// Simple property ViewModel - no factories needed for string properties
}

#pragma endregion

}
