#define _VARIADIC_MAX 10
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

// src: REASONED 0x1425bced0
//
// std::function<Sig>::function(function&&) for a callback that receives an entitlement
// list: the wrapper hands the source's state to _Func_class<...>::_Resetm, which moves the
// stored callable or steals its pointer. The bytes and the callee's own name give the
// entitlement element type; the 2019 name for this slot reads the element type one along.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

class BSEntitlement;
}

template <class T, class Allocator>
class BSTArray;

template std::function<void(BSPlatform::BNetResult, unsigned __int64,
                            const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64,
                       const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)>&&);
