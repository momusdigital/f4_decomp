// Functions of game/script/bindings/BGSDebugBindings in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <type_traits>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/BSTIteratorBase.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTArrayConstIterator.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSSemaphore.h"
#include "types/BGSActorCellEvent.h"
#include "types/DoorTeleportData.h"
#include "types/TESObjectCELL.h"
#include "types/BGSBaseAlias.h"
#include "types/ActorKnowledge.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/HighProcessData.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/PositionPlayerEvent.h"
#include "BSTSingletonSDM.h"

// @f4 0x1413b9130  game/script/bindings/BGSDebugBindings.cpp:51
namespace ns_GameScript_st_Debug_CenterOnCell {
namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};



class PlayerCharacter
{
public:
    bool CenterOnCell(const char* apCellName, TESObjectCELL* apCell);
};

extern PlayerCharacter* pPlayer_2;

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal
{
template <typename T>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(T aData) : m_data(aData) {}
    T m_data;
    BSFixedString m_cachedStr;
};
}

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aSeverity) const;
};
}

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1413b9130
void st_Debug_CenterOnCell(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
{
    if (arg1.QLength() != 0)
    {
        pPlayer_2->CenterOnCell(arg1.QString(), NULL);
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> errorMsg("Cannot center on a cell with no name");
        apVM->PostCachedErrorToLogger(errorMsg, auiStackID, BSScript::ErrorLogger::kError);
    }
}
}
}
}   // namespace ns_GameScript_st_Debug_CenterOnCell

// @f4 0x1413b9370  game/script/bindings/BGSDebugBindings.cpp:287
namespace ns_GameScript_st_Debug_DumpAliasData {
// src: PC_PDB_2019 0x1413b9370
// GameScript::`anonymous namespace'::st_Debug_DumpAliasData (Game/Script/Bindings/BGSDebugBindings.cpp): the native
// behind Debug.DumpAliasData: writes the quest's header line and every alias to the AliasDump log (opened on first use).

// src: PC_PDB_2019 (MemoryManager, only what operator new uses)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend class BSLog;
};

extern unsigned int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;  // MemoryManager singleton

// src: PC_PDB_2019 (BSLog, reduced)
class BSLog
{
public:
    BSLog(const char* apName, const char* apPath, bool abTimestamp, unsigned int auiFlags, unsigned int auiBufferSize);
    bool WriteEntry(const char* apText, bool abFlush);

    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apBlock);

    char m_pad00[0x58];
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    // src: RTTI (BSScript::ICachedErrorMessage)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<const char*>)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}

            T Message;                  // 08
            BSFixedString kCache;       // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // src: PC_PDB_2019 (IVirtualMachine, reduced: slots 1-59 only keep the slot numbers)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void VirtualSlot45();
        virtual void VirtualSlot46();
        virtual void VirtualSlot47();
        virtual void VirtualSlot48();
        virtual void VirtualSlot49();
        virtual void VirtualSlot50();
        virtual void VirtualSlot51();
        virtual void VirtualSlot52();
        virtual void VirtualSlot53();
        virtual void VirtualSlot54();
        virtual void VirtualSlot55();
        virtual void VirtualSlot56();
        virtual void VirtualSlot57();
        virtual void VirtualSlot58();
        virtual void VirtualSlot59();
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, unsigned int auiStackID,
            ErrorLogger::Severity aeSeverity) const;   // 1e0

    };
}


// src: PC_PDB_2019 (TESForm, reduced: slots 1-57 only keep the slot numbers)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;   // 1d0

    unsigned int GetFormID() const { return uiFormID; }

    char m_pad08[0x14 - 0x08];
    unsigned int uiFormID;   // 14
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        iterator(const iterator& arOther) : pItem(arOther.pItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }

        T* pItem;
    };

    iterator begin() const { return iterator(!this->size ? 0 : (T*)this->data); }
    iterator end() const { return iterator(!this->size ? 0 : (T*)this->data + this->size); }

    template <class F>
    __forceinline BSContainer::ForEachResult ForEachIn(iterator aIt, F& functor) const
    {
        T* aEnd = end().pItem;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt.pItem != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        return ForEachIn(begin(), functor);
    }
};

// src: PC_PDB_2019 (TESQuest, reduced)
class TESQuest : public TESForm
{
public:
    char m_pad18[0x70 - 0x18];
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;   // 70
};

