#pragma once

#include "ObservableModelImpl_CH.h"
#include "IPartItem.h"

namespace TrainingSupport3idm::AddIn::Observable {

class PartItem : public ObservableModelImpl<IPartItem>
{
#pragma region Construction

public:
	/// <summary> Constructor. </summary>
	PartItem();

#pragma endregion

#pragma region Properties

public:
	/// <summary> Gets or sets the FileName property. </summary>
	OBSERVABLE_AUTO_STRING_PROPERTY(FileName);

	/// <summary> Gets or sets the FilePath property. </summary>
	OBSERVABLE_AUTO_STRING_PROPERTY(FilePath);

	/// <summary> Gets or sets the FileType property. </summary>
	OBSERVABLE_AUTO_STRING_PROPERTY(FileType);

	/// <summary> Gets or sets the IsSelected property. </summary>
	OBSERVABLE_AUTO_PROPERTY(IsSelected, bool);

#pragma endregion
};

using PartItemPtr = std::shared_ptr<PartItem>;

}
