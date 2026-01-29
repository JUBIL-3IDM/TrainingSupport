#pragma once

#include "IObservableModelCollection_CH.h"
#include "IPartItem.h"

namespace TrainingSupport3idm::AddIn::Observable {

/// <summary> IPartItem Collection Interface. </summary>
class IPartItemCollection : public IObservableModelCollection<IPartItemPtr>
{
};

}