extern BSLog* pAliasDumpLog;        // pAliasDumpLog
extern BSSpinLock kAliasDumpLogLock;    // kAliasDumpLogLock

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 (GameScript::`anonymous namespace'::AliasDumpFunctor)
        struct AliasDumpFunctor
        {
            BSContainer::ForEachResult operator()(BGSBaseAlias* apAlias) { return GameScript_AliasDumpFunctor_operator_call(apAlias); }
            BSContainer::ForEachResult GameScript_AliasDumpFunctor_operator_call(BGSBaseAlias* apAlias);

            TESQuest* pQuest;   // 00
            BSLog* pLog;        // 08
        };

        void st_Debug_DumpAliasData(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, TESQuest* arg1)
        {
            if (arg1)
            {
                BSAutoLock<BSSpinLock> kLock(kAliasDumpLogLock);
                if (!pAliasDumpLog)
                    pAliasDumpLog = new BSLog("AliasDump", "Logs/Script/AliasDump", false, 4, 0x800);
                char sbuffer[0x400];
                FormatTextBuffer(sbuffer, sizeof(sbuffer), "QUEST '%s' (%08X)", arg1->GetFormEditorID(), arg1->GetFormID());
                pAliasDumpLog->WriteEntry(sbuffer, false);
                AliasDumpFunctor kdumpFunctor = { arg1, pAliasDumpLog };
                arg1->pAliasesA.ForEach(kdumpFunctor);
            }
            else
            {
                apVM->PostCachedErrorToLogger(
                    BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot dump a None quest's aliases to the log"),
                    auiStackID, BSScript::ErrorLogger::kError);
            }
        }
    }
}
}   // namespace ns_GameScript_st_Debug_DumpAliasData

// @f4 0x1413b9570  game/script/bindings/BGSDebugBindings.cpp:313
namespace ns_GameScript_st_Debug_DumpEventRegistrations {
class StaticFunctionTag;
class EventRegistrationLog;

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];  // CachedErrorMessageImpl<const char*> vtable

// Refcounted script type information.
class ObjectTypeInfo {
public:
    virtual void* DeleteThis(uint32_t flags);  // slot 0

    long refCount;     // +0x08
    uint32_t unk0C;
    void* name;        // +0x10
};

// Script object: its type information at +8.
struct Object {
    void* unk00;
    ObjectTypeInfo* pType;  // +0x08
};

// Cached error message posted to the virtual machine.
struct CachedStringMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

class IVirtualMachine {
public:
    void PostError(CachedStringMessage* error, uint32_t stackID, uint32_t severity) {
        PostErrorImpl(error, stackID, severity);
    }

private:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void PostErrorImpl(CachedStringMessage* error, uint32_t stackID, uint32_t severity);  // slot 60
};

extern EventRegistrationLog* BSTSingletonSDMBase_pinstanceS_GameVM;

void* BSScript_Object_GetHandle(Object* object);
void BSScript_ICachedErrorMessage_ctor(CachedStringMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedStringMessage* message);
void BSFixedString_ctor(void** text);
void BSFixedString_dtor(void** text);

class EventRegistrationLog {
public:
    void GameVM_DumpEventRegistrationsToLog(void* handle, void** typeName);
};

// Counted reference to script type information.
struct TypeInfoPtr {
    ObjectTypeInfo* object;
    explicit TypeInfoPtr(ObjectTypeInfo* source) : object(0) {
        if (source) {
            object = source;
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~TypeInfoPtr() {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
};

namespace PapyrusDebug {
void DumpEventRegistrations(IVirtualMachine* vm, uint32_t stackID, StaticFunctionTag* base, Object* script);
}

// Debug.DumpEventRegistrations: logs the event registrations of a script.
void PapyrusDebug::DumpEventRegistrations(IVirtualMachine* apVM, uint32_t auiStackID, StaticFunctionTag* base,
                                          Object* arg1)  // src: STRING "DumpEventRegistrations"
{
    if (arg1) {
        TypeInfoPtr type(arg1->pType);
        EventRegistrationLog* log = BSTSingletonSDMBase_pinstanceS_GameVM;
        log->GameVM_DumpEventRegistrationsToLog(BSScript_Object_GetHandle(arg1), &type.object->name);
    } else {
        CachedStringMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.text = "Cannot dump a None script's event registrations to the log";
        BSFixedString_ctor(&error.message);
        apVM->PostError(&error, auiStackID, 2);
        BSFixedString_dtor(&error.message);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
}
}   // namespace ns_GameScript_st_Debug_DumpEventRegistrations

// @f4 0x1413b9690  game/script/bindings/BGSDebugBindings.cpp:365
namespace ns_GameScript_st_Debug_EnableDetection {
namespace BSScript
{
class IVirtualMachine;
}


// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};


// One known actor: its handle and the process's knowledge of it.  src: reasoned name (16-byte entry)
struct KnowledgeEntry
{
    unsigned int hActor;
    ActorKnowledge* pKnowledge;
};

// Clears the detection state of every knowledge entry it is handed.  src: PC_PDB_2019 (DetectionStateClearer)
struct DetectionStateClearer
{
    void operator()(KnowledgeEntry& arEntry) const { arEntry.pKnowledge->ClearDetectionState(); }
};

// src: PC_PDB_2019 (AIProcess; only the high-process data is read here)
class AIProcess
{
public:
    BSReadWriteLock* QKnowledgeLock();              // QKnowledgeArray (the array's lock)
    BSTArray<KnowledgeEntry>& QKnowledgeArray();     // QKnowledgeArray

    // src: PC_PDB_2019 (AIProcess::ForEachActorKnowledge<DetectionStateClearer>, kept copy 0x1413bc030)
    template <class T>
    void ForEachActorKnowledge(T& arFunctor)
    {
        if (pHigh)
        {
            BSAutoReadLock kLock(QKnowledgeLock());
            BSTArray<KnowledgeEntry>& rKnowledge = QKnowledgeArray();
            for (BSTArray<KnowledgeEntry>::iterator it = rKnowledge.begin(), itEnd = rKnowledge.end(); it != itEnd; ++it)
                arFunctor(*it);
        }
    }

    MiddleLowProcessData* pMiddleLow;    // 0x00
    MiddleHighProcessData* pMiddleHigh;   // 0x08
    HighProcessData* pHigh;         // 0x10
};

// src: PC_PDB_2019 (Actor::currentProcess at 0x300)
class PlayerCharacter
{
public:
    char cPad000[0x300];
    AIProcess* currentProcess;   // 0x300
};

extern PlayerCharacter* pPlayer_2;


// The lambda in st_Debug_EnableDetection: clears what each high-process actor knows, with the caller's clearer
// (captured by reference).
struct lambda_92bab009aa1b143c341c5697f980fff6
{
    explicit lambda_92bab009aa1b143c341c5697f980fff6(DetectionStateClearer& arClearer) : clearDetectionState(arClearer) {}

    DetectionStateClearer& clearDetectionState;
};

class ProcessLists
{
public:
    void ForHighProcessArray(const lambda_92bab009aa1b143c341c5697f980fff6& arFunctor) const;   // ForHighProcessArray<lambda>

    char cPad00[0x30];
    bool bEnableDetection;   // 0x30  src: reasoned name
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstanceS

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1413b9690
void st_Debug_EnableDetection(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, bool arg1)
{
    // Q14: the singleton is read once into a local (a second read of the global reloads it after the store).
    ProcessLists* pProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    pProcessLists->bEnableDetection = arg1;
    if (!arg1)
    {
        DetectionStateClearer clearDetectionState;
        pProcessLists->ForHighProcessArray(lambda_92bab009aa1b143c341c5697f980fff6(clearDetectionState));
        pPlayer_2->currentProcess->ForEachActorKnowledge(clearDetectionState);
    }
}
}
}
}   // namespace ns_GameScript_st_Debug_EnableDetection

// @f4 0x1413b99b0  game/script/bindings/BGSDebugBindings.cpp:550
namespace ns_GameScript_st_Debug_StartScriptProfiling {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace BSScript
{
class ObjectTypeInfo;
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

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

// src: PC_PDB_2019 (BSScript::ObjectTypeInfo)
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    unsigned int uiRefCount;
    char pad0C[0x34];
    unsigned int uiFlags;
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual bool GetScriptObjectType(const BSFixedString& arName, BSTSmartPointer<ObjectTypeInfo>& arspType);
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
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
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::Profiler)
class Profiler
{
public:
    void RegisterScriptForProfile(const BSFixedString& arScriptName);
};
} // namespace GameScript

// src: PC_PDB_2019 (GameVM)
class GameVM
{
public:
    GameScript::Profiler* GetProfiler();
};

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern const char str_Script_s_is_not_valid_ignoring_profiling[];
extern const char str_Script_s_does_not_exist_ignoring_profili[];
extern const char str_Script_profiling_is_disabled_profiling_r[];

namespace GameScript
{
// src: PC_PDB_2019 0x1413b99b0
void st_Debug_StartScriptProfiling(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
{
    Profiler* pProfiler = BSTSingletonSDMBase_pinstanceS_GameVM->GetProfiler();
    if (pProfiler)
    {
        BSTSmartPointer<BSScript::ObjectTypeInfo> pobjType;
        if (apVM->GetScriptObjectType(arg1, pobjType) && pobjType)
        {
            if ((pobjType->uiFlags & 3) == 3)
            {
                pProfiler->RegisterScriptForProfile(arg1);
            }
            else
            {
                char sbuffer[1024];
                FormatTextBuffer(sbuffer, 1024, str_Script_s_is_not_valid_ignoring_profiling, arg1.QString());
                apVM->PostErrorToLogger(sbuffer, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, 1024, str_Script_s_does_not_exist_ignoring_profili, arg1.QString());
            apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_Script_profiling_is_disabled_profiling_r), auiStackID, BSScript::ErrorLogger::kWarning);
    }
}
} // namespace GameScript
}   // namespace ns_GameScript_st_Debug_StartScriptProfiling

// @f4 0x1413b9ee0  game/script/bindings/BGSDebugBindings.cpp:656
namespace ns_GameScript_st_Debug_StopScriptProfiling {
class BSFixedString  // src: RTTI
{
public:
	~BSFixedString();

	BSFixedString* BSFixedString_ctor();  // construct empty

	const char* data;  // 00
};

namespace BSScript
{
	class __declspec(novtable) ICachedErrorMessage  // src: RTTI
	{
	public:
		ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(); }
		~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(); }

		void BSScript_ICachedErrorMessage_ctor();  // construct
		void BSScript_ICachedErrorMessage_dtor();  // destroy

		virtual void Unk00();
	};

	namespace Internal
	{
		template <class T>
		class CachedErrorMessageImpl : public ICachedErrorMessage  // src: RTTI
		{
		public:
			explicit CachedErrorMessageImpl(T a_message) : message(a_message) { cache.BSFixedString_ctor(); }

			virtual void Unk00();

			T             message;  // 08
			BSFixedString cache;    // 10
		};
	}
}

class IVirtualMachine
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void PostError(const BSScript::ICachedErrorMessage& a_message, uint32_t a_stackID, uint32_t a_severity);  // 1E0
};

struct Profiler
{
	void GameScript_Profiler_UnregisterScriptForProfile(void* a_argument);
};

struct ObjectManager;
extern ObjectManager* BSTSingletonSDMBase_pinstanceS_GameVM;
Profiler* GameVM_GetProfiler(ObjectManager* a_manager);

extern const char str_Script_profiling_is_disabled_profiling_r[];  // error text

void GameScript_st_Debug_StopScriptProfiling(IVirtualMachine* apVM, uint32_t auiStackID, void* a_unused, void* arg1)
{
	Profiler* object = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
	if (object) {
		object->GameScript_Profiler_UnregisterScriptForProfile(arg1);
	} else {
		BSScript::Internal::CachedErrorMessageImpl<const char*> message(str_Script_profiling_is_disabled_profiling_r);
		apVM->PostError(message, auiStackID, 1);
	}
}
}   // namespace ns_GameScript_st_Debug_StopScriptProfiling

// @f4 0x1413ba460  game/script/bindings/BGSDebugBindings.cpp:801
namespace ns_GameScript_st_Debug_TraceUser {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTThreadScrapFunction;
template <class T, class Policy> class BSTSet;
template <class T, class Allocator, int N> class BSTObjectArena;
struct BSTScatterTableDefaultHashPolicy;
namespace BSContainer { enum ForEachResult : int; }
namespace BSJobs { class JobList; }

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};

class ObjectTypeInfo;
class StructTypeInfo;
class TypeInfo { public: enum RawType : int; };
class Struct;
class Array;
class IFunction;
class Object;
class Variable;
class IStackCallbackFunctor;
class BoundScript;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString&) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl;

template <>
class CachedErrorMessageImpl<char*> : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(const char* aMessage) : message(aMessage) {}
    virtual void GetErrorMessage(BSFixedString&) const;

private:
    const char* message;
    mutable BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(const T& aMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const
    {
        Internal::CachedErrorMessageImpl<typename std::decay<T>::type> message(aMessage);
        PostCachedErrorToLogger(message, auiStackID, aeSeverity);
    }

private:
    // Earlier interface entries establish the position of PostCachedErrorToLogger.
    virtual ~IVirtualMachine() = 0;
    virtual void UnknownVirtual8() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void UnknownVirtual28() = 0;
    virtual void UnknownVirtual30() = 0;
    virtual bool RegisterObjectType(unsigned int, char const*) = 0;
    virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo>&) = 0;
    virtual bool GetScriptObjectType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo>&) = 0;
    virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo>&) const = 0;
    virtual bool GetScriptObjectTypeNoLoad(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo>&) const = 0;
    virtual void UnknownVirtual60() = 0;
    virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
    virtual bool GetParentNativeType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo>&) = 0;
    virtual bool TypeIsValid(BSFixedString const&) = 0;
    virtual bool ReloadType(char const*) = 0;
    virtual void TasksToJobs(BSJobs::JobList&) = 0;
    virtual void CalculateFullReloadList(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
    virtual void UnknownVirtual98() = 0;
    virtual bool GetScriptStructTypeNoLoad(BSFixedString const&, BSTSmartPointer<StructTypeInfo>&) const = 0;
    virtual bool GetChildStructTypes(BSFixedString const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
    virtual void UnknownVirtualB0() = 0;
    virtual void UnknownVirtualB8() = 0;
    virtual bool CreateStruct(BSFixedString const&, BSTSmartPointer<Struct>&) = 0;
    virtual void UnknownVirtualC8() = 0;
    virtual bool CreateArray(TypeInfo::RawType, BSFixedString const&, unsigned int, BSTSmartPointer<Array>&) = 0;
    virtual bool BindNativeMethod(IFunction*) = 0;
    virtual void SetCallableFromTasklets(char const*, char const*, char const*, bool) = 0;
    virtual void UnknownVirtualE8() = 0;
    virtual void ForEachBoundObject(uint64_t, BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)> const&) = 0;
    virtual void UnknownVirtualF8() = 0;
    virtual void MoveBoundObjects(uint64_t, uint64_t) = 0;
    virtual void ResetAllBoundObjects(uint64_t) = 0;
    virtual bool CastObject(BSTSmartPointer<Object> const&, BSTSmartPointer<ObjectTypeInfo> const&, BSTSmartPointer<Object>&) = 0;
    virtual bool SetPropertyValue(BSTSmartPointer<Object> const&, char const*, Variable const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual bool GetPropertyValue(BSTSmartPointer<Object> const&, char const*, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual void UnknownVirtual128() = 0;
    virtual bool GetVariableValue(uint64_t, BSFixedString const&, unsigned int, Variable&) const = 0;
    virtual bool HandleImplementsEvent(uint64_t, BSFixedString const&) const = 0;
    virtual bool AddEventRelay(uint64_t, BSFixedString const&, BSTSmartPointer<Object> const&) = 0;
    virtual void RemoveEventRelay(uint64_t, BSFixedString const&, BSTSmartPointer<Object> const&) = 0;
    virtual void RemoveAllEventRelays(BSTSmartPointer<Object> const&) = 0;
    virtual void SendEvent(uint64_t, BSFixedString const&, BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)> const&, BSTThreadScrapFunction<bool(BSTSmartPointer<Object> const&)> const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual bool DispatchStaticCall(BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual void UnknownVirtual168() = 0;
    virtual bool DispatchMethodCall(uint64_t, BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual bool DispatchUnboundMethodCall(uint64_t, BSTSmartPointer<BoundScript> const&, BSFixedString const&, BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual void UnknownVirtual180() = 0;
    virtual void ReturnFromLatent(unsigned int, Variable const&) = 0;
    virtual void UnknownVirtual190() = 0;
    virtual void UnknownVirtual198() = 0;
    virtual void UnknownVirtual1A0() = 0;
    virtual void UnknownVirtual1A8() = 0;
    virtual void UnknownVirtual1B0() = 0;
    virtual void UnknownVirtual1B8() = 0;
    virtual void UnknownVirtual1C0() = 0;
    virtual void UnknownVirtual1C8() = 0;
    virtual void UnknownVirtual1D0() = 0;
    virtual void UnknownVirtual1D8() = 0;
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;
};
}

class GameVM {
public:
    bool LogToUserLog(const BSFixedString& aLog, const char* apText, BSScript::ErrorLogger::Severity aeSeverity);
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;  // GameVM::pinstanceS
extern bool bVMEnableTrace_uValue_str;     // script tracing enabled (inferred)
int BSsprintf(char* apBuffer, size_t aSize, const char* apFormat, ...);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413ba460
bool st_Debug_TraceUser(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*,
                        const BSFixedString& arg1, const BSFixedString& arg2, unsigned int arg3)
{
    bool success = false;
    if (bVMEnableTrace_uValue_str) {
        if (arg3 >= BSScript::ErrorLogger::kFatal) {
            char sbuffer[128];  // formatted diagnostic text
            BSsprintf(sbuffer, sizeof(sbuffer), "Trace error severity is out of range: %u", arg3);
            apVM->PostErrorToLogger(sbuffer, auiStackID, BSScript::ErrorLogger::kError);
        } else {
            success = BSTSingletonSDMBase_pinstanceS_GameVM->LogToUserLog(arg1, arg2.QString(), static_cast<BSScript::ErrorLogger::Severity>(arg3));
        }
    }
    return success;
}
}
}
}   // namespace ns_GameScript_st_Debug_TraceUser

// @f4 0x1413bc030  game/ai/AIProcess.h:1724
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AIProcess_ForEachActorKnowledge_lambda_da6d0106 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one st_Debug_EnableDetection passes to this ForEachActorKnowledge instance: it clears the
// detection state of every actor knowledge.
// src: PDB 1.10.155 (function name; class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};






// src: PDB 1.10.155 (pHigh, QKnowledgeLock, QKnowledgeArray, the member template ForEachActorKnowledge with its
// parameter); a private stand-in until include/ has it
class AIProcess
{
public:
    // AIProcess::QKnowledgeLock (src: PDB 1.10.155): the shared map does not name it
    BSReadWriteLock& QKnowledgeLock();
    // AIProcess::QKnowledgeArray (src: PDB 1.10.155): the shared map does not name it
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>& QKnowledgeArray();

    template <class KnowledgeFunctor>
    void ForEachActorKnowledge(KnowledgeFunctor& arFunctor);

    uint8_t unknown000[0x10];
    HighProcessData* pHigh;  // 10
    uint8_t unknown018[0xD0];
};

// src: PDB 1.10.155 (the closure (no captures), its call operator with the parameter arpKnowledge; the first parameter
// is unnamed in the PDB; the closure's name is ours): st_Debug_EnableDetection's lambda, after the game's own copy of
// its call operator (0x1413b9750)
struct DetectionStateClearer
{
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge>& arpKnowledge) const
    {
        arpKnowledge->ClearDetectionState();
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: while the process has its
// high-level data, every actor knowledge is passed to the functor under the knowledge lock (read).
template <>
void AIProcess::ForEachActorKnowledge<DetectionStateClearer>(DetectionStateClearer& arFunctor)
{
    if (pHigh)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(QKnowledgeLock());
        QKnowledgeArray().ForEach([&arFunctor](const BSTTuple<unsigned int, NiPointer<ActorKnowledge> >& arTuple)
                                    -> BSContainer::ForEachResult { return arFunctor(arTuple.First, arTuple.Second); });
    }
}
}   // namespace ns_AIProcess_ForEachActorKnowledge_lambda_da6d0106
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1413bc0c0  game/ai/ProcessLists.h:423
namespace ns_ProcessLists_ForHighProcessArray_lambda_92bab009 {
// src: PC_PDB_2019 (NiPointer<Actor>, the one member); the special members are the engine's usual intrusive
// reference counting, written out here.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
};

// One entry of the handle manager's table. src: reasoned from GetSmartPointer.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle manager's entry table


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function: it resolves a handle
    // to a counted pointer and clears a handle that has gone stale. It is defined here, not only declared,
    // because the caller below is compiled differently when the compiler can see what it does with the two
    // references it is handed; at this size it stays out of line, as in the game.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.iBits = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};





typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (the two closure types, by their compiler-made names). The inner closure is only passed on.
struct lambda_da6d0106f826a51eef51f0140b59e8c2;

// src: PC_PDB_2019 0x1413bc030, AIProcess::ForEachActorKnowledge for the inner closure.
void AIProcess_ForEachActorKnowledge_lambda_da6d0106(AIProcess* apProcess, lambda_da6d0106f826a51eef51f0140b59e8c2& aVisitor);

// The visitor of this instance: it runs the inner closure over everything the actor's process knows about and
// always asks for the walk to go on. src: reasoned from 0x1413bc0c0, where it is inlined.
struct lambda_92bab009aa1b143c341c5697f980fff6
{
    lambda_da6d0106f826a51eef51f0140b59e8c2& rKnowledgeVisitor;

    bool operator()(Actor* apActor) const
    {
        AIProcess* pProcess = apActor->pCurrentProcess;
        if (pProcess)
        {
            AIProcess_ForEachActorKnowledge_lambda_da6d0106(pProcess, rKnowledgeVisitor);
        }
        return true;
    }
};

// src: PC_PDB_2019 (bases and members up to the high-process array, at their offsets)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Visitor>
    void ForHighProcessArray(const Visitor& aVisitor) const;

private:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x1413bc0c0
template <>
void ProcessLists::ForHighProcessArray<lambda_92bab009aa1b143c341c5697f980fff6>(const lambda_92bab009aa1b143c341c5697f980fff6& aVisitor) const
{
    // Q14: the visitor's answer is kept in a continue flag and tested in the loop condition; this visitor always
    // answers true, so no test is left, but the flag and this way of updating it are what give the game's code.
    bool bContinue = true;
    for (uint32_t uiIndex = 0; uiIndex < HighActorHandleArray.size && bContinue; ++uiIndex)
    {
        ActorHandle hActor = static_cast<const ActorHandle*>(HighActorHandleArray.data)[uiIndex];
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
        bContinue = !spActor || aVisitor(spActor);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_lambda_92bab009

// @f4 0x1413bc170  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_52 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_52

// @f4 0x1413bc200  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_59_uint {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_59_uint

// @f4 0x1413bc290  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_128 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void SetLinkedCallback();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Update();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void UpdateTasklets();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void SetOverstressed();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void IsCompletelyFrozen();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void RegisterObjectType();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_128

// @f4 0x1413bc320  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_32cb6b89 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void SetLoader();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void SetLinkedCallback();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Update();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void UpdateTasklets();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void SetOverstressed();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void IsCompletelyFrozen();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void RegisterObjectType();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_32cb6b89

// @f4 0x1413bc3b0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_68a6c319 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void SetLoader();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void SetLinkedCallback();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Update();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void UpdateTasklets();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void SetOverstressed();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void IsCompletelyFrozen();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void RegisterObjectType();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_68a6c319

// @f4 0x1413bc550  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_Object {
// src: PC_PDB_2019 0x1413bc550

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC_BGSDebugBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSDebugBindings, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<StaticFunctionTag, void, Object*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, void*, Object*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_Object

// @f4 0x1413bc650  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_TESObjectREFR {
// src: PC_PDB_2019 0x1413bc650

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<StaticFunctionTag, void, TESObjectREFR*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, void*, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_TESObjectREFR

// @f4 0x1413bc750  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_TESQuest_ctor {
// src: PC_PDB_2019 0x1413bc750

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESQuest { public: enum { kTypeID = 0x50 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<StaticFunctionTag, void, TESQuest*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, void*, TESQuest*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_TESQuest_ctor

// @f4 0x1413bca40  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_StaticFunctionTag_Object {
// src: PC_PDB_2019 0x1413bca40

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC_BGSDebugBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSDebugBindings, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<StaticFunctionTag, void, const BSFixedString&, Object*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, void*, const BSFixedString&, Object*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_ctor_StaticFunctionTag_Object

// @f4 0x1413bce00  game/script/bindings/BGSDebugBindings.cpp:237
namespace ns_GameScript_AliasDumpFunctor_operator_call {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = nullptr) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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


// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    const char* QString() const;

    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    operator const char*() const { return QString(); }

    void* pData;
};

// src: PC_PDB_2019 (TESForm)
class TESFileArray;
class TESForm
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFullName() const; // 0x1d0

    unsigned int GetFormID() const { return iFormID; }

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation : public TESForm
{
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
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(unsigned int auiAliasID) const;
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
};

// src: PC_PDB_2019 (BGSBaseAlias)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void Load();
    virtual void InitItem();
    virtual const BSFixedString& QType() const;

    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
    unsigned int uiFlags;
    unsigned short eFillType;
};

// src: PC_PDB_2019 (BSLog)
class BSLog
{
public:
    bool WriteEntry(const char* apText, bool abTimeStamp);
};

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
} // namespace BSContainer

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;
extern BSFixedString BGSLocAlias_Type;

// Resolves a reference handle into a smart pointer.
inline NiPointer<TESObjectREFR> LookupRefByHandle(const ObjectRefHandle& aHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spRef);
    return spRef;
}

namespace GameScript
{
// Writes each alias of a quest and what fills it to a log.  src: PC_PDB_2019 (`anonymous namespace'::AliasDumpFunctor)
class AliasDumpFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSBaseAlias* apAlias);

    TESQuest* pQuest;
    BSLog* pLog;
};

