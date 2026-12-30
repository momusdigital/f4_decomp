#pragma once
#include "f4_common.h"
#include "shared/NiTLargeArray.h"
#include "shared/NiTNewInterface.h"

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};
