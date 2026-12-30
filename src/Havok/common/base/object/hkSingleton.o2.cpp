// Functions of Havok/common/base/object/hkSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "havok_base.h"
#include "shared/hkCachedHashMap.h"

// @f4 0x14175b7b0  Havok/common/base/object/hkSingleton.cpp:54
namespace ns_hkSingletonInitNode_findByName {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkString
{
    int strCmp(char const * first, char const * second);
}

struct hkSingletonInitNode
{
    char const * name;
    unsigned char unknown008[0x8];
    hkSingletonInitNode* next;

    hkSingletonInitNode* findByName(char const * targetName);
};

hkSingletonInitNode* hkSingletonInitNode::findByName(char const * targetName)
{
    hkSingletonInitNode* node = this;
    do
    {
        char const * name = node->name;
        if (name != NULL && hkString::strCmp(targetName, name) == 0)
            return node;
        node = node->next;
    } while (node != NULL);
    return NULL;
}
}   // namespace ns_hkSingletonInitNode_findByName

// @f4 0x14175b800  Havok/common/base/container/stringmap/hkstringmap.h:48
// src: PC_PDB_2019 0x14175b800
// hkStringMap<hkSingletonInitNode const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.




template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkSingletonInitNode const*, hkContainerHeapAllocator>;
