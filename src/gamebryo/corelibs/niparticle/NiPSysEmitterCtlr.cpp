// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stddef.h>
#include <stdint.h>
#include <float.h>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <new>
#include "shared/NiBinaryStream.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiInterpolator.h"
#include "types/NiBoolKey.h"
#include "types/NiFloatKey.h"

// @f4 0x141c5d0f0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:914
// NiPSysEmitterCtlr::LoadBinary (vtable slot 27): loads the base modifier-controller data, then reads
// the link id of the visibility interpolator.

struct NiPSysEmitterCtlr;
struct NiStream;

void NiPSysModifierCtlr_LoadBinary(NiPSysEmitterCtlr* self, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

void NiPSysEmitterCtlr_LoadBinary(NiPSysEmitterCtlr* self, NiStream* stream)
{
	NiPSysModifierCtlr_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
}

// @f4 0x141c5d300  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:971
namespace ns_NiPSysEmitterCtlr_RegisterStreamables {
struct NiPSysEmitterCtlr;
class NiInterpolator;

struct NiPSysEmitterCtlr
{
	char pad00[0x60];
	NiInterpolator* m_spEmitterActiveInterpolator;
};

class NiInterpolator
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables(unsigned __int64);
};

unsigned char NiPSysModifierCtlr_RegisterStreamables();

unsigned char NiPSysEmitterCtlr_RegisterStreamables(NiPSysEmitterCtlr* apThis, unsigned __int64 kStream)
{
	unsigned char registerStreamables = NiPSysModifierCtlr_RegisterStreamables();
	if (!(unsigned char)registerStreamables)
	{
	return (unsigned char)registerStreamables;
	}
	NiInterpolator* p602 = apThis->m_spEmitterActiveInterpolator;
	if (p602)
	{
	p602->RegisterStreamables(kStream);
	}
	return 1;
}
}   // namespace ns_NiPSysEmitterCtlr_RegisterStreamables

// @f4 0x141c5d350  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:984
namespace ns_NiPSysEmitterCtlr_SaveBinary {
// Writes a particle emitter controller: its base class's data, then a link to its visibility interpolator.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;



// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifierCtlr)
class NiPSysModifierCtlr : public NiObject
{
public:
    void SaveBinary(NiStream& stream);   // NiPSysModifierCtlr::SaveBinary, the base class's own
};


// src: RTTI (NiPSysEmitterCtlr); the field as the NIF format names it (NifTools nif.xml).
class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    void SaveBinary(NiStream& stream);

    unsigned char unknown010[0x50];
    NiInterpolator* visibilityInterpolator;
};

void NiPSysEmitterCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierCtlr::SaveBinary(kStream);
    kStream.SaveLinkID(visibilityInterpolator);
}
}   // namespace ns_NiPSysEmitterCtlr_SaveBinary

// @f4 0x141c5d390  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:991
namespace ns_NiPSysEmitterCtlr_IsEqual {
// NiPSysEmitterCtlr::IsEqual (vtable slot 31): equal when the base
// modifier-controller data matches and both visibility interpolators are
// equal (or both missing).
struct NiPSysEmitterCtlr
{
	char pad00[0x60];
	NiObject* visibilityInterp;  // +0x60
};

bool NiPSysModifierCtlr_IsEqual(NiPSysEmitterCtlr* self, NiPSysEmitterCtlr* other);

bool NiPSysEmitterCtlr_IsEqual(NiPSysEmitterCtlr* self, NiPSysEmitterCtlr* pkObject)
{
	if (!NiPSysModifierCtlr_IsEqual(self, pkObject))
		return false;
	if (!pkObject->visibilityInterp && self->visibilityInterp || pkObject->visibilityInterp && !self->visibilityInterp)
		return false;
	if (pkObject->visibilityInterp && !pkObject->visibilityInterp->IsEqual(self->visibilityInterp))
		return false;
	return true;
}
}   // namespace ns_NiPSysEmitterCtlr_IsEqual

// @f4 0x141c5d400  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:911
namespace ns_NiPSysEmitterCtlr_CreateObject {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t etMemContextS;


extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class NiPSysModifierCtlr;
void NiPSysModifierCtlr_ctor(NiPSysModifierCtlr* controller) throw();

// The controller base.  src: Gamebryo naming
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiPSysModifierCtlr {
public:
    NiPSysModifierCtlr() throw() { NiPSysModifierCtlr_ctor(this); }
    virtual ~NiPSysModifierCtlr() throw();

    void* operator new(size_t size) throw() { return MemoryManager_Allocate(GetMemoryManager(), size, 0, false); }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext_m_pObject;
    uint64_t m_spInterpolator_m_pObject;
    uint64_t m_kModifierName_pData;
    uint64_t m_pkModifier;
};



// Controls when a particle emitter is active.  src: RTTI; member roles from Gamebryo naming
class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
public:
    NiPSysEmitterCtlr() throw()
        : lastBirthInterpolator(0), fFracParticle(0), lastActive(false)
    {
        lastScaledTime = -FLT_MAX;
    }
    virtual ~NiPSysEmitterCtlr() throw();

    static NiPSysEmitterCtlr* CreateObject();

