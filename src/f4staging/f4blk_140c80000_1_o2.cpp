// src/f4staging/f4blk_140c80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "TESForm.h"
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESObjectREFR.h"

// @f4 0x140c81140
namespace f4m_140c81140 {
// src: checked FO4 Buffer serialization reference; target fields, calls and TESForm downcasts reconstructed from assembly and RTTI.
struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140d06bc0(unsigned*);};
class TESBoundObject:public TESForm{};class TESEffectShader:public TESForm{};TESForm* FUN_140152c90(unsigned);
struct Object{void* unk00;void* unk08;void* unk10;void* unk18;void* unk20;void* unk28;void* unk30;void* unk38;void* unk40;void* unk48;void* unk50;void* unk58;void* unk60;void* unk68;void* unk70;void* unk78;void* unk80;void* unk88;void* unk90;void* unk98;void* unka0;void* unka8;void* unkb0;void* unkb8;void* unkc0;void* unkc8;void* unkd0;void* unkd8;void* unke0;TESBoundObject* fieldE8;TESEffectShader* fieldF0;void* unkF8;void* unk100;unsigned field108,field10c,field110,field114,field118,field11c;void FUN_140c81710();void FUN_140c7c390(Buffer*);void FUN_140c81140(Buffer*);};
void Object::FUN_140c81140(Buffer* buffer){FUN_140c81710();FUN_140c7c390(buffer);buffer->FUN_140d06e20(&field108,4,4);buffer->FUN_140d06e20(&field10c,4,4);buffer->FUN_140d06e20(&field110,4,4);buffer->FUN_140d06e20(&field114,4,4);buffer->FUN_140d06e20(&field118,4,4);field118&=~0x18u;{unsigned id=0;buffer->FUN_140d06bc0(&id);fieldE8=dynamic_cast<TESBoundObject*>(FUN_140152c90(id));id=0;buffer->FUN_140d06bc0(&id);fieldF0=dynamic_cast<TESEffectShader*>(FUN_140152c90(id));}buffer->FUN_140d06e20(&field11c,4,4);}
}   // namespace f4m_140c81140

// @f4 0x140c81290
namespace f4m_140c81290 {
void FUN_140c7c490();

void FUN_140c81290(void)
{
    FUN_140c7c490();
    return;
}
}   // namespace f4m_140c81290

// @f4 0x140c812a0
namespace f4m_140c812a0 {
void FUN_140c81cf0(uint32_t*, char*, char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c812a0(char* arg0)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x20));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
    out1 = value1;
    FUN_140c81cf0(&out1, value4, value3, value2);
}
}   // namespace f4m_140c812a0

// @f4 0x140c812d0
namespace f4m_140c812d0 {
// Pushes the effect once more (the count at +0x11C) when it has the data at +0xF8.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
// src: RTTI (ShaderReferenceEffect; bases ReferenceEffect, BSTempEffect)
class ShaderReferenceEffect : public NiObject
{
public:
    void FUN_140c812d0();

    unsigned char unknown010[0xE8];
    void* unknown0F8;   // 0F8
    unsigned char unknown100[0x1C];
    uint32_t unknown11C;   // 11C
};

void ShaderReferenceEffect::FUN_140c812d0()
{
    if (unknown0F8)
        ++unknown11C;
}
}   // namespace f4m_140c812d0

// @f4 0x140c812f0
namespace f4m_140c812f0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual unsigned __int64 V65();
	char pad08[0xc8];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	char pade8[0x8];
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	char pad100[0x14];
	unsigned int u114;
	unsigned int u118;
	unsigned int u11c;
};

void FUN_1403116d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_140311af0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void FUN_140c812f0(Object* apThis)
{
	unsigned int v0 = apThis->u11c;
	if (v0)
	{
	apThis->u11c = v0 - 1;
	if (!(v0 - 1))
	{
	if (apThis->uf8)
	{
	unsigned __int64 r0 = apThis->V65();
	if (r0)
	{
	if (!((unsigned char)(apThis->u118 >> 5) & 1))
	{
	unsigned __int64 v2 = apThis->ud0;
	unsigned __int64 v1 = apThis->ue0;
	unsigned __int64 v3 = apThis->ud8;
	apThis->u114 = 0;
	unsigned __int64 r1 = apThis->V65();
	FUN_1403116d0(apThis->uf0, apThis->uf8, r1, v2, v3, v1);
	unsigned __int64 r3 = apThis->V65();
	FUN_140311af0(apThis->uf0, r3, apThis->uf8, 0);
	}
	}
	}
	}
	}
}
}   // namespace f4m_140c812f0

