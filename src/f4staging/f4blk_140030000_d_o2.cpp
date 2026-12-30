// src/f4staging/f4blk_140030000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14003d600
namespace f4m_14003d600 {
// Fun with the original layout; source provenance: PC_PDB_2019 0x14003d600
struct Thing;
extern "C" {
    extern Thing* DAT_1459dc028;
    extern Thing* DAT_1459dc060;
    void FUN_1400414d0(void* bodyData, const void* functor);
    void* FUN_140d6fdc0(const Thing* actor);
    void FUN_141b10d00(void* base);
    void FUN_141b10fc0(void* base);
    void FUN_141b114b0(void* alloc);
}

struct Thing;

struct SubPart {
    virtual void unused0() {}
    virtual bool check(void* a, void* b) { (void)a; (void)b; return false; }
};

struct FlagHolder {
    uint8_t pad00[0x1d8];
    uint32_t flags;
};

struct Thing {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void v79() = 0;
    virtual void v80() = 0;
    virtual void v81() = 0;
    virtual void v82() = 0;
    virtual void v83() = 0;
    virtual void v84() = 0;
    virtual void v85() = 0;
    virtual void v86() = 0;
    virtual void v87() = 0;
    virtual void v88() = 0;
    virtual void v89() = 0;
    virtual void v90() = 0;
    virtual void v91() = 0;
    virtual void v92() = 0;
    virtual void v93() = 0;
    virtual void v94() = 0;
    virtual void v95() = 0;
    virtual void v96() = 0;
    virtual void v97() = 0;
    virtual void v98() = 0;
    virtual void v99() = 0;
    virtual void v100() = 0;
    virtual void v101() = 0;
    virtual void v102() = 0;
    virtual void v103() = 0;
    virtual void v104() = 0;
    virtual void v105() = 0;
    virtual void v106() = 0;
    virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void v109() = 0;
    virtual void v110() = 0;
    virtual void v111() = 0;
    virtual void v112() = 0;
    virtual void v113() = 0;
    virtual void v114() = 0;
    virtual void v115() = 0;
    virtual void v116() = 0;
    virtual void v117() = 0;
    virtual void v118() = 0;
    virtual void v119() = 0;
    virtual void v120() = 0;
    virtual void v121() = 0;
    virtual void v122() = 0;
    virtual void v123() = 0;
    virtual void v124() = 0;
    virtual void v125() = 0;
    virtual void v126() = 0;
    virtual void v127() = 0;
    virtual void v128() = 0;
    virtual void v129() = 0;
    virtual void v130() = 0;
    virtual void v131() = 0;
    virtual void v132() = 0;
    virtual void v133() = 0;
    virtual void v134() = 0;
    virtual void v135() = 0;
    virtual void v136() = 0;
    virtual void v137() = 0;
    virtual void v138() = 0;
    virtual void* getPart(void* arg) = 0;
    uint8_t pad08[0x12];
    uint8_t type;
    uint8_t pad1b[0x35];
    SubPart sub;
    uint8_t pad58[0x278];
    uint32_t flags2d0;
    uint8_t pad2d4[0x144];
    FlagHolder* holder418;
    uint8_t pad420[0x40];
};

struct ScrapAlloc {
    void* data;
    void* scrap;
    uint32_t capacity;
};

struct Collector {
    Thing** pactor;
    bool* force;
    ScrapAlloc* alloc;
    void** result;
};

inline bool testFlag(uint32_t flags, uint32_t bit) {
    return ((flags >> bit) & 1) != 0;
}


struct ScrapArray {
    ScrapAlloc alloc;
    BSTArrayBase base;
};
// src: PC_PDB_2019 0x14003d600
void FUN_14003d600(Thing* self, Thing* arRef, bool force) {
    Thing* pactor;    void* result;    ScrapArray arr;
    Collector collect;
    pactor = (arRef->type == 0x41) ? const_cast<Thing*>(arRef) : (Thing*)0;
    if (!pactor) return;
    if (!testFlag(pactor->holder418->flags, 12)) return;
    Thing* pactorRoot = DAT_1459dc028;
    if (!pactorRoot || pactorRoot->type != 4) pactorRoot = (Thing*)0;
    Thing* modData = DAT_1459dc060;
    if (!modData || modData->type != 4) modData = (Thing*)0;
    bool early = pactor->sub.check(modData, nullptr);
    if (!early) {
        if (testFlag(pactor->flags2d0, 26)) return;
        if (pactor->sub.check(pactorRoot, nullptr)) return;
    }
    result = pactor->getPart(nullptr);
    if (!result) return;
    void* bodyData = FUN_140d6fdc0(pactor);
    if (!bodyData) return;
    arr.alloc.data = nullptr;
    arr.alloc.scrap = nullptr;
    arr.alloc.capacity = 0;
    FUN_141b10d00(&arr.base);
    collect.pactor = &pactor;
    collect.force = &force;
    collect.alloc = &arr.alloc;
    collect.result = &result;
    FUN_1400414d0(bodyData, &collect);
    if (arr.alloc.scrap) {
        FUN_141b114b0(&arr.alloc);
        arr.base.size = 0;
    }
    FUN_141b10fc0(&arr.base);
}
}   // namespace f4m_14003d600