    NiPointer<NiInterpolator> activeInterpolator;
    NiInterpolator* lastBirthInterpolator;
    float lastScaledTime;
    uint32_t fFracParticle;
    bool lastActive;
};

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// Creates a controller, with the thread's allocation context switched to 0x3E while it is allocated.
NiPSysEmitterCtlr* NiPSysEmitterCtlr::CreateObject()
{
    AllocationContextScope scope(0x3E);
    return new NiPSysEmitterCtlr;
}
}   // namespace ns_NiPSysEmitterCtlr_CreateObject

// @f4 0x141c5d520  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:59
namespace ns_NiPSysEmitterCtlr_Stop {
// Stops the emitter controller: clears the value at +0x74, makes the time at +0x70 invalid, then stops it as any time controller.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void Stop();   // NiTimeController::Stop (src: CommonLibF4 NiTimeController.h)
};

// src: RTTI (NiPSysEmitterCtlr; bases NiPSysModifierCtlr, NiSingleInterpController, NiInterpController)
class NiPSysEmitterCtlr : public NiTimeController
{
public:
    void Stop();

    unsigned char unknown010[0x60];
    float m_fLastScaledTime;      // 070
    uint32_t fFracParticle;   // 074
};

void NiPSysEmitterCtlr::Stop()
{
    fFracParticle = 0;
    m_fLastScaledTime = -FLT_MAX;
    NiTimeController::Stop();
}
}   // namespace ns_NiPSysEmitterCtlr_Stop

// @f4 0x141c5deb0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:726
namespace ns_NiPSysEmitterCtlr_GuaranteeTimeRange {
struct NiPSysEmitterCtlr;

struct NiPSysEmitterCtlr
{
	char pad00[0x60];
	NiInterpolator* m_spEmitterActiveInterpolator;
};


void NiSingleInterpController_GuaranteeTimeRange();

void NiPSysEmitterCtlr_GuaranteeTimeRange(NiPSysEmitterCtlr* apThis, float fStartTime, float fEndTime)
{
	NiSingleInterpController_GuaranteeTimeRange();
	NiInterpolator* p602 = apThis->m_spEmitterActiveInterpolator;
	if (p602)
	{
	p602->GuaranteeTimeRange(fStartTime, fEndTime);
	}
}
}   // namespace ns_NiPSysEmitterCtlr_GuaranteeTimeRange

// @f4 0x141c5df00  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:737
namespace ns_NiPSysEmitterCtlr_ResetTimeExtrema {

class NiPSysModifierCtlr_Base
{
public:
    virtual void vf00();
    char data08[0x8];
    uint16_t m_uFlags;       // 0x10
    char data12[0xa];
    enum { MANAGERCONTROLLED_MASK = 0x0020 };
    bool GetBit(uint16_t uMask) const { return (m_uFlags & uMask) != 0; }
    float m_fLoKeyTime;        // 0x1c
    float m_fHiKeyTime;        // 0x20
    char data24[0x24];
    NiInterpolator* m_spInterpolator;  // 0x48
    char data50[0x10];
};

// src: RTTI
class NiPSysEmitterCtlr : public NiPSysModifierCtlr_Base
{
public:
    virtual void ResetTimeExtrema();

    NiInterpolator* m_spEmitterActiveInterpolator;  // 0x60
};

// src: PC_PDB_2019 0x141c5df00
void NiPSysEmitterCtlr::ResetTimeExtrema()
{
    if (!GetBit(MANAGERCONTROLLED_MASK)) {
        m_spInterpolator->GetActiveTimeRange(m_fLoKeyTime, m_fHiKeyTime, true);
        float fLoKeyTime, fHiKeyTime;
        m_spEmitterActiveInterpolator->GetActiveTimeRange(fLoKeyTime, fHiKeyTime, true);
        if (!(fLoKeyTime >= m_fLoKeyTime))
            m_fLoKeyTime = fLoKeyTime;
        if (fHiKeyTime > m_fHiKeyTime)
            m_fHiKeyTime = fHiKeyTime;
    }
}
}   // namespace ns_NiPSysEmitterCtlr_ResetTimeExtrema

// @f4 0x141c5df80  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:760
class NiPSysEmitterCtlr;

unsigned int NiPSysEmitterCtlr_GetInterpolatorCount(const NiPSysEmitterCtlr*)
{
    return 0x2u;
}

// @f4 0x141c5df90  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:765
namespace ns_NiPSysEmitterCtlr_GetInterpolatorID {
// Names the interpolators of a particle emitter controller by index: 0 the birth rate, 1 the emitter's active
// flag; any other index has none.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// The controller's interpolator names (placeholders until the symbol map names them).
extern const char* NiPSysEmitterCtlr_ms_pcBirthRate;   // the birth rate interpolator's name
extern const char* NiPSysEmitterCtlr_ms_pcEmitterActive;   // the emitter-active interpolator's name

// Private stand-in until include/ has the type.
// src: RTTI (NiPSysEmitterCtlr)
class NiPSysEmitterCtlr
{
public:
    virtual ~NiPSysEmitterCtlr();
    const char* GetInterpolatorID(uint16_t index);
};

const char* NiPSysEmitterCtlr::GetInterpolatorID(uint16_t usIndex)
{
    if (usIndex == 0)
        return NiPSysEmitterCtlr_ms_pcBirthRate;
    if (usIndex == 1)
        return NiPSysEmitterCtlr_ms_pcEmitterActive;
    return NULL;
}
}   // namespace ns_NiPSysEmitterCtlr_GetInterpolatorID

