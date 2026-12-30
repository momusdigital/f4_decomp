#define _VARIADIC_MAX 10
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

// src: PC_PDB_2019 0x14258f1e0
//
// std::function<Sig>::function(function&&) for a callback that receives a list of strings:
// the wrapper hands the source's state to _Func_class<...>::_Resetm, which moves the
// stored callable or steals its pointer.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};
}

class DynamicMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT;

template <class T, class Allocator>
class BSTArray;

template std::function<void(BSPlatform::BNetResult, unsigned __int64,
                            const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>,
                                           BSTArrayHeapAllocator>&)>::function(
	std::function<void(BSPlatform::BNetResult, unsigned __int64,
                       const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>,
                                      BSTArrayHeapAllocator>&)>&&);
