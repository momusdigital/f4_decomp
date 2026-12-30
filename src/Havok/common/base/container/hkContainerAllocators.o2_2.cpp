// Functions of Havok/common/base/container/hkContainerAllocators in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc050
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkContainerDebugAllocator_s_alloc;
void hkMemoryAllocator_dtor(void *object);

void atexit_hkContainerDebugAllocator_s_alloc() { hkMemoryAllocator_dtor(&hkContainerDebugAllocator_s_alloc); }

// @f4 0x142bfc060
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkContainerHeapAllocator_s_alloc;
void hkMemoryAllocator_dtor(void *object);

void atexit_hkContainerHeapAllocator_s_alloc() { hkMemoryAllocator_dtor(&hkContainerHeapAllocator_s_alloc); }

// @f4 0x142bfc070
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkContainerTempAllocator_s_alloc;
void hkMemoryAllocator_dtor(void *object);

void atexit_hkContainerTempAllocator_s_alloc() { hkMemoryAllocator_dtor(&hkContainerTempAllocator_s_alloc); }