// @f4 0x141c5dfc0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:781
struct NameResolver;

extern const char* NiPSysEmitterCtlr_ms_pcBirthRate;
extern const char* NiPSysEmitterCtlr_ms_pcEmitterActive;
extern const uint16_t NiInterpController_INVALID_INDEX;

uint16_t NiPSysEmitterCtlr_GetInterpolatorIndex(NameResolver* resolver, const char* name)
{
    const int comparison = _stricmp(name, NiPSysEmitterCtlr_ms_pcBirthRate);
    if (comparison == 0)
        return static_cast<uint16_t>(comparison);
    if (_stricmp(name, NiPSysEmitterCtlr_ms_pcEmitterActive) == 0)
        return 1;
    return NiInterpController_INVALID_INDEX;
}

// @f4 0x141c5e020  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:796
uint64_t NiPSysEmitterCtlr_GetInterpolator(uint64_t self, uint64_t usIndex)
{
    if (!(static_cast<uint16_t>(usIndex) != 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x48);
        return value1;
    }
    if (!(static_cast<uint16_t>(usIndex) != 1)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x60);
        return value1;
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x141c5e040  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:811
namespace ns_NiPSysEmitterCtlr_SetInterpolator {
struct NiInterpolator {
    virtual void unk00();
    virtual void release();

    long m_uiRefCount;
};

struct NiPSysEmitterCtlr {
    char unk00[0x48];
    NiInterpolator* m_spInterpolator;
    char unk50[0x10];
    NiInterpolator* m_spEmitterActiveInterpolator;
};

void NiPSysEmitterCtlr_SetInterpolator(NiPSysEmitterCtlr* self, NiInterpolator* pkInterpolator, uint16_t usIndex)
{
    if (usIndex == 0) {
        NiInterpolator* prev = self->m_spInterpolator;
        if (prev == pkInterpolator)
            return;
        if (pkInterpolator != 0)
            _InterlockedIncrement(&pkInterpolator->m_uiRefCount);
        self->m_spInterpolator = pkInterpolator;
        if (prev != 0 && _InterlockedDecrement(&prev->m_uiRefCount) == 0)
            prev->release();
    } else if (usIndex == 1) {
        NiInterpolator* prev = self->m_spEmitterActiveInterpolator;
        if (prev == pkInterpolator)
            return;
        if (pkInterpolator != 0)
            _InterlockedIncrement(&pkInterpolator->m_uiRefCount);
        self->m_spEmitterActiveInterpolator = pkInterpolator;
        if (prev != 0 && _InterlockedDecrement(&prev->m_uiRefCount) == 0)
            prev->release();
    }
}
}   // namespace ns_NiPSysEmitterCtlr_SetInterpolator

// @f4 0x141c5e0a0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:828
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int NiFloatInterpolator_ctor_float(unsigned __int64, float);
unsigned int NiBoolInterpolator_ctor_bool(unsigned __int64, unsigned int);

unsigned int NiPSysEmitterCtlr_CreatePoseInterpolator(void*, unsigned short auiArg1)
{
	if (!(unsigned short)auiArg1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
	if (!r1)
	{
	return 0;
	}
	return NiFloatInterpolator_ctor_float(r1, 0.0f);

	}
	if ((unsigned short)auiArg1 == 1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r4 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
	if (r4)
	{
	return NiBoolInterpolator_ctor_bool(r4, 0);

	}
	}
	return 0;
}

// @f4 0x141c5e150  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:843
class NiPSysEmitterCtlr;

void NiPSysEmitterCtlr_SynchronizePoseInterpolator(NiPSysEmitterCtlr*)
{
}

// @f4 0x141c5e160  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:851
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int NiBlendFloatInterpolator_ctor_bool(unsigned __int64, unsigned int, float, unsigned int);
unsigned int NiBlendBoolInterpolator_ctor_bool(unsigned __int64, unsigned int, float, unsigned int);

unsigned int NiPSysEmitterCtlr_CreateBlendInterpolator(void*, unsigned short auiArg1, unsigned char auiArg2, void*, float afArg4, unsigned char auiArg5)
{
	if (!(unsigned short)auiArg1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	if (!r1)
	{
	return 0;
	}
	return NiBlendFloatInterpolator_ctor_bool(r1, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	if ((unsigned short)auiArg1 == 1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r4 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	if (r4)
	{
	return NiBlendBoolInterpolator_ctor_bool(r4, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	}
	return 0;
}

// @f4 0x141c5e230  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:898
uint64_t NiPSysModifierCtlr_ProcessClone();
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t NiPSysEmitterCtlr_ProcessClone(uint64_t self, uint64_t kCloning)
{
    const uint64_t callResult1 = NiPSysModifierCtlr_ProcessClone();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    if (value2 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_24*>(value2)->Invoke(kCloning);
    return callResult2;
}

// @f4 0x141c5e270  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:55
namespace ns_NiPSysEmitterCtlr_ctor {
struct NiPSysEmitterCtlr
{
	void** pVtable;
	char pad08[0x58];
	volatile unsigned __int64 u60;
	volatile unsigned __int64 u68;
	volatile unsigned int u70;
	volatile unsigned int u74;
	volatile unsigned char u78;
};
extern void* NiPSysEmitterCtlr_vftable[];
void NiPSysModifierCtlr_ctor(NiPSysEmitterCtlr* apThis);

NiPSysEmitterCtlr* NiPSysEmitterCtlr_ctor(NiPSysEmitterCtlr* apThis)
{
	NiPSysModifierCtlr_ctor(apThis);
	apThis->pVtable = NiPSysEmitterCtlr_vftable;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u74 = 0;
	apThis->u78 = 0;
	apThis->u70 = 0xff7fffff;
	return apThis;
}
}   // namespace ns_NiPSysEmitterCtlr_ctor

// @f4 0x141c5e2b0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:694
namespace ns_NiPSysEmitterCtlr_InterpolatorIsCorrectType {
struct NiInterpolator {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    NiInterpolator* unk08_next;
};

extern NiInterpolator NiFloatInterpolator_ms_RTTI;
extern NiInterpolator NiBlendFloatInterpolator_ms_RTTI;
extern NiInterpolator NiBoolInterpolator_ms_RTTI;
extern NiInterpolator NiBlendBoolInterpolator_ms_RTTI;

static bool HasRTTI(NiInterpolator* object, NiInterpolator* target)
{
    NiInterpolator* rtti = (NiInterpolator*)object->GetRTTI();
    while (rtti != 0) {
        if (rtti == target)
            return true;
        rtti = rtti->unk08_next;
    }
    return false;
}

bool NiPSysEmitterCtlr_InterpolatorIsCorrectType(const NiPSysEmitterCtlr* unused, NiInterpolator* pkInterp, uint16_t usIndex)
{
    if (usIndex == 0) {
        if (pkInterp == 0)
            return false;
        if (HasRTTI(pkInterp, &NiFloatInterpolator_ms_RTTI))
            return true;
        if (HasRTTI(pkInterp, &NiBlendFloatInterpolator_ms_RTTI))
            return true;
        return false;
    }
    if (usIndex == 1) {
        if (pkInterp == 0)
            return false;
        if (HasRTTI(pkInterp, &NiBoolInterpolator_ms_RTTI))
            return true;
        if (HasRTTI(pkInterp, &NiBlendBoolInterpolator_ms_RTTI))
            return true;
        return false;
    }
    return false;
}
}   // namespace ns_NiPSysEmitterCtlr_InterpolatorIsCorrectType

// @f4 0x141c5e380  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:713
namespace ns_NiPSysEmitterCtlr_InterpTargetIsCorrectType {
// InterpTargetIsCorrectType: NiPSysEmitterCtlr, virtual function slot 63 (TargetIsRequiredType): the base
// check must pass, and the target particle system must have a modifier with this
// controller's modifier name that is an NiPSysEmitter.

struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

extern NiRTTI NiPSysEmitter_ms_RTTI;

class PSysModifier
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    unsigned char pad08[0x8];
    void* name;
};

struct ModifierListNode
{
    ModifierListNode* next;
    ModifierListNode* prev;
    PSysModifier* element;
};

struct ParticleSystemTarget
{
    unsigned char pad000[0x170];
    ModifierListNode* modifiersHead;
};

class NiPSysEmitterCtlr
{
public:
    bool InterpTargetIsCorrectType(ParticleSystemTarget* a_target);
    bool NiPSysModifierCtlr_InterpTargetIsCorrectType(ParticleSystemTarget* a_target);

    unsigned char pad00[0x50];
    void* modifierName;
};

inline bool IsKindOfEmitter(const PSysModifier* a_object)
{
    if (!a_object) {
        return false;
    }
    for (const NiRTTI* rtti = a_object->GetRTTI(); rtti; rtti = rtti->baseRTTI) {
        if (rtti == &NiPSysEmitter_ms_RTTI) {
            return true;
        }
    }
    return false;
}

bool NiPSysEmitterCtlr::InterpTargetIsCorrectType(ParticleSystemTarget* pkTarget)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(pkTarget)) {
        return false;
    }
    for (ModifierListNode* node = pkTarget->modifiersHead; node; ) {
        PSysModifier* const* element = &node->element;
        node = node->next;
        PSysModifier* modifier = *element;
        if (modifier && modifier->name == modifierName) {
            const NiRTTI* rtti = modifier->GetRTTI();
            if (!rtti) {
                return false;
            }
            do {
                if (rtti == &NiPSysEmitter_ms_RTTI) {
                    return true;
                }
                rtti = rtti->baseRTTI;
            } while (rtti);
            return false;
        }
    }
    return false;
}
}   // namespace ns_NiPSysEmitterCtlr_InterpTargetIsCorrectType

// @f4 0x141c5e420  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:679
namespace ns_NiPSysEmitterCtlr_TargetIsRequiredType {
// src: PC_PDB_2019 0x141c5e420
// NiPSysEmitterCtlr::TargetIsRequiredType (Gamebryo/CoreLibs/NiParticle/NiPSysEmitterCtlr.cpp): the target must be
// a particle system whose modifier of this controller's name is an emitter.


extern const NiRTTI NiPSysEmitter_ms_RTTI;   // NiPSysEmitter::ms_RTTI

// src: Gamebryo (NiFixedString: a pooled string handle, equal when the handles are)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& akString) const { return m_kHandle == akString.m_kHandle; }

    const char* m_kHandle;
};

// src: Gamebryo (NiObject: GetRTTI is virtual slot 2)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->m_pkBaseRTTI;
        }
        return false;
    }

    unsigned int m_uiRefCount;   // 08
};

