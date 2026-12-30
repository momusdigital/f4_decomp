#define _VARIADIC_MAX 10
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

// src: REASONED 0x14258f210
//
// std::function<Sig>::function(function&&) for a callback that receives the user-content
// list: the wrapper hands the source's state to _Func_class<...>::_Resetm, which moves the
// stored callable or steals its pointer. The call this body makes names the element type as
// the user-content list, so that is the instantiation; the 2019 name for this slot reads the
// single-element form that the next slot takes.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

class BSUserContent;
}

template <class T, class Allocator>
class BSTArray;

template std::function<void(BSPlatform::BNetResult, unsigned __int64,
                            const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64,
                       const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)>&&);
