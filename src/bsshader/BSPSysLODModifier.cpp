// Functions of bsshader/BSPSysLODModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>
#include "types/NiRTTI.h"
#include "types/NiParticleSystem.h"
#include "types/BSPSysLODModifier.h"

// @f4 0x1428c7c10  bsshader/BSPSysLODModifier.cpp:100
namespace ns_BSPSysLODModifier_CopyMembers {
struct BSPSysLODModifier;
struct Arg1;

struct BSPSysLODModifier
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int fEndSizeScale;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

void NiPSysModifier_CopyMembers();

void BSPSysLODModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	pkDest->u30 = u30;
	pkDest->u34 = u34;
	pkDest->u38 = u38;
	unsigned int u3c2 = fEndSizeScale;
	pkDest->u3c = u3c2;
}
}   // namespace ns_BSPSysLODModifier_CopyMembers

// @f4 0x1428c7c50  bsshader/BSPSysLODModifier.cpp:114
namespace ns_BSPSysLODModifier_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSPSysLODModifier@@); the fields this function streams

void NiPSysModifier_LoadBinary(BSPSysLODModifier* object, NiStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSPSysLODModifier) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them, and sets the word at +0x18 to 1.
void LoadBinary(BSPSysLODModifier* object, NiStream& kStream)
{
    NiPSysModifier_LoadBinary(object, kStream);
    PairLoadBinary(kStream, object->fBeginLODDist);
    PairLoadBinary(kStream, object->fEndLODDist);
    PairLoadBinary(kStream, object->fEndEmitScale);
    PairLoadBinary(kStream, object->fEndSizeScale);
    object->m_uiOrder = 1;
}
}   // namespace ns_BSPSysLODModifier_LoadBinary

// @f4 0x1428c7d00  bsshader/BSPSysLODModifier.cpp:126
void NiPSysModifier_LinkObject();

void BSPSysLODModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x1428c7d10  bsshader/BSPSysLODModifier.cpp:131
void NiPSysModifier_RegisterStreamables();

void BSPSysLODModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x1428c7d20  bsshader/BSPSysLODModifier.cpp:136
namespace ns_BSPSysLODModifier_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSPSysLODModifier@@); the fields this function streams

void NiPSysModifier_SaveBinary(BSPSysLODModifier* object, NiStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSPSysLODModifier) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(BSPSysLODModifier* object, NiStream& kStream)
{
    NiPSysModifier_SaveBinary(object, kStream);
    PairSaveBinary(kStream, object->fBeginLODDist);
    PairSaveBinary(kStream, object->fEndLODDist);
    PairSaveBinary(kStream, object->fEndEmitScale);
    PairSaveBinary(kStream, object->fEndSizeScale);
}
}   // namespace ns_BSPSysLODModifier_SaveBinary

// @f4 0x1428c7f90  bsshader/BSPSysLODModifier.cpp:57
// Target: BSPSysLODModifier_Update (170 bytes)
struct R { char pad[0x108]; unsigned __int64 flags; char pad2[0x1b8 - 0x110]; float value; };
struct Q { char pad[0x48]; R* r; };
struct P { char pad[0x138]; Q* q; char pad2[0x188 - 0x140]; float cur; float prev; float other; };
struct Obj { char pad[0x20]; P* p; char pad2[0x30 - 0x28]; float lo; float hi; float b; float a; };

bool BSPSysLODModifier_Update(Obj* self)
{
    P* p = self->p;
    Q* q = p->q;
    if (q) {
        R* r = q->r;
        float a = 1.0f;
        float b = 1.0f;
        if (!(bool)((r->flags >> 15) & 1) && r->value > self->lo) {
            float v = r->value;
            if (v > self->hi) {
                b = self->b;
                a = self->a;
            } else {
                float t = (v - self->lo) / (self->hi - self->lo);
                b = (self->b - 1.0f) * t + 1.0f;
                a = (self->a - 1.0f) * t + 1.0f;
            }
        }
        p->prev = p->cur;
        p->cur = b;
        self->p->other = a;
    }
    return true;
}

// @f4 0x1428c8040  bsshader/BSPSysLODModifier.cpp:45
namespace ns_BSPSysLODModifier_ctor {
struct BSPSysLODModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned int fBeginLODDist;
	unsigned int fEndLODDist;
	unsigned int fEndEmitScale;
	unsigned int fEndSizeScale;
};
extern void* BSPSysLODModifier_vftable[];
void NiPSysModifier_ctor(BSPSysLODModifier* apThis);

BSPSysLODModifier* BSPSysLODModifier_ctor(BSPSysLODModifier* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = BSPSysLODModifier_vftable;
	apThis->fBeginLODDist = 0x3f800000;
	apThis->fEndLODDist = 0x3f800000;
	apThis->fEndEmitScale = 0x3f800000;
	apThis->fEndSizeScale = 0x3f800000;
	return apThis;
}
}   // namespace ns_BSPSysLODModifier_ctor

// @f4 0x1428c8090  bsshader/BSPSysLODModifier.cpp:111
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysLODModifier_CreateObject();

void CreateNS_BSPSysLODModifier_Create(void)
{
    BSPSysLODModifier_CreateObject();
    return;
}

// @f4 0x1428c80b0
struct MemoryManager;
class NiPSysModifier;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void NiPSysModifier_dtor(NiPSysModifier* modifier);

NiPSysModifier* BSPSysLODModifier_scalar_deleting_dtor(NiPSysModifier* modifier, uint32_t flags)
{
    NiPSysModifier_dtor(modifier);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, modifier, false);
    }
    return modifier;
}

// @f4 0x1428c8110  bsshader/BSPSysLODModifier.h:30
namespace ns_BSPSysLODModifier_GetRTTI {
extern const NiRTTI BSPSysLODModifier_ms_RTTI;

class BSPSysLODModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysLODModifier::GetRTTI() const
{
    return &BSPSysLODModifier_ms_RTTI;
}
}   // namespace ns_BSPSysLODModifier_GetRTTI

// @f4 0x1428c8120  gamebryo/corelibs/niparticle/NiParticleSystem.h:100
// A float kept in a one-member struct.
struct NiParticleSystem_SetLODEmitScale_Value
{
    float value;
};

// Reasoned: sets the value at 0x188, keeping the old one at 0x18c.
struct NiParticleSystem_SetLODEmitScale_Object
{
    void NiParticleSystem_SetLODEmitScale(float value);

    uint8_t unk000[0x188];
    NiParticleSystem_SetLODEmitScale_Value current;  // 0x188
    NiParticleSystem_SetLODEmitScale_Value previous; // 0x18c
};

void NiParticleSystem_SetLODEmitScale_Object::NiParticleSystem_SetLODEmitScale(float value)
{
    NiParticleSystem_SetLODEmitScale_Value old = current;
    current.value = value;
    previous = old;
}

// @f4 0x1428c8140  gamebryo/corelibs/niparticle/NiParticleSystem.h:106
void NiParticleSystem_SetLODSizeScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x190) = value;
}

// @f4 0x142b4fc60  bsshader/BSPSysLODModifier.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysLODModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysLODModifier type by name.  src: STRING "BSPSysLODModifier"
void init_BSPSysLODModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysLODModifier_ms_RTTI, "BSPSysLODModifier", &NiPSysModifier_ms_RTTI);
}
