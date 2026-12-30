// src: PC_PDB_2019 0x1405d8020
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSQuestObjective.h"
#include "types/BGSLocation.h"
#include "types/QueuedPromoteQuestTask.h"

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;

    void ExpandBuffer(uint32_t auiNewSize);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiStartPos);
    void SaveFormID(const TESForm* apForm, uint32_t auiStartPos = 0);
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue);
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiStartPos);

    template <typename T>
    void SaveData(const T* apData, uint32_t auiSize = sizeof(T), uint32_t auiStartPos = 0) {
        if (auiSize == sizeof(T) && auiStartPos == 0) {
            T kData = *apData;
            uint32_t uiNewPos = uiBufferPosition + sizeof(T);
            if (uiNewPos > uiBufferSize) {
                ExpandBuffer(uiNewPos);
            }
            *reinterpret_cast<T*>(pBuffer + uiBufferPosition) = kData;
            uiBufferPosition = uiNewPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiStartPos);
        }
    }
};

#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    uint8_t cFormID[3];
    uint32_t iChangeFlags;
    uint8_t FormInfo;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader kHeader;

    bool HasChangeFlag(uint32_t auiBit) const {
        return ((kHeader.iChangeFlags >> auiBit) & 1u) != 0;
    }
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        pLock->LockForRead();
    }

    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

struct TESQuestStage {
    uint8_t cPad00[0x18];
    uint16_t usIndex;
    uint8_t cFlags;
};


class BGSQuestInstanceText {
public:
    void SaveGame(BGSSaveFormBuffer* apBuffer) const;
};

class BGSStoryEvent {
public:
    void SaveGame(BGSSaveGameBuffer* apBuffer) const;
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

struct lambda_5b4d7653ebb31ef07cbd58b968724462 {
    BGSSaveFormBuffer* pBuffer;
};

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint8_t cPad0c[0x24];

    template <class F>
    void ForEachImpl(const F& arFunc) const;
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        unsigned int,
        BGSLocation*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned int>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >,
        8> > LocationMapBase;

struct ObjectiveConstIterator {
    BGSQuestObjective* const* pCur;
    ObjectiveConstIterator(BGSQuestObjective* const* apCur) : pCur(apCur) {}
    BGSQuestObjective* operator*() const { return *pCur; }
    ObjectiveConstIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const ObjectiveConstIterator& arOther) const { return pCur != arOther.pCur; }
};

struct ObjectiveArray : BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> {
    ObjectiveConstIterator begin() const {
        BGSQuestObjective* const* p = 0;
        if (size != 0) p = static_cast<BGSQuestObjective* const*>(data);
        return ObjectiveConstIterator(p);
    }
    ObjectiveConstIterator end() const { return ObjectiveConstIterator(size == 0 ? 0 : static_cast<BGSQuestObjective* const*>(data) + size); }
};

class TESQuest : public TESForm {
public:
    struct SaveAliasFunctor {
        BGSSaveFormBuffer* pBuffer;
        uint32_t* pIndex;
    };

    uint8_t cPad20[0x38 - sizeof(TESForm)];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> kInstanceText;
    uint32_t uiInstanceData;
    uint8_t cPad54[0x90 - 0x54];
    LocationMapBase kLocationMap;
    uint8_t cPadC0[0xd0 - (0x90 + sizeof(LocationMapBase))];
    BSReadWriteLock kAliasLock;
    uint8_t cPadD8[0xf0 - 0xd8];
    float fDelayTime;
    uint16_t usFlags;
    uint8_t cPadF6[0x100 - 0xf6];
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> kExecutedStages;
    ObjectiveArray kObjectives;
    uint8_t cPad130[0x2b0 - 0x130];
    uint32_t uiField2B0;
    uint16_t usPad2B4;
    uint8_t cAlreadyRun;
    uint8_t cPad2B7[0x2c8 - 0x2b7];
    BGSStoryEvent* pStoryEvent;
    QueuedPromoteQuestTask* pField2D0;

    void ForEachAliasedRef(const SaveAliasFunctor& arFunc) const;
    void SaveLocations(BGSSaveFormBuffer* apBuffer, uint32_t& ruiCount) const {
        const LocationMapBase* pLoc = &kLocationMap;
        ruiCount = pLoc->uiSize - pLoc->uiFreeCount;
        apBuffer->SaveData(&ruiCount);
        if (ruiCount != 0) {
            lambda_5b4d7653ebb31ef07cbd58b968724462 kLocFunc = { apBuffer };
            pLoc->ForEachImpl(kLocFunc);
        }
    }
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
};

void TESQuest::SaveGame(BGSSaveFormBuffer* apBuffer) {
    TESForm::SaveGame(apBuffer);

    if (apBuffer->HasChangeFlag(1)) {
        apBuffer->SaveData(&usFlags);
    }

    if (apBuffer->HasChangeFlag(2)) {
        apBuffer->SaveData(&fDelayTime);
    }

    if ((apBuffer->kHeader.iChangeFlags & 0x80000000u) != 0) {
        const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>* pStages = &kExecutedStages;
        uint32_t uiCount = pStages ? kExecutedStages.size : 0;
        apBuffer->SaveVariableSizedValue(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            TESQuestStage* const* ppStages = static_cast<TESQuestStage* const*>(pStages->data);
            uint16_t usIndex = ppStages[i]->usIndex;
            uint8_t cFlags = ppStages[i]->cFlags & 1;
            apBuffer->SaveData(&usIndex);
            apBuffer->SaveData(&cFlags);
        }
    }

    if (apBuffer->HasChangeFlag(29)) {
        uint32_t uiStart = apBuffer->StartVariableSizedValue();
        uint32_t uiCount = 0;
        for (ObjectiveConstIterator kIt = kObjectives.begin(), kEnd = kObjectives.end(); kIt != kEnd; ++kIt) {
            BGSQuestObjective* pObj = *kIt;
            int32_t iState = pObj->cState;
            if (iState != 0) {
                uint32_t uiIndex = pObj->usIndex;
                apBuffer->SaveData(&uiIndex);
                apBuffer->SaveDataEndian(&iState, 4, 4, 0);
                ++uiCount;
            }
        }
        apBuffer->SaveVariableSizedValue(uiCount, uiStart);
    }

    if (apBuffer->HasChangeFlag(28)) {
        BSAutoReadLock kLock(kAliasLock);
        bool bHasData = (pField2D0 != 0);
        apBuffer->SaveData(&bHasData);
        uint32_t uiCount = 0;
        apBuffer->SaveData(&uiField2B0);
        {
            SaveAliasFunctor kFunc = { apBuffer, &uiCount };
            ForEachAliasedRef(kFunc);
        }
        SaveLocations(apBuffer, uiCount);
        bool bHasEvent = false;
        if (pStoryEvent) {
            bHasEvent = true;
            apBuffer->SaveData(&bHasEvent);
            pStoryEvent->SaveGame(apBuffer);
        } else {
            apBuffer->SaveData(&bHasEvent);
        }
    }

    if (apBuffer->HasChangeFlag(27)) {
        apBuffer->SaveData(&uiInstanceData);
        const BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>* pText = &kInstanceText;
        uint32_t uiCount = pText ? kInstanceText.size : 0;
        apBuffer->SaveVariableSizedValue(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            static_cast<BGSQuestInstanceText* const*>(pText->data)[i]->SaveGame(apBuffer);
        }
    }

    if (apBuffer->HasChangeFlag(26)) {
        apBuffer->SaveData(&cAlreadyRun);
    }
}