// src: Gamebryo (NiPSysModifier, reduced)
class NiPSysModifier : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;   // 10
};

typedef void* NiTListIterator;

// src: Gamebryo (NiTPointerList<T>, reduced: the walk)
template <class T>
class NiTPointerList
{
public:
    struct NiTListItem
    {
        NiTListItem* m_pkNext;   // 00
        NiTListItem* m_pkPrev;   // 08
        T m_element;             // 10
    };

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem*)kPos)->m_element;
        kPos = ((NiTListItem*)kPos)->m_pkNext;
        return element;
    }

    NiTListItem* m_pkHead;   // 00
};

// src: Gamebryo (NiParticleSystem, reduced)
class NiParticleSystem
{
public:
    NiPSysModifier* GetModifierByName(const BSFixedString& kName) const
    {
        NiTListIterator kIter = m_kModifierList.GetHeadPos();
        while (kIter)
        {
            NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
            if (pkModifier && pkModifier->GetName() == kName)
                return pkModifier;
        }
        return 0;
    }

    char m_pad00[0x170];
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 170
};

// src: Gamebryo (NiTimeController, reduced)
class NiTimeController : public NiObject
{
public:
    char m_pad10[0x38 - 0x10];
    NiObject* m_pkTarget;   // 38
};

// src: Gamebryo (NiSingleInterpController)
class NiSingleInterpController : public NiTimeController
{
protected:
    virtual bool TargetIsRequiredType() const;
};

