// Functions of bsshader/BSShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/HandleOwner.h"
#include "NiObject.h"
#include "shared/NiBinaryStream.h"
#include "shared/RefCounted.h"
#include "shared/NiTNewInterface.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/NiAlphaProperty.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiShadeProperty.h"
#include "types/BSRenderPass.h"
#include "types/BSShaderProperty.h"

// @f4 0x1427bb720  bsshader/BSShaderProperty.cpp:462
namespace ns_BSShaderProperty_CreateClone {
class BSShaderProperty;

int BSShaderProperty_CreateClone(const BSShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSShaderProperty_CreateClone

// @f4 0x1427bb730  bsshader/BSShaderProperty.cpp:472
namespace ns_BSShaderProperty_CopyMembers {
extern "C" void NiShadeProperty_CopyMembers(void* self, void* other);
extern "C" void BSShaderProperty_SetMaterial(void* self, void* src, bool flag);

class BSShaderMaterial;
struct BSShaderProperty {
    uint8_t unk00[0x18];
    uint64_t m_spControllers;
    uint8_t unk20[8];
    uint32_t fAlpha;
    uint8_t unk2c[4];
    uint64_t ulFlags;
    uint8_t unk38[0x20];
    BSShaderMaterial* pMaterial;
};

struct Cls_dst {
    uint8_t unk00[0x28];
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint8_t unk38[0x20];
    void* unk58;
};

extern "C" void BSShaderProperty_CopyMembers(BSShaderProperty* self, Cls_dst* pDest)
{
    NiShadeProperty_CopyMembers(self, pDest);
    pDest->unk30 = self->ulFlags;
    void* rdx = self->pMaterial;
    if (rdx != nullptr) {
        if (self->m_spControllers == 0 && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdx) + 0x30) == 0) {
            BSShaderProperty_SetMaterial(pDest, rdx, false);
        } else {
            BSShaderProperty_SetMaterial(pDest, rdx, true);
        }
    } else {
        pDest->unk58 = nullptr;
    }
    uint32_t eax = self->fAlpha;
    pDest->unk2c = 0x7fffffff;
    pDest->unk28 = eax;
}
}   // namespace ns_BSShaderProperty_CopyMembers

// @f4 0x1427bb7b0  bsshader/BSShaderProperty.cpp:49
namespace ns_BSShaderProperty_LoadBinary {
struct BSShaderProperty;

void BSShaderProperty_LoadBinary_BSShaderMaterial(BSShaderProperty* object, void* argument, void* member);

class BSShaderMaterial;
struct BSShaderProperty
{
    void BSShaderProperty_LoadBinary(void* argument);

    uint8_t unk00[0x58];
    BSShaderMaterial* pMaterial; // 0x58
};

// Forwards with the member.
void BSShaderProperty::BSShaderProperty_LoadBinary(void* kStream)
{
    BSShaderProperty_LoadBinary_BSShaderMaterial(this, kStream, pMaterial);
}
}   // namespace ns_BSShaderProperty_LoadBinary

// @f4 0x1427bb7c0  bsshader/BSShaderProperty.cpp:118
void NiShadeProperty_LinkObject();

void BSShaderProperty_LinkObject(void)
{
    NiShadeProperty_LinkObject();
    return;
}

// @f4 0x1427bb7d0  bsshader/BSShaderProperty.cpp:123
void NiShadeProperty_RegisterStreamables();

void BSShaderProperty_RegisterStreamables(void)
{
    NiShadeProperty_RegisterStreamables();
    return;
}

// @f4 0x1427bb7e0  bsshader/BSShaderProperty.cpp:128
namespace ns_BSShaderProperty_SaveBinary {
// Writes a shader property: the shade property's data, its flags, then its material's first texture coordinate
// offset and scale.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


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

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// Layout after CommonLibF4 NiPoint2.h.
class NiPoint2
{
public:
    void SaveBinary(NiStream& stream);   // writes the point

    float x;
    float y;
};

// src: RTTI (BSShaderMaterial); the texture coordinate offsets and scales as F4SE NiMaterials.h names them.
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();

    unsigned char unknown008[0x4];
    NiPoint2 textCoordOffset[2];
    NiPoint2 textCoordScale[2];
};

// src: RTTI (NiShadeProperty)
class NiShadeProperty
{
public:
    virtual ~NiShadeProperty();
    void SaveBinary(NiStream& stream);   // NiShadeProperty::SaveBinary, the base class's own

    unsigned char unknown008[0x28];
};

// src: RTTI (BSShaderProperty); flags and shaderMaterial as F4SE NiProperties.h names them.
class BSShaderProperty : public NiShadeProperty
{
public:
    void SaveBinary(NiStream& stream);

    uint64_t flags;
    unsigned char unknown038[0x20];
    BSShaderMaterial* shaderMaterial;
};

void BSShaderProperty::SaveBinary(NiStream& kStream)
{
    NiShadeProperty::SaveBinary(kStream);
    kStream.ostr->Write(&flags, sizeof(flags));
    shaderMaterial->textCoordOffset[0].SaveBinary(kStream);
    shaderMaterial->textCoordScale[0].SaveBinary(kStream);
}
}   // namespace ns_BSShaderProperty_SaveBinary

// @f4 0x1427bb850  bsshader/BSShaderProperty.cpp:137
class BSShaderProperty;

bool BSShaderProperty_IsEqual(const BSShaderProperty*)
{
    return false;
}

