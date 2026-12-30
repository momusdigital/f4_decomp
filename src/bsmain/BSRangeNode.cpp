// Functions of bsmain/BSRangeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include "types/NiCamera.h"
#include "types/NiCollisionObject.h"
#include "types/NiRTTI.h"
#include "types/NiExtraDataContainer.h"
#include "types/BSRangeNode.h"
#include "types/NiStream.h"

// @f4 0x141cbfcc0  bsmain/BSRangeNode.cpp:66
namespace ns_BSRangeNode_CreateClone {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiCloningProcess;

// Stand-in for the BSRangeNode base class (constructor BSNiNode_ctor, copy helper BSNiNode_CopyMembers).
class BSRangeNodeBase_BSNiNode_ctor
{
public:
    BSRangeNodeBase_BSNiNode_ctor() throw();
    virtual ~BSRangeNodeBase_BSNiNode_ctor() throw();

    void BSNiNode_CopyMembers(BSRangeNodeBase_BSNiNode_ctor* clone, NiCloningProcess* process) throw();

    char pad08[0x140 - 0x8];
};

// src: RTTI (vtable ??_7BSRangeNode@@6B@)
class BSRangeNode : public BSRangeNodeBase_BSNiNode_ctor
{
public:
    BSRangeNode() throw() : value(0xff000001) {}
    virtual ~BSRangeNode() throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0x10, true);
    }
    static void operator delete(void* memory);

    void BSRangeNode_SetCurrent(uint32_t flag) throw();

    BSRangeNode* CreateClone(NiCloningProcess& process);

    uint32_t value;     // 0x140 (bytes 0x141..0x143 are flags)
    char pad144[0x150 - 0x144];
};

BSRangeNode* BSRangeNode::CreateClone(NiCloningProcess& arCloneData)
{
    BSRangeNode* clone = new BSRangeNode();
    BSNiNode_CopyMembers(clone, &arCloneData);
    ((uint8_t*)clone)[0x142] = ((uint8_t*)this)[0x142];
    ((uint8_t*)clone)[0x143] = ((uint8_t*)this)[0x143];
    clone->BSRangeNode_SetCurrent(((uint8_t*)this)[0x141]);
    return clone;
}
}   // namespace ns_BSRangeNode_CreateClone

// @f4 0x141cbfd90  bsmain/BSRangeNode.cpp:78
extern "C" void BSNiNode_CopyMembers(void* self);
extern "C" void BSRangeNode_SetCurrent(void* self, uint8_t value);

extern "C" void BSRangeNode_CopyMembers(void* self, void* other)
{
    uint8_t* src = reinterpret_cast<uint8_t*>(self);
    uint8_t* dst = reinterpret_cast<uint8_t*>(other);
    BSNiNode_CopyMembers(self);
    dst[0x142] = src[0x142];
    dst[0x143] = src[0x143];
    uint8_t value = src[0x141];
    BSRangeNode_SetCurrent(other, value);
}

// @f4 0x141cbfde0  bsmain/BSRangeNode.cpp:95
namespace ns_BSRangeNode_LoadBinary {
uint64_t NiNode_LoadBinary();
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_86 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
uint64_t BSRangeNode_SetCurrent(uint64_t, uint32_t);

uint64_t BSRangeNode_LoadBinary(BSRangeNode* self, NiStream* arStream)
{
    uint8_t outputValue1;
    NiNode_LoadBinary();
    const uint64_t value2 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoRead(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint8_t value6 = outputValue1;
    self->cMin = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint64_t value8 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_5c*>(value8)->DoRead(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult3);
    const uint8_t value12 = outputValue1;
    self->cMax = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint64_t value14 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_86*>(value14)->DoRead(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult4);
    const uint8_t value18 = outputValue1;
    const uint64_t callResult5 = BSRangeNode_SetCurrent(reinterpret_cast<uint64_t>(self), static_cast<uint32_t>(value18));
    return callResult5;
}
}   // namespace ns_BSRangeNode_LoadBinary

// @f4 0x141cbfe90  bsmain/BSRangeNode.cpp:115
void NiNode_LinkObject();

void BSRangeNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}

// @f4 0x141cbfea0  bsmain/BSRangeNode.cpp:127
unsigned char NiNode_RegisterStreamables();

bool BSRangeNode_RegisterStreamables()
{
    unsigned char result = NiNode_RegisterStreamables();
    return result != 0;
}

// @f4 0x141cbfec0  bsmain/BSRangeNode.cpp:141
// src: modding community (NiBinaryStream: Write is slot 6, the count so far at +8)
class RangeNodeBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05();
    virtual size_t Write(const void* buffer, size_t bytes);   // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its output stream at +0x3A0)
