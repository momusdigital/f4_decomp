// Functions of shared/tesforms/character/CreatureSounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/CREATURE_SOUND.h"
#include "enums/BSContainer.h"

// @f4 0x1405a1880  shared/tesforms/character/CreatureSounds.cpp:32
namespace ns_CreatureSounds_LoadCreatureSoundV2 {
class TESFile;
class BGSSoundDescriptorForm;
class BGSKeyword;

extern int TESFile_GetTESChunk(TESFile* self);
extern bool TESFile_GetChunkData_uint(TESFile* self, void* apData, unsigned int auiMaxSize);
extern bool TESFile_NextChunk(TESFile* self);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize, unsigned int auiNewAllocSize, unsigned int auiElemSize);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESFile {
public:
    int GetTESChunk() { return TESFile_GetTESChunk(this); }
    bool GetChunkData(void* apData, unsigned int auiMaxSize) { return TESFile_GetChunkData_uint(this, apData, auiMaxSize); }
    bool NextChunk() { return TESFile_NextChunk(this); }
};

struct CREATURE_SOUND {
    CREATURE_SOUND() : pSound(0), pKeyword(0) {}
    BGSSoundDescriptorForm* pSound;
    BGSKeyword* pKeyword;
};

struct HeapFunctor {
    const void* const* table;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void SetAllocSize(unsigned auiNewAllocSize) {
        HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
        BSTArrayBase_SetAllocSize(this, &functor, capacity, auiNewAllocSize, sizeof(T));
        functor.table = BSTArrayBase_IAllocatorFunctor_vftable;
    }
    void Add(const T& item) {
        HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.table = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (static_cast<T*>(data) + index) T(item);
    }
};

class CreatureSounds {
public:
    bool LoadCreatureSoundV2(TESFile& arFile, bool& arbSkipChunkAdvance);

    BSTArray<CREATURE_SOUND> ConsciousLoopsA;
    bool StopLoopWhenUnconscious;
};

// src: PC_PDB_2019 0x1405a1880
bool CreatureSounds::LoadCreatureSoundV2(TESFile& arFile, bool& arbSkipChunkAdvance)
{
    bool bResult = true;
    bool bUnknownChunk = false;
    int chunk = arFile.GetTESChunk();
    ConsciousLoopsA.Clear();
    unsigned uiarraySize = 0;
    arFile.GetChunkData(&uiarraySize, 4);
    ConsciousLoopsA.SetAllocSize(uiarraySize);
    arFile.NextChunk();
    unsigned uisoundID = 0;
    unsigned uikeywordID = 0;
    CREATURE_SOUND localCreatureSound;
    bool bDone = false;
    do {
        chunk = arFile.GetTESChunk();
        if (chunk == 'E2SC')
            bDone = true;
        else
        switch (chunk) {
        case 'D2SC':
            arFile.GetChunkData(&uisoundID, 4);
            localCreatureSound.pSound = reinterpret_cast<BGSSoundDescriptorForm*>(static_cast<size_t>(uisoundID));
            ConsciousLoopsA.Add(localCreatureSound);
            localCreatureSound = CREATURE_SOUND();
            break;
        case 'K2SC':
            arFile.GetChunkData(&uikeywordID, 4);
            localCreatureSound.pKeyword = reinterpret_cast<BGSKeyword*>(static_cast<size_t>(uikeywordID));
            break;
        default:
            bUnknownChunk = true;
            bResult = false;
            bDone = true;
            break;
        }
    } while (!bDone && arFile.NextChunk());
    bool bFound = false;
    if (chunk == 'E2SC' && arFile.NextChunk() && arFile.GetTESChunk() == 'F2SC') {
        bool temp = false;
        arFile.GetChunkData(&temp, 1);
        StopLoopWhenUnconscious = temp != false;
        bFound = true;
    }
    arbSkipChunkAdvance = !bFound || bUnknownChunk;
    return bResult;
}
}   // namespace ns_CreatureSounds_LoadCreatureSoundV2

// @f4 0x1405a1a60  shared/tesforms/character/CreatureSounds.cpp:96
namespace ns_CreatureSounds_InitCreatureSounds {
// Hands an array of form ids to the routine that resolves them, when there is a form to resolve
// them against.  With no form there is nothing to answer for - the id of a form is only meaningful
// inside the file that defines it - so this returns without doing anything at all, and it is the
// array's own owner that carries on.  Otherwise the form's slot is what goes to the resolver: it
// reads through that slot twice - the form it holds, then the form's own data - to find the file
// each id belongs to, and never replaces what the slot holds.
// src: no name is recoverable for this function.  Its only data cross-reference is the unwind entry
// that describes this very range - a pair of four-byte relative addresses, not a table of routines,
// so it belongs to no class's table and nothing points at it by name; it reads no string and holds
// no table of its own, and it has a single caller.  The class named below is not a guess - the
// routine it calls is TESForm::GetFile and TESForm::AddCompileIndex by their own names in the
// executable, and the value carried here is the form those calls run on.

struct FormIdArray;   // owns the array of form ids; this function never looks inside it
struct TESForm;       // the form whose file those ids are resolved against; not looked inside here

// Resolves every id in the array against the file of the form the given slot holds, and answers
// whether it managed to.  It is given the slot rather than the form because it reads the form
// through it, once per entry.
bool BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ForEach_lambda_4031924e(FormIdArray* owner, TESForm** const& formSlot);

void CreatureSounds_InitCreatureSounds(FormIdArray* owner, TESForm* apOwner)
{
    if (apOwner)
    {
        BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ForEach_lambda_4031924e(owner, &apOwner);
    }
}
}   // namespace ns_CreatureSounds_InitCreatureSounds