// @f4 0x140c813f0
namespace f4m_140c813f0 {
class ShaderReferenceEffect;

bool FUN_140c813f0(const ShaderReferenceEffect*)
{
    return true;
}
}   // namespace f4m_140c813f0

// @f4 0x140c81710
namespace f4m_140c81710 {
class NiAVObject;
class NiTexture;
class NiNode;
class TESObjectCELL;
class TESObjectREFR;
class TESEffectShader;
class BSEffectShaderData;
class ReferenceEffectController;

template <class T> class NiPointer {
    T* object;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSModelDB { struct DBTraits; }

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T, class Args> class Entry;
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };

template <class E> class EntryQueue {
public:
    void Push(E* entry);

private:
    long lock;
    E* head;
    E** tail;
};

typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef EntryDB<BSModelDB::DBTraits> ModelDB;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
template <> class EntryDB<BSTextureDB::DBTraits> {
public:
    enum { kReleaseQueueCount = 64 };
    void Release(TextureEntry* entry) {
        if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(entry))) {
            const unsigned int& previous = readQueue + (kReleaseQueueCount - 1);
            releaseQueues[previous % kReleaseQueueCount].Push(entry);
        }
    }

private:
    unsigned char stateBeforeReleaseQueues[0x22700];
    EntryQueue<TextureEntry> releaseQueues[kReleaseQueueCount];
    unsigned int readQueue;
};
}

extern BSResource::TextureDB* DAT_1458d0800;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
    ~RHandleType() {
        if (entry)
            DAT_1458d0800->Release(entry);
    }

    void Reset() {
        E* previous = entry;
        if (previous) {
            entry = 0;
            DAT_1458d0800->Release(previous);
        }
    }