// src: PC_PDB_2019 0x1413bce00
BSContainer::ForEachResult AliasDumpFunctor::operator()(const BGSBaseAlias* apAlias)
{
    if (apAlias)
    {
        char saliasBuffer[1024];
        if (apAlias->QType() == BGSRefAlias_Type || apAlias->QType() == BGSRefAlias_CollType)
        {
            NiPointer<TESObjectREFR> hobj = LookupRefByHandle(pQuest->GetAliasedRef(apAlias->uiAliasID));
            if (hobj)
                FormatTextBuffer(saliasBuffer, sizeof(saliasBuffer), "REF '%s' -> '%s' (%08X)", (const char*)apAlias->AliasName, hobj->GetFullName(), hobj->GetFormID());
            else
                FormatTextBuffer(saliasBuffer, sizeof(saliasBuffer), "REF '%s' -> NONE", (const char*)apAlias->AliasName);
        }
        else if (apAlias->QType() == BGSLocAlias_Type)
        {
            BGSLocation* pLocation = pQuest->GetAliasedLoc(apAlias->uiAliasID);
            if (pLocation)
                FormatTextBuffer(saliasBuffer, sizeof(saliasBuffer), "LOC '%s' -> '%s' (%08X)", (const char*)apAlias->AliasName, pLocation->GetFullName(), pLocation->GetFormID());
            else
                FormatTextBuffer(saliasBuffer, sizeof(saliasBuffer), "LOC '%s' -> NONE", (const char*)apAlias->AliasName);
        }
        pLog->WriteEntry(saliasBuffer, false);
    }
    return BSContainer::Continue;
}
} // namespace GameScript
}   // namespace ns_GameScript_AliasDumpFunctor_operator_call