// @f4 0x1405a1a90  shared/tesforms/character/CreatureSounds.cpp:136
namespace ns_CreatureSounds_Copy {
extern "C" void BSTArray_CopyTo_CREATURE_SOUND(void* self, void* other);

struct CreatureSounds {
    void* ConsciousLoopsA_pBuffer;
    uint32_t ConsciousLoopsA_iAllocSize;
    uint32_t pad0c;
    uint32_t ConsciousLoopsA_iSize;
    uint32_t pad14;
    uint8_t StopLoopWhenUnconscious;
};

extern "C" void CreatureSounds_Copy(CreatureSounds* self, CreatureSounds* apCopy)
{
    if (self->ConsciousLoopsA_pBuffer != nullptr) {
        reinterpret_cast<BSTArrayHeapAllocator*>(self)->Deallocate();
        self->ConsciousLoopsA_iSize = 0;
    }
    if (apCopy != nullptr) {
        BSTArray_CopyTo_CREATURE_SOUND(apCopy, self);
        self->StopLoopWhenUnconscious = apCopy->StopLoopWhenUnconscious;
    }
}
}   // namespace ns_CreatureSounds_Copy

// @f4 0x1405a1ae0  shared/tesforms/character/CreatureSounds.cpp:150
namespace ns_CreatureSounds_PickCreatureSound {

namespace BSStringPool {
    struct Entry;
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

extern BSFixedString awakeTagC;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* pResult = 0;
        if (size) {
            pResult = static_cast<const T*>(data);
        }
        return pResult;
    }

    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
};

struct CREATURE_SOUND {
    const BGSSoundDescriptorForm* pSound;
    const BGSKeyword* pKeyword;
};

class CreatureSounds {
public:
    const BGSSoundDescriptorForm* PickCreatureSound(const BSFixedString& arTag, const BGSKeyword* apFilterKeyword) const;

    BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator> ConsciousLoopsA;
    bool StopLoopWhenUnconscious;
};

// src: PC_PDB_2019 0x1405a1ae0
const BGSSoundDescriptorForm* CreatureSounds::PickCreatureSound(const BSFixedString& arTag, const BGSKeyword* apFilterKeyword) const
{
    const BGSSoundDescriptorForm* pFilteredSound = 0;
    const BGSSoundDescriptorForm* pDefaultSound = 0;

    if (arTag == awakeTagC) {
        const CREATURE_SOUND* pIter = ConsciousLoopsA.begin();
        const CREATURE_SOUND* pEnd = ConsciousLoopsA.end();

        if (pIter != pEnd) {
            do {
            const BGSKeyword* pKeyword = pIter->pKeyword;
            if (pKeyword == apFilterKeyword) {
                pFilteredSound = pIter->pSound;
                break;
            }
            if (!pDefaultSound && !pKeyword) {
                pDefaultSound = pIter->pSound;
            }
            ++pIter;
        } while (pIter != pEnd);
        }
    }

    return pFilteredSound ? pFilteredSound : pDefaultSound;
}
}   // namespace ns_CreatureSounds_PickCreatureSound

// @f4 0x1405a1b40  shared/tesforms/character/CreatureSounds.cpp:178
namespace ns_CreatureSounds_QAwakeTag {
extern void* awakeTagC;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459dabe0.
void* CreatureSounds_QAwakeTag()
{
    return &awakeTagC;
}
}   // namespace ns_CreatureSounds_QAwakeTag

// @f4 0x1405a1b50  shared/tesforms/character/CreatureSounds.cpp:110
void* CreatureSounds_lambda_4031924e_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1405a1b60  shared/tesforms/character/CreatureSounds.cpp:101
class TESFile;