struct RangeNodeStream {
    uint8_t unk000[0x3a0];
    RangeNodeBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void RangeNodeSaveBinary(RangeNodeStream& stream, const T& value)
{
    RangeNodeBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSRangeNode@@, an NiNode); the fields this function saves
struct BSRangeNodeView {
    uint8_t unk000[0x141];
    uint8_t unk141;   // 141
    uint8_t unk142;   // 142
    uint8_t unk143;   // 143
};

void NiNode_SaveBinary(BSRangeNodeView* node, RangeNodeStream& stream);   // NiNode::SaveBinary

// src: RTTI (slot 30 of BSRangeNode's vtable) and Gamebryo (SaveBinary): the base node, then the bytes at +0x142,
// +0x143 and +0x141.
void SaveBinary(BSRangeNodeView* node, RangeNodeStream& stream)
{
    NiNode_SaveBinary(node, stream);
    uint8_t value = node->unk142;
    RangeNodeSaveBinary(stream, value);
    value = node->unk143;
    RangeNodeSaveBinary(stream, value);
    value = node->unk141;
    RangeNodeSaveBinary(stream, value);
}

// @f4 0x141cbff70  bsmain/BSRangeNode.cpp:161
namespace ns_BSRangeNode_IsEqual {
class NiObject
{
public:
    virtual ~NiObject();
    virtual bool IsEqual(NiObject* object);
};

class NiNode : public NiObject
{
public:
    virtual bool IsEqual(NiObject* object);

    uint8_t pad08[0x138];
};

class BSRangeNode : public NiNode
{
public:
    virtual bool IsEqual(NiObject* object);

    uint8_t cFlags;    // +0x140
    uint8_t cMin;      // +0x141
    uint8_t cMax;      // +0x142
    uint8_t cCurrent;  // +0x143
};

// src: PC_PDB_2019 0x141cbff70
bool BSRangeNode::IsEqual(NiObject* apObject)
{
    bool equal = NiNode::IsEqual(apObject);
    if (equal)
    {
        BSRangeNode* node = static_cast<BSRangeNode*>(apObject);
        equal = cMax == node->cMax && cCurrent == node->cCurrent && cMin == node->cMin;
    }
    return equal;
}
}   // namespace ns_BSRangeNode_IsEqual

// @f4 0x141cbffe0  bsmain/BSRangeNode.cpp:178
namespace ns_BSRangeNode_CreateObject {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSRangeNode_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_ctor(Result1*);

Result1* BSRangeNode_CreateObject()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSNiNode_ctor(r1);
	r1->u140 = 0xff000001;
	r1->pVtable = BSRangeNode_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSRangeNode_CreateObject

// @f4 0x141cc0060  bsmain/BSRangeNode.cpp:37
namespace ns_BSRangeNode_ctor {
struct BSRangeNode {
    void** vtable;
    uint8_t base[0x138];
    uint32_t flags;
};

void BSNiNode_ctor(BSRangeNode* object);

extern void* BSRangeNode_vftable[];

// Constructor: runs the base constructor, installs the vtable and sets the initial flags.
BSRangeNode* BSRangeNode_ctor(BSRangeNode* object)
{
    BSNiNode_ctor(object);
    object->vtable = BSRangeNode_vftable;
    object->flags = 0xff000001;
    return object;
}
}   // namespace ns_BSRangeNode_ctor

// @f4 0x141cc00a0  bsmain/BSRangeNode.cpp:48
uint64_t BSNiNode_ctor_NiNode(uint64_t, uint64_t, uint8_t);

extern unsigned char BSRangeNode_vftable[];

uint64_t BSRangeNode_ctor_NiNode(uint64_t self, uint64_t apNode)
{
    BSNiNode_ctor_NiNode(self, apNode, 1);
    *reinterpret_cast<uint32_t*>(self + 0x140) = 0xff000001u;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSRangeNode_vftable);
    return self;
}

// @f4 0x141cc00e0  bsmain/BSRangeNode.cpp:209
namespace ns_BSRangeNode_SetCurrent {
template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }

    T m_uFlags;
};


class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiTimeController;
class NiAVObject {
public:
    enum { APP_CULLED_MASK = 1 };

    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool bAppCulled);

    bool GetAppCulled() const { return m_uFlags.GetBit(APP_CULLED_MASK); }
    void Update(NiUpdateData& kUpdateData);

    void* pUnknown08;
    void* pUnknown10;
    NiTimeController* pUnknown18;
    NiExtraDataContainer* pUnknown20;
    NiNode* m_pkParent;
    float m_kLocal[16];
    float m_kWorld[16];
    float m_kWorldBound[4];
    float m_kPreviousWorld[16];
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    void* m_kChildren[3];
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSNiNode : public NiNode {};

class BSRangeNode;