private:
    E* entry;
};
}

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return this->size; }
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    void Clear(bool freeStorage) {
        T* item = static_cast<T*>(this->data);
        if (item) {
            unsigned int count = this->size;
            if (count) {
                size_t remaining = count;
                do {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            if (freeStorage)
                this->Deallocate();
            this->size = 0;
        }
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSTempEffect : public NiRefObject {
public:
    enum Type { kShaderReferenceEffect = 10 };
    Type GetType() const {
        return (*reinterpret_cast<const Dispatch* const*>(this))->getType(this);
    }

private:
    struct Dispatch {
        void (*priorSlots[47])();
        Type (*getType)(const BSTempEffect*);
    };

    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned int effectID;
};

class ReferenceEffect : public BSTempEffect {
protected:
    ReferenceEffectController* controller;
    ObjectRefHandle target;
    ObjectRefHandle aimTarget;
    uint16_t referenceFlags;
};

class BSMagicShaderParticles {
    unsigned char particleState[0x20];
};

class ShaderReferenceEffect : public ReferenceEffect {
public:
    virtual bool GetStackableMatch(BSTempEffect* effect) const;

private:
    typedef BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> TextureHandle;
    typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
    typedef BSTTuple<TextureHandle, NiPointer<NiTexture>*> TextureRequest;
    enum { kNonStackable = 1 << 6 };

    void ClearTextureRequests();

    BSMagicShaderParticles particles;
    BSTArray<TextureRequest> textureRequests;
    BSTArray<NiPointer<NiAVObject> > attachedNodes;
    BSTArray<ModelHandle> modelRequests;
    BSTArray<NiPointer<NiAVObject> > modelNodes;
    uint32_t particleHandle;
    uint16_t particleHandleFlags;
    NiPointer<NiTexture> fillTexture;
    NiPointer<NiTexture> particleTexture;
    NiPointer<NiTexture> holesTexture;
    void* textureState;
    TESEffectShader* effectShader;
    BSEffectShaderData* effectShaderData;
    NiPointer<NiAVObject> attachRoot;
    float shaderTimesAndScales[4];
    unsigned int shaderFlags;
};

static_assert(sizeof(ReferenceEffect) == 0x48, "Reference effect layout");
static_assert(sizeof(ShaderReferenceEffect) == 0x120, "Shader reference effect layout");

// src: PC_PDB_2019 0x140c81710
void ShaderReferenceEffect::ClearTextureRequests()
{
    for (unsigned int index = 0; index < textureRequests.GetSize(); ++index)
        textureRequests[index].first.Reset();
    textureRequests.Clear(true);
}
}   // namespace f4m_140c81710

// @f4 0x140c81830
namespace f4m_140c81830 {
// src: PDB 1.10.155
class SRE1830_Texture {};

// src: PDB 1.10.155
template <class T>
class SRE1830_Pointer {
public:
	T* m_pObject;
};

namespace {


// src: PDB 1.10.155
class SRE1830_BaseForm {
public:
	virtual ~SRE1830_BaseForm();
};

// src: PDB 1.10.155
class SRE1830_TexForm : public SRE1830_BaseForm {
public:
	BSFixedString TextureName;
};

// An entry of the texture database (BSResource::Entry holding a SRE1830_Pointer<SRE1830_Texture>).  src: PDB 1.10.155
struct SRE1830_DbEntry;

// One entry of SRE1830_Owner::SRE1830_RequestA: the texture DB entry plus the handle the caller asked for.
// src: PDB 1.10.155
struct SRE1830_Request {
	SRE1830_DbEntry* pEntry;
	SRE1830_Pointer<SRE1830_Texture>* spTexture;
};

// SRE1830_Owner::SRE1830_RequestA (BSTArray<SRE1830_Request, BSTArrayHeapAllocator>).  src: PDB 1.10.155
struct SRE1830_RequestArray {
	BSTArrayHeapAllocator Allocator;
	BSTArrayBase Base;
};

// One bucket of the texture DB's release queue.  src: PDB 1.10.155
struct SRE1830_Bucket {
	BSSpinLock Lock;             // 0x00
	uint32_t uiPad08;            // 0x08
	uint32_t uiPad0C;            // 0x0C
	SRE1830_DbEntry* pWrite;      // 0x10
};

// The DB's release queue: 64 buckets taken round robin, uiStep is the bucket the next release goes to.
// src: PDB 1.10.155
struct SRE1830_Queue {
	SRE1830_Bucket Buckets[64];
	volatile uint32_t uiStep;
};

// BSTextureDB's singleton object; the release queue starts at +0x22700.  src: PDB 1.10.155
struct SRE1830_EntryDB {
	uint8_t m_entryTables[0x22700];
	SRE1830_Queue ReleaseQueue;
};

extern SRE1830_EntryDB* DAT_1458d0800;

// A handle on a texture DB entry.  src: PDB 1.10.155
struct SRE1830_Handle {
	SRE1830_Handle() : pEntry(nullptr) {}

	SRE1830_DbEntry* pEntry;
};

// src: PC_PDB_2019 0x141b6e100 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
bool FUN_141b6e100(SRE1830_DbEntry* apEntry);
// src: PC_PDB_2019 0x1400f06c0 (BSResource::EntryQueue::Push)
void FUN_1400f06c0(SRE1830_Bucket* apBucket, SRE1830_DbEntry* apEntry);
// src: PC_PDB_2019 0x141c96040 (BSTextureDB::Request)
void FUN_141c96040(const char* apPath, SRE1830_Handle* apHandle, bool abArg3, bool abArg4, uint32_t auiArg5,
                   uint32_t auiArg6, bool abArg7, bool abSRGB, bool abArg9);

// src: PDB 1.10.155
struct SRE1830_Owner {

	// The ReferenceEffect base and BSMagicShaderParticles Particles take the first 0x68 bytes.
	uint8_t m_unknown00[0x68];
	SRE1830_RequestArray SRE1830_RequestA;
};

// src: PC_PDB_2019 0x140c81830
void FUN_140c81830(SRE1830_Owner* self, SRE1830_TexForm* apTexture, SRE1830_Pointer<SRE1830_Texture>* aspTexture, bool abSRGB)
{
	if (!apTexture)
		return;

	if (apTexture->TextureName.QLength() == 0)
		return;

	SRE1830_Handle hhandle;
	FUN_141c96040(apTexture->TextureName.QString(), &hhandle, true, false, 0, 0, false, abSRGB, true);

	if (hhandle.pEntry != nullptr)
	{
		SRE1830_DbEntry* pEntry = hhandle.pEntry;
		hhandle.pEntry = nullptr;

		SRE1830_RequestArray& kRequests = self->SRE1830_RequestA;
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kRequests.Allocator);
		uint32_t uiIndex = kRequests.Base.AddUninitialized(kFunctor, kRequests.Allocator.capacity,
		                                                  sizeof(SRE1830_Request));
		SRE1830_Request* pRequest = static_cast<SRE1830_Request*>(kRequests.Allocator.data) + uiIndex;
		if (pRequest)
		{
			pRequest->pEntry = pEntry;
			pRequest->spTexture = aspTexture;
		}
		else if (pEntry)
		{
			// The array did not take the entry, so it goes back to the database.
			SRE1830_EntryDB* pDB = DAT_1458d0800;
			if (FUN_141b6e100(pEntry))
			{
				uint32_t uiBucket = pDB->ReleaseQueue.uiStep + 63;
				uiBucket &= 0x3F;
				FUN_1400f06c0(&pDB->ReleaseQueue.Buckets[uiBucket], pEntry);
			}
		}
	}

	SRE1830_DbEntry* pUnqueuedEntry = hhandle.pEntry;
	if (pUnqueuedEntry)
	{
		SRE1830_EntryDB* pDB = DAT_1458d0800;
		if (FUN_141b6e100(pUnqueuedEntry))
		{
			uint32_t uiBucket = pDB->ReleaseQueue.uiStep + 63;
			uiBucket &= 0x3F;
			FUN_1400f06c0(&pDB->ReleaseQueue.Buckets[uiBucket], pUnqueuedEntry);
		}
	}
}

} // namespace
}   // namespace f4m_140c81830

// @f4 0x140c819b0
namespace f4m_140c819b0 {
extern "C" void FUN_140c81830(void* self, void* a, void* b, uint8_t flag);

struct Cls_140c819b0 {
    uint8_t unk00[0xd0];
    uint8_t unk_d0[8];
    uint8_t unk_d8[8];
    uint8_t unk_e0[0x10];
    void* unk_f0;
};

extern "C" void FUN_140c819b0(Cls_140c819b0* self)
{
    void* rdx = self->unk_f0;
    if ((*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rdx) + 0xe8) & 1) != 0) {
        return;
    }
    FUN_140c81830(self, reinterpret_cast<uint8_t*>(rdx) + 0xf8, self->unk_d0, 1);
    rdx = self->unk_f0;
    FUN_140c81830(self, reinterpret_cast<uint8_t*>(rdx) + 0x108, self->unk_d8, 0);
    rdx = self->unk_f0;
    FUN_140c81830(self, reinterpret_cast<uint8_t*>(rdx) + 0x118, self->unk_e0, 1);
}
}   // namespace f4m_140c819b0

