// Functions of game/savegame/buffers/BGSLoadGameSubBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <string.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "TESForm.h"
#include "shared/BGSSaveLoadScrapBuffer.h"
#include "types/BGSLoadFormData.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140d07330  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:49
namespace ns_BGSLoadGameSubBuffer_LoadCharController {
class bhkCharacterController;
class AIProcess;

// Slot 0 is the virtual destructor; AsReference is slot 0x33, GetFormEditorID slot 0x3A.
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual TESObjectREFR* AsReference();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;

    uint32_t GetFormID() const { return iFormID; }
};

class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;

    // The actor's current AI process (+0x300).
    AIProcess* GetCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300); }
};

class ScrapHeap;
class BGSLoadGameBuffer {
public:
    BGSLoadGameBuffer();
    virtual ~BGSLoadGameBuffer();

    void* Buffer_pBuffer;
    ScrapHeap* Buffer_pScrapHeap;
    void* unk18;
    void* unk20;
};

class BGSLoadFormData {
public:
    BGSLoadFormData();

    void* unk00;
    void* unk08;
    TESForm* pForm;
    void* unk18;
    void* unk20;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

class AIProcess {
public:
    void LoadCharController(BGSLoadFormBuffer* apBuffer);
};

void SaveGameWarning(const char* format, ...);


class BGSLoadGameSubBuffer {
public:
    void CreateLoadFormData(BGSLoadFormBuffer& arBuffer, TESForm* apForm);
    void LoadCharController(TESForm* apForm);

    BGSSaveLoadBuffer Buffer;
};

// src: PC_PDB_2019 0x140d07330
void BGSLoadGameSubBuffer::LoadCharController(TESForm* apForm)
{
    BGSLoadFormBuffer lfb;
    CreateLoadFormData(lfb, apForm);
    TESObjectREFR* ref = apForm->AsReference();
    if (ref) {
        Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            if (actor->GetCharController())
                actor->GetCurrentProcess()->LoadCharController(&lfb);
            else
                SaveGameWarning("Mobile Object '%s' %08X with queued char controller does not have one to load", apForm->GetFormEditorID(), apForm->GetFormID());
        } else {
            SaveGameWarning("Reference '%s' %08X with queued char controller is not a mobile object", apForm->GetFormEditorID(), apForm->GetFormID());
        }
    } else {
        SaveGameWarning("Form '%s' %08X with queued char controller is not a reference", apForm->GetFormEditorID(), apForm->GetFormID());
    }
}
}   // namespace ns_BGSLoadGameSubBuffer_LoadCharController

// @f4 0x140d07b50  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:227
namespace ns_BGSSaveLoadQueuedSubBufferMap_QueueSubBuffer {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

unsigned int GetVariableSizedValueSize(unsigned int auiValue);
void SaveVariableSizedValueToBuffer(char* apBuffer, unsigned int auiValue);


class BGSSaveLoadBuffer
{
public:
    BGSSaveLoadBuffer() : pBuffer(0) {}

    void AllocateBuffer(unsigned int auiSize);

    char* pBuffer;   // name is a guess
};

class BGSLoadGameSubBuffer
{
public:
    BGSSaveLoadBuffer Buffer;
};





template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey), 0);
        return uiCRC;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
               const typename Traits::value_type& aValue, PreviousValueFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool SetAt(const Key& aKey, const Value& aValue) { return this->SetAtImpl(aKey, aValue); }
};

enum QUEUED_SUB_BUFFER_TYPE
{
};

class BGSSaveLoadQueuedSubBufferMap
{
public:
    void QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType, BGSLoadFormBuffer* apLoadFormBuffer, TESForm* apParentForm);

    BSTHashMap<TESForm*, BGSLoadGameSubBuffer, BSTDefaultScatterTable> QueuedSubBuffers[3];
};

// src: PC_PDB_2019 0x140d07b50
void BGSSaveLoadQueuedSubBufferMap::QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType, BGSLoadFormBuffer* apLoadFormBuffer,
                                                   TESForm* apParentForm)
{
    BGSLoadGameSubBuffer subBuffer;
    unsigned int uiDataSize;
    // Copy the sub-buffer: its header byte, the data size, then the data.
    {
        unsigned char ucHeader;   // first byte of the sub-buffer (meaning unknown)
        apLoadFormBuffer->LoadDataEndian(&ucHeader, 1, 1);
        uiDataSize = apLoadFormBuffer->LoadVariableSizedValue();
        if (uiDataSize)
        {
            unsigned int uiSizeBytes = GetVariableSizedValueSize(uiDataSize);
            subBuffer.Buffer.AllocateBuffer(uiDataSize + 1 + uiSizeBytes);
            char* pBuffer = subBuffer.Buffer.pBuffer;
            char* pData = pBuffer + 1;
            *pBuffer = ucHeader;
            SaveVariableSizedValueToBuffer(pData, uiDataSize);
            memcpy(pData + uiSizeBytes, apLoadFormBuffer->Buffer.pBuffer + apLoadFormBuffer->iBufferPosition, uiDataSize);
            apLoadFormBuffer->iBufferPosition += uiDataSize;
        }
    }
    if (uiDataSize)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(88), false, 0, 0);
        TESForm* pform = apParentForm ? apParentForm : apLoadFormBuffer->GetForm();
        QueuedSubBuffers[aeType].SetAt(pform, subBuffer);
    }
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_QueueSubBuffer