// Callback pointer in uninitialized data (zero in the file image, set at runtime).
extern void (*BSRangeNode_pVisibilityChangedCB)(BSRangeNode*, bool);

class BSRangeNode : public BSNiNode {
public:
    bool SetCurrent(unsigned char acVal);

    bool bEnabled;
    unsigned char cCurrent;
    unsigned char cMin;
    unsigned char cMax;
};

// src: PC_PDB_2019 0x141cc00e0
bool BSRangeNode::SetCurrent(unsigned char acVal) {
    const bool bVisible = !GetAppCulled();
    const bool bInRange = acVal >= cMin && acVal <= cMax;
    if (bVisible != bInRange) {
        SetAppCulled(!bInRange);
        if (BSRangeNode_pVisibilityChangedCB) {
            BSRangeNode_pVisibilityChangedCB(this, bInRange);
        } else if (bInRange) {
            NiUpdateData kupdatedata;
            Update(kupdatedata);
        }
    }
    return bInRange;
}
}   // namespace ns_BSRangeNode_SetCurrent

// @f4 0x141cc0190  bsmain/BSRangeNode.cpp:241
namespace ns_BSRangeNode_ParseNameForRanges {
extern const char* (*imp_strstr)(const char*, const char*);   // strstr
extern int (*imp_atoi)(const char*);                         // atoi
extern const char str_empty_19[];

const char* BSFixedString_QString(void* fixedString) throw();

class BSRangeNode
{
public:
    virtual void v0();
    void ParseNameForRanges();

    char pad08[0x10 - 0x8];
    char name[0x142 - 0x10];        // 0x10
    uint8_t minValue;               // 0x142
    uint8_t maxValue;               // 0x143
};

// Parses a trailing "low-high" or single number out of the name.
void BSRangeNode::ParseNameForRanges()
{
    const char* text = BSFixedString_QString(name);
    uint32_t length = (uint32_t)strlen(text);
    uint32_t i = 1;
    for (;;)
    {
        uint8_t c = text[length - i];
        if (!((uint8_t)(c - '0') <= 9 || c == '-'))
            break;
        if (i > length)
            break;
        ++i;
    }
    text += length - i + 1;
    int low = 0;
    int high = 255;
    const char* dash = imp_strstr(text, str_empty_19);
    if (dash)
    {
        if (dash != text)
            low = imp_atoi(text);
        if (dash[1] != 0)
            high = imp_atoi(dash + 1);
    }
    else if (*text != 0)
    {
        low = imp_atoi(text);
        high = low;
    }
    minValue = (uint8_t)(low < high ? low : high);
    maxValue = (uint8_t)(low > high ? low : high);
}
}   // namespace ns_BSRangeNode_ParseNameForRanges

// @f4 0x141cc02a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_dtor(void*, int);

void* BSRangeNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNiNode_dtor(apArg1, apArg2);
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

// @f4 0x141cc0300  bsmain/BSRangeNode.h:37
namespace ns_BSRangeNode_GetRTTI {
extern const NiRTTI BSRangeNode_ms_RTTI;

class BSRangeNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSRangeNode::GetRTTI() const
{
    return &BSRangeNode_ms_RTTI;
}
}   // namespace ns_BSRangeNode_GetRTTI

// @f4 0x141cc0310  bsmain/BSRangeNode.h:52
namespace ns_BSRangeNode_QCurrent {
struct BSRangeNode
{
    uint8_t BSRangeNode_QCurrent() const;

    uint8_t unk00[0x141];
    uint8_t cCurrent; // 0x141
};

// Returns the field at 0x141.
uint8_t BSRangeNode::BSRangeNode_QCurrent() const
{
    return cCurrent;
}
}   // namespace ns_BSRangeNode_QCurrent

// @f4 0x141cc0320  bsmain/BSRangeNode.h:58
struct Obj {
    char m_pad[0x143];
    unsigned char m_value;
};

void BSRangeNode_SetMax(Obj* self, unsigned char v) { self->m_value = v; }

// @f4 0x141cc0330  bsmain/BSRangeNode.h:56
namespace ns_BSRangeNode_SetMin {
struct BSRangeNode {
    char pad000[0x142];
    bool cMin;  // 142

    void BSRangeNode_SetMin(bool value);
};

// Set the flag at +0x142.
void BSRangeNode::BSRangeNode_SetMin(bool acVal)
{
    cMin = acVal;
}
}   // namespace ns_BSRangeNode_SetMin

// @f4 0x142af4860  bsmain/BSRangeNode.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSRangeNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSRangeNode type by name.  src: STRING "BSRangeNode"
void init_BSRangeNode_ms_RTTI()
{
    NiRTTI_ctor(&BSRangeNode_ms_RTTI, "BSRangeNode", &BSNiNode_ms_RTTI);
}
