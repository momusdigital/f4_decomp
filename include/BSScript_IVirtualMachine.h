// BSScript_IVirtualMachine.h: BSScript::IVirtualMachine (bsscript, class, 0x10): the Papyrus VM interface
// Header wave, 10 Dec 2026 (requested by contributor #900310 and xwcg): written from the PC_PDB_2019 facts (credit: mathisto).
// The compiler's own layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB: vfptr at 0, base
// BSIntrusiveRefCounted at 8, size 0x10.
// The virtual list is the game's: the 62 slots of ??_7IVirtualMachine@BSScript@@6B@ (0x14307a9c8; all pure but the
// destructor), named from BSScript::Internal::VirtualMachine's table (0x14307d6d8), every slot of which the 2019 PDB names.
// The compiler's table for this header has the same 62 slots in the same order (checked). VS2012 lays an overload group
// out in reverse, so each pair below is declared last slot first. Slots 50-55: the 2019 PDB links its five policy getters
// one function off there (1.10.163 has one getter more), so they follow the bytes: each returns one reference member of
// VirtualMachine. Slot 50 returns rkErrorLogger; the 2019 build has no such function, so GetErrorLogger is our name.
// Call through the interface as the game does, e.g.
//     apVM->PostCachedErrorToLogger(kMessage, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
// The destructor is out of line (0x1426fcff0). Flag-only under Q5: a private copy stays accepted (counted as Q5 debt).
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_TypeInfo.h"

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0> class BSScrapArray;
template<class T0> class BSTEventSink;
template<class T0, class T1> class BSTSet;
template<class T0, class T1, unsigned int T2> class BSTObjectArena;
template<class T0, class T1> class BSTScrapHashMap;
template<class T0> class BSTThreadScrapFunction;
struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
namespace BSContainer { enum ForEachResult; }
namespace BSJobs { class JobList; }