// @f4 0x1413bd9a0  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BSFixedString_1 {
namespace BSScript {

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
};
}

class TypeInfo {
public:
    enum RawType { kNone = 0, kBool = 5 };
    TypeInfo(RawType aeType) : uiRaw(0) { eType = aeType; }
    RawType GetRawType() const;
    union {
        uint64_t uiRaw;
        RawType eType;
    };
};

class Variable {
public:
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& arOther) {
        uint64_t uiNewValue = arOther.uiValue;
        TypeInfo kNewType = arOther.VarType;
        arOther.VarType = VarType;
        VarType = kNewType;
        arOther.uiValue = uiValue;
        uiValue = uiNewValue;
        return *this;
    }
    void SetBool(bool abValue) {
        if (VarType.GetRawType() == TypeInfo::kBool)
            uiValue = abValue != false;
    }
    TypeInfo VarType;    // 00
    uint64_t uiValue;    // 08
private:
    void Cleanup();
};

}

typedef bool (*NativeBoolFunction)(BSScript::IVirtualMachine*, uint32_t, void*, const BSFixedString&);

// Calls a static Papyrus native taking one string and packs its bool result into the return variable.
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BSFixedString_1(BSScript::Variable&, NativeBoolFunction apStub, const BSFixedString& p1, BSScript::Internal::VirtualMachine* apVM, uint32_t auiStackID, BSScript::Variable& arRetValue) {
    bool bResult = apStub(apVM, auiStackID, 0, p1);
    BSScript::Variable kResult((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
    kResult.SetBool(bResult);
    arRetValue = static_cast<BSScript::Variable&&>(kResult);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BSFixedString_1

// @f4 0x1413be6b0  game/script/bindings/BGSDebugBindings.cpp:121
namespace ns_GameScript_LatentPlayerMover_MovePlayer {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    void* pData;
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

namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
} // namespace ErrorLogger

// src: PC_PDB_2019 (BSScript::IVirtualMachine)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot8();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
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
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    unsigned int uiRefCount;
};
} // namespace BSScript

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                _InterlockedIncrement((long*)&apObject->uiRefCount);
            pObject = apObject;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// BSPrecisionTimer::fFrequencyMS.  src: PC_PDB_2019 (static member)
extern float BSPrecisionTimer_fFrequencyMS;

// src: PC_PDB_2019 (BSPrecisionTimer)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    // Starts the timer with a target that many milliseconds away.
    void Start(float afMilliseconds)
    {
        iStartTime = GetTimer();
        iTargetTime = (__int64)(BSPrecisionTimer_fFrequencyMS * afMilliseconds);
    }

    __int64 iStartTime;
    __int64 iTargetTime;
};


enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};


template <class Event> class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};


class TESWorldSpace;
class TESObjectREFR;

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (NiPoint3A)
class NiPoint3A : public NiPoint3
{
public:
    float w;
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x40];
    unsigned short cCellFlags;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    static TESForm* GetFormByEditorID(const BSFixedString& arEditorID);

    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual TESObjectREFR* IsReference();
};

// src: PC_PDB_2019 (OBJ_REFR)
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    char pad008[0xb0];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};


// The null reference handle.  src: PC_PDB_2019 (static member)
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (PLAYER_TARGET_LOC)
struct PLAYER_TARGET_LOC
{
    PLAYER_TARGET_LOC()
        : pWorld(0), pInterior(0), pTransitionTel(0), pWalkThroughDoor(0), pfnArrivalFunc(0), iArrivalFuncData(0), hFurnitureRef(BSUntypedPointerHandle_21_5_hNull),
          hFastTravelMarker(BSUntypedPointerHandle_21_5_hNull), fFastTravelDist(0.0f), bResetWeather(false), bAllowAutoSave(true), bPreventLoadMenu(false),
          bSkyTransition(false), bIsValid(false)
    {
    }

    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    void (*pfnArrivalFunc)(__int64);
    __int64 iArrivalFuncData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    bool CenterOnCell(const char* apCellName, TESObjectCELL* apCell);
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& arLoc);

    char pad000[0x4c8];
    BSTEventSource<BGSActorCellEvent> kActorCellEventSource;
};

