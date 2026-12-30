// Functions of Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141dfffc0  Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection.cpp:68
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthknpBroadPhaseConfigLayer()
{
}

// @f4 0x141dfffd0  Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection.cpp:143
void hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(void* object);

// Hands the object to hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag unless it is null.
void finishLoadedObjecthknpDefaultBroadPhaseConfig(void* object)
{
    if (object) {
        hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(object);
    }
}

// @f4 0x141dffff0  Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection.cpp:149
namespace ns_cleanupLoadedObjecthknpDefaultBroadPhaseConfig {
struct hknpDefaultBroadPhaseConfig
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthknpDefaultBroadPhaseConfig();
};

// Calls virtual function 0 with 0.
void hknpDefaultBroadPhaseConfig::cleanupLoadedObjecthknpDefaultBroadPhaseConfig()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDefaultBroadPhaseConfig

// @f4 0x141e00000  Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection.cpp:153
namespace ns_getVtablehknpDefaultBroadPhaseConfig {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpDefaultBroadPhaseConfig()
{
    Result u;
    hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehknpDefaultBroadPhaseConfig

// @f4 0x142b0db70  Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection.cpp:102
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpBroadPhaseConfigClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpBroadPhaseConfigClass()
{
    hkClass_ctor(hknpBroadPhaseConfigClass, "hknpBroadPhaseConfig", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b0dbd0  Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection.cpp:58
extern const char hknpBroadPhaseConfig_LayerClass_Members[];
extern unsigned char hknpBroadPhaseConfigLayerClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hknpBroadPhaseConfigLayerClass()
{
    hkClass_ctor(hknpBroadPhaseConfigLayerClass, "hknpBroadPhaseConfigLayer", 0, 8, 0, 0, 0, 0, hknpBroadPhaseConfig_LayerClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b0dc30  Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection.cpp:133
extern unsigned char hknpDefaultBroadPhaseConfig_Members[];
extern unsigned char hknpDefaultBroadPhaseConfigClass[];
extern unsigned char hknpBroadPhaseConfigClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDefaultBroadPhaseConfigClass()
{
    hkClass_ctor(hknpDefaultBroadPhaseConfigClass, "hknpDefaultBroadPhaseConfig", hknpBroadPhaseConfigClass, 48, 0, 0, 0, 0, hknpDefaultBroadPhaseConfig_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b0dca0  Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection.cpp:175
extern const char* hknpDefaultBroadPhaseConfigTypeInfo;
extern const char* hknpDefaultBroadPhaseConfigTypeInfo_m_scopedName;
extern void* hknpDefaultBroadPhaseConfigTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpDefaultBroadPhaseConfigTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpDefaultBroadPhaseConfigTypeInfo_m_vtable;
extern unsigned __int64 hknpDefaultBroadPhaseConfigTypeInfo_m_size;
void* getVtablehknpDefaultBroadPhaseConfig();
void finishLoadedObjecthknpDefaultBroadPhaseConfig(void* apObject);
void cleanupLoadedObjecthknpDefaultBroadPhaseConfig(void* apObject);

void init_hknpDefaultBroadPhaseConfigTypeInfo()
{
	void* pType = getVtablehknpDefaultBroadPhaseConfig();
	hknpDefaultBroadPhaseConfigTypeInfo = "hknpDefaultBroadPhaseConfig";
	hknpDefaultBroadPhaseConfigTypeInfo_m_scopedName = "!hknpDefaultBroadPhaseConfig";
	hknpDefaultBroadPhaseConfigTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDefaultBroadPhaseConfig;
	hknpDefaultBroadPhaseConfigTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDefaultBroadPhaseConfig;
	hknpDefaultBroadPhaseConfigTypeInfo_m_vtable = pType;
	hknpDefaultBroadPhaseConfigTypeInfo_m_size = 0x30;
}
