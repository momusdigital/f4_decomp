// Functions of bsmain/BSPSysMultiTargetEmitterCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiObject.h"
#include "NiPointer.h"
#include "fields/NiPSysEmitter.h"
#include "types/NiRTTI.h"
#include "NiObjectNET.h"
#include "types/NiTimeController.h"
#include "types/NiPSysModifier.h"
#include "types/BSMasterParticleSystem.h"

// @f4 0x141ce51e0  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:313
namespace ns_BSPSysMultiTargetEmitterCtlr_CopyMembers {
struct BSPSysMultiTargetEmitterCtlr;
struct Arg1;

struct BSPSysMultiTargetEmitterCtlr
{
	char pad00[0x88];
	unsigned short usMaxFullEmitters;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x88];
	unsigned short u88;
};

void NiPSysEmitterCtlr_CopyMembers();

void BSPSysMultiTargetEmitterCtlr::CopyMembers(Arg1* pDest)
{
	NiPSysEmitterCtlr_CopyMembers();
	unsigned short u882 = usMaxFullEmitters;
	pDest->u88 = (unsigned short)u882;
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_CopyMembers

// @f4 0x141ce5220  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:341
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

void* NiStream_ResolveLinkID(PairStream& stream);  // NiStream::ReadLinkID

// src: RTTI (.?AVBSPSysMultiTargetEmitterCtlr@@, a NiPSysEmitterCtlr); fields from this function
struct MultiTargetEmitterCtlrLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* masterLink;       // 80 (a link ID until links are resolved)
    uint16_t maxEmitters;   // 88
};

void NiPSysEmitterCtlr_LoadBinary(MultiTargetEmitterCtlrLoadView* controller, PairStream& stream);  // NiPSysEmitterCtlr::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSPSysMultiTargetEmitterCtlr) and RTTI. Loads
// the base controller, the emitter count (at least 1) and the link to its master particle system.
void LoadBinary(MultiTargetEmitterCtlrLoadView* controller, PairStream& stream)
{
    NiPSysEmitterCtlr_LoadBinary(controller, stream);
    PairLoadBinary(stream, controller->maxEmitters);
    if (controller->maxEmitters < 1) {
        controller->maxEmitters = 1;
    }
    controller->masterLink = NiStream_ResolveLinkID(stream);
}

// @f4 0x141ce52a0  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:355
void NiPSysEmitterCtlr_LinkObject();

void BSPSysMultiTargetEmitterCtlr_LinkObject(void)
{
    NiPSysEmitterCtlr_LinkObject();
    return;
}

// @f4 0x141ce52b0  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:361
unsigned char NiPSysEmitterCtlr_RegisterStreamables();

bool BSPSysMultiTargetEmitterCtlr_RegisterStreamables()
{
    unsigned char result = NiPSysEmitterCtlr_RegisterStreamables();
    return result != 0;
}

// @f4 0x141ce52d0  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:371
// BSPSysMultiTargetEmitterCtlr_SaveBinary: BSPSysMultiTargetEmitterCtlr virtual slot 30 (src: RTTI/owner).
// Types are minimal stand-ins with fields at their observed offsets.

void NiPSysEmitterCtlr_SaveBinary(void* a1, void* a2);

struct TgtCtlrArg {
    char pad0[0x80];
    void* field_80;
    char field_88[8];
};

struct EmitterNode {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual __int64 v6(void* p, int n) = 0;
    __int64 field_8;
};

struct MultiTargetCtlr {
    virtual void w0() = 0;
    virtual void w1() = 0;
    virtual void w2() = 0;
    virtual void w3() = 0;
    virtual void w4() = 0;
    virtual void w5() = 0;
    virtual void w6() = 0;
    virtual void w7() = 0;
    virtual void w8() = 0;
    virtual void w9() = 0;
    virtual void w10() = 0;
    virtual void w11(void* a) = 0;
    char pad[0x398];
    EmitterNode* field_3a0;
};

void BSPSysMultiTargetEmitterCtlr_SaveBinary(TgtCtlrArg* self, MultiTargetCtlr* kStream)
{
    NiPSysEmitterCtlr_SaveBinary(self, kStream);
    EmitterNode* node = kStream->field_3a0;
    __int64 r = node->v6(&self->field_88, 2);
    node->field_8 += r;
    kStream->w11(self->field_80);
}