// @f4 0x140c81a30
namespace f4m_140c81a30 {
extern bool FUN_1401cc6c0(void* arg);
extern void FUN_140c81710(void* self);
extern void FUN_140c81af0(void* self);
extern void FUN_140c82330(void* arg1, uint32_t** arg2, uint32_t arg3);

bool FUN_140c81a30(void* self)
{
    uint32_t flags = *(uint32_t*)((uint8_t*)self + 0x118);
    uint32_t shifted = flags >> 3;
    uint32_t* pShifted = &shifted;
    if ((*pShifted & 1) != 0 && FUN_1401cc6c0((uint8_t*)self + 0x48)) {
        void* result = ((void* (*)(void*))(*(void***)self)[65])(self);
        if (result == 0) {
            goto done;
        }
        {
            uint32_t flags2 = *(uint32_t*)((uint8_t*)self + 0x118);
            uint32_t shifted2 = flags2 >> 4;
            uint32_t* pShifted2 = &shifted2;
            if ((*pShifted2 & 1) != 0) {
                goto done;
            }
        }
        FUN_140c81af0(self);
        FUN_140c81710(self);
        *(uint32_t*)((uint8_t*)self + 0x118) |= 0x10;
        {
            uint32_t outFlags = *(uint32_t*)((uint8_t*)self + 0x118);
            uint8_t b = (uint8_t)(outFlags >> 4);
            b &= 1;
            return b ? true : false;
        }
    }

    if (*(uint32_t*)((uint8_t*)self + 0x78) != 0) {
        uint32_t counter = 0;
        uint32_t* counterPtr = &counter;
        FUN_140c82330((uint8_t*)self + 0x68, &counterPtr, 0);
        if (counter == *(uint32_t*)((uint8_t*)self + 0x78)) {
            *(uint32_t*)((uint8_t*)self + 0x118) |= 8;
        }
    }

done:
    {
        uint32_t outFlags = *(uint32_t*)((uint8_t*)self + 0x118);
        uint8_t b = (uint8_t)(outFlags >> 4);
        b &= 1;
        return b ? true : false;
    }
}
}   // namespace f4m_140c81a30

