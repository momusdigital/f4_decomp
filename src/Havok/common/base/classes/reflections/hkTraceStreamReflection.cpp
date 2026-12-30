// Functions of Havok/common/base/classes/reflections/hkTraceStreamReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8d60  Havok/common/base/classes/reflections/hkTraceStreamReflection.cpp:61
extern unsigned char hkTraceStreamTitleClass[];

void* hkTraceStream_Title_staticClass()
{
    return hkTraceStreamTitleClass;
}

// @f4 0x141de8d70  Havok/common/base/classes/reflections/hkTraceStreamReflection.cpp:68
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkTraceStreamTitle() {
}

// @f4 0x142b00ca0  Havok/common/base/classes/reflections/hkTraceStreamReflection.cpp:58
extern unsigned char hkTraceStream_TitleClass_Members[];
extern unsigned char hkTraceStreamTitleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, uint32_t, int);

void init_hkTraceStreamTitleClass()
{
    hkClass_ctor(hkTraceStreamTitleClass, "hkTraceStreamTitle", 0, 32, 0, 0, 0, 0, hkTraceStream_TitleClass_Members, 1, 0, 0, 1, 0);
}