// src: Gamebryo (NiPSysModifierCtlr, reduced)
class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    char m_pad40[0x50 - 0x40];
    BSFixedString m_kModifierName;   // 50
};

// src: PC_PDB_2019 (NiPSysEmitterCtlr)
class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
protected:
    virtual bool TargetIsRequiredType() const;
};

bool NiPSysEmitterCtlr::TargetIsRequiredType() const
{
    if (!NiPSysModifierCtlr::TargetIsRequiredType())
        return false;

    NiPSysModifier* pkModifier = ((NiParticleSystem*)m_pkTarget)->GetModifierByName(m_kModifierName);
    if (!pkModifier)
        return false;
    return pkModifier->IsKindOf(&NiPSysEmitter_ms_RTTI);
}
}   // namespace ns_NiPSysEmitterCtlr_TargetIsRequiredType

// @f4 0x141c5e7a0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:867
class NiPSysEmitterCtlr;

void NiPSysEmitterCtlr_SetTargetData(NiPSysEmitterCtlr*)
{
}

// @f4 0x141c5e7b0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:911
void NiPSysEmitterCtlr_CreateObject();

void CreateNS_NiPSysEmitterCtlr_Create(void)
{
    NiPSysEmitterCtlr_CreateObject();
    return;
}

// @f4 0x141c5e7c0  gamebryo/corelibs/nimain/nismartpointer.h:106
struct RefObj { void* vt; volatile long refCount; };
struct RefCountedPtr { RefObj* p; RefCountedPtr(RefObj* o); };
RefCountedPtr::RefCountedPtr(RefObj* o) : p(o) { if (p) _InterlockedIncrement(&p->refCount); }

// @f4 0x141c5e7e0  gamebryo/corelibs/nimain/nismartpointer.h:119
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_NiPSysEmitterCtlrData_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}

// @f4 0x141c5e800
namespace ns_NiPSysEmitterCtlr_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct NiPSysEmitterCtlr
{
	char pad00[0x60];
	NiRefObject* m_spEmitterActiveInterpolator;
};
void NiPSysModifierCtlr_dtor(NiPSysEmitterCtlr* apThis);

void NiPSysEmitterCtlr_dtor(NiPSysEmitterCtlr* apThis)
{
	if (NiRefObject* p60 = apThis->m_spEmitterActiveInterpolator)
	{
		if (_InterlockedDecrement(&p60->m_uiRefCount) == 0)
			p60->DeleteThis();
	}
	NiPSysModifierCtlr_dtor(apThis);
}
}   // namespace ns_NiPSysEmitterCtlr_dtor

// @f4 0x141c5e850
namespace ns_NiPSysEmitterCtlr_scalar_deleting_dtor {
// The pointee holds its vtable pointer at +0 and an atomic refcount at +8; when
// the count reaches zero the slot-1 virtual (destructor) is called.  src: reasoned
class NiInterpolator {
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;   // +0x08
};

// Stand-in owner of NiPSysEmitterCtlr_scalar_deleting_dtor.  src: reasoned (staging file, no RTTI for it yet)
class NiPSysEmitterCtlr {
public:
    uint8_t          unknown_00[0x60];
    NiInterpolator* m_spEmitterActiveInterpolator;   // +0x60, refcounted pointer

    NiPSysEmitterCtlr* NiPSysEmitterCtlr_scalar_deleting_dtor(unsigned int a2);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from the call sites.
extern void NiPSysModifierCtlr_dtor(NiPSysEmitterCtlr* holder);
extern void MemoryManager_UpdateInitState(unsigned char* lock, int* state);
extern void MemoryManager_Deallocate(unsigned char* lock, void* holder, void* arg);
extern unsigned char MemoryManager_Instance_cbuffer;   // registry lock
extern int MemoryManager_Instance_uiinitFence;             // registry lock state

NiPSysEmitterCtlr* NiPSysEmitterCtlr::NiPSysEmitterCtlr_scalar_deleting_dtor(unsigned int a2)
{
    NiInterpolator* entry = m_spEmitterActiveInterpolator;
    if (entry != nullptr) {
        if (_InterlockedDecrement(&entry->refCount) == 0) {
            entry->DeleteThis();
        }
    }
    NiPSysModifierCtlr_dtor(this);
    if ((a2 & 1u) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, nullptr);
    }
    return this;
}
}   // namespace ns_NiPSysEmitterCtlr_scalar_deleting_dtor