// @f4 0x140c81af0
namespace f4m_140c81af0 {
struct NiNode;
struct NiTexture;

struct RootNode;
struct BSEffectShaderData;

struct TargetPointer {
    TESObjectREFR* ptr;                      
    TargetPointer() : ptr(0) {}
};

struct Handle {
    uint64_t value;                             
};

__declspec(noalias) void FUN_14000ab60(Handle& handle, TargetPointer& result);

struct NiNode {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual NiNode* unk20();
};

struct BSMagicParticles {
    uint8_t unk00[0x10];                        
    uint8_t unk10;                              
    uint8_t unk11[0xf];                         
    void FUN_1401cc790(NiNode* node, uint32_t value);
};

void FUN_1403e0090(TESObjectCELL* cell, TESObjectREFR* reference, bool first, bool second);

struct RootNode {
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual NiNode* unk20();
};

struct Unk30Obj {
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unkA0();
    virtual bool unkA8();
};

struct GlobalState {
    uint8_t unk00[0x108];                       
    uint8_t unk108;                             
};

struct GlobalObj {
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unkA0(); virtual void unkA8(); virtual void unkB0(); virtual void unkB8();
    virtual void unkC0(); virtual void unkC8(); virtual void unkD0(); virtual void unkD8();
    virtual void unkE0(); virtual void unkE8(); virtual void unkF0(); virtual void unkF8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190(); virtual void unk198();
    virtual void unk1A0(); virtual void unk1A8(); virtual void unk1B0(); virtual void unk1B8();
    virtual void unk1C0(); virtual void unk1C8(); virtual void unk1D0(); virtual void unk1D8();
    virtual void unk1E0(); virtual void unk1E8(); virtual void unk1F0(); virtual void unk1F8();
    virtual void unk200(); virtual void unk208(); virtual void unk210(); virtual void unk218();
    virtual void unk220(); virtual void unk228(); virtual void unk230(); virtual void unk238();
    virtual void unk240(); virtual void unk248(); virtual void unk250(); virtual void unk258();
    virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298();
    virtual void unk2A0(); virtual void unk2A8(); virtual void unk2B0(); virtual void unk2B8();
    virtual void unk2C0(); virtual void unk2C8(); virtual void unk2D0(); virtual void unk2D8();
    virtual void unk2E0(); virtual void unk2E8(); virtual void unk2F0(); virtual void unk2F8();
    virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338();
    virtual void unk340(); virtual void unk348(); virtual void unk350(); virtual void unk358();
    virtual void unk360(); virtual void unk368(); virtual void unk370(); virtual void unk378();
    virtual void unk380(); virtual void unk388(); virtual void unk390(); virtual void unk398();
    virtual void unk3A0(); virtual void unk3A8(); virtual void unk3B0(); virtual void unk3B8();
    virtual void unk3C0(); virtual void unk3C8(); virtual void unk3D0(); virtual void unk3D8();
    virtual void unk3E0(); virtual void unk3E8(); virtual void unk3F0(); virtual void unk3F8();
    virtual void unk400(); virtual void unk408(); virtual void unk410(); virtual void unk418();
    virtual void unk420(); virtual void unk428(); virtual void unk430(); virtual void unk438();
    virtual void unk440(); virtual void unk448(); virtual void unk450();
    virtual GlobalState* unk458(int mode);
};

extern GlobalObj* DAT_145aa4388;

struct BSEffectShaderData {
    void* unk00;                                
    void* unk08;                                
};

struct TESEffectShader {
    uint8_t unk00[0xe8];                        
    uint32_t unkE8;                             
    uint8_t unkEC[8];                           
    uint8_t unkF4;                              
    BSEffectShaderData* FUN_140311570(RootNode* obj, NiTexture* a, NiTexture* b, NiTexture* c);
    unsigned int FUN_140311af0(RootNode* obj, BSEffectShaderData* data, bool flag);
};

struct ShaderReferenceEffect {
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unkA0(); virtual void unkA8(); virtual void unkB0(); virtual void unkB8();
    virtual void unkC0(); virtual void unkC8(); virtual void unkD0(); virtual void unkD8();
    virtual void unkE0(); virtual void unkE8(); virtual void unkF0(); virtual void unkF8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190(); virtual void unk198();
    virtual void unk1A0(); virtual void unk1A8(); virtual void unk1B0(); virtual void unk1B8();
    virtual void unk1C0(); virtual void unk1C8(); virtual void unk1D0(); virtual void unk1D8();
    virtual void unk1E0(); virtual void unk1E8(); virtual void unk1F0(); virtual void unk1F8();
    virtual void unk200();
    virtual RootNode* unk208();