// The player.  src: PC_PDB_2019 (PlayerCharacter singleton)
extern PlayerCharacter* pPlayer_2;

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);
extern const char str_LatentPlayerMover_could_not_find_destina[];

namespace GameScript
{
// Moves the player for a latent debug command.  src: PC_PDB_2019 (LatentPlayerMover, anonymous namespace)
class LatentPlayerMover : public BSTEventSink<BGSActorCellEvent>
{
public:
    enum MOVE_TYPE
    {
        kCell = 0,
        kReference = 1
    };

    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& arEvt, BSTEventSource<BGSActorCellEvent>* apSrc);
    void MovePlayer(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSPrecisionTimer Timer;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
    unsigned int uiStackID;
    bool bMoving;
};

// LatentPlayerMover::MovePlayer
// src: PC_PDB_2019 0x1413be6b0
void LatentPlayerMover::MovePlayer(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    spVM = apVM;
    Timer.Start(0.0f);
    if (spVM)
    {
        bMoving = true;
        uiStackID = auiStackID;
        pPlayer_2->kActorCellEventSource.RegisterSink(this);
        switch (aeMoveType)
        {
        case kCell:
            pPlayer_2->CenterOnCell(astrDest.QString(), 0);
            break;
        case kReference:
        {
            TESForm* pForm = TESForm::GetFormByEditorID(astrDest);
            TESObjectREFR* pRef = pForm ? pForm->IsReference() : 0;
            if (pRef)
            {
                PLAYER_TARGET_LOC loc;
                loc.Location = pRef->data.Location;
                loc.Angle = pRef->data.Angle;
                loc.bResetWeather = true;
                loc.bIsValid = true;
                TESObjectCELL* pCell = pRef->pParentCell;
                TESWorldSpace* pWorld = pRef->GetWorldspace();
                if (pWorld)
                    loc.pWorld = pWorld;
                else if (pCell && pCell->IsInterior())
                    loc.pInterior = pCell;
                pPlayer_2->RequestPositionPlayer(loc);
            }
            else
            {
                char buf[128];
                FormatTextBuffer(buf, sizeof(buf), str_LatentPlayerMover_could_not_find_destina, astrDest.QString());
                BSScript::IVirtualMachine* pVM = spVM;
                unsigned int uiID = uiStackID;
                pVM->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(buf), uiID, BSScript::ErrorLogger::kError);
                bMoving = false;
            }
            break;
        }
        }
    }
}
} // namespace GameScript
}   // namespace ns_GameScript_LatentPlayerMover_MovePlayer

