#pragma once

#include "IObservableModel_CH.h"
#include "ObservableProperty_CH.h"

namespace TrainingSupport3idm::AddIn::Observable {

/// <summary> Interface for a single part item in the gallery. </summary>
class IPartItem : public IObservableModel
{
#pragma region Construction

public:
	virtual ~IPartItem() = default;

#pragma endregion

#pragma region Properties

public:
	/// <summary> Gets or sets the FileName property. </summary>
	OBSERVABLE_PROPERTY_DECL(FileName, LPCTSTR);

	/// <summary> Gets or sets the FilePath property. </summary>
	OBSERVABLE_PROPERTY_DECL(FilePath, LPCTSTR);

	/// <summary> Gets or sets the FileType property. </summary>
	OBSERVABLE_PROPERTY_DECL(FileType, LPCTSTR);

	/// <summary> Gets or sets the IsSelected property. </summary>
	OBSERVABLE_PROPERTY_DECL(IsSelected, bool);

#pragma endregion
};

/// <summary> A smart pointer alias for IPartItem. </summary>
using IPartItemPtr = std::shared_ptr<IPartItem>;

OBSERVABLE_MODEL_PROXY_CLASS(IPartItem);
}

OBSERVABLE_MODEL_PROXY_FUNCTIONS(TrainingSupport3idm::AddIn::Observable::IPartItem);

#pragma make_public(TrainingSupport3idm::AddIn::Observable::IPartItem)
#pragma make_public(TrainingSupport3idm::AddIn::Observable::IPartItemProxy)
