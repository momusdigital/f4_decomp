// Functions of shared/ai/BGSProcedurePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "types/CustomActorPackageData.h"
#include "types/BGSAction.h"
#include "types/ActionInput.h"
#include "types/TESPickNewIdleEvent.h"
#include "types/TESActionData.h"

// @f4 0x1400132d0  shared/ai/BGSProcedurePlayIdle.cpp:254
namespace ns_BGSProcedurePlayIdleExecState_SaveGame {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);

    // Saves the form ID of the handle's object.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID<T,H>)
    template <class T, class H>
    void SaveFormID(BSPointerHandle<T, H> ahHandle, unsigned int auiFlags)
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        SaveFormID(spObject, auiFlags);
    }
};

// The writer of one form's save data.  src: PC_PDB_2019 BGSSaveFormBuffer
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// An idle animation form.  src: PC_PDB_2019 TESIdleForm
class TESIdleForm : public TESForm {
};



// The running state of a PlayIdle procedure.  src: PC_PDB_2019 BGSProcedurePlayIdleExecState
class BGSProcedurePlayIdleExecState : public BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>,
                                      public BSTEventSink<TESPickNewIdleEvent> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
    const TESIdleForm* pCurrentIdle;
    unsigned int uiIdlesPlayed;
};

// Saves the actor, the idle playing and the number of idles played.
// src: PC_PDB_2019 0x1400132d0
void BGSProcedurePlayIdleExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->SaveFormID(hActorRef, 0);
    apSaveGameBuffer->SaveFormID(pCurrentIdle, 0);
    apSaveGameBuffer->SaveFormID(uiIdlesPlayed, 0);
}
}   // namespace ns_BGSProcedurePlayIdleExecState_SaveGame

// @f4 0x140013bf0  shared/misc/BGSActionData.h:188
namespace ns_BGSActionData_ctor_BGSProcedurePlayIdle {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
private:
    const char* data;
};

class ActionInput
{
public:
    virtual ~ActionInput();
    enum ACTIONPRIORITY { kDefault = 0 };
    struct Data
    {
        float value;
        Data() : value(0.0f) {}
    };
protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);
private:
    unsigned char inputState[32];
};

class TESIdleForm;
class ActionOutput
{
protected:
    ActionOutput() : result(0), first(0), second(0), state(0) {}
    BSFixedString name;
    BSFixedString event;
    unsigned int result;
    TESIdleForm* first;
    TESIdleForm* second;
    unsigned int state;
};

class BGSActionData : public ActionInput, public ActionOutput
{
protected:
    BGSActionData();
    virtual ~BGSActionData();
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140013bf0
BGSActionData::BGSActionData() : ActionInput(kDefault, 0, 0, 0, Data()), uiFlags(0)
{
}
}   // namespace ns_BGSActionData_ctor_BGSProcedurePlayIdle

// @f4 0x140013c70  shared/misc/BGSActionData.h:168
namespace ns_BGSActionData_ctor_ActionInput {
class TESIdleForm;

class BSFixedString
{
public:
    BSFixedString();

    void* pData;
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_DEFAULT
    };

    struct Data
    {
        unsigned int uiData;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData);

public:
    char inputState[0x20];
};

class ActionOutput
{
public:
    ActionOutput() : eResult(0), pSequence(0), pIdleForm(0), uiSequenceIndex(0) {}

    BSFixedString AnimationEvent;
    BSFixedString TargetAnimationEvent;
    int eResult;
    TESIdleForm* pSequence;
    TESIdleForm* pIdleForm;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData);
    virtual ~BGSActionData();

    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140013c70
BGSActionData::BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData)
    : ActionInput(aePriority, apRef, apAction, apTargetRef, aActionData), uiFlags(0)
{
}
}   // namespace ns_BGSActionData_ctor_ActionInput

// @f4 0x140013ed0  shared/misc/BGSActionData.h:156
namespace ns_BGSActionData_dtor {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned char m_pad_0000[8];
};


class ActionOutput
{
public:
    BSFixedString m_first;                                  // +0x00
    BSFixedString m_second;                                 // +0x08
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData();

    unsigned char m_pad_0038[0x58 - 0x38];                  // +0x38
    unsigned int uiFlags;                                   // +0x58
};

// src: PC_PDB_2019 0x140013ed0
BGSActionData::~BGSActionData()
{
}
}   // namespace ns_BGSActionData_dtor

// @f4 0x140014210
namespace ns_BGSActionData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140014210
// Shared/AI/BGSProcedurePlayIdle.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};


class TESIdleForm;


// src: modding community (layout, names)
class ActionOutput
{
public:
    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    unsigned int uiResult;
    TESIdleForm* pSequence;
    TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData() {}

    unsigned int uiFlags;
};


// BGSActionData::`scalar deleting destructor'
void* BGSActionData_scalar_deleting_dtor(BGSActionData* p, unsigned int uiFlags)
{
    p->BGSActionData::~BGSActionData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BGSActionData_scalar_deleting_dtor

// @f4 0x140014380
namespace ns_TESActionData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140014380
// Shared/AI/BGSProcedurePlayIdle.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};


class TESIdleForm;


// src: modding community (layout, names)
class ActionOutput
{
public:
    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    unsigned int uiResult;
    TESIdleForm* pSequence;
    TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData() {}

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    virtual ~TESActionData() {}
};

// TESActionData::`scalar deleting destructor'
void* TESActionData_scalar_deleting_dtor(TESActionData* p, unsigned int uiFlags)
{
    p->TESActionData::~TESActionData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_TESActionData_scalar_deleting_dtor

// @f4 0x1400144e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedurePlayIdle : public BGSProcedureBase
{
public:
    virtual ~BGSProcedurePlayIdle();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_Create()
{
    return new BGSProcedurePlayIdle();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_Create

// @f4 0x140014580  shared/misc/BGSActionData.h:160
namespace ns_BGSActionData_CreateCopy {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
	__forceinline static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer;
	}
	void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

class BSFixedString
{
public:
	BSFixedString& operator=(const BSFixedString& rhs);
	void* pData;
};

struct ActionInput
{
	virtual ~ActionInput();
	void CopyTo(ActionInput* apTarget);
	void* pad08[4];
};

class TESIdleForm;
struct ActionOutput
{
	BSFixedString strAnimEvent;
	BSFixedString strTargetEvent;
	unsigned int uiResult;
	unsigned int pad14;
	void* pSequence;
	TESIdleForm* pAnimGraph;
	unsigned int uiSequenceIndex;
	unsigned int pad2c;

	ActionOutput& operator=(const ActionOutput& rhs)
	{
		strAnimEvent = rhs.strAnimEvent;
		uiResult = rhs.uiResult;
		void* pSeq = rhs.pSequence;
		unsigned int uiIndex = rhs.uiSequenceIndex;
		pSequence = pSeq;
		uiSequenceIndex = uiIndex;
		return *this;
	}
	void CopyTo(ActionOutput* apTarget) const
	{
		*apTarget = *this;
	}
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
	__forceinline static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
	virtual BGSActionData* CreateCopy() const;
	unsigned int uiFlags;
protected:
	BGSActionData();
};

// src: PC_PDB_2019 0x140014580
BGSActionData* BGSActionData::CreateCopy() const
{
	BGSActionData* pCopy = new BGSActionData();
	const_cast<BGSActionData*>(this)->ActionInput::CopyTo(pCopy);
	ActionOutput::CopyTo(pCopy);
	return pCopy;
}
}   // namespace ns_BGSActionData_CreateCopy
