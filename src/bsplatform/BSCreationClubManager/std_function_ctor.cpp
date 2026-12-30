#define _VARIADIC_MAX 10
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

// src: REASONED 0x1425d30d0
//
// std::function<Sig>::function(function&&) for a callback that receives a list of
// creations: the wrapper keeps its inline space and hands the source's state to
// _Func_class<...>::_Resetm, which moves the stored callable or steals its pointer.
// The element type is the unsigned-int form the callee's own name gives; the 2019 name
// for this slot reads one element type along, so the bytes are what this follows.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};
}

template <class T, class Allocator>
class BSTArray;

template std::function<void(BSPlatform::BNetResult, unsigned __int64,
                            const BSTArray<unsigned int, BSTArrayHeapAllocator>&)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64,
                       const BSTArray<unsigned int, BSTArrayHeapAllocator>&)>&&);