// @f4 0x141c5e8d0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.inl:22
namespace ns_NiPSysEmitterCtlr_GetBirthRateInterpolator {
struct NiRTTI {
    const char* m_name;
    const NiRTTI* m_base;

    bool IsKindOf(const NiRTTI* type) const {
        for (const NiRTTI* current = this; current; current = current->m_base) {
            if (current == type)
                return true;
        }
        return false;
    }
};

extern const NiRTTI NiFloatInterpolator_ms_RTTI; // NiFloatInterpolator RTTI.
extern const NiRTTI NiBlendFloatInterpolator_ms_RTTI; // NiBlendFloatInterpolator RTTI.
extern const unsigned char NiBlendInterpolator_INVALID_INDEX; // Invalid blend index.

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* type) const { return GetRTTI()->IsKindOf(type); }
};


class NiInterpolator : public NiObject {
    float m_fLastTime;
};

class NiKeyBasedInterpolator : public NiInterpolator {};
class NiFloatInterpolator : public NiKeyBasedInterpolator {};

class NiBlendInterpolator : public NiInterpolator {
public:
    unsigned char GetHighestWeightedIndex() const;

    NiInterpolator* GetInterpolator(unsigned char index) const {
        if (m_ucInterpCount == 1 && index == m_ucSingleIdx)
            return m_spSingleInterpolator;
        return m_pkInterpArray[index].m_spInterpolator;
    }

private:
    struct InterpArrayItem {
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        unsigned char m_ucPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    unsigned char m_ucFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    InterpArrayItem* m_pkInterpArray;
    NiPointer<NiInterpolator> m_spSingleInterpolator;
};

class NiBlendFloatInterpolator : public NiBlendInterpolator {};

class NiTimeController : public NiObject {
    unsigned short m_flags;
    float m_frequency, m_phase, m_lowKeyTime, m_highKeyTime;
    float m_startTime, m_lastTime, m_weightedLastTime, m_scaledTime;
    NiObjectNET* m_target;
    NiPointer<NiTimeController> m_next;
};

class NiInterpController : public NiTimeController {};
class NiSingleInterpController : public NiInterpController {
protected:
    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiPSysModifierCtlr : public NiSingleInterpController {
    BSFixedString m_kModifierName;
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
public:
    NiFloatInterpolator* GetBirthRateInterpolator() const;
};

template <class T>
T* NiDynamicCast(const NiRTTI* type, NiObject* object) {
    if (!object)
        return nullptr;
    return object->IsKindOf(type) ? static_cast<T*>(object) : nullptr;
}

// src: PC_PDB_2019 0x141c5e8d0
NiFloatInterpolator* NiPSysEmitterCtlr::GetBirthRateInterpolator() const {
    static_assert(sizeof(NiTimeController) == 0x48, "NiTimeController layout");
    NiFloatInterpolator* interpolator = NiDynamicCast<NiFloatInterpolator>(&NiFloatInterpolator_ms_RTTI, m_spInterpolator);
    if (interpolator)
        return interpolator;

    NiBlendFloatInterpolator* blend = NiDynamicCast<NiBlendFloatInterpolator>(&NiBlendFloatInterpolator_ms_RTTI, m_spInterpolator);
    if (blend) {
        const unsigned char index = blend->GetHighestWeightedIndex();
        if (index != NiBlendInterpolator_INVALID_INDEX)
            return static_cast<NiFloatInterpolator*>(blend->GetInterpolator(index));
    }
    return nullptr;
}
}   // namespace ns_NiPSysEmitterCtlr_GetBirthRateInterpolator

// @f4 0x141c5ea00  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.inl:47
namespace ns_NiPSysEmitterCtlr_GetEmitterActiveInterpolator {
// src: reasoned name
struct TypeNode
{
    void* m_pName;      // 0x00
    TypeNode* m_pParent;  // 0x08
};

extern "C" TypeNode NiBlendBoolInterpolator_ms_RTTI;
extern "C" unsigned char NiBlendInterpolator_INVALID_INDEX;

// src: reasoned name
struct NiInterpolator
{
    virtual void Slot00();
    virtual void DeleteThis();
    virtual TypeNode* GetType();  // slot 2
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2a();
    virtual void Slot2b();
    virtual void Slot2c();
    virtual void Slot2d();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void GuaranteeTimeRange();
    virtual void GetSequenceInterpolator();
    virtual void ResolveDependencies();
    virtual void SetUpDependencies();
    virtual void AlwaysUpdate();
    virtual void* Lookup();  // slot 58
};

// src: reasoned name
struct Table
{
    uint8_t m_auGap000[0x18];
    uint8_t m_bMode;    // 0x18 gap follows
    uint8_t m_bPad19;
    uint8_t m_bKind;    // 0x1a
    uint8_t m_bIndex;   // 0x1b
    uint8_t m_auGap01c[4];
    void* m_pEntries;   // 0x20
    void* m_pDefault;   // 0x28
};

// src: reasoned name
struct NiPSysEmitterCtlr
{
    uint8_t m_auGap000[0x60];
    NiInterpolator* m_spEmitterActiveInterpolator;  // 0x60
    void* GetEmitterActiveInterpolator();
};

unsigned char NiBlendInterpolator_GetHighestWeightedIndex(void* table);

static bool DerivesFromTable(TypeNode* type)
{
    for (; type; type = type->m_pParent)
    {
        if (type == &NiBlendBoolInterpolator_ms_RTTI)
            return true;
    }
    return false;
}

static Table* AsTable(NiInterpolator* object)
{
    bool isTable = DerivesFromTable(object->GetType());
    return isTable ? (Table*)object : nullptr;
}

// src: reasoned name
void* NiPSysEmitterCtlr::GetEmitterActiveInterpolator()
{
    void* result = m_spEmitterActiveInterpolator->Lookup();
    if (result)
        return result;

    NiInterpolator* target = m_spEmitterActiveInterpolator;
    if (target)
    {
        Table* table = AsTable(target);
        if (table)
        {
            unsigned char key = NiBlendInterpolator_GetHighestWeightedIndex(table);
            if (key != NiBlendInterpolator_INVALID_INDEX)
            {
                if (table->m_bKind == 1 && key == table->m_bIndex)
                    return table->m_pDefault;
                return *(void**)((char*)table->m_pEntries + ((unsigned __int64)key << 5));
            }
        }
    }
    return nullptr;
}
}   // namespace ns_NiPSysEmitterCtlr_GetEmitterActiveInterpolator

// @f4 0x141c5eb20  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.h:32
namespace ns_NiPSysEmitterCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterCtlr_ms_RTTI;

class NiPSysEmitterCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterCtlr::GetRTTI() const
{
    return &NiPSysEmitterCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterCtlr_GetRTTI

// @f4 0x141c5eb30  gamebryo/corelibs/nianimation/NiBlendInterpolator.inl:163
float NiBlendInterpolator_GetTime(uint64_t self, uint64_t ucIndex)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x1a);
    if (!(value1 != 1)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0x1b);
        if (!(static_cast<uint8_t>(ucIndex) != value2)) {
            const float value3 = *reinterpret_cast<const float*>(self + 0x34);
            return value3;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x20);
        const float value4 = *reinterpret_cast<const float*>((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(ucIndex))) << 5) + value3 + 0x18);
        return value4;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    const float value3 = *reinterpret_cast<const float*>((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(ucIndex))) << 5) + value2 + 0x18);
    return value3;
}