// @f4 0x14003d770
namespace f4m_14003d770 {
// src: PC_PDB_2019 0x14003d770
// Shared/ExtraData/BGSObjectInstanceExtra.cpp

class BGSLoadFormBuffer;

struct ModArray
{
    char unk00[0x18];
    uint32_t count;     // 0x18
};

class BSDataBufferHeapAllocator;
template <int N, class Allocator> class BSTDataBuffer;
class BGSObjectInstanceExtra;

class TESForm
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual bool IsReference();             // 0x170
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual TESObjectREFR* GetObjectReference();  // 0x198
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual ModArray* GetModArray();        // 0x220

    char unk08[0x12];
    unsigned char formType;                 // 0x1a
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;  // 0x18
    unsigned short usItemIndex;             // 0x20

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

template <int N, class Allocator>
class BSTDataBuffer
{
protected:
    void FreeBuffer();
private:
    void _AllocateBuffer(unsigned int size);
    char* _AllocateBlock(unsigned char type, unsigned int size);
public:
    friend class BGSObjectInstanceExtra;
    void Initialize(unsigned int size) { data = 0; capacity = 0; _AllocateBuffer(size); }

    void* data;                             // 0x00
    uint32_t capacity;                      // 0x08
    uint32_t unk0c;                         // 0x0c
};

struct ModEntry
{
    uint32_t formID;                        // 0x00
    unsigned char unk04;                    // 0x04
    unsigned char unk05;                    // 0x05
    unsigned char unk06;                    // 0x06
    unsigned char unk07;                    // 0x07
};

extern "C"
{
    void FUN_140d06e20(void* buffer, void* data, unsigned int size, unsigned int advance);
    bool FUN_140d06bc0(void* buffer, unsigned int* formID);
    TESForm* FUN_140d06430(void* formData);
    void FUN_1400434b0(const void* buffer);
    void FUN_140044640(void* buffer, unsigned int size);
    char* FUN_140044570(void* buffer, unsigned char type, unsigned int size);
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(void* cbuffer, unsigned long long size, unsigned int align, bool unk);
    void FUN_141b0f2e0(void* cbuffer, void* ptr, bool unk);
    void* FUN_140154b60(TESForm* form, unsigned int componentType);
    unsigned int FUN_14003c640(void* self, const void* array);

    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

void BGSObjectInstanceExtra::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FUN_140d06e20(apLoadGameBuffer, &usItemIndex, 2, 2);

    TESForm* pForm = 0;
    if (usItemIndex != 0xffff)
    {
        TESForm* pLoadedForm = FUN_140d06430(reinterpret_cast<char*>(apLoadGameBuffer) + 0x28);
        if (pLoadedForm)
        {
            if (pLoadedForm->GetObjectReference())
                pForm = reinterpret_cast<TESForm*>(pLoadedForm->GetObjectReference()->data.pObjectReference);
            else if (pLoadedForm->IsReference())
                pForm = pLoadedForm;

            if (pForm)
            {
                ModArray* pArray = pForm->GetModArray();
                if (!pArray || usItemIndex >= pArray->count)
                    usItemIndex = 0xffff;
            }
            else
            {
                usItemIndex = 0xffff;
            }
        }
    }

    uint32_t uimodcount = 0;
    FUN_140d06e20(apLoadGameBuffer, &uimodcount, 4, 4);

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pOld = pValues;
    if (pOld)
    {
        const_cast<BSTDataBuffer<1, BSDataBufferHeapAllocator>*>(pOld)->FreeBuffer();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, const_cast<void*>(static_cast<const void*>(pOld)), false);
        pValues = 0;
    }

