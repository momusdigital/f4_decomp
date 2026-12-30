// Functions of Havok/common/base/reflection/hkTypeInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417c6300  Havok/common/base/reflection/hkTypeInfo.cpp:50
namespace ns_hkTypeInfo_cleanupLoadedObject {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkTypeInfo
{
    uint8_t unknown000[0x18];
    void (*cleanupFunction)(void*);

    void cleanupLoadedObject(void* object) const;
};

void hkTypeInfo::cleanupLoadedObject(void* ptr) const
{
    void (*callback)(void*) = cleanupFunction;
    if (callback != NULL)
        callback(ptr);
}
}   // namespace ns_hkTypeInfo_cleanupLoadedObject

// @f4 0x1417c6320  Havok/common/base/reflection/hkTypeInfo.cpp:20
struct CallbackHolder
{
    uint8_t unknown000[0x10];
    void (*callback)(void*, uint32_t);
};

void hkTypeInfo_finishLoadedObject(CallbackHolder* holder, void* context, uint32_t value)
{
    void (*callback)(void*, uint32_t) = holder->callback;
    if (callback != NULL)
        callback(context, value);
}

// @f4 0x1417c6340  Havok/common/base/reflection/hkTypeInfo.cpp:42
struct hkTypeInfo
{
    const char* m_typeName;                                   // 0
    const char* m_scopedName;                                 // 8
    void (*m_finishLoadedObjectFunction)(void*, int);         // 16
    void (*m_cleanupLoadedObjectFunction)(void*, int);        // 24
    const void* m_vtable;                                     // 32
    unsigned __int64 m_size;                                  // 40

    void finishLoadedObjectWithoutTracker(void* ptr, int finishFlag) const;
};

void hkTypeInfo::finishLoadedObjectWithoutTracker(void* ptr, int finishFlag) const
// src: PC_PDB_2019 0x1417c6340
{
    if (m_finishLoadedObjectFunction)
    {
        m_finishLoadedObjectFunction(ptr, finishFlag);
    }
}