// @f4 0x1427bb860  bsshader/BSShaderProperty.cpp:54
namespace ns_BSShaderProperty_LoadBinary_BSShaderMaterial {
class NiStream;

// Binary input stream; slot 5 reads raw bytes and returns how many were read.
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t ReadBytes(void* buffer, size_t bytes);

    size_t position;  // +0x08

    void BinaryRead(void* buffer, size_t bytes) { position += ReadBytes(buffer, bytes); }
};

// Object stream: file version at +8, input stream at +0x398.
class NiStream {
public:
    void* unk00;
    uint32_t version;  // +0x08

    NiBinaryStream* GetInput() const { return *reinterpret_cast<NiBinaryStream* const*>(reinterpret_cast<const uint8_t*>(this) + 0x398); }
};

struct NiPoint2 {
    float x;
    float y;
    void LoadBinary(NiStream& stream);  // LoadBinary
};

// Data block loaded with the shader: two points, each followed by a copy.
struct BSShaderMaterial {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t uiRefCount;
    NiPoint2 first;        // +0x0C
    NiPoint2 firstCopy;   // +0x14
    NiPoint2 second;         // +0x1C
    NiPoint2 secondCopy;    // +0x24
};

class NiTimeController;
class NiExtraDataContainer;
class BSShaderProperty {
public:
    void NiShadeProperty_LoadBinary(NiStream& stream, BSShaderMaterial* data);
    void BSShaderProperty_LoadBinary_BSShaderMaterial(NiStream& stream, BSShaderMaterial* data);

    void* unk00;
    void* unk08;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    uint32_t fAlpha;
    uint32_t iLastRenderPassState;  // +0x2C
    uint64_t flags;  // +0x30
};

// Loads the shader flags (clearing two retired bits from old files) and the two points of the data block.
void BSShaderProperty::BSShaderProperty_LoadBinary_BSShaderMaterial(NiStream& kStream, BSShaderMaterial* apMaterial) {
    NiShadeProperty_LoadBinary(kStream, apMaterial);
    kStream.GetInput()->BinaryRead(&flags, sizeof(flags));
    if (kStream.version < 0x6d) {
        if (flags & (1ull << 25))
            iLastRenderPassState = 0x7fffffff;
        flags &= ~(1ull << 25);
        if (flags & (1ull << 47))
            iLastRenderPassState = 0x7fffffff;
        flags &= ~(1ull << 47);
    }
    apMaterial->first.LoadBinary(kStream);
    apMaterial->second.LoadBinary(kStream);
    apMaterial->firstCopy = apMaterial->first;
    apMaterial->secondCopy = apMaterial->second;
}
}   // namespace ns_BSShaderProperty_LoadBinary_BSShaderMaterial

// @f4 0x1427bb940  bsshader/BSShaderProperty.cpp:143
void NiObjectNET_PostLinkObject();

void BSShaderProperty_PostLinkObject(void)
{
    NiObjectNET_PostLinkObject();
    return;
}

// @f4 0x1427bb9d0  bsshader/BSShaderProperty.cpp:169
namespace ns_BSShaderProperty_dtor {
extern "C" void BSShaderProperty_ClearRenderPasses(void* self);
extern "C" void BSMaterialManager_UnregisterMaterial(void* a, void* b);
extern "C" void BSEffectShaderData_scalar_deleting_dtor(void* self, int flag);
extern "C" void BSShaderProperty_RenderPassArray_Clear(void* self);
extern "C" void NiObjectNET_dtor(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern "C" void* BSShaderProperty_vftable;

struct BSEffectShaderData {
    volatile long refCount;
};

class BSShaderMaterial;
struct BSShaderProperty {
    void* vtable;
    uint8_t unk08[0x30];
    uint8_t unk38[8];
    uint8_t unk40[0x10];
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
};

extern "C" void BSShaderProperty_dtor(BSShaderProperty* self)
{
    self->vtable = &BSShaderProperty_vftable;
    BSShaderProperty_ClearRenderPasses(self);
    void* p58 = self->pMaterial;
    self->pMaterial = nullptr;
    if (p58 != nullptr) {
        BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, p58);
    }
    BSEffectShaderData* p50 = self->pEffectData;
    if (p50 != nullptr) {
        if (_InterlockedDecrement(&p50->refCount) == 0) {
            BSEffectShaderData* q = self->pEffectData;
            if (q != nullptr) {
                BSEffectShaderData_scalar_deleting_dtor(q, 1);
            }
        }
    }
    BSShaderProperty_RenderPassArray_Clear(&self->unk40);
    BSShaderProperty_RenderPassArray_Clear(&self->unk38);
    NiObjectNET_dtor(self);
}
}   // namespace ns_BSShaderProperty_dtor

// @f4 0x1427bba50  bsshader/BSShaderProperty.cpp:837
namespace ns_BSShaderProperty_SetupGeometry {
class BSShaderProperty;

bool BSShaderProperty_SetupGeometry(const BSShaderProperty*)
{
    return true;
}
}   // namespace ns_BSShaderProperty_SetupGeometry