    if (uimodcount != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        BSTDataBuffer<1, BSDataBufferHeapAllocator>* pNew =
            reinterpret_cast<BSTDataBuffer<1, BSDataBufferHeapAllocator>*>(
                FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false));
        if (pNew)
        {
            pNew->Initialize(uimodcount * 8);
        }
        else
        {
            pNew = 0;
        }

        char* pData = pNew->_AllocateBlock(0, uimodcount * 8);
        pValues = pNew;

        for (uint32_t i = 0; i < uimodcount; ++i)
        {
            ModEntry* pEntry = reinterpret_cast<ModEntry*>(pData) + i;
            FUN_140d06bc0(apLoadGameBuffer, &pEntry->formID);
            FUN_140d06e20(apLoadGameBuffer, &pEntry->unk04, 1, 1);
            FUN_140d06e20(apLoadGameBuffer, &pEntry->unk05, 1, 1);

            unsigned char version = (*reinterpret_cast<unsigned char (__fastcall**)(void*)>(
                reinterpret_cast<char*>(*reinterpret_cast<void**>(apLoadGameBuffer)) + 8))(apLoadGameBuffer);
            if (version >= 0x15)
                FUN_140d06e20(apLoadGameBuffer, &pEntry->unk06, 1, 1);
            else
                pEntry->unk06 = 0;
        }

        if (pForm && pForm->formType != 0x2d)
        {
            void* pComponent = FUN_140154b60(pForm, 0x41505041);
            FUN_14003c640(this, pComponent);
        }
    }
}
}   // namespace f4m_14003d770

// @f4 0x14003d9b0
namespace f4m_14003d9b0 {
struct SavedForm;
struct FormData;
struct SavedFormDispatch
{
    void (*inheritedMethods[51])();
    FormData* (*getData)(SavedForm* form);
};
struct SavedForm
{
    SavedFormDispatch* dispatch;
};

struct SavedFormReference
{
    uint32_t formId;
    uint32_t referenceKind;
    void* owningPlugin;
    SavedForm* resolvedForm;
};

struct ImportStream
{
    void* operations;
    const uint8_t* data;
    uint64_t chunkPosition;
    uint64_t chunkSize;
    uint32_t bufferSize;
    uint32_t cursor;
    SavedFormReference owner;
};

struct ActorImport;
SavedForm* FUN_140d06430(SavedFormReference* reference);
void FUN_14003d600(ActorImport* importer, SavedForm* form, bool update);

void FUN_14003d9b0(ActorImport* importer, ImportStream* stream)
{
    SavedForm* form = FUN_140d06430(&stream->owner);
    if (form && form->dispatch->getData(form))
        FUN_14003d600(importer, form, true);
}
}   // namespace f4m_14003d9b0