// @f4 0x141c5eb90  gamebryo/corelibs/niparticle/NiParticleSystem.h:129
namespace ns_NiParticleSystem_QEmitScale {
// NiParticleSystem_QEmitScale: returns the float at +0x194.
// src: reasoned (name unknown)
struct NiParticleSystem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint64_t unk158;  // 158
    uint64_t m_spModelData;  // 160
    uint64_t unk168;  // 168
    uint64_t m_kModifierList_m_pkHead;  // 170
    uint64_t m_kModifierList_m_pkTail;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint32_t fLODSizeScale;  // 190
    float    fEmitScale;  // 194

    float NiParticleSystem_QEmitScale();
};

float NiParticleSystem::NiParticleSystem_QEmitScale()
{
    return fEmitScale;
}
}   // namespace ns_NiParticleSystem_QEmitScale

// @f4 0x141c5eba0  gamebryo/corelibs/niparticle/NiParticleSystem.h:115
namespace ns_NiParticleSystem_QLODEmitScale {
// NiParticleSystem_QLODEmitScale: returns the float at +0x188.
// src: reasoned (name unknown)
struct NiParticleSystem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint64_t unk158;  // 158
    uint64_t m_spModelData;  // 160
    uint64_t unk168;  // 168
    uint64_t m_kModifierList_m_pkHead;  // 170
    uint64_t m_kModifierList_m_pkTail;  // 178
    uint64_t unk180;  // 180
    float    fLODEmitScale;  // 188

    float NiParticleSystem_QLODEmitScale();
};

float NiParticleSystem::NiParticleSystem_QLODEmitScale()
{
    return fLODEmitScale;
}
}   // namespace ns_NiParticleSystem_QLODEmitScale

// @f4 0x141c5ebb0  gamebryo/corelibs/niparticle/NiParticleSystem.h:120
namespace ns_NiParticleSystem_QLODLastEmitScale {
// NiParticleSystem_QLODLastEmitScale: returns the float at +0x18C.
// src: reasoned (name unknown)
struct NiParticleSystem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint64_t unk158;  // 158
    uint64_t m_spModelData;  // 160
    uint64_t unk168;  // 168
    uint64_t m_kModifierList_m_pkHead;  // 170
    uint64_t m_kModifierList_m_pkTail;  // 178
    uint64_t unk180;  // 180
    uint32_t fLODEmitScale;  // 188
    float    fLODLastEmitScale;  // 18C

    float NiParticleSystem_QLODLastEmitScale();
};

float NiParticleSystem::NiParticleSystem_QLODLastEmitScale()
{
    return fLODLastEmitScale;
}
}   // namespace ns_NiParticleSystem_QLODLastEmitScale

// @f4 0x141c5ebc0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.h:71
extern unsigned short NiPSysEmitterCtlr_sLimitParticlesS;