// @f4 0x1427bba60  bsshader/BSShaderProperty.cpp:922
namespace ns_BSShaderProperty_RenderPassArray_Clear {
void BSRenderPass_dtor(BSRenderPass* node);
void BSRenderPass_operator_delete(BSRenderPass* node, size_t size);


struct RenderPassArray
{
    BSRenderPass* head;
    void BSShaderProperty_RenderPassArray_Clear();
};

void RenderPassArray::BSShaderProperty_RenderPassArray_Clear()
{
    BSRenderPass* node = head;
    while (node)
    {
        BSRenderPass* next = node->pNext;
        BSRenderPass_dtor(node);
        BSRenderPass_operator_delete(node, sizeof(BSRenderPass));
        node = next;
    }
    head = 0;
}
}   // namespace ns_BSShaderProperty_RenderPassArray_Clear

// @f4 0x1427bbad0  bsshader/BSShaderProperty.cpp:937
namespace ns_BSShaderProperty_RenderPassArray_ClearAfter {
struct BSRenderPass;

extern "C" void BSRenderPass_dtor(BSRenderPass* pass);
extern "C" void BSRenderPass_SetNext(BSRenderPass* pass, BSRenderPass* next);
extern "C" void BSRenderPass_operator_delete(BSRenderPass* pass, size_t size);
extern "C" void BSShaderProperty_RenderPassArray_Clear(void* owner);

// One node of the render-pass chain.  src: reasoned name
struct BSRenderPass
{
    uint8_t m_auGap00[0x38];
    BSRenderPass* m_pNext;  // 0x38
};

// src: reasoned name — releases the passes that follow the given one, or the
// whole chain when no pass is given.
void BSShaderProperty_RenderPassArray_ClearAfter(void* owner, BSRenderPass* apStart)
{
    if (apStart != NULL)
    {
        BSRenderPass* next = apStart->m_pNext;
        BSRenderPass_SetNext(apStart, NULL);

        while (next != NULL)
        {
            BSRenderPass* following = next->m_pNext;
            BSRenderPass_dtor(next);
            BSRenderPass_operator_delete(next, 0x58);
            next = following;
        }
    }
    else
    {
        BSShaderProperty_RenderPassArray_Clear(owner);
    }
}
}   // namespace ns_BSShaderProperty_RenderPassArray_ClearAfter

// @f4 0x1427bbb40  bsshader/BSShaderProperty.cpp:638
namespace ns_BSShaderProperty_RenderPassArray_AddHead {
class BSRenderPass;
struct RenderPassArray {
    void* head;
    void AddHead(BSRenderPass* node);
};
void BSRenderPass_SetNext(void* node, void* head);

// Links the node in front of the head and makes it the head.
void RenderPassArray::AddHead(BSRenderPass* apPass)
{
    BSRenderPass_SetNext(apPass, head);
    head = apPass;
}
}   // namespace ns_BSShaderProperty_RenderPassArray_AddHead

// @f4 0x1427bbc80  bsshader/BSShaderProperty.cpp:695
namespace ns_BSShaderProperty_RenderPassArray_Replace {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BSRenderPass;
class BSShader;
class BSGeometry;
class BSLight;

class BSShaderProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* Add(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, unsigned int flags, unsigned char alpha, BSLight* light1, BSLight* light2, BSLight* light3, BSLight* light4);
    };
};

struct RenderPassData
{
    uint8_t unknown000[8];
    BSShader* shader;
    BSShaderProperty* property;
    BSGeometry* geometry;
    uint8_t unknown020[0x28];
    unsigned int flags;
    unsigned int unknown04c;
};

BSRenderPass* BSShaderProperty_RenderPassArray_Replace(BSShaderProperty::RenderPassArray* array, BSRenderPass* apPass, BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, unsigned int auiPassEnum)
{
    BSRenderPass* result;
    if (apPass == NULL)
        result = array->Add(apShader, apShaderProperty, apGeometry, auiPassEnum, 0, NULL, NULL, NULL, NULL);
    else
    {
        RenderPassData* data = (RenderPassData*)apPass;
        data->shader = apShader;
        data->property = apShaderProperty;
        data->geometry = apGeometry;
        data->flags = auiPassEnum;
        data->unknown04c = 0x30000;
        result = apPass;
    }
    return result;
}
}   // namespace ns_BSShaderProperty_RenderPassArray_Replace

// @f4 0x1427bbd00  bsshader/BSShaderProperty.cpp:723
namespace ns_BSShaderProperty_RenderPassArray_MoveHeadToOtherArray {
struct BSRenderPass {
    char pad00[0x38];
    BSRenderPass* pNext;  // 38
};
void BSRenderPass_SetNext(void* node, void* head);

// Takes the first free node, links it in front of the list in the slot (BSRenderPass_SetNext) and makes it the slot's head.
BSRenderPass* BSShaderProperty_RenderPassArray_MoveHeadToOtherArray(BSRenderPass** head, void** apOtherArray)
{
    BSRenderPass* node = *head;
    *head = node->pNext;
    BSRenderPass_SetNext(node, *apOtherArray);
    *apOtherArray = node;
    return node;
}
}   // namespace ns_BSShaderProperty_RenderPassArray_MoveHeadToOtherArray

