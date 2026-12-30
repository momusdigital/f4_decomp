// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/TBO_InstanceData.h"

// @f4 0x140089dc0  shared/extradata/ExtraDataList.cpp:17469
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

enum EXTRA_DATA_TYPE {
    kExtraData_TextDisplayData = 0x99
};

extern const char str_empty[];  // ""

// src: PC_PDB_2019 (class name)
template <class T, int MAX, class Policy>
class BSStringT {
public:
    BSStringT() : pString(nullptr), sLen(0), sMax(0) {}
    ~BSStringT()
    {
        T* pData = pString;
        if (pData) {
            MemoryManager::GetSingleton().Deallocate(pData, false);
        }
    }

    const T* c_str() const { return pString ? pString : str_empty; }

    T* pString;            // 00
    unsigned short sLen;   // 08
    unsigned short sMax;   // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

// src: PC_PDB_2019 (class name).  Reasoned fields.
class TESQuest;
class ExtraTextDisplayData : public BSExtraData {
public:
    ExtraTextDisplayData();
    virtual ~ExtraTextDisplayData();

    // A name set by the player or a quest wins over a generated one.
    bool HasCustomName() const { return (usFlags & 1) || pDisplayName || pOwnerQuest; }

    char pad18[0x20 - 0x18];
    const char* pDisplayName;  // 20
    TESQuest* pOwnerQuest;         // 28
    char pad30[0x48 - 0x30];
};

// ExtraTextDisplayData::SetCustomName (InitializeTextIfEmpty in the symbol map)
void ExtraTextDisplayData_SetCustomName_char(ExtraTextDisplayData* apExtra, const char* apName);

class TESBoundObject;

// src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (class name)
class BGSObjectInstanceExtra {
public:
    bool GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apData, BSString& arName);
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetDisplayNameFromInstanceData(BGSObjectInstanceExtra* pinstextra, TESBoundObject* apObject,
                                        const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& spdata);
};

// src: PC_PDB_2019 0x140089dc0
void ExtraDataList::SetDisplayNameFromInstanceData(
    BGSObjectInstanceExtra* pinstextra, TESBoundObject* apObject,
    const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& spdata)
{
    ExtraTextDisplayData* pExtra =
        static_cast<ExtraTextDisplayData*>(ExtraDataList_GetExtraData(this, kExtraData_TextDisplayData));
    if (pExtra && pExtra->HasCustomName()) {
        return;
    }

    BSString strgeneratedName;
    if (pinstextra->GenerateName(*apObject, spdata.get(), strgeneratedName)) {
        if (!pExtra) {
            pExtra = new ExtraTextDisplayData();
            AddExtra(pExtra);
        }
        ExtraTextDisplayData_SetCustomName_char(pExtra, strgeneratedName.c_str());
    } else {
        RemoveExtra(kExtraData_TextDisplayData);
    }
}
