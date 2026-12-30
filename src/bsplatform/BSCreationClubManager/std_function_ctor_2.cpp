#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"

// src: PC_PDB_2019 0x1425d3100
//
// std::function<Sig>::function(function&&) for the callback that reports a list
// of creations: the move constructor hands the source to
// _Func_class<...>::_Resetm, which moves or steals the stored callable.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

class BSCreation;
}

template <class T, class Allocator>
class BSTArray;

template std::function<void(BSPlatform::BNetResult, unsigned __int64,
                            const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64,
                       const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&)>&&);