    uint8_t pad08[0x28];                        
    Unk30Obj* targetObj;              
    Handle targetHandle;              
    uint8_t pad40[8];                           
    BSMagicParticles Particles;       
    uint8_t pad68[0x68];                        
    NiTexture* shaderTexture;         
    NiTexture* blockOutTexture;       
    NiTexture* paletteTexture;        
    uint8_t padE8[8];                           
    TESEffectShader* effectShader;    
    BSEffectShaderData* shaderData;   
    uint8_t pad100[0x18];                       
    uint32_t flags118;                          

    void StartParticleShaders();
};

extern uint8_t DAT_140c81f00;
void FUN_140c81f30();

// src: PC_PDB_2019 0x140c81af0
void ShaderReferenceEffect::StartParticleShaders()
{
    TESObjectREFR* target;
    TESObjectREFR* matched = 0;
    TargetPointer sptarget;
    FUN_14000ab60(targetHandle, sptarget);

    RootNode* root = unk208();
    target = sptarget.ptr;

    if (Particles.unk10 && root)
    {
        uint32_t applyFlags = effectShader->unkF4;
        NiNode* node = root->unk20();
        Particles.FUN_1401cc790(node, applyFlags);
        if (target && target->pParentCell)
            FUN_1403e0090(target->pParentCell, target, false, true);
    }

    bool flag = targetObj ? targetObj->unkA8() : false;

    if (target)
        matched = (target->cFormType == 0x41) ? target : 0;
    if (matched && !flag && !targetObj)
        flag = true;

    if (target == reinterpret_cast<TESObjectREFR*>(DAT_145aa4388))
    {
        if (DAT_145aa4388->unk458(0))
        {
            GlobalState* state = DAT_145aa4388->unk458(0);
            if ((static_cast<uint8_t>(~state->unk108) & 1) != 0)
                flags118 |= 1;
            else
                flags118 &= ~1u;
        }
    }

    if (!(effectShader->unkE8 & 1))
    {
        if (!shaderData)
            shaderData = effectShader->FUN_140311570(root, shaderTexture, blockOutTexture, paletteTexture);
        if (flag)
        {
            uint8_t selector = static_cast<uint8_t>(effectShader->unkE8 >> 10) & 1;
            shaderData->unk08 = selector
                ? reinterpret_cast<void*>(&FUN_140c81f30) : reinterpret_cast<void*>(&DAT_140c81f00);
        }
        effectShader->FUN_140311af0(root, shaderData, false);
    }

    if (target)
        target->DecRefCount();
}
}   // namespace f4m_140c81af0

