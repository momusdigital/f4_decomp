// Functions of game/script/bindings/BGSGameBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/BGSListForm.h"
#include "types/ScrapHeap.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

// @f4 0x1413c05f0  game/script/bindings/BGSGameBindings.cpp:348
namespace ns_GameScript_st_Game_FindClosestReferenceOfAnyTypeInList {
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiItemSize);

// The thread scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        BSTArrayBase_InitialReserve(this, kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->pBuffer)
        {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->uiBufferSize, sizeof(T));
        if (uiIndex != 0xffffffff)
        {
            T* pItem = this->pBuffer + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }
};





class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// src: PC_PDB_2019 (TESForm)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot28();
    virtual void Slot30();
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
    virtual bool IsBoundObject() const;

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};


template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};



template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};


// The list visitor that collects every bound object of a form list.
struct CollectBoundObjects
{
    BSScrapArray<TESBoundObject*>* pBoundObjects;
};

void BGSListForm_ForEachInList_lambda_0f6520bf(BGSListForm* apList, CollectBoundObjects& arFunctor);

class TES
{
public:
    bool FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arBaseObjects, const NiPoint3& arCenter, float afRadius, NiPointer<TESObjectREFR>& aspRefOut) const;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot28();
    virtual void Slot30();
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
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

extern TES* tes_2;
extern const char str_None_or_invalid_form_list_passed_in_to_F[];
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

namespace GameScript
{
// src: PC_PDB_2019 0x1413c05f0
TESObjectREFR* st_Game_FindClosestReferenceOfAnyTypeInList(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, BGSListForm* arg1, float arg2, float arg3, float arg4, float arg5)
{
    TESObjectREFR* result = 0;
    if (arg1)
    {
        BSScrapArray<TESBoundObject*> boundObjects(arg1->QSizeOfArray());
        CollectBoundObjects collector;
        collector.pBoundObjects = &boundObjects;
        BGSListForm_ForEachInList_lambda_0f6520bf(arg1, collector);
        if (boundObjects.size != 0)
        {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = BSUntypedPointerHandle_21_5_hNull;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
            NiPoint3 center;
            center.x = arg2;
            center.y = arg3;
            center.z = arg4;
            if (tes_2->FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius(boundObjects, center, arg5, spref))
                result = spref;
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_None_or_invalid_form_list_passed_in_to_F), auiStackID, BSScript::Severity_Error);
    }
    return result;
}
} // namespace GameScript
}   // namespace ns_GameScript_st_Game_FindClosestReferenceOfAnyTypeInList

// @f4 0x1413c09b0  game/script/bindings/BGSGameBindings.cpp:412
namespace ns_GameScript_st_Game_FindRandomReferenceOfAnyTypeInList {
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiItemSize);

// The thread scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        BSTArrayBase_InitialReserve(this, kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->pBuffer)
        {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->uiBufferSize, sizeof(T));
        if (uiIndex != 0xffffffff)
        {
            T* pItem = this->pBuffer + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }
};





class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// src: PC_PDB_2019 (TESForm)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot28();
    virtual void Slot30();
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
    virtual bool IsBoundObject() const;

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};


template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};



template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};


// The list visitor that collects every bound object of a form list.
struct CollectBoundObjects
{
    BSScrapArray<TESBoundObject*>* pBoundObjects;
};

void BGSListForm_ForEachInList_lambda_81d0e461(BGSListForm* apList, CollectBoundObjects& arFunctor);

class TES
{
public:
    bool FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arBaseObjects, const NiPoint3& arCenter, float afRadius, NiPointer<TESObjectREFR>& aspRefOut) const;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot28();
    virtual void Slot30();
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
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

extern TES* tes_2;
extern const char str_None_or_invalid_form_list_passed_in_to_F[];
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

namespace GameScript
{
// src: PC_PDB_2019 0x1413c09b0
TESObjectREFR* st_Game_FindRandomReferenceOfAnyTypeInList(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, BGSListForm* arg1, float arg2, float arg3, float arg4, float arg5)
{
    TESObjectREFR* result = 0;
    if (arg1)
    {
        BSScrapArray<TESBoundObject*> boundObjects(arg1->QSizeOfArray());
        CollectBoundObjects collector;
        collector.pBoundObjects = &boundObjects;
        BGSListForm_ForEachInList_lambda_81d0e461(arg1, collector);
        if (boundObjects.size != 0)
        {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = BSUntypedPointerHandle_21_5_hNull;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
            NiPoint3 center;
            center.x = arg2;
            center.y = arg3;
            center.z = arg4;
            if (tes_2->FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius(boundObjects, center, arg5, spref))
                result = spref;
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_None_or_invalid_form_list_passed_in_to_F), auiStackID, BSScript::Severity_Error);
    }
    return result;
}
} // namespace GameScript
}   // namespace ns_GameScript_st_Game_FindRandomReferenceOfAnyTypeInList