struct ActorValueInfo;
ActorValueInfo* BGSAudio_GetSoundDescriptor_uint(uint32_t formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

struct KeywordValue {
    ActorValueInfo* value;
    BGSKeyword* keyword;
};

struct OwnerRef {
    TESForm* form;
};

struct KeywordResolver {
    uint32_t CreatureSounds_lambda_4031924e_operator_call(KeywordValue* entry);

    OwnerRef* owner;
};

// Resolves the entry's plugin form ids against the owner's file.
uint32_t KeywordResolver::CreatureSounds_lambda_4031924e_operator_call(KeywordValue* entry) {
    uint32_t id = 0;
    TESForm* form = owner->form;
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry->value));
    if (id && form) {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        entry->value = BGSAudio_GetSoundDescriptor_uint(id);
    }
    form = owner->form;
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry->keyword));
    if (id && form) {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        entry->keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(id));
    }
    return 1;
}

// @f4 0x1405a1c90  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool CreatureSounds_lambda_babdac70_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1405a1d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreatureSounds_lambda_a9248766_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CreatureSounds_lambda_a9248766_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CreatureSounds_lambda_a9248766_operator_call

// @f4 0x1405a1d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreatureSounds_lambda_a9248766_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CreatureSounds_lambda_a9248766_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CreatureSounds_lambda_a9248766_helper_func_cdecl

// @f4 0x1405a1da0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CREATURE_SOUND {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// One 16-byte item of the array.
struct Unknown_Item {
    uint64_t unk00;
    uint64_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_CREATURE_SOUND(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = arDestArray->size;
        for (auto& item : *source) {
            if (i < count) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_CREATURE_SOUND

// @f4 0x1405a1f40  bscore/BSTArray.h:700
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ForEach_lambda_4031924e {
class TESFile;



TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void* BGSAudio_GetSoundDescriptor_uint(uint32_t formID);

struct KeywordEntry {
    union {
        uint32_t formID;
        void* form;
    };
    union {
        uint32_t keywordID;
        BGSKeyword* keyword;
    };
};

struct LoadContext {
    TESForm* owner;
};

struct KeywordEntryArray {
    KeywordEntry* begin() { return size == 0 ? 0 : data; }
    KeywordEntry* end() { return size == 0 ? 0 : data + size; }

    uint32_t BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ForEach_lambda_4031924e(LoadContext** context);

    KeywordEntry* data;
    uint64_t unk08;
    uint32_t size;
};

// Resolves the stored form IDs after load.
uint32_t KeywordEntryArray::BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ForEach_lambda_4031924e(LoadContext** functor) {
    for (KeywordEntry* it = begin(), *last = end(); it != last; ++it) {
        uint32_t id = 0;
        TESForm* owner = (*functor)->owner;
        id = it->formID;
        if (id && owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            it->form = BGSAudio_GetSoundDescriptor_uint(id);
        }
        owner = (*functor)->owner;
        id = it->keywordID;
        if (id && owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            it->keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(id));
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ForEach_lambda_4031924e

// @f4 0x1405a2170  bscore/BSTArray.inl:584
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_Add(PairEntryArray* array, const CREATURE_SOUND& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<CREATURE_SOUND*>(array->data) + index) CREATURE_SOUND(aValue);
    return index;
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_Add

// @f4 0x1405a21e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_AddUninitialized {
struct CREATURE_SOUND;  // CREATURE_SOUND

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CREATURE_SOUNDArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CREATURE_SOUND) */);
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405a2220  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_Clear {
struct CREATURE_SOUND;  // CREATURE_SOUND

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CREATURE_SOUNDArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_Clear

// @f4 0x1405a22a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1405a22e0  bscore/BSTArray.inl:380
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetSize {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct LocalQuaternion
{
    LocalQuaternion() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct LocalPinnedArrayAllocator
{
    // Allocate
    bool BSTArrayHeapAllocator_Allocate(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool BSTArrayHeapAllocator_Reallocate(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray : public LocalPinnedArrayAllocator
{
    unsigned int uiSize;

    // SetSize
    bool BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetSize(unsigned int aiNewSize);
};

static inline void ConstructItems(LocalQuaternion* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) LocalQuaternion;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray::BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = BSTArrayHeapAllocator_Allocate(aiNewSize, sizeof(LocalQuaternion));
                }
                else
                {
                    bResult = BSTArrayHeapAllocator_Reallocate(aiNewSize, uiOldSize, 0, 0, sizeof(LocalQuaternion));
                }
                if (bResult)
                {
                    ConstructItems((LocalQuaternion*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((LocalQuaternion*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_SetSize

// @f4 0x1429d5730  shared/tesforms/character/CreatureSounds.cpp:22
namespace ns_init_awakeTagC {
class BSFixedString;

extern BSFixedString awakeTagC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_awakeTagC();
extern int atexit_atonexit(void (*cleanup)());

void init_awakeTagC()
{
    BSFixedString_ctor_char(&awakeTagC, "enum_awake");
    atexit_atonexit(atexit_awakeTagC);
}
}   // namespace ns_init_awakeTagC

// @f4 0x142b6e160
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char awakeTagC;
void BSFixedString_dtor(void *object);

void atexit_awakeTagC() { BSFixedString_dtor(&awakeTagC); }