namespace BSScript
{
    struct ILoader;
    class ITypeLinkedCallback;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Object;
    class Struct;
    class Array;
    class Variable;
    class IFunction;
    class BoundScript;
    class IStackCallbackFunctor;
    struct IObjectHandlePolicy;
    class ObjectBindPolicy;
    class ISavePatcherInterface;
    struct LogEvent;
    struct StatsEvent;

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();   // slot 0 (+0x0), VirtualMachine 0x1427616f0
        virtual void SetLoader(ILoader*) = 0;   // slot 1 (+0x8), VirtualMachine 0x1427316d0
        virtual void SetLinkedCallback(ITypeLinkedCallback*) = 0;   // slot 2 (+0x10), VirtualMachine 0x142731750
        virtual void Update(float) = 0;   // slot 3 (+0x18), VirtualMachine 0x1427317c0
        virtual void UpdateTasklets(float) = 0;   // slot 4 (+0x20), VirtualMachine 0x142731ec0
        virtual void SetOverstressed(bool) = 0;   // slot 5 (+0x28), VirtualMachine 0x142732080
        virtual bool IsCompletelyFrozen() const = 0;   // slot 6 (+0x30), VirtualMachine 0x142732090
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;   // slot 7 (+0x38), VirtualMachine 0x142732100
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 9 (+0x48), VirtualMachine 0x1427323a0
        virtual bool GetScriptObjectType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 8 (+0x40), VirtualMachine 0x1427324d0
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;   // slot 11 (+0x58), VirtualMachine 0x142732580
        virtual bool GetScriptObjectTypeNoLoad(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;   // slot 10 (+0x50), VirtualMachine 0x142732790
        virtual bool GetTypeIDForScriptObject(BSFixedString const&, unsigned int&) const = 0;   // slot 12 (+0x60), VirtualMachine 0x1427328b0
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;   // slot 13 (+0x68), VirtualMachine 0x142732970
        virtual bool GetParentNativeType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 14 (+0x70), VirtualMachine 0x142732a90
        virtual bool TypeIsValid(BSFixedString const&) = 0;   // slot 15 (+0x78), VirtualMachine 0x142732c90
        virtual bool ReloadType(const char*) = 0;   // slot 16 (+0x80), VirtualMachine 0x142732cf0
        virtual void TasksToJobs(BSJobs::JobList&) = 0;   // slot 17 (+0x88), VirtualMachine 0x14273faf0
        virtual void CalculateFullReloadList(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;   // slot 18 (+0x90), VirtualMachine 0x142732ea0
        virtual bool GetScriptStructType(BSFixedString const&, BSTSmartPointer<StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 19 (+0x98), VirtualMachine 0x142733050
        virtual bool GetScriptStructTypeNoLoad(BSFixedString const&, BSTSmartPointer<StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;   // slot 20 (+0xa0), VirtualMachine 0x142733100
        virtual bool GetChildStructTypes(BSFixedString const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;   // slot 21 (+0xa8), VirtualMachine 0x142733220
        virtual bool CreateObject(BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 23 (+0xb8), VirtualMachine 0x1427333b0
        virtual bool CreateObject(BSFixedString const&, BSTScrapHashMap<BSFixedString, Variable> const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 22 (+0xb0), VirtualMachine 0x142733410
        virtual bool CreateStruct(BSFixedString const&, BSTSmartPointer<Struct, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 24 (+0xc0), VirtualMachine 0x1427334b0
        virtual bool CreateArray(TypeInfo::RawType, BSFixedString const&, unsigned int, BSTSmartPointer<Array, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 26 (+0xd0), VirtualMachine 0x142733670
        virtual bool CreateArray(TypeInfo const&, unsigned int, BSTSmartPointer<Array, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 25 (+0xc8), VirtualMachine 0x1427337e0
        virtual bool BindNativeMethod(IFunction*) = 0;   // slot 27 (+0xd8), VirtualMachine 0x1427338a0
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;   // slot 29 (+0xe8), VirtualMachine 0x142733b00
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;   // slot 28 (+0xe0), VirtualMachine 0x142733b30
        virtual void ForEachBoundObject(unsigned __int64, BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(Object*)> const&) = 0;   // slot 30 (+0xf0), VirtualMachine 0x142733eb0
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;   // slot 31 (+0xf8), VirtualMachine 0x142734060
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;   // slot 32 (+0x100), VirtualMachine 0x142734110
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;   // slot 33 (+0x108), VirtualMachine 0x142734530
        virtual bool CastObject(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 34 (+0x110), VirtualMachine 0x142734770
        virtual bool SetPropertyValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, const char*, Variable const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 35 (+0x118), VirtualMachine 0x142734970
        virtual bool GetPropertyValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, const char*, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 36 (+0x120), VirtualMachine 0x142735000
        virtual bool GetVariableValue(unsigned __int64, BSFixedString const&, unsigned int, Variable&) const = 0;   // slot 38 (+0x130), VirtualMachine 0x142735430
        virtual bool GetVariableValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, unsigned int, Variable&) const = 0;   // slot 37 (+0x128), VirtualMachine 0x142735570
        virtual bool HandleImplementsEvent(unsigned __int64, BSFixedString const&) const = 0;   // slot 39 (+0x138), VirtualMachine 0x142735650
        virtual bool AddEventRelay(unsigned __int64, BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 40 (+0x140), VirtualMachine 0x142735830
        virtual void RemoveEventRelay(unsigned __int64, BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 41 (+0x148), VirtualMachine 0x142735af0
        virtual void RemoveAllEventRelays(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 42 (+0x150), VirtualMachine 0x142735cb0
        virtual void SendEvent(unsigned __int64, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 43 (+0x158), VirtualMachine 0x142735d50
        virtual bool DispatchStaticCall(BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 44 (+0x160), VirtualMachine 0x142736470
        virtual bool DispatchMethodCall(unsigned __int64, BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 46 (+0x170), VirtualMachine 0x142736840
        virtual bool DispatchMethodCall(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 45 (+0x168), VirtualMachine 0x1427369a0
        virtual bool DispatchUnboundMethodCall(unsigned __int64, BSTSmartPointer<BoundScript, ::BSTSmartPointerIntrusiveRefCount> const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 47 (+0x178), VirtualMachine 0x1427369d0
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;   // slot 48 (+0x180), VirtualMachine 0x142736de0
        virtual void ReturnFromLatent(unsigned int, Variable const&) = 0;   // slot 49 (+0x188), VirtualMachine 0x142736f10
        virtual ErrorLogger& GetErrorLogger() = 0;   // slot 50 (+0x190), VirtualMachine 0x142737530; returns VirtualMachine's rkErrorLogger (+0x80). Not in the 2019 PDB: the name is ours
        virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;   // slot 52 (+0x1a0), VirtualMachine 0x142737540
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;   // slot 51 (+0x198), VirtualMachine 0x142737550
        virtual const ObjectBindPolicy& GetObjectBindPolicy() const = 0;   // slot 54 (+0x1b0), VirtualMachine 0x142737560
        virtual ObjectBindPolicy& GetObjectBindPolicy() = 0;   // slot 53 (+0x1a8), VirtualMachine 0x142737570
        virtual ISavePatcherInterface& GetSavePatcherInterface() = 0;   // slot 55 (+0x1b8), VirtualMachine 0x142737580
        virtual void RegisterForLogEvent(BSTEventSink<LogEvent>*) = 0;   // slot 56 (+0x1c0), VirtualMachine 0x142737590
        virtual void UnregisterForLogEvent(BSTEventSink<LogEvent>*) = 0;   // slot 57 (+0x1c8), VirtualMachine 0x1427375f0
        virtual void RegisterForStatsEvent(BSTEventSink<StatsEvent>*) = 0;   // slot 58 (+0x1d0), VirtualMachine 0x142737650
        virtual void UnregisterForStatsEvent(BSTEventSink<StatsEvent>*) = 0;   // slot 59 (+0x1d8), VirtualMachine 0x1427376a0
        virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, ErrorLogger::Severity) const = 0;   // slot 61 (+0x1e8), VirtualMachine 0x14273fbe0
        virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;   // slot 60 (+0x1e0), VirtualMachine 0x14273fc70
    };
}