// @f4 0x141ce5340  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:380
namespace ns_BSPSysMultiTargetEmitterCtlr_IsEqual {
// BSPSysMultiTargetEmitterCtlr_IsEqual: BSPSysMultiTargetEmitterCtlr, virtual function slot 31 (equality test). Equal
// when the base controller parts are equal and the target list and target count match.

class NiPSysEmitterCtlr
{
public:
    virtual void Unk_00();

    bool NiPSysEmitterCtlr_IsEqual(NiPSysEmitterCtlr* a_other);

    unsigned char pad08[0x78];
};

class BSMasterParticleSystem;
class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr
{
public:
    bool BSPSysMultiTargetEmitterCtlr_IsEqual(BSPSysMultiTargetEmitterCtlr* a_other);

    BSMasterParticleSystem* targets;
    unsigned short targetCount;
};

bool BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr_IsEqual(BSPSysMultiTargetEmitterCtlr* pkObject)
{
    if (NiPSysEmitterCtlr_IsEqual(pkObject) && targets == pkObject->targets && targetCount == pkObject->targetCount) {
        return true;
    }
    return false;
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_IsEqual

// @f4 0x141ce5460  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:34
namespace ns_BSPSysMultiTargetEmitterCtlr_ctor_char {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned __int64 u80;
	unsigned short u88;
};

extern void* BSPSysMultiTargetEmitterCtlr_vftable[];
void NiPSysEmitterCtlr_ctor_char();

Object* BSPSysMultiTargetEmitterCtlr_ctor_char(Object* apThis, void*, unsigned __int64 apMasterParticleSystem, unsigned short ausMaxFullEmitters)
{
	NiPSysEmitterCtlr_ctor_char();
	apThis->u80 = apMasterParticleSystem;
	apThis->pVtable = BSPSysMultiTargetEmitterCtlr_vftable;
	apThis->u88 = (unsigned short)((unsigned short)ausMaxFullEmitters);
	return apThis;
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_ctor_char

// @f4 0x141ce54b0  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:54
namespace ns_BSPSysMultiTargetEmitterCtlr_dtor {
struct ControllerDispatch;
struct NiInterpolator
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct BSPSysMultiTargetEmitterCtlr
{
    const ControllerDispatch* dispatch;
    uint32_t m_uiRefCount;
    uint32_t flags;
    float frequency;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    uint64_t timing[3];
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
    NiInterpolator* m_spInterpolator;
    const char* m_kModifierName;
    NiPSysModifier* m_pkModifier;
    NiInterpolator* m_spEmitterActiveInterpolator;
    float emissionRate;
    float lastUpdate;
    void* targetList;
    void* activeTarget;
    BSMasterParticleSystem* pMasterParticleSystem;
};

extern const ControllerDispatch BSPSysMultiTargetEmitterCtlr_vftable;
void NiPSysModifierCtlr_dtor(BSPSysMultiTargetEmitterCtlr* controller);

void BSPSysMultiTargetEmitterCtlr_dtor(BSPSysMultiTargetEmitterCtlr* controller)
{
    controller->dispatch = &BSPSysMultiTargetEmitterCtlr_vftable;
    controller->pMasterParticleSystem = 0;
    NiInterpolator* target = controller->m_spEmitterActiveInterpolator;
    if (target && !_InterlockedDecrement(&target->references))
    {
        target->DeleteThis();
    }
    return NiPSysModifierCtlr_dtor(controller);
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_dtor

// @f4 0x141ce5500  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:321
namespace ns_BSPSysMultiTargetEmitterCtlr_ProcessClone {
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};



class BSMasterParticleSystem;

// src: PC_PDB_2019 (class name)
class NiPSysEmitterCtlr : public NiObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk10[0x80 - 0x10];
    BSMasterParticleSystem* pMasterParticleSystem;
    unsigned short usMaxFullEmitters;
};

// src: PC_PDB_2019 0x141ce5500
void BSPSysMultiTargetEmitterCtlr::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterCtlr::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    kCloning.m_kCloneMap.GetAt(this, pkClone);
    BSPSysMultiTargetEmitterCtlr* pkDest = static_cast<BSPSysMultiTargetEmitterCtlr*>(pkClone);

    // The clone keeps the master system's clone; when the master was not cloned, pkClone still holds the controller.
    kCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(pMasterParticleSystem), pkClone);
    pkDest->pMasterParticleSystem = reinterpret_cast<BSMasterParticleSystem*>(pkClone);
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_ProcessClone

// @f4 0x141ce5800  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:44
namespace ns_BSPSysMultiTargetEmitterCtlr_ctor {
struct BSPSysMultiTargetEmitterCtlr
{
	void** pVtable;
	char pad08[0x78];
	unsigned __int64 pMasterParticleSystem;
	unsigned short usMaxFullEmitters;
};
extern void* BSPSysMultiTargetEmitterCtlr_vftable[];
void NiPSysEmitterCtlr_ctor(BSPSysMultiTargetEmitterCtlr* apThis);

BSPSysMultiTargetEmitterCtlr* BSPSysMultiTargetEmitterCtlr_ctor(BSPSysMultiTargetEmitterCtlr* apThis)
{
	NiPSysEmitterCtlr_ctor(apThis);
	apThis->pVtable = BSPSysMultiTargetEmitterCtlr_vftable;
	apThis->pMasterParticleSystem = 0;
	apThis->usMaxFullEmitters = 0;
	return apThis;
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_ctor

// @f4 0x141ce5af0  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:338
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysMultiTargetEmitterCtlr_CreateObject();

void CreateNS_BSPSysMultiTargetEmitterCtlr_Create(void)
{
    BSPSysMultiTargetEmitterCtlr_CreateObject();
    return;
}

// @f4 0x141ce5b00
namespace ns_BSPSysMultiTargetEmitterCtlr_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BSPSysMultiTargetEmitterCtlr
{
	void** pVtable;
	char pad08[0x58];
	NiRefObject* m_spEmitterActiveInterpolator;
	char pad68[0x18];
	unsigned __int64 pMasterParticleSystem;
};
extern void* BSPSysMultiTargetEmitterCtlr_vftable[];
void NiPSysModifierCtlr_dtor(BSPSysMultiTargetEmitterCtlr* apThis);

BSPSysMultiTargetEmitterCtlr* BSPSysMultiTargetEmitterCtlr_scalar_deleting_dtor(BSPSysMultiTargetEmitterCtlr* apThis, unsigned int auiFlags)
{
	apThis->pMasterParticleSystem = 0;
	apThis->pVtable = BSPSysMultiTargetEmitterCtlr_vftable;
	if (NiRefObject* p60 = apThis->m_spEmitterActiveInterpolator)
	{
		if (_InterlockedDecrement(&p60->m_uiRefCount) == 0)
			p60->DeleteThis();
	}
	NiPSysModifierCtlr_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_scalar_deleting_dtor

// @f4 0x141ce5ba0  bsmain/BSPSysMultiTargetEmitterCtlr.h:33
namespace ns_BSPSysMultiTargetEmitterCtlr_GetRTTI {
extern const NiRTTI BSPSysMultiTargetEmitterCtlr_ms_RTTI;

class BSPSysMultiTargetEmitterCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysMultiTargetEmitterCtlr::GetRTTI() const
{
    return &BSPSysMultiTargetEmitterCtlr_ms_RTTI;
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_GetRTTI

// @f4 0x141ce5bb0  gamebryo/corelibs/niparticle/NiPSysEmitter.inl:128
// movss xmm0, dword ptr [rcx + 0x6c]. // src: reasoned name

float NiPSysEmitter_GetScale(void* self, void* a2)
{
    return ((fields::NiPSysEmitter *)self)->m_fScale;
}

// @f4 0x141ce5bc0  gamebryo/corelibs/niparticle/NiPSysEmitter.inl:133
// movss dword ptr [rcx + 0x6c], xmm1. // src: reasoned name

void NiPSysEmitter_SetScale(void* self, float fScale)
{
    ((fields::NiPSysEmitter *)self)->m_fScale = fScale;
}

// @f4 0x142af5450  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:15
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysMultiTargetEmitterCtlr_ms_RTTI;
extern TypeInfo NiPSysEmitterCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysMultiTargetEmitterCtlr type by name.  src: STRING "BSPSysMultiTargetEmitterCtlr"
void init_BSPSysMultiTargetEmitterCtlr_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysMultiTargetEmitterCtlr_ms_RTTI, "BSPSysMultiTargetEmitterCtlr", &NiPSysEmitterCtlr_ms_RTTI);
}