// @f4 0x14003da00
namespace f4m_14003da00 {
class BGSSaveLoadBuffer {
public:
    unsigned char* uiUnknown00; // meaning unknown
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(unsigned, unsigned);
    BGSSaveLoadBuffer Buffer;
    unsigned iBufferSize;
    unsigned iBufferPosition;
    void SaveDataEndian(const void*, unsigned, unsigned, unsigned);
    template<class T>
    void SaveData(const T* values, unsigned count, unsigned flags) {
        if (count == 1) {
            T value = *values;
            unsigned end = iBufferPosition + sizeof(value);
            if (end > iBufferSize)
                ExpandBuffer(end);
            *reinterpret_cast<T*>(Buffer.uiUnknown00 + iBufferPosition) = value;
            iBufferPosition = end;
        } else {
            SaveDataEndian(values, count, sizeof(T), flags);
        }
    }
protected:
    void ExpandBuffer(unsigned);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BSDataBufferHeapAllocator;
template<int N, class Allocator> class BSTDataBuffer {
public:
    const unsigned char* uiUnknown00; // meaning unknown
    unsigned uiUnknown08; // meaning unknown
};

namespace BGSMod { namespace Attachment {
struct Instance {
    unsigned uiUnknown00; // meaning unknown
    unsigned char uiUnknown04; // meaning unknown
    unsigned char uiUnknown05; // meaning unknown
    unsigned char uiUnknown06; // meaning unknown
};
}}

class BGSObjectInstanceExtra : public BSExtraData {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// src: PC_PDB_2019 0x14003da00
void BGSObjectInstanceExtra::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveData(&usItemIndex, 1, 0);

    unsigned uimodcount = 0;
    const BGSMod::Attachment::Instance* mods;
    unsigned& count = uimodcount;
    if (pValues) {
        const unsigned char* data = pValues->uiUnknown00;
        if (data) {
            const unsigned* header = reinterpret_cast<const unsigned*>(data + pValues->uiUnknown08);
            if (header) {
                unsigned offset = 0;
                for (unsigned i = 0; i < 1; ++i, ++header) {
                    unsigned char type = reinterpret_cast<const unsigned char*>(header)[3];
                    if (type == 0) {
                        mods = reinterpret_cast<const BGSMod::Attachment::Instance*>(data + offset);
                        count = (*header & 0xffffff) / sizeof(*mods);
                        goto saveModCount;
                    }
                    if (type == 0xff)
                        break;
                    offset += *header & 0xffffff;
                }
            }
        }
        count = 0;
    }
    mods = 0;

saveModCount:
    apSaveGameBuffer->SaveData(&uimodcount, 1, 0);

    if (mods) {
        for (unsigned i = 0; i < uimodcount; ++i) {
            const BGSMod::Attachment::Instance& mod = mods[i];
            apSaveGameBuffer->SaveFormID(mod.uiUnknown00, 0);
            apSaveGameBuffer->SaveData(&mod.uiUnknown04, 1, 0);
            apSaveGameBuffer->SaveData(&mod.uiUnknown05, 1, 0);
            apSaveGameBuffer->SaveData(&mod.uiUnknown06, 1, 0);
        }
    }
}
}   // namespace f4m_14003da00

// @f4 0x14003dba0
namespace f4m_14003dba0 {
extern "C" void FUN_140324450(void* recipient, void* context, const void* self);

void DispatchIfValid(const void* self, void* recipient, void* context) // src: target disassembly
{
    if (recipient != 0) {
        const uint8_t* fields = static_cast<const uint8_t*>(self);
        if (*reinterpret_cast<void* const*>(fields + 0x18) != 0 ||
            *reinterpret_cast<const uint16_t*>(fields + 0x20) != 0xffff) {
            FUN_140324450(recipient, context, self);
        }
    }
}
}   // namespace f4m_14003dba0

// @f4 0x14003dbe0
namespace f4m_14003dbe0 {
extern bool FUN_14003e6f0(const void* left, const void* right, uint32_t flags, void* context);
// src: RTTI for BGSObjectInstanceExtra, reasoned comparison of equal extra-data types.
bool CompareObjectInstanceExtra(const void* left, const void* right)
{
    if (right && *(static_cast<const uint8_t*>(right) + 0x12) ==
                     *(static_cast<const uint8_t*>(left) + 0x12)) {
        return FUN_14003e6f0(left, right, 0, 0);
    }
    return true;
}
}   // namespace f4m_14003dbe0

// @f4 0x14003dc10
namespace f4m_14003dc10 {
struct ModAttachmentData;

struct ExtraData
{
    virtual ~ExtraData();

    ExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct BGSObjectInstanceExtra : ExtraData
{
    ModAttachmentData* attachments;
    uint16_t instanceIndex;

    bool FUN_14003dc10(const ExtraData* other) const;
};

bool FUN_14003e6f0(const BGSObjectInstanceExtra* instance,
    const BGSObjectInstanceExtra* other, uint16_t index, uint16_t otherIndex);

bool BGSObjectInstanceExtra::FUN_14003dc10(const ExtraData* other) const
{
    if (other->type == type)
    {
        const BGSObjectInstanceExtra* instance = static_cast<const BGSObjectInstanceExtra*>(other);
        return FUN_14003e6f0(this, instance, instanceIndex, instance->instanceIndex);
    }
    return true;
}
}   // namespace f4m_14003dc10

// @f4 0x14003dc40
namespace f4m_14003dc40 {
void* FUN_14003dc40(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14003dc40

// @f4 0x14003dc50
namespace f4m_14003dc50 {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t value;
};

// FUN_14003dc50: true when the entry's value differs from the value behind the pointer.  src: reasoned name (placeholder kept)
int FUN_14003dc50(uint32_t** reference, Entry* entry)
{
    return entry->value != **reference;
}
}   // namespace f4m_14003dc50

// @f4 0x14003dc70
namespace f4m_14003dc70 {
void* FUN_14003dc70(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14003dc70

// @f4 0x14003dc80
namespace f4m_14003dc80 {
extern "C" int FUN_140011500(void* p);

int FUN_14003dc80(void** self)
{
    FUN_140011500(self[0]);
    return 1;
}
}   // namespace f4m_14003dc80

// @f4 0x14003dcb0
namespace f4m_14003dcb0 {
extern "C" int FUN_1400115b0(void* p);

int FUN_14003dcb0(void** self)
{
    FUN_1400115b0(self[0]);
    return 1;
}
}   // namespace f4m_14003dcb0

// @f4 0x14003dd40
namespace f4m_14003dd40 {
extern "C" int FUN_1402f2cd0(void* a, void* b, void* c, uint8_t d);

struct S {
    int* counter;    // +0
    void* p8;        // +8
    void* p10;       // +0x10
    uint8_t* p18;    // +0x18
};

int FUN_14003dd40(S* self, void* arg)
{
    uint8_t v = *self->p18;
    void* p10 = self->p10;
    int* counter = self->counter;
    void* p8 = self->p8;
    int r = FUN_1402f2cd0(arg, p8, p10, v);
    *counter += r;
    return 1;
}
}   // namespace f4m_14003dd40

// @f4 0x14003dda0
namespace f4m_14003dda0 {
extern "C" int FUN_1402f2df0(void* a, void* b, void* c, uint8_t d);

struct S {
    int* counter;    // +0
    void* p8;        // +8
    void* p10;       // +0x10
    uint8_t* p18;    // +0x18
};

int FUN_14003dda0(S* self, void* arg)
{
    uint8_t v = *self->p18;
    void* p10 = self->p10;
    int* counter = self->counter;
    void* p8 = self->p8;
    int r = FUN_1402f2df0(arg, p8, p10, v);
    *counter += r;
    return 1;
}
}   // namespace f4m_14003dda0

// @f4 0x14003dde0
namespace f4m_14003dde0 {
// addr: 0x14003dde0
// src: reasoned

extern const char DAT_142c4bde0[];
extern int FormatTextBuffer(char* dest, uint64_t cap, const char* fmt, ...);
extern uint32_t FUN_1402f3290(void* owner, void* arg, const char* text);

uint32_t FUN_14003dde0(void* owner, uint8_t tag, void* arg)
{
    uint32_t ret = 0;
    if (owner) {
        const char* text = 0;
        if (tag) {
            char buffer[8];
            FormatTextBuffer(buffer, ret + 8, DAT_142c4bde0, static_cast<uint32_t>(tag));
            text = buffer;
        }
        ret = FUN_1402f3290(owner, arg, text);
    }
    return ret;
}
}   // namespace f4m_14003dde0

// @f4 0x14003de60
namespace f4m_14003de60 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();

// src: RTTI (class name)
class NiNode
{
public:
    NiNode(unsigned int capacity) throw();
    virtual ~NiNode();
    virtual void DeleteThis();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0x10, true);
    }

