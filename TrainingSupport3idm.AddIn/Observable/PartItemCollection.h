#pragma once

#include "IPartItemCollection.h"
#include "ObservableModelCollectionImpl_CH.h"

namespace TrainingSupport3idm::AddIn::Observable {

/// <summary> Defines an alias representing collection of PartItems. </summary>
typedef ObservableModelCollectionImpl<IPartItemPtr, IPartItemCollection> PartItemCollection;

}
