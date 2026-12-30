#include "f4_common.h"

// src: PC_PDB_2019 0x1413507f0
namespace BSStorageDefs { enum ErrorCode { kErrorNone = 0 }; }
class BSStorage
{
public:
    template <class T> BSStorageDefs::ErrorCode Write(T aValue);
};
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

namespace GameScript {

bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

bool GameScript_WaitingOnQuestStageItemScripts_Save(void* self, BSStorage& arStorage);
namespace QuestMgrInternal {
class WaitingOnQuestStageItemScripts
{
public:
};
}

namespace {
template <class T> class WriteIntMapFunctor
{
public:
    bool bSuccess;
    bool bKeyIsFormID;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(unsigned int auiKey, const T& akItem)
    {
        if (bKeyIsFormID)
            bSuccess = bSuccess && WriteFormIDToSave(*pStorage, auiKey);
        else
            bSuccess = bSuccess && pStorage->Write(auiKey) == BSStorageDefs::kErrorNone;
        bSuccess = bSuccess && akItem && GameScript_WaitingOnQuestStageItemScripts_Save(akItem.pPtr, *pStorage);
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template class WriteIntMapFunctor<BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount> >;

}