// @f4 0x1413be920  game/script/bindings/BGSDebugBindings.cpp:98
namespace ns_GameScript_LatentPlayerMover_ProcessEvent {
namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetFloat(const float& arValue)
    {
        if (varType.GetRawType() == TypeInfo::kFloat)
            value.u = *reinterpret_cast<const unsigned int*>(&arValue);
    }

    TypeInfo varType;
    union
    {
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};
// src: PC_PDB_2019 (BSScript::IVirtualMachine)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void ReturnLatentResult(unsigned int auiStackID, Variable& arResult);

    unsigned int uiRefCount;
};
} // namespace BSScript


// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    void Reset()
    {
        T* pOld = pObject;
        if (pOld)
        {
            pObject = 0;
            if (_InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSPrecisionTimer)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
};

extern float BSPrecisionTimer_fFrequencyMSRecip;
extern const float real_3a83126f;

// src: PC_PDB_2019 (BGSActorCellEvent)
struct BGSActorCellEvent
{
    enum CELL_EVENT_TYPE
    {
        kEnter = 0,
        kLeave = 1
    };

    unsigned int uiActorID;
    unsigned int uiCellID;
    CELL_EVENT_TYPE eType;
};

enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};


template <class Event> class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};


namespace GameScript
{
// Moves the player for a latent debug command.  src: PC_PDB_2019 (`anonymous namespace'::LatentPlayerMover)
class LatentPlayerMover : public BSTEventSink<BGSActorCellEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& arEvt, BSTEventSource<BGSActorCellEvent>* apSrc);

    __int64 iStartTime;
    void* pUnknown10;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
    unsigned int uiStackID;
    bool bMoving;
};