// @f4 0x1427bbd70  bsshader/BSShaderProperty.cpp:422
namespace ns_BSShaderProperty_GetRenderPasses_ShadowMapOrMask {
class BSShaderProperty;

int BSShaderProperty_GetRenderPasses_ShadowMapOrMask(const BSShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSShaderProperty_GetRenderPasses_ShadowMapOrMask

// @f4 0x1427bbd80  bsshader/BSShaderProperty.cpp:427
class BSShaderProperty;

int BSShaderProperty_GetRenderPasses_LocalMap(const BSShaderProperty*)
{
    return 0;
}

// @f4 0x1427bc2c0  bsshader/BSShaderProperty.cpp:388
extern __declspec(thread) int32_t etMemContextS;  // allocation context

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

extern uint64_t BSUtilityShader_pInstance;  // current frame stamp

struct CachedRecord
{
	uint64_t unk00;   // 00
	uint64_t stamp;   // 08
	void*    owner;   // 10
	void*    arg;     // 18
	uint8_t  unk20[0x28];
	uint32_t flags;   // 48
};

struct CachedRecordPtr
{
	void BSShaderProperty_RenderPassArray_Add(void* a1, void* a2, void* a3, uint32_t a4, bool a5, void* a6, void* a7, void* a8, void* a9);  // create

	CachedRecord* record;
};

// src: reasoned - the cached record, created on demand and refreshed once per frame stamp while flags are set.
class RecordSource
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual uint32_t GetRecordFlags();  // 1E8

	CachedRecordPtr* BSShaderProperty_GetSilhouetteRenderPass(void* a_arg);

	uint8_t         unk08[0x38];
	CachedRecordPtr cached;  // 40
};

CachedRecordPtr* RecordSource::BSShaderProperty_GetSilhouetteRenderPass(void* a_arg)
{
	AllocContext context(28);
	uint32_t flags = GetRecordFlags();
	if (flags) {
		if (!cached.record)
			cached.BSShaderProperty_RenderPassArray_Add(0, 0, 0, 0, false, 0, 0, 0, 0);
		CachedRecord* record = cached.record;
		if (record->stamp != BSUtilityShader_pInstance) {
			record->stamp = BSUtilityShader_pInstance;
			record->owner = this;
			record->flags = flags | 0x80000;
			record->arg = a_arg;
		}
	}
	context.Restore();
	return &cached;
}

// @f4 0x1427bc3a0  bsshader/BSShaderProperty.cpp:843
namespace ns_BSShaderProperty_CanMerge {
class BSShaderMaterial;
struct BSShaderProperty {
    char pad00[0x10];
    uint64_t m_kName;  // 10
    char pad18[0x18];
    uint64_t ulFlags;  // 30
    char pad38[0x20];
    BSShaderMaterial* pMaterial;     // 58
};
bool BSShaderMaterial_IsCopy(void* a, void* b);

// True when both objects agree on +0x30 and +0x10 and BSShaderMaterial_IsCopy accepts their +0x58 members.
bool BSShaderProperty_CanMerge(const BSShaderProperty* first, const BSShaderProperty* apProp)
{
    if (first->ulFlags == apProp->ulFlags && first->m_kName == apProp->m_kName && BSShaderMaterial_IsCopy(first->pMaterial, apProp->pMaterial)) {
        return true;
    }
    return false;
}
}   // namespace ns_BSShaderProperty_CanMerge

// @f4 0x1427bc3e0  bsshader/BSShaderProperty.cpp:899
namespace ns_BSShaderProperty_SetFlag {
// A shader property: the render pass state at 0x2c, its 64 flags at 0x30.  src: modding community (F4SE BSShaderProperty)
class BSShaderProperty {
public:
    void SetFlag(uint32_t flag, bool enable);

    char unk00[0x2c];
    int32_t lastRenderPassState;
    uint64_t flags;
};

// Sets or clears one flag; a change makes the render passes be rebuilt.  src: modding community (F4SE 0.6.23)
void BSShaderProperty::SetFlag(uint32_t aiFlag, bool abSetFlag)
{
    uint64_t bit = 1ULL << aiFlag;
    if (abSetFlag) {
        if (!(flags & bit)) {
            lastRenderPassState = 0x7FFFFFFF;
        }
        flags |= bit;
    } else {
        if (flags & bit) {
            lastRenderPassState = 0x7FFFFFFF;
        }
        flags &= ~bit;
    }
}
}   // namespace ns_BSShaderProperty_SetFlag

// @f4 0x1427bc470  bsshader/BSShaderProperty.cpp:1153
namespace ns_BSShaderProperty_GetRootName {
extern int S4_BSShaderProperty;
extern unsigned char sNullRootName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSShaderProperty_GetRootName_sNullRootName();

void* BSShaderProperty_GetRootName()
{
    if ((S4_BSShaderProperty & 1) == 0)
    {
        S4_BSShaderProperty = S4_BSShaderProperty | 1;
        BSFixedString_ctor(sNullRootName);
        atexit_atonexit(atexit_BSShaderProperty_GetRootName_sNullRootName);
    }
    return sNullRootName;
}
}   // namespace ns_BSShaderProperty_GetRootName

// @f4 0x1427bc4c0  bsshader/BSShaderProperty.cpp:450
namespace ns_BSShaderProperty_ClearRenderPasses {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSNonReentrantSpinLock {
    volatile long uiLock;

    void Lock() {
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            if (spinCount < 10000) {
                ++spinCount;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }
};

class BSFadeNode;
class BSEffectShaderData;
class BSShaderMaterial;
class BSShaderProperty {
public:
    struct RenderPassArray {
        void* pHead;
        void Clear();
    };

    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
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
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual void QShader();
    virtual void ClearUnusedMaterialValues();
    virtual void ClarifyShader();
    virtual void GetBaseTexture();
    virtual void GetWaterFogPassList();
    virtual void AcceptsEffectData();
    virtual void PrecacheTextures();
    virtual void DetermineUtilityShaderDecl();
    virtual void GetMaterialType();
    virtual void OnClearRenderPasses();