    volatile long refCount;
    char pad0c[0x140 - 0xc];
};

struct NiNodePtr_14003de60
{
    NiNode* object;

    NiNodePtr_14003de60& operator=(NiNode* node) throw()
    {
        NiNode* old = object;
        if (old != node)
        {
            if (node)
                _InterlockedIncrement(&node->refCount);
            object = node;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct NodeList_14003de60
{
    char pad000[8];
    NiNodePtr_14003de60 nodes[103];
    uint32_t count;     // 0x340
};

struct Source_14003de60
{
    char pad00[8];
    void* model;
};

struct Object_14003de60
{
    char pad00[0x50];
    char name[8];
};

int FUN_141b42170(void* name);
void* FUN_1400e1500(void* model, uint32_t index);
NiNode* FUN_141b94b00(void* object);

struct Collector_14003de60
{
    Source_14003de60* source;
    uint32_t* index;
    NodeList_14003de60* list;

    int FUN_14003de60(Object_14003de60* object);
};

int Collector_14003de60::FUN_14003de60(Object_14003de60* object)
{
    if (FUN_141b42170(object->name))
    {
        void* found = FUN_1400e1500(source->model, (*index)++);
        if (found)
        {
            NiNode* node = FUN_141b94b00(found);
            list->nodes[list->count++] = node;
        }
        else
        {
            NiNode* node = new NiNode(0);
            list->nodes[list->count++] = node;
        }
    }
    return 1;
}
}   // namespace f4m_14003de60

// @f4 0x14003df90
namespace f4m_14003df90 {
struct FixedString
{
    const char* entry;
};

struct ItemForm
{
    unsigned char stateBeforeName[0x50];
    FixedString name;
};

struct ItemFilter;
struct ItemCountVisitor
{
    uint32_t* total;
    ItemFilter* filter;
};

struct ItemEntry
{
    uint32_t index;
    uint8_t variant;
};

uint32_t FUN_141b42170(const FixedString* string);
int FUN_1400431d0(char* buffer, size_t length, const char* format, ...);
uint32_t FUN_1402f3290(ItemForm* item, ItemFilter* filter, const char* variant);

inline uint32_t CountMatchingItems(ItemForm* item, ItemFilter* filter, uint8_t variant)
{
    uint32_t count = 0;
    if (item)
    {
        char label[8];
        const char* variantLabel = 0;
        if (variant != 0)
        {
            FUN_1400431d0(label, sizeof(label), "%u", static_cast<unsigned int>(variant));
            variantLabel = label;
        }
        count = FUN_1402f3290(item, filter, variantLabel);
    }
    return count;
}

uint32_t FUN_14003df90(ItemCountVisitor* visitor, ItemForm* item, const ItemEntry& entry)
{
    if (FUN_141b42170(&item->name))
    {
        ItemFilter* filter = visitor->filter;
        const uint32_t count = CountMatchingItems(item, filter, entry.variant);
        *visitor->total += count;
    }
    return 1;
}
}   // namespace f4m_14003df90