// src: PC_PDB_2019 0x1413be920
BSEventNotifyControl LatentPlayerMover::ProcessEvent(const BGSActorCellEvent& arEvt, BSTEventSource<BGSActorCellEvent>* apSrc)
{
    if (arEvt.eType == BGSActorCellEvent::kEnter)
    {
        if (apSrc)
            apSrc->UnregisterSink(this);
        BSScript::IVirtualMachine* pVM = spVM;
        if (pVM)
        {
            float fElapsed = (float)(BSPrecisionTimer::GetTimer() - iStartTime) * BSPrecisionTimer_fFrequencyMSRecip * real_3a83126f;
            BSScript::Variable kResult(BSScript::TypeInfo::kFloat);
            kResult.SetFloat(fElapsed);
            pVM->ReturnLatentResult(uiStackID, kResult);
        }
        spVM.Reset();
        uiStackID = 0;
        bMoving = false;
    }
    return BSEVENT_CONTINUE;
}
} // namespace GameScript
}   // namespace ns_GameScript_LatentPlayerMover_ProcessEvent

// @f4 0x1413bebb0  game/script/bindings/BGSDebugBindings.cpp:84
namespace ns_GameScript_LatentPlayerMover_TryMovePlayer {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    unsigned int QLength() const;
    void* pData;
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
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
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

extern const char str_Destination_string_is_empty_or_already_t[];

namespace GameScript
{
// Moves the player for a latent debug command.  src: PC_PDB_2019 (`anonymous namespace'::LatentPlayerMover)
class LatentPlayerMover
{
public:
    enum MOVE_TYPE
    {
        kMove_Cell = 0
    };

    bool TryMovePlayer(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    void MovePlayer(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    char pad000[0x24];
    bool bMoving;
};

// src: PC_PDB_2019 0x1413bebb0
bool LatentPlayerMover::TryMovePlayer(const BSFixedString& astrDest, MOVE_TYPE aeMoveType, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    bool bResult = astrDest.QLength() && !bMoving;
    if (bResult)
    {
        MovePlayer(astrDest, aeMoveType, auiStackID, apVM);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_Destination_string_is_empty_or_already_t), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_LatentPlayerMover_TryMovePlayer

// @f4 0x142ad8850  game/script/bindings/BGSDebugBindings.cpp:40
namespace ns_init_bVMEnableTrace {
// src: PC_PDB_2019 0x142ad8850: bVMEnableTrace. One definition, two functions: its dynamic initializer 0x142ad8850 and its atexit
// destructor 0x142bf9440.
SettingT<INISettingCollection> bVMEnableTrace("bEnableTrace:Papyrus", false);
}   // namespace ns_init_bVMEnableTrace

// @f4 0x142bf9440
// src: PC_PDB_2019 0x142ad8850: bVMEnableTrace. One definition, two functions: its dynamic initializer 0x142ad8850 and its atexit
// destructor 0x142bf9440.
SettingT<INISettingCollection> bVMEnableTrace("bEnableTrace:Papyrus", false);