    void ClearRenderPasses();

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    float fAlpha;
    int32_t iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    uint32_t uiLastAccumTime;
    float fLODFade;
    BSNonReentrantSpinLock ClearRenderPassesLock;
};

// src: PC_PDB_2019 0x1427bc4c0
void BSShaderProperty::ClearRenderPasses() {
    BSNonReentrantSpinLock* pLock = &ClearRenderPassesLock;
    pLock->Lock();
    OnClearRenderPasses();
    kRenderPassList.Clear();
    iLastRenderPassState = 0x7FFFFFFF;
    if (pLock) {
        pLock->Unlock();
    }
}
}   // namespace ns_BSShaderProperty_ClearRenderPasses

// @f4 0x1427bc560  bsshader/BSShaderProperty.cpp:855
namespace ns_BSShaderProperty_SetMaterial {
class BSShaderProperty;
class BSShaderMaterial;
class BSMaterialManager;

// src: PDB 1.10.155 (BSShaderProperty virtual table; slots counted from offset 0)
struct BSShaderPropertyVtbl
{
	void* slots[52];
	BSFixedString* (*GetRootName)(BSShaderProperty*); // 0x1a0
};

// src: PDB 1.10.155 (BSShaderProperty : NiShadeProperty); only the members this function touches.
class NiTimeController;
class BSShaderProperty
{
public:
	BSShaderPropertyVtbl* vtable;   // 0x0
	char pad_0008[0x10];            // 0x8: NiObjectNET reference count and name
	NiTimeController* m_spControllers;          // 0x18: m_spControllers.m_pObject
	char pad_0020[0x10];            // 0x20
	unsigned __int64 ulFlags;       // 0x30
	char pad_0038[0x20];            // 0x38: render pass arrays, fade node, effect data
	BSShaderMaterial* pMaterial;    // 0x58
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);
};

// src: PDB 1.10.155 (BSShaderMaterial virtual table)
struct BSShaderMaterialVtbl
{
	void* slots[7];
	void (*ReceiveValuesFromRootMaterial)(BSShaderMaterial*, BSShaderProperty*); // 0x38
};

// src: PDB 1.10.155
class BSShaderMaterial
{
public:
	BSShaderMaterialVtbl* vtable; // 0x0
};

// src: PDB 1.10.155 (material bookkeeping singleton instance)
extern BSMaterialManager* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;

extern unsigned int BSFixedString_QLength(BSFixedString* apName);
extern BSShaderMaterial* BSMaterialManager_RegisterMaterial(BSMaterialManager* apManager, BSShaderMaterial* apMaterial, bool abUnique, bool abFlagged);
extern void BSMaterialManager_UnregisterMaterial(BSMaterialManager* apManager, BSShaderMaterial* apMaterial);

// BSShaderProperty::SetMaterial  // src: PDB 1.10.155
void BSShaderProperty::SetMaterial(BSShaderMaterial* apMaterial, bool abUnique)
{
	BSShaderMaterial* pOldMaterial = pMaterial;
	BSShaderMaterial* pNewMaterial;

	if (apMaterial != nullptr)
	{
		BSFixedString* pRootName = vtable->GetRootName(this);
		if (BSFixedString_QLength(pRootName) != 0)
			apMaterial->vtable->ReceiveValuesFromRootMaterial(apMaterial, this);

		pNewMaterial = BSMaterialManager_RegisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, apMaterial,
			abUnique || m_spControllers != nullptr,
			(ulFlags & 0x4000000000ULL) > 0);
	}
	else
	{
		pNewMaterial = nullptr;
	}

	pMaterial = pNewMaterial;

	if (pOldMaterial != nullptr)
		BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, pOldMaterial);
}
}   // namespace ns_BSShaderProperty_SetMaterial

// @f4 0x1427bc620  bsshader/BSShaderProperty.cpp:883
namespace ns_BSShaderProperty_SetPreRegisteredMaterial {
extern "C" void BSMaterialManager_UnregisterMaterial(void* self, void* ptr);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;


class BSShaderMaterial;
struct BSShaderProperty {
    uint64_t unk00[11];
    void* pMaterial;
};

extern "C" void BSShaderProperty_SetPreRegisteredMaterial(BSShaderProperty* self, RefCounted* apMaterial)
{
    void* old = self->pMaterial;
    _InterlockedIncrement(&apMaterial->refCount);
    if (old != nullptr) {
        BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, old);
    }
    self->pMaterial = apMaterial;
}
}   // namespace ns_BSShaderProperty_SetPreRegisteredMaterial

// @f4 0x1427bc670  bsshader/BSShaderProperty.cpp:487
namespace ns_BSShaderProperty_ToggleMotionBlurRecurse {
typedef __int64 (*Callback)(void);
typedef __int64 (*Callback2)(__int64);
void BSShaderProperty_ToggleMotionBlurRecurse(__int64);

void BSShaderProperty_ToggleMotionBlurRecurse(__int64 apObject)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int value;
    __int64 cursor;
    __int64 count;
    __int64 value2;
    if (apObject != 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)apObject + 0x40))() == 0) {
            ptr = ((Callback2)*(__int64*)((char*)*(__int64*)apObject + 0x20))(apObject);
            ptr2 = ptr;
            if (ptr != 0) {
                value = *(unsigned short*)(ptr + 0x132);
                if (value != 0) {
                    cursor = 0;
                    count = value;
                    do {
                        value2 = *(__int64*)(cursor + *(__int64*)(ptr2 + 0x128));
                        if (value2 != 0) {
                            BSShaderProperty_ToggleMotionBlurRecurse(value2);
                        }
                        cursor += 8;
                        --count;
                    } while (count != 0);
                }
            }
        }
    }
}
}   // namespace ns_BSShaderProperty_ToggleMotionBlurRecurse