// @f4 0x140c81e70
namespace f4m_140c81e70 {
// Texture swap bookkeeping lambda from ShaderReferenceEffect: counts the
// textures whose resource entries are ready (fetching the texture when the
// slot is still empty) and flags failed / released entries for removal.

class NiTexture;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSResource {

struct EntryBase {
    void* pUnknown00;
    unsigned int uiUnknown08;
    volatile unsigned int uiCtrl;  // shared control word; bits 28-30 hold the load state
};

template <class T, class CArgsT>
class Entry : public EntryBase {
public:
    T data;
};

template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class EntryT, class DB>
class RHandleType {
public:
    unsigned int GetState() const { return pEntry->uiCtrl & 0x70000000; }
    bool IsLoaded() const
    {
        if (!pEntry)
            return false;
        unsigned int uiState = GetState();
        return uiState == 0x30000000 || uiState == 0x40000000;
    }
    bool IsInvalid() const
    {
        bool bResult = false;
        if (pEntry) {
            unsigned int uiState = GetState();
            bResult = uiState == 0x50000000 || uiState == 0;
        }
        return bResult;
    }

    EntryT* pEntry;
};

}  // namespace BSResource

namespace BSTextureDB {
struct DBTraits {
};
typedef BSResource::EntryDB<DBTraits> DB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, DB>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DB> Handle;

void GetTextureFromHandle(NiPointer<NiTexture>& arTexture, Handle& arHandle);
}  // namespace BSTextureDB

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TexturePair {
    BSTextureDB::Handle first;
    NiPointer<NiTexture>* second;
};

struct FUN_140c81e70_Lambda {
    BSContainer::ForEachResult FUN_140c81e70(TexturePair& arPair, bool& arbRemove) const;

    unsigned int& uiLoadedCount;
};

// src: PC_PDB_2019 0x140c81e70
BSContainer::ForEachResult FUN_140c81e70_Lambda::FUN_140c81e70(TexturePair& arPair, bool& arbRemove) const
{
    if (arPair.first.IsLoaded()) {
        if (!arPair.second->m_pObject)
            BSTextureDB::GetTextureFromHandle(*arPair.second, arPair.first);
        ++uiLoadedCount;
        return BSContainer::kContinue;
    }
    arbRemove = arPair.first.IsInvalid();
    return BSContainer::kContinue;
}
}   // namespace f4m_140c81e70

// @f4 0x140c81f00
namespace f4m_140c81f00 {
// Same code as 0x140ae29d0 (matched). Original name unknown.

extern void* DAT_1458d4fc8;
extern void* DAT_1458d4fd0;
extern void* DAT_1458d4fd8;

bool FUN_140c81f00(void* const* kind)
{
    void* value = *kind;
    if (value == DAT_1458d4fc8 || value == DAT_1458d4fd0 || value == DAT_1458d4fd8) {
        return true;
    }
    return false;
}
}   // namespace f4m_140c81f00

// @f4 0x140c81f30
namespace f4m_140c81f30 {
extern "C" bool FUN_140348000(void* self);
extern "C" void* DAT_1458d4fc8;
extern "C" void* DAT_1458d4fd0;
extern "C" void* DAT_1458d4fd8;

extern "C" bool FUN_140c81f30(void* self)
{
    if (FUN_140348000(self)) {
        return true;
    }
    void* v = *reinterpret_cast<void**>(self);
    if (v == DAT_1458d4fc8 || v == DAT_1458d4fd0 || v == DAT_1458d4fd8) {
        return true;
    }
    return false;
}
}   // namespace f4m_140c81f30

// @f4 0x140c81f90
namespace f4m_140c81f90 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c81f90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c81f90
