#include "pch.h"
#include "UiManager.h"

namespace TrainingSupport3idm::AddIn::Observable {

UiManager::UiManager()
{
	SetPartsFolder(L"");
	SetStatusText(L"Ready");
	SetIsLoading(false);
	SetSelectedFilter(L"All Files");
}

}