// @f4 0x1427bc700  bsshader/BSShaderProperty.cpp:530
namespace ns_BSShaderProperty_SetMotionBlurRecurse {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void* IsGeometry();
};

class NiNode
{
public:
    char pad[0x128];
    NiAVObject** m_kChildren;       // 0x128
    uint16_t m_usArrayCount;        // 0x130 (size)
    uint16_t m_usSize;              // 0x132
};

class BSShaderProperty
{
public:
    static void SetMotionBlurRecurse(NiAVObject* apObject, bool abMotionBlur);
};

// src: PC_PDB_2019 0x1427bc700
void BSShaderProperty::SetMotionBlurRecurse(NiAVObject* apObject, bool abMotionBlur)
{
    if (apObject)
    {
        if (!apObject->IsGeometry())
        {
            NiNode* node = apObject->IsNode();
            if (node)
            {
                unsigned int n = node->m_usSize;
                for (unsigned int i = 0; i < n; ++i)
                {
                    NiAVObject* child = node->m_kChildren[i];
                    if (child)
                        SetMotionBlurRecurse(child, abMotionBlur);
                }
            }
        }
    }
}
}   // namespace ns_BSShaderProperty_SetMotionBlurRecurse

// @f4 0x1427bc790  bsshader/BSShaderProperty.cpp:575
namespace ns_BSShaderProperty_SetFlagRecurse {
class NiNode;
class BSGeometry;
class NiAVObject;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
};

template <class T> class NiPointer {
public:
    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};


template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& operator[](unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren[index].get(); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};


class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { kFlagCount = 64 };

    static bool SetFlagRecurse(NiAVObject* object, EShaderPropertyFlag flag, bool enable,
                               bool lightingShaderOnly, EShaderPropertyFlag dontSetFlag);
    void SetFlag(unsigned int flag, bool enable);

private:
    uint64_t GetFlags() const { return ulFlags; }

    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    BSShaderProperty* GetShaderProperty() const { return shaderProperty.get(); }

private:
    NiBound modelBound;
    NiPointer<NiAlphaProperty> alphaProperty;
    NiPointer<BSShaderProperty> shaderProperty;
};

extern "C" const NiRTTI BSLightingShaderProperty_ms_RTTI;  // BSLightingShaderProperty::ms_RTTI

// src: PC_PDB_2019 0x1427bc790
bool BSShaderProperty::SetFlagRecurse(NiAVObject* apObject, EShaderPropertyFlag aeFlag, bool abEnable,
                                      bool abLightingShaderOnly, EShaderPropertyFlag aDontSetFlag)
{
    bool found = false;
    if (apObject) {
        if (apObject->AsGeometry()) {
            if (BSShaderProperty* property = static_cast<BSGeometry*>(apObject)->GetShaderProperty()) {
                if (!abLightingShaderOnly || property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) {
                    if (aDontSetFlag == kFlagCount || (property->GetFlags() & (1ULL << aDontSetFlag)) <= 0)
                        property->SetFlag(aeFlag, abEnable);
                    found = true;
                }
            }
        } else if (NiNode* node = apObject->AsNode()) {
            const unsigned int childCount = node->GetArrayCount();
            for (unsigned int index = 0; index < childCount; ++index) {
                if (NiAVObject* child = node->GetAt(index))
                    found |= SetFlagRecurse(child, aeFlag, abEnable, abLightingShaderOnly, aDontSetFlag);
            }
        }
    }
    return found;
}
}   // namespace ns_BSShaderProperty_SetFlagRecurse

// @f4 0x1427bc940  bsshader/BSShaderProperty.cpp:775
namespace ns_BSShaderProperty_ProcessFadingLODFeature_int {
// src: PC_PDB_2019 (class name and member)
class BSShaderProperty {
protected:
    static bool ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                        int& aiLastRenderPassState);
};

template <class T>
inline T Max(T a, T b)
{
    return a > b ? a : b;
}

template <class T>
inline T Min(T a, T b)
{
    return a >= b ? b : a;
}

// src: PC_PDB_2019 0x1427bc940
bool BSShaderProperty::ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                               int& aiLastRenderPassState)
{
    bool bVisible = true;
    if (afCurrentLod > afFadeEnd) {
        if (!(afPreviousLOD > afFadeEnd)) {
            aiLastRenderPassState = 0x7fffffff;
        }
        bVisible = false;
    } else if (afCurrentLod > afFadeStart) {
        afFadeAmount = Min(Max((afCurrentLod - afFadeEnd) / (afFadeStart - afFadeEnd), 0.0f), 1.0f);
        if (afPreviousLOD > afFadeEnd) {
            aiLastRenderPassState = 0x7fffffff;
        }
    } else {
        afFadeAmount = 1.0f;
    }
    return bVisible;
}
}   // namespace ns_BSShaderProperty_ProcessFadingLODFeature_int

