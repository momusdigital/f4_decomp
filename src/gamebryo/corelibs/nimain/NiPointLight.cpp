// Functions of gamebryo/corelibs/nimain/NiPointLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141ba84d0  gamebryo/corelibs/nimain/NiPointLight.cpp:38
namespace ns_NiPointLight_CopyMembers {
extern "C" void NiLight_CopyMembers(void* self, void* other);

struct NiPointLight {
    uint8_t unk00[0x170];
    uint32_t m_fAtten0;
    uint32_t m_fAtten1;
    uint32_t m_fAtten2;
};

extern "C" void NiPointLight_CopyMembers(NiPointLight* self, NiPointLight* pDest)
{
    NiLight_CopyMembers(self, pDest);
    pDest->m_fAtten0 = self->m_fAtten0;
    pDest->m_fAtten1 = self->m_fAtten1;
    pDest->m_fAtten2 = self->m_fAtten2;
}
}   // namespace ns_NiPointLight_CopyMembers

// @f4 0x141ba8520  gamebryo/corelibs/nimain/NiPointLight.cpp:57
namespace ns_NiPointLight_LoadBinary {
// The scene-side accumulator stored in the lighting context at +0x398.  src: RTTI (vtable, count at +0x08)
struct NiBinaryStream
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Seek() = 0;
    virtual void GetPosition() = 0;
    virtual void GetBufferInfo() = 0;
    virtual uint64_t Add(const void* value, uint32_t byteSize) = 0;

    uint64_t m_uiAbsoluteCurrentPos;                                  // +0x08
};

// The point-light object; only the three trailing parameters are needed here.  src: RTTI
struct NiPointLight
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t m_pvRendererData;
    uint64_t unk168;
    uint32_t m_fAtten0;
    uint32_t m_fAtten1;
    uint32_t m_fAtten2;
};

// The lighting context passed by the caller.  src: reasoned name (member at +0x398)
struct NiStream
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t m_kGroups_ExtendedBuffer_Core_Buffer;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t m_pkSearchPath;
    uint64_t unk318;
    uint64_t m_kObjects_m_pBase;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t m_kObjectSizes_m_pBase;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t m_kTopObjects_m_pBase;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t m_kFixedStrings_m_pBase;
    uint64_t unk388;
    uint64_t unk390;
    NiBinaryStream* m_pkIstr;                       // +0x398
};

extern "C" void NiLight_LoadBinary(NiPointLight* light, NiStream* context);

// Appends the point light's parameters to the scene accumulator.  src: reasoned name (NiPointLight vtable slot 27)
void NiPointLight_AppendParameters(NiPointLight* self, NiStream* stream)
{
    NiLight_LoadBinary(self, stream);
    {
        NiBinaryStream* collector = stream->m_pkIstr;
        collector->m_uiAbsoluteCurrentPos += collector->Add(&self->m_fAtten0, 4);
    }
    {
        NiBinaryStream* collector = stream->m_pkIstr;
        collector->m_uiAbsoluteCurrentPos += collector->Add(&self->m_fAtten1, 4);
    }
    {
        NiBinaryStream* collector = stream->m_pkIstr;
        collector->m_uiAbsoluteCurrentPos += collector->Add(&self->m_fAtten2, 4);
    }
}
}   // namespace ns_NiPointLight_LoadBinary

// @f4 0x141ba85c0  gamebryo/corelibs/nimain/NiPointLight.cpp:66
void NiLight_LinkObject();

void NiPointLight_LinkObject(void)
{
    NiLight_LinkObject();
    return;
}

// @f4 0x141ba85d0  gamebryo/corelibs/nimain/NiPointLight.cpp:74
void NiLight_RegisterStreamables();

void NiPointLight_RegisterStreamables(void)
{
    NiLight_RegisterStreamables();
    return;
}

// @f4 0x141ba85e0  gamebryo/corelibs/nimain/NiPointLight.cpp:82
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

// src: RTTI (.?AVNiPointLight@@); the fields this function streams
struct NiPointLightStreamView {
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
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    uint32_t value170;  // 170
    uint32_t value174;  // 174
    uint32_t value178;  // 178
};

void NiLight_SaveBinary(NiPointLightStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPointLight) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(NiPointLightStreamView* object, PairStream& stream)
{
    NiLight_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value170);
    PairSaveBinary(stream, object->value174);
    PairSaveBinary(stream, object->value178);
}

// @f4 0x141ba86f0  gamebryo/corelibs/nimain/NiPointLight.cpp:54
namespace ns_NiPointLight_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size, uint32_t alignment) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, alignment, true);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class NiLight_ctor_ {
public:
    NiLight_ctor_() throw();
    virtual void Unk00();
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
};

class NiPointLight : public NiLight_ctor_ {
public:
    static void* operator new(size_t size) { return HeapAllocate(size, 0x10); }
    static void operator delete(void*) {}
    NiPointLight() : m_fAtten0(0), m_fAtten1(1.0f), m_fAtten2(2.0f) {}
    virtual ~NiPointLight() {}
    float m_fAtten0;
    float m_fAtten1;
    float m_fAtten2;
    uint32_t unk17c;
    void* unk180;
    void* unk188;
};

NiPointLight* NiPointLight_CreateObject()
{
    ContextSave context(0x3b);
    NiPointLight* result = new NiPointLight();
    context.Restore();
    return result;
}
}   // namespace ns_NiPointLight_CreateObject

// @f4 0x141ba87c0  gamebryo/corelibs/nimain/NiPointLight.cpp:26
namespace ns_NiPointLight_ctor {
struct NiPointLight
{
	void** pVtable;
	char pad08[0x168];
	unsigned int m_fAtten0;
	unsigned int m_fAtten1;
	unsigned int m_fAtten2;
};
extern void* NiPointLight_vftable[];
void NiLight_ctor(NiPointLight* apThis);

NiPointLight* NiPointLight_ctor(NiPointLight* apThis)
{
	NiLight_ctor(apThis);
	apThis->pVtable = NiPointLight_vftable;
	apThis->m_fAtten0 = 0;
	apThis->m_fAtten1 = 0x3f800000;
	apThis->m_fAtten2 = 0x40000000;
	return apThis;
}
}   // namespace ns_NiPointLight_ctor

// @f4 0x141ba8830
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiLight_dtor(void*, int);

void* NiPointLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141ba8890  gamebryo/corelibs/nimain/NiPointLight.h:30
namespace ns_NiPointLight_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPointLight_ms_RTTI;

class NiPointLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPointLight::GetRTTI() const
{
    return &NiPointLight_ms_RTTI;
}
}   // namespace ns_NiPointLight_GetRTTI

// @f4 0x142aeee20  gamebryo/corelibs/nimain/NiPointLight.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPointLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPointLight type by name.  src: STRING "NiPointLight"
void init_NiPointLight_ms_RTTI()
{
    NiRTTI_ctor(&NiPointLight_ms_RTTI, "NiPointLight", &NiLight_ms_RTTI);
}
