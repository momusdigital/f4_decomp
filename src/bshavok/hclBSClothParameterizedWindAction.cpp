// Functions of bshavok/hclBSClothParameterizedWindAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141dd6e70  bshavok/hclBSClothParameterizedWindAction.cpp:41
namespace ns_hclBSClothParameterizedWindAction_ctor {
struct hclBSClothParameterizedWindAction;

struct hclBSClothParameterizedWindAction
{
	void** pVtable;
	char pad08[0x48];
	void (*pfn50)();
	unsigned char u58;
};

extern void* hclBSClothParameterizedWindAction_vftable[];
void goodNoiseFunction_float();
void hclSimpleWindAction_ctor_hkVector4f();

hclBSClothParameterizedWindAction* hclBSClothParameterizedWindAction_ctor(hclBSClothParameterizedWindAction* apThis)
{
	hclSimpleWindAction_ctor_hkVector4f();
	apThis->pVtable = hclBSClothParameterizedWindAction_vftable;
	apThis->u58 = 0;
	apThis->pfn50 = goodNoiseFunction_float;
	return apThis;
}
}   // namespace ns_hclBSClothParameterizedWindAction_ctor

// @f4 0x141dd6eb0  bshavok/hclBSClothParameterizedWindAction.cpp:46
struct LocalHclBSClothParameterizedWindAction;

void hclBSClothParameterizedWindAction_updateAirVelocity(LocalHclBSClothParameterizedWindAction* action, float time);

// src: RTTI (slot 7 of hclBSClothParameterizedWindAction's vtable); the function's name is not known. Advances the
// action's time (+0x40) by the step; while it is active (+0x58) continues in hclBSClothParameterizedWindAction_updateAirVelocity with the new time.
void hclBSClothParameterizedWindAction_step(LocalHclBSClothParameterizedWindAction* action, float step)
{
    char* bytes = reinterpret_cast<char*>(action);
    bool active = bytes[0x58] != 0;
    float time = *reinterpret_cast<float*>(bytes + 0x40) + step;
    *reinterpret_cast<float*>(bytes + 0x40) = time;
    if (active) {
        hclBSClothParameterizedWindAction_updateAirVelocity(action, time);
    }
}

// @f4 0x141dd6ed0  bshavok/hclBSClothParameterizedWindAction.cpp:56
extern "C" float real_3f800000;
extern "C" float real_3f000000;

struct hclBSClothParameterizedWindAction {
    char pad0[0x10];
    float vec[4];
    float f20, f24;
    float m_windFrequency;
    char pad2[4];
    float out[4];
    float m_currentTime;
    char pad1[0xc];
    float (*cb)(float);

protected:
    void _updateAirVelocity();
};

// src: PC_PDB_2019 0x141dd6ed0
void hclBSClothParameterizedWindAction::_updateAirVelocity() {
    float b = f20;
    float r = (real_3f800000 + cb(m_currentTime * m_windFrequency)) * real_3f000000 * (f24 - b) + b;
    _mm_store_ps(out, _mm_mul_ps(_mm_load_ps(vec), _mm_set1_ps(r)));
}

// @f4 0x141dd6f60  bshavok/hclBSClothParameterizedWindAction.cpp:26
extern float real_40490fdb;
extern float real_40400000;
extern float real_40000000;

float goodNoiseFunction(float angle)
{
    float input = angle;
    float thirdHarmonic = sinf(sinf(input) * real_40490fdb) * real_40400000;
    float fundamental = cosf(cosf(input) * real_40490fdb) * real_40000000;
    return thirdHarmonic - fundamental;
}

// @f4 0x141dd6fd0  bshavok/hclBSClothParameterizedWindAction.cpp:32
extern "C" float sinf(float value);
extern "C" float cosf(float value);

float fastNoiseFunction(float x)
{
    return sinf(x * 3.14159274f) * 3.0f
         - cosf(cosf(x) * 3.14159274f) * 2.0f
         + 1.0f;
}

// @f4 0x141dd7070  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.h:24
namespace ns_hclSimpleWindAction_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclSimpleWindAction_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSimpleWindAction_operator_delete

// @f4 0x141dd70c0
namespace ns_hclBSClothParameterizedWindAction_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSClothParameterizedWindAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSClothParameterizedWindAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBSClothParameterizedWindAction_scalar_deleting_dtor

// @f4 0x141dd7120  bshavok/hclBSClothParameterizedWindAction.h:39
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x58];
	unsigned char u58;
};

struct Arg1
{
	unsigned char u0;
};

Arg1* hclBSClothParameterizedWindAction_isActive(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u58;
	return apArg1;
}