// @f4 0x1427bc9c0  bsshader/BSShaderProperty.cpp:810
namespace ns_BSShaderProperty_ProcessLODFeature {
class BSShaderProperty {
public:
    static bool ProcessLODFeature(float afCurrentLod, float afPreviousLOD, float afEnd, int& aiLastRenderPassState);
};

// src: PC_PDB_2019 0x1427bc9c0
bool BSShaderProperty::ProcessLODFeature(float afCurrentLod, float afPreviousLOD, float afEnd, int& aiLastRenderPassState)
{
    bool result;
    if (afEnd >= afPreviousLOD && !(afEnd > afCurrentLod)) {
        aiLastRenderPassState = 0x7fffffff;
        result = false;
    } else if (afCurrentLod > afEnd) {
        result = false;
    } else {
        result = true;
        if (afEnd >= afCurrentLod && !(afEnd > afPreviousLOD))
            aiLastRenderPassState = 0x7fffffff;
    }
    return result;
}
}   // namespace ns_BSShaderProperty_ProcessLODFeature

// @f4 0x1427bca00  bsshader/BSShaderProperty.cpp:446


void BSShaderProperty::DoClearRenderPasses()
{
}


// @f4 0x1427bca10  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSShaderProperty_lambda_dd3b4e01_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1427bca20  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSShaderProperty_lambda_dd3b4e01_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x1427bcab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderProperty_lambda_c204591f_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderProperty_lambda_c204591f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderProperty_lambda_c204591f_operator_call

// @f4 0x1427bcad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderProperty_lambda_c204591f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderProperty_lambda_c204591f_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSShaderProperty_lambda_c204591f_helper_func_cdecl

// @f4 0x1427bcb20
namespace ns_BSRenderPass_scalar_deleting_dtor {
void BSRenderPass_dtor(void*, int);
void BSRenderPass_operator_delete(void*, int);

void* BSRenderPass_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSRenderPass_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        BSRenderPass_operator_delete(apArg1, 0x58);
    }
    return apArg1;
}
}   // namespace ns_BSRenderPass_scalar_deleting_dtor

// @f4 0x1427bcb60
namespace ns_BSShaderProperty_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Shader property of a geometry (RTTI); its destructor body is BSShaderProperty_dtor.
class BSShaderProperty
{
public:
    BSShaderProperty* BSShaderProperty_scalar_deleting_dtor(uint32_t flags);
};

void BSShaderProperty_dtor(BSShaderProperty* property);