// Returns the global 16-bit setting value.
unsigned short NiPSysEmitterCtlr_QLimitParticles()
{
    return NiPSysEmitterCtlr_sLimitParticlesS;
}

// @f4 0x141c5ebd0  gamebryo/corelibs/nimain/nismartpointer.h:82
// NiPointer_NiPSysEmitterCtlrData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiPSysEmitterCtlrData {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiPSysEmitterCtlrData_Release(NiPSysEmitterCtlrData* a_object);
};

void Object::NiPointer_NiPSysEmitterCtlrData_Release(NiPSysEmitterCtlrData* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->DeleteThis();
    }
}

// @f4 0x141c5ebf0  gamebryo/corelibs/nianimation/NiBoolInterpolator.inl:42
namespace ns_NiBoolInterpolator_ReplaceKeys {
struct NiBoolInterpolator;
struct Object2;
struct NiBoolData;

struct NiBoolInterpolator
{
    uint8_t pad0[0x20];
    NiBoolData* m_spBoolData; // +0x20
    int m_uiLastIdx; // +0x28
    void ReplaceKeys(NiBoolKey* apArg2, int apArg3, unsigned int apArg4);
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct NiBoolData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiBoolData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, int, int);
void* NiObject_ctor(Object2*);
void* NiBoolData_ReplaceAnim(void*, void*, int, int);

void NiBoolInterpolator::ReplaceKeys(NiBoolKey* pkKeys, int eType, unsigned int uiNumKeys)
{
    if (uiNumKeys != 0)
    {
        if (m_spBoolData == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, eType, uiNumKeys);
            }
            Object2* result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
            Object2* value5;
            if (result2 != 0)
            {
                NiObject_ctor(result2);
                result2->m10 = 0;
                result2->m0 = NiBoolData_vftable;
                result2->m18 = 0;
                result2->m20 = 0;
                result2->m24 = 0;
                value5 = result2;
            }
            else
            {
                value5 = 0;
            }
            if (m_spBoolData != (void*)value5)
            {
                NiBoolData* value7 = m_spBoolData;
                if (value5 != 0)
                {
                    void* value6 = m_spBoolData;
                    _InterlockedIncrement((long*)&value5->m8);
                    value7 = (NiBoolData*)value6;
                }
                m_spBoolData = (NiBoolData*)value5;
                if (value7 != 0)
                {
                    if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
                    {
                        value7->DeleteThis();
                    }
                }
            }
        }
        NiBoolData_ReplaceAnim(m_spBoolData, pkKeys, uiNumKeys, eType);
        m_uiLastIdx = 0;
        return;
    }
    if (m_spBoolData != 0)
    {
        NiBoolData_ReplaceAnim(m_spBoolData, 0, 0, NiAnimationKey::NOINTERP);
    }
}
}   // namespace ns_NiBoolInterpolator_ReplaceKeys

// @f4 0x141c5ed10  gamebryo/corelibs/nianimation/NiFloatInterpolator.inl:42
namespace ns_NiFloatInterpolator_ReplaceKeys {
struct NiFloatInterpolator;
struct Object2;
struct NiFloatData;

struct NiFloatInterpolator
{
    uint8_t pad0[0x20];
    NiFloatData* m_spFloatData; // +0x20
    int m_uiLastIdx; // +0x28
    void ReplaceKeys(NiFloatKey* apArg2, unsigned int apArg3, int apArg4);
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct NiFloatData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiFloatData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, int, int);
void* NiObject_ctor(Object2*);
void* NiFloatData_ReplaceAnim(void*, void*, int, int);

void NiFloatInterpolator::ReplaceKeys(NiFloatKey* pkKeys, unsigned int apArg3, int eType)
{
    if (apArg3 != 0)
    {
        if (m_spFloatData == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, apArg3, eType);
            }
            Object2* result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
            Object2* value5;
            if (result2 != 0)
            {
                NiObject_ctor(result2);
                result2->m10 = 0;
                result2->m0 = NiFloatData_vftable;
                result2->m18 = 0;
                result2->m20 = 0;
                result2->m24 = 0;
                value5 = result2;
            }
            else
            {
                value5 = 0;
            }
            if (m_spFloatData != (void*)value5)
            {
                NiFloatData* value7 = m_spFloatData;
                if (value5 != 0)
                {
                    void* value6 = m_spFloatData;
                    _InterlockedIncrement((long*)&value5->m8);
                    value7 = (NiFloatData*)value6;
                }
                m_spFloatData = (NiFloatData*)value5;
                if (value7 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value7->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value7->DeleteThis();
                    }
                }
            }
        }
        NiFloatData_ReplaceAnim(m_spFloatData, pkKeys, apArg3, eType);
        m_uiLastIdx = 0;
        return;
    }
    if (m_spFloatData != 0)
    {
        NiFloatData_ReplaceAnim(m_spFloatData, 0, 0, NiAnimationKey::NOINTERP);
    }
}
}   // namespace ns_NiFloatInterpolator_ReplaceKeys

// @f4 0x142af24e0  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:28
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterCtlr type by name.  src: STRING "NiPSysEmitterCtlr"
void init_NiPSysEmitterCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterCtlr_ms_RTTI, "NiPSysEmitterCtlr", &NiPSysModifierCtlr_ms_RTTI);
}
