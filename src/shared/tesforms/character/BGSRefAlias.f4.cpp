// Functions of shared/tesforms/character/BGSRefAlias in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/TESCondition.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/TESObjectCELL.h"
#include "types/TESPackage.h"
#include "types/TESFaction.h"
#include "types/BGSMessage.h"
#include "types/BGSLocation.h"
#include "types/BGSStoryEvent.h"
#include "types/BSFixedStringCS.h"
#include "AIProcess.h"
#include "types/Calendar.h"
#include "types/BaseExtraList.h"
#include "types/TESContainer.h"

// @f4 0x14057a030  shared/tesforms/character/BGSRefAlias.cpp:165
namespace ns_BGSRefAlias_dtor {
// BGSRefAlias destructor: frees the owned fill data, removes this alias from the global alias maps (deleting the
// mapped values), then runs the base alias destructor.  src: RTTI (vtables of BGSRefAlias and BGSBaseAlias)

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// A mapped value deleted through its virtual destructor.
struct AliasObject {
    virtual ~AliasObject();
};

// A mapped value that is a heap array.
struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct AliasEntry {
    void* key;
    void* value;
    AliasEntry* next;
};

struct AliasMap {
    AliasEntry* Find(void* key)
    {
        AliasEntry* result = 0;
        if (entries) {
            uint32_t hash = (uint32_t)((uint64_t)key >> 3);
            AliasEntry* e = &entries[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool GetAt(void* key, void*& value)
    {
        AliasEntry* e = Find(key);
        bool found = e != 0;
        if (found)
            value = e->value;
        return found;
    }

    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    AliasEntry* sentinel;
    void* allocator;
    AliasEntry* entries;
};

extern AliasMap BGSBaseAlias_AllForceIntoMap_at_8;
extern AliasMap BGSRefAlias_AllContainersMap_at_8;
extern AliasMap BGSRefAlias_AllSpellArraysMap_at_8;
extern AliasMap BGSRefAlias_AllFactionArraysMap_at_8;
extern AliasMap BGSRefAlias_AllPackageArraysMap_at_8;
extern AliasMap BGSRefAlias_AllKeywordDataMap_at_8;
extern AliasMap BGSRefAlias_AllDisplayNamesMap_at_8;
extern AliasMap BGSRefAlias_AllOverridePacksMap_at_8;
extern AliasMap BGSRefAlias_AllLinkedAliasAMap_at_8;
extern AliasMap AllDeathItemMap_at_8;
extern AliasMap AllForcedVoiceMap_at_8;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void TESCondition_dtor(void* fill);
void BGSBaseAlias_RemoveFromLinkedExternalMap(void* alias);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(AliasMap* map, AliasEntry* entries, uint32_t hash, void** key, uint32_t* removed);

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias() {}

    BSFixedString aliasName;
    uint64_t pOwningQuest;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    ~BGSRefAlias();

    TESCondition* fillData;
};

BGSRefAlias::~BGSRefAlias()
{
    void* fill = fillData;
    if (fill) {
        TESCondition_dtor(fill);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(fill, false);
    }

    uint32_t hash;
    {
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)this, 0);
        if (BGSBaseAlias_AllForceIntoMap_at_8.entries) {
            AliasEntry* e = &BGSBaseAlias_AllForceIntoMap_at_8.entries[size_t(hash) & (BGSBaseAlias_AllForceIntoMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSBaseAlias_AllForceIntoMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSBaseAlias_AllForceIntoMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSBaseAlias_AllForceIntoMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSBaseAlias_AllForceIntoMap_at_8.sentinel);
            }
        }
    }
    {
        void* found;
        if (BGSRefAlias_AllContainersMap_at_8.GetAt(this, found)) {
            AliasObject* value = (AliasObject*)found;
            if (value)
                delete value;
        if (BGSRefAlias_AllContainersMap_at_8.entries) {
            AliasEntry* e = &BGSRefAlias_AllContainersMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (BGSRefAlias_AllContainersMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSRefAlias_AllContainersMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSRefAlias_AllContainersMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSRefAlias_AllContainersMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSRefAlias_AllContainersMap_at_8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (BGSRefAlias_AllSpellArraysMap_at_8.GetAt(this, found)) {
            AliasArray* value = (AliasArray*)found;
            if (value) {
                if (value->data) {
                    value->Deallocate();
                    value->size = 0;
                }
                BSTArrayBase_dtor(value);
                BSTArrayHeapAllocator_dtor(value);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(value, false);
            }
        if (BGSRefAlias_AllSpellArraysMap_at_8.entries) {
            AliasEntry* e = &BGSRefAlias_AllSpellArraysMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (BGSRefAlias_AllSpellArraysMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSRefAlias_AllSpellArraysMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSRefAlias_AllSpellArraysMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSRefAlias_AllSpellArraysMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSRefAlias_AllSpellArraysMap_at_8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (BGSRefAlias_AllOverridePacksMap_at_8.GetAt(this, found)) {
            AliasObject* value = (AliasObject*)found;
            if (value)
                delete value;
        if (BGSRefAlias_AllOverridePacksMap_at_8.entries) {
            AliasEntry* e = &BGSRefAlias_AllOverridePacksMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (BGSRefAlias_AllOverridePacksMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSRefAlias_AllOverridePacksMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSRefAlias_AllOverridePacksMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSRefAlias_AllOverridePacksMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSRefAlias_AllOverridePacksMap_at_8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (BGSRefAlias_AllLinkedAliasAMap_at_8.GetAt(this, found)) {
            AliasArray* value = (AliasArray*)found;
            if (value) {
                if (value->data) {
                    value->Deallocate();
                    value->size = 0;
                }
                BSTArrayBase_dtor(value);
                BSTArrayHeapAllocator_dtor(value);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(value, false);
            }
        if (BGSRefAlias_AllLinkedAliasAMap_at_8.entries) {
            AliasEntry* e = &BGSRefAlias_AllLinkedAliasAMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (BGSRefAlias_AllLinkedAliasAMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSRefAlias_AllLinkedAliasAMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSRefAlias_AllLinkedAliasAMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSRefAlias_AllLinkedAliasAMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSRefAlias_AllLinkedAliasAMap_at_8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (BGSRefAlias_AllFactionArraysMap_at_8.GetAt(this, found)) {
            AliasArray* value = (AliasArray*)found;
            if (value) {
                if (value->data) {
                    value->Deallocate();
                    value->size = 0;
                }
                BSTArrayBase_dtor(value);
                BSTArrayHeapAllocator_dtor(value);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(value, false);
            }
        if (BGSRefAlias_AllFactionArraysMap_at_8.entries) {
            AliasEntry* e = &BGSRefAlias_AllFactionArraysMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (BGSRefAlias_AllFactionArraysMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSRefAlias_AllFactionArraysMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSRefAlias_AllFactionArraysMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSRefAlias_AllFactionArraysMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSRefAlias_AllFactionArraysMap_at_8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (BGSRefAlias_AllPackageArraysMap_at_8.GetAt(this, found)) {
            AliasArray* value = (AliasArray*)found;
            if (value) {
                if (value->data) {
                    value->Deallocate();
                    value->size = 0;
                }
                BSTArrayBase_dtor(value);
                BSTArrayHeapAllocator_dtor(value);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(value, false);
            }
        if (BGSRefAlias_AllPackageArraysMap_at_8.entries) {
            AliasEntry* e = &BGSRefAlias_AllPackageArraysMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (BGSRefAlias_AllPackageArraysMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSRefAlias_AllPackageArraysMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSRefAlias_AllPackageArraysMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSRefAlias_AllPackageArraysMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSRefAlias_AllPackageArraysMap_at_8.sentinel);
            }
        }
        }
    }
    {
        void* found;
        if (BGSRefAlias_AllKeywordDataMap_at_8.GetAt(this, found)) {
            AliasObject* value = (AliasObject*)found;
            if (value)
                delete value;
        if (BGSRefAlias_AllKeywordDataMap_at_8.entries) {
            AliasEntry* e = &BGSRefAlias_AllKeywordDataMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (BGSRefAlias_AllKeywordDataMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSRefAlias_AllKeywordDataMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSRefAlias_AllKeywordDataMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSRefAlias_AllKeywordDataMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSRefAlias_AllKeywordDataMap_at_8.sentinel);
            }
        }
        }
    }
    {
        if (BGSRefAlias_AllDisplayNamesMap_at_8.entries) {
            AliasEntry* e = &BGSRefAlias_AllDisplayNamesMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (BGSRefAlias_AllDisplayNamesMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == BGSRefAlias_AllDisplayNamesMap_at_8.sentinel) {
                            if (prev)
                                prev->next = BGSRefAlias_AllDisplayNamesMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++BGSRefAlias_AllDisplayNamesMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != BGSRefAlias_AllDisplayNamesMap_at_8.sentinel);
            }
        }
    }

    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler[0x100d])
        BGSBaseAlias_RemoveFromLinkedExternalMap(this);

    {
        if (AllDeathItemMap_at_8.entries) {
            AliasEntry* e = &AllDeathItemMap_at_8.entries[size_t((uint32_t)((uint64_t)this >> 3)) & (AllDeathItemMap_at_8.capacity - 1)];
            if (e->next) {
                AliasEntry* prev = 0;
                do {
                    if (e->key == this) {
                        AliasEntry* next = e->next;
                        if (next == AllDeathItemMap_at_8.sentinel) {
                            if (prev)
                                prev->next = AllDeathItemMap_at_8.sentinel;
                            e->next = 0;
                        } else {
                            e->next = 0;
                            memcpy_s(e, sizeof(AliasEntry), next, sizeof(AliasEntry));
                            next->next = 0;
                        }
                        ++AllDeathItemMap_at_8.freeCount;
                        break;
                    }
                    prev = e;
                    e = e->next;
                } while (e != AllDeathItemMap_at_8.sentinel);
            }
        }
    }

    void* key = this;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(&AllForcedVoiceMap_at_8, AllForcedVoiceMap_at_8.entries, (uint32_t)((uint64_t)this >> 3), &key, &hash);
}
}   // namespace ns_BGSRefAlias_dtor

// @f4 0x14057b100  shared/tesforms/character/BGSRefAlias.cpp:251
namespace ns_BGSRefAlias_ApplyToRef {
// src: PDB 1.10.155
class TESQuest;
class SpellItem;
class BGSRefAlias;
class Actor;



class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool includeBuffered);
};

template<class T, class Allocator> class BSTArray;

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned handle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    unsigned uiAliasID;
    unsigned uiFlags;
    unsigned short eFillType;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    struct GenericFillData {
        uint64_t iData1;
        uint64_t iData2;
        uint64_t iData3;
    } FillData;
    TESCondition* pConditions;
    void ApplyToRef(RefHandle ahRef, bool abRecalc) const;
};




class ExtraDataList {
public:
    bool IsInAlias(const BGSRefAlias* alias) const;
    class ExtraTextDisplayData* GetTextData() const;

    unsigned refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool HasNonStartsEnabledAlias() const;
    bool GetRefRespawns() const;
    void AddQuestAlias(TESQuest*, const BGSRefAlias*, const BSTArray<TESPackage*, BSTArrayHeapAllocator>*);
    void AddAliasContainerToInventory(class TESContainer*, TESQuest*, unsigned);
    void SetTextData(BGSMessage*, TESQuest*, unsigned);
    void UpdateCachedAttractFormFlag();
    bool HasRadioExtra() const;
    Actor* AsActor();

    char referenceComponents[0x88];
    TESObjectCELL* pParentCell;
    char referenceData[0x40];
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class Actor : public TESObjectREFR {
public:
    bool ShouldReset(unsigned hours, bool checkRespawn) const;
    void HandleActorReset(bool recalc);
    void SetFactionRank(TESFaction*, char);
    bool AddSpell(SpellItem*);
    void EndInterruptPackage(bool evaluate);
    void EvaluatePackage(bool force, bool reset);

    char actorComponents[0x1f0];
    AIProcess* pCurrentProcess;
    char processData[0x134];
    unsigned uiFlags;
    unsigned uiMoreFlags;
    char actorRuntimeData[0x34];
    unsigned iLastSeenTime;
};

inline Actor* TESObjectREFR::AsActor() {
    const unsigned characterFormType = 65;
    return cFormType == characterFormType ? static_cast<Actor*>(this) : nullptr;
}

class TESQuest : public TESForm {
public:
    unsigned GetNextInstanceID() const {
        return pStartEventData ? uiCurrentInstanceID + 1 : uiCurrentInstanceID;
    }

    char questComponents[0x30];
    unsigned uiCurrentInstanceID;
    char questData[0x27c];
    const BGSStoryEvent* pStartEventData;
};




class ExtraTextDisplayData : public BSExtraData {
public:
    bool CanReplace(const TESQuest* quest, unsigned instance) const {
        if (pOwnerQuest && (pOwnerQuest != quest || uiOwnerInstance == instance))
            return false;
        return !(usFlags & 1) || !DisplayName.QLength();
    }

    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    unsigned uiOwnerInstance;
};

template<class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    T* m_pObject;
};

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(RefHandle& handle, NiPointer<T>& result);
    typedef T Object;
};

template<class Manager>
class BSPointerHandleSmartPointer : public NiPointer<typename Manager::Object> {
public:
    explicit BSPointerHandleSmartPointer(RefHandle& handle) {
        Manager::GetSmartPointer(handle, *this);
    }
};

class AliasReference {
public:
    // Own the reference acquired by the handle lookup.
    explicit AliasReference(NiPointer<TESObjectREFR>& source) : object(source.m_pObject) {}
    ~AliasReference() {
        if (object)
            object->DecRefCount();
    }

    operator TESObjectREFR*() const { return object; }
    TESObjectREFR* operator->() const { return object; }

private:
    TESObjectREFR* object;
};

namespace RadioManager {
    void RegisterRadioTransmitter(TESObjectREFR& ref, unsigned formID, TESObjectREFR* parent);
}

template<unsigned Bit>
inline bool TestFlag(unsigned flags) {
    return (flags >> Bit) & 1;
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};

template<class T>
struct AliasMap {
    struct Entry {
        const BGSRefAlias* Key;
        T* Value;
        Entry* pNext;
    };

    static Entry* Find(const BGSRefAlias* alias, Entry* const& pTable, const unsigned& uiSize,
                       Entry* const& pTerminator) {
        if (!pTable)
            return nullptr;
        unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(alias) >> 3);
        Entry* entry = pTable + (hash & (uiSize - 1));
        if (!entry || !entry->pNext)
            return nullptr;
        const Entry* end = pTerminator;
        Entry* result = nullptr;
        do {
            if (entry->Key == alias) {
                result = entry;
                break;
            }
            entry = entry->pNext;
        } while (entry && entry != end);
        return result;
    }

    static bool Get(const BGSRefAlias* alias, Entry* const& table, const unsigned& size,
                    Entry* const& end, T*& value) {
        const Entry* found = Find(alias, table, size, end);
        if (!found)
            return false;
        value = found->Value;
        return true;
    }
};

typedef AliasMap<TESContainer> Containers;
typedef AliasMap<BSTArray<SpellItem*, BSTArrayHeapAllocator> > Spells;
typedef AliasMap<BSTArray<TESFaction*, BSTArrayHeapAllocator> > Factions;
typedef AliasMap<const BSTArray<TESPackage*, BSTArrayHeapAllocator> > Packages;
typedef AliasMap<BGSMessage> DisplayNames;

extern unsigned BGSRefAlias_AllContainersMap_uiSize, BGSRefAlias_AllSpellArraysMap_uiSize, BGSRefAlias_AllFactionArraysMap_uiSize, BGSRefAlias_AllPackageArraysMap_uiSize, BGSRefAlias_AllDisplayNamesMap_uiSize;
extern Containers::Entry *BGSRefAlias_AllContainersMap_pTable, *BGSRefAlias_AllContainersMap_pTerminator;
extern Spells::Entry *BGSRefAlias_AllSpellArraysMap_pTable, *BGSRefAlias_AllSpellArraysMap_pTerminator;
extern Factions::Entry *BGSRefAlias_AllFactionArraysMap_pTable, *BGSRefAlias_AllFactionArraysMap_pTerminator;
extern Packages::Entry *BGSRefAlias_AllPackageArraysMap_pTable, *BGSRefAlias_AllPackageArraysMap_pTerminator;
extern DisplayNames::Entry *BGSRefAlias_AllDisplayNamesMap_pTable, *BGSRefAlias_AllDisplayNamesMap_pTerminator;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern TES* tes_2;
enum MEM_CONTEXT { MC_GAME_QUESTS = 108 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

bool TESForm_IsCreated(const TESForm*);

struct AutoMemContext {
    explicit AutoMemContext(MEM_CONTEXT context) : iOldMemContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = iOldMemContext; }
    const MEM_CONTEXT iOldMemContext;
};


typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

inline bool TESObjectREFR::HasRadioExtra() const {
    const unsigned char radioExtraType = 0x64;
    ExtraDataList* extra = spExtraList;
    BSAutoReadLock lock(extra->ExtraRWLock);
    return extra->ExtraData.HasExtra(radioExtraType);
}

// src: PC_PDB_2019 0x14057b100
void BGSRefAlias::ApplyToRef(RefHandle ahRef, bool abRecalc) const {
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
    BGSMessage* displayName = nullptr;
    AutoMemContext memoryContext(MC_GAME_QUESTS);
    BSPointerHandleSmartPointer<RefManager> spref(ahRef);
    AliasReference ref(spref);
    if (ref && !ref->spExtraList->IsInAlias(this)) {
        Actor* actor = ref->AsActor();
        TESObjectCELL* parentCell;
        if (abRecalc && actor && !actor->HasNonStartsEnabledAlias() &&
            !TestFlag<12>(actor->uiMoreFlags) && !TESForm_IsCreated(actor) &&
            (TestFlag<11>(actor->iFormFlags) || !(parentCell = actor->pParentCell) ||
             !tes_2->IsCellLoaded(parentCell, false)) &&
            actor != TESObjectREFR_pPlayerRefr) {
            if (!actor->iLastSeenTime ||
                (actor->GetRefRespawns() && actor->ShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), true)))
                actor->HandleActorReset(true);
        }

        const BSTArray<TESPackage*, BSTArrayHeapAllocator>* packages = nullptr;
        Packages::Get(this, BGSRefAlias_AllPackageArraysMap_pTable, BGSRefAlias_AllPackageArraysMap_uiSize, BGSRefAlias_AllPackageArraysMap_pTerminator, packages);
        ref->AddQuestAlias(pOwningQuest, this, packages);
        if (actor) {
            BSTArray<TESFaction*, BSTArrayHeapAllocator>* factions;
            if (Factions::Get(this, BGSRefAlias_AllFactionArraysMap_pTable, BGSRefAlias_AllFactionArraysMap_uiSize, BGSRefAlias_AllFactionArraysMap_pTerminator, factions) && factions)
                for (unsigned index = 0; index < factions->size; ++index)
                    actor->SetFactionRank((*factions)[index], 0);

            BSTArray<SpellItem*, BSTArrayHeapAllocator>* spells;
            if (Spells::Get(this, BGSRefAlias_AllSpellArraysMap_pTable, BGSRefAlias_AllSpellArraysMap_uiSize, BGSRefAlias_AllSpellArraysMap_pTerminator, spells) && spells)
                for (unsigned index = 0; index < spells->size; ++index)
                    actor->AddSpell((*spells)[index]);
            if (actor->pCurrentProcess && !actor->pCurrentProcess->QTalkingtoPC()) {
                if (actor != TESObjectREFR_pPlayerRefr || !actor->pCurrentProcess->IsRunningRunOnce()) {
                    if (!TestFlag<4>(actor->uiFlags))
                        actor->EndInterruptPackage(false);
                    actor->EvaluatePackage(false, false);
                }
                actor->pCurrentProcess->SetProcedureEvalTimer(0.0f);
            }
        }

        TESContainer* container;
        if (Containers::Get(this, BGSRefAlias_AllContainersMap_pTable, BGSRefAlias_AllContainersMap_uiSize, BGSRefAlias_AllContainersMap_pTerminator, container) &&
            container && container->uiNumContainerObjects)
            ref->AddAliasContainerToInventory(container, pOwningQuest, uiAliasID);

        DisplayNames::Get(this, BGSRefAlias_AllDisplayNamesMap_pTable, BGSRefAlias_AllDisplayNamesMap_uiSize, BGSRefAlias_AllDisplayNamesMap_pTerminator, displayName);

        if (displayName || TestFlag<14>(uiFlags)) {
            unsigned instance = pOwningQuest->GetNextInstanceID();
            const ExtraTextDisplayData* text = ref->spExtraList->GetTextData();
            if (!text || text->CanReplace(pOwningQuest, instance))
                ref->SetTextData(displayName, pOwningQuest, instance);
        }

        if (pOwningQuest && ref->HasRadioExtra())
            RadioManager::RegisterRadioTransmitter(*ref, pOwningQuest->iFormID, nullptr);
        ref->UpdateCachedAttractFormFlag();
    }
}
}   // namespace ns_BGSRefAlias_ApplyToRef

// @f4 0x14057b600  shared/tesforms/character/BGSRefAlias.cpp:370
#pragma push_macro("AllDisplayNamesMap")
#pragma push_macro("AllFactionArraysMap")
#pragma push_macro("AllSpellArraysMap")
namespace ns_BGSRefAlias_RemoveFromRef {
class TESQuest : public TESForm {};
class SpellItem;
class TESBoundObject;
class BGSRefAlias;
struct BSReadLockGuard {
  BSReadWriteLock *pLock;
  explicit BSReadLockGuard(BSReadWriteLock *lock) : pLock(lock) {
    lock->LockForRead();
  }
  ~BSReadLockGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
class ExtraDataList {
public:
  unsigned __int64 refCount;
  BaseExtraList data;
  BSReadWriteLock lock;
  bool IsInAlias(const BGSRefAlias *) const;
  void ClearMatchingTextData(BGSMessage *, TESQuest *, TESBoundObject *);
  bool HasExtra(unsigned char type) {
    BSReadLockGuard guard(&lock);
    return data.HasExtra(type);
  }
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xe0 - 0x30];
  TESBoundObject *pObjectReference;
  char extraState[24];
  ExtraDataList *extraList;
  void RemoveQuestAlias(const BGSRefAlias *);
  void UpdateCachedAttractFormFlag();
};
class Actor : public TESObjectREFR {
public:
  void EvaluatePackage(bool, bool);
  void SetFactionRank(TESFaction *, char);
  bool RemoveSpell(SpellItem *);
};
namespace RadioManager {
void UnregisterRadioTransmitter(TESObjectREFR &, unsigned);
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 108; }
  ~MemoryContext() { etMemContextS = previous; }
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *operator[](unsigned i) const { return static_cast<T **>(data)[i]; }
};
template <class T> struct AliasEntry {
  const BGSRefAlias *key;
  T *value;
  AliasEntry *next;
};
template <class T> class AliasTable {
public:
  unsigned flags, capacity, freeCount, freePosition;
  AliasEntry<T> *sentinel;
  void *allocator;
  AliasEntry<T> *entries;
  AliasEntry<T> *Locate(const BGSRefAlias *const &alias) const {
    AliasEntry<T> *found = 0;
    if (entries) {
      unsigned hash =
          static_cast<unsigned>(reinterpret_cast<size_t>(alias) >> 3);
      AliasEntry<T> *entry = entries + (size_t(hash) & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == alias) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool Lookup(const BGSRefAlias *const &alias, T *&result) const {
    AliasEntry<T> *found = Locate(alias);
    bool hit = found != 0;
    if (hit)
      result = found->value;
    return hit;
  }
};
typedef AliasArray<TESFaction> Factions;
typedef AliasArray<SpellItem> Spells;
#define AllFactionArraysMap BGSRefAlias_AllFactionArraysMap_at_8
#define AllSpellArraysMap BGSRefAlias_AllSpellArraysMap_at_8
#define AllDisplayNamesMap BGSRefAlias_AllDisplayNamesMap_at_8
extern AliasTable<Factions> AllFactionArraysMap;
extern AliasTable<Spells> AllSpellArraysMap;
extern AliasTable<BGSMessage> AllDisplayNamesMap;
class BGSBaseAlias {
public:
  virtual ~BGSBaseAlias();
  BSFixedString AliasName;
  TESQuest *pOwningQuest;
  unsigned uiAliasID, uiFlags;
  unsigned short eFillType;
  bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
class BGSRefAlias : public BGSBaseAlias {
public:
  void RemoveFromRef(ObjectRefHandle ahRef) const;
};
// src: PC_PDB_2019 0x14057b600
void BGSRefAlias::RemoveFromRef(ObjectRefHandle ahRef) const {
  MemoryContext context;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(ahRef, spref);
  if (spref) {
    if (spref->extraList->IsInAlias(this)) {
      Actor *actor =
          spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
      if (actor) {
        actor->EvaluatePackage(false, false);
        Factions *factions = 0;
        AllFactionArraysMap.Lookup(this, factions);
        if (factions)
          for (unsigned i = 0; i < factions->size; ++i)
            actor->SetFactionRank((*factions)[i], -1);
        Spells *spells = 0;
        AllSpellArraysMap.Lookup(this, spells);
        if (spells)
          for (unsigned i = 0; i < spells->size; ++i)
            actor->RemoveSpell((*spells)[i]);
      }
      BGSMessage *message = 0;
      AllDisplayNamesMap.Lookup(this, message);
      if (TestFlag(17))
        spref->extraList->ClearMatchingTextData(message, pOwningQuest,
                                                spref->pObjectReference);
      if (pOwningQuest && spref->extraList->HasExtra(100))
        RadioManager::UnregisterRadioTransmitter(*spref, pOwningQuest->iFormID);
      spref->RemoveQuestAlias(this);
      spref->UpdateCachedAttractFormFlag();
    }
  }
}
}   // namespace ns_BGSRefAlias_RemoveFromRef
#pragma pop_macro("AllDisplayNamesMap")
#pragma pop_macro("AllFactionArraysMap")
#pragma pop_macro("AllSpellArraysMap")