// Deleting destructor: runs the destructor, then frees the object when asked to.
BSShaderProperty* BSShaderProperty::BSShaderProperty_scalar_deleting_dtor(uint32_t flags)
{
    BSShaderProperty_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSShaderProperty_scalar_deleting_dtor

// @f4 0x1427bcbc0  bsshader/BSShaderProperty.h:544
class BSShaderProperty;

bool BSShaderProperty_AcceptsEffectData(const BSShaderProperty*)
{
    return false;
}

// @f4 0x1427bcbd0  bsshader/BSShaderProperty.h:535
namespace ns_BSShaderProperty_ClarifyShader {
class BSShaderProperty;

int BSShaderProperty_ClarifyShader(const BSShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSShaderProperty_ClarifyShader

// @f4 0x1427bcbe0  bsshader/BSShaderProperty.h:491


void BSShaderProperty::ClearUnusedMaterialValues()
{
}


// @f4 0x1427bcbf0  bsshader/BSShaderProperty.h:237
namespace ns_BSShaderProperty_CreateVatsMaskRenderPass {
class BSShaderProperty;

int BSShaderProperty_CreateVatsMaskRenderPass(const BSShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSShaderProperty_CreateVatsMaskRenderPass

// @f4 0x1427bcc00  bsshader/BSShaderProperty.h:576
class BSShaderProperty;

int BSShaderProperty_DetermineUtilityShaderDecl(const BSShaderProperty*)
{
    return 0;
}

// @f4 0x1427bcc10  bsshader/BSShaderProperty.h:419
namespace ns_BSShaderProperty_ForEachTexture {
class BSShaderProperty;

unsigned int BSShaderProperty_ForEachTexture(const BSShaderProperty*)
{
    return 1u;
}
}   // namespace ns_BSShaderProperty_ForEachTexture

// @f4 0x1427bcc20  bsshader/BSShaderProperty.h:536
namespace ns_BSShaderProperty_GetBaseTexture {
class BSShaderProperty;

int BSShaderProperty_GetBaseTexture(const BSShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSShaderProperty_GetBaseTexture

// @f4 0x1427bcc30  bsshader/BSShaderProperty.h:603
namespace ns_BSShaderProperty_GetMaterialType {
class BSShaderProperty;

int BSShaderProperty_GetMaterialType(const BSShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSShaderProperty_GetMaterialType

// @f4 0x1427bcc40  bsshader/BSShaderProperty.h:241
class BSShaderProperty;

unsigned int BSShaderProperty_GetNumberofPasses(const BSShaderProperty*)
{
    return 1u;
}

// @f4 0x1427bcc50  bsshader/BSShaderProperty.h:75
namespace ns_BSShaderProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSShaderProperty_ms_RTTI;

class BSShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSShaderProperty::GetRTTI() const
{
    return &BSShaderProperty_ms_RTTI;
}
}   // namespace ns_BSShaderProperty_GetRTTI

// @f4 0x1427bcc60  bsshader/BSShaderProperty.h:243
namespace ns_BSShaderProperty_GetRenderDepthPass {
class BSShaderProperty;

int BSShaderProperty_GetRenderDepthPass(const BSShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSShaderProperty_GetRenderDepthPass

// @f4 0x1427bcc70  bsshader/BSShaderProperty.h:542
namespace ns_BSShaderProperty_GetWaterFogPassList {
class BSShaderProperty;

int BSShaderProperty_GetWaterFogPassList(const BSShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSShaderProperty_GetWaterFogPassList

// @f4 0x1427bcc80  bsshader/BSShaderProperty.h:197
namespace ns_BSShaderProperty_RenderPassArray_IsEmpty {
struct RenderPassArray
{
    bool BSShaderProperty_RenderPassArray_IsEmpty() const;

    void* pPassList; // 0x00
};

// Compares the field with zero.
bool RenderPassArray::BSShaderProperty_RenderPassArray_IsEmpty() const
{
    return pPassList == NULL;
}
}   // namespace ns_BSShaderProperty_RenderPassArray_IsEmpty

// @f4 0x1427bcc90  bsshader/BSShaderProperty.h:674
// src: REASONED combines the inputs with a left shift of eight bits.
uint32_t CombineDwordsWithByteShift(uint32_t low, uint32_t high) {
    return (high << 8) | low;
}

// @f4 0x1427bcca0  bsshader/BSShaderProperty.h:553
class BSShaderProperty;

void BSShaderProperty_PrecacheTextures(BSShaderProperty*)
{
}

// @f4 0x1427bccb0  bsshader/BSLight.h:373
uint32_t BSLight_QAffectLand(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x175);
}

// @f4 0x1427bccc0  bsshader/BSFadeNode.h:315
struct Obj { char m_pad[1]; };
Obj* BSFadeNode_QLightData(Obj* self) { return (Obj*)(self + 0x140); }

// @f4 0x1427bccd0  bsshader/BSShaderProperty.h:458
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x140.  src: reasoned name
struct Part {
    char unknown000[0x140];
    Member member;
};

// An object with an optional part at +0x48.  src: reasoned name
struct Owner {
    char unknown000[0x48];
    Part* part;

    Member* BSShaderProperty_QLightData() const;
};

// The part's member, or the default when there is no part.
Member* Owner::BSShaderProperty_QLightData() const
{
    return part ? &part->member : 0;
}

// @f4 0x1427bccf0  bsshader/BSShaderPropertyLightData.h:45
namespace ns_BSShaderPropertyLightData_QLightListChanged {
// Reader of a 32-bit field at offset 8 of the object in rcx.
class BSShaderPropertyLightData
{
public:
    int32_t uiLightListFence;
    int32_t uiShadowAccumFlags;
    int32_t uiLightListChanged;
public:
    int32_t QLightListChanged();
};

int32_t BSShaderPropertyLightData::QLightListChanged()
{
    return uiLightListChanged;
}
}   // namespace ns_BSShaderPropertyLightData_QLightListChanged

// @f4 0x1427bcd00  bsshader/BSShaderProperty.h:408
extern float real_3f800000;

float BSShaderProperty_QMaterialAlpha()
{
    return real_3f800000;
}

// @f4 0x1427bcd10  bsshader/shaders/BSLightingShaderMaterial.h:143
class NiTexture;
struct BSLightingShaderMaterialBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture;
    uint64_t spNormalTexture;
    NiTexture* spRimSoftLightingTexture;
    NiTexture* QRimLightingTexture();
};

NiTexture* BSLightingShaderMaterialBase::QRimLightingTexture() {
    return spRimSoftLightingTexture;
}

// @f4 0x1427bcd20  bsshader/BSShaderProperty.h:469


int BSShaderProperty::QShader() const
{
    return 0;
}


// @f4 0x1427bcd30  bsshader/shaders/BSLightingShaderMaterial.h:145
namespace ns_BSLightingShaderMaterialBase_QSoftLightingTexture {
class NiTexture;
struct BSLightingShaderMaterialBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture;
    uint64_t spNormalTexture;
    NiTexture* spRimSoftLightingTexture;
    NiTexture* QSoftLightingTexture();
};

NiTexture* BSLightingShaderMaterialBase::QSoftLightingTexture() {
    return spRimSoftLightingTexture;
}
}   // namespace ns_BSLightingShaderMaterialBase_QSoftLightingTexture

// @f4 0x1427bcd40  bsshader/BSShaderProperty.h:407
class BSShaderProperty;

void BSShaderProperty_SetMaterialAlpha(BSShaderProperty*)
{
}

// @f4 0x142b49b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderProperty {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderProperty();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderProperty()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderProperty);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderProperty

// @f4 0x142b49b80  bsshader/BSShaderProperty.cpp:147
namespace ns_init_BSShaderProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderProperty_ms_RTTI;
extern TypeInfo NiShadeProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderProperty type by name.  src: STRING "BSShaderProperty"
void init_BSShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderProperty_ms_RTTI, "BSShaderProperty", &NiShadeProperty_ms_RTTI);
}
}   // namespace ns_init_BSShaderProperty_ms_RTTI

// @f4 0x142c07fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderProperty {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderProperty()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderProperty

// @f4 0x142c07fc0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNullRootName;
void BSFixedString_dtor(void *object);

void atexit_BSShaderProperty_GetRootName_sNullRootName() { BSFixedString_dtor(&sNullRootName); }
