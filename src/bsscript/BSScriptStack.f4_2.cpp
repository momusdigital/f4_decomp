// Functions of bsscript/BSScriptStack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427074b0  bsscript/BSScriptStack.cpp:213
// The engine's interned string handle.  src: modding community
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);

    const char* data;
};

void BSTArrayBase_ctor(BSTArrayBase* base);   // BSTArrayBase constructor
void BSTArrayBase_dtor(BSTArrayBase* base);   // BSTArrayBase destructor

// BSScrapArray<BSFixedString>.
struct NameArray
{
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18

    NameArray()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~NameArray()
    {
        BSFixedString* items = (BSFixedString*)allocator.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                uint64_t n = count;
                do
                {
                    items->~BSFixedString();
                    ++items;
                } while (--n);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

// A reference-counted list node with a name.
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();
    volatile long refCount;            // 0x08
    BSFixedString sName;                // 0x10
    ObjectTypeInfo* pParentTypeInfo;              // 0x18
};

// Strong pointer to a node.
struct NodePtr
{
    ObjectTypeInfo* object;

    explicit NodePtr(ObjectTypeInfo* p) : object(p)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NodePtr()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    NodePtr& operator=(ObjectTypeInfo* p)
    {
        if (p != object)
        {
            ObjectTypeInfo* old = object;
            object = p;
            if (p)
                _InterlockedIncrement(&p->refCount);
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

void BSScript_ObjectTypeInfo_GetVariableNameArray(ObjectTypeInfo* node, NameArray* names);

class IFunction
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual const BSFixedString& GetName();     // 0x10
    virtual void GetStateName(); virtual void GetReturnType(); virtual void GetParamCount(); virtual void GetParam(); virtual void GetStackFrameSize();
    virtual void GetIsNative();
    virtual bool IsDefault();                   // 0x48
};

class IVirtualMachine
{
public:
    virtual void Unk00(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update(); virtual void UpdateTasklets();
    virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType();
    virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes(); virtual void Unk22(); virtual void Unk23(); virtual void CreateStruct();
    virtual void Unk25(); virtual void Unk26(); virtual void BindNativeMethod(); virtual void Unk28(); virtual void Unk29();
    virtual void ForEachBoundObject(); virtual void FindBoundObject(); virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject();
    virtual void SetPropertyValue(); virtual void GetPropertyValue(); virtual void Unk37(); virtual void Unk38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall();
    virtual void Unk45(); virtual void Unk46(); virtual void DispatchUnboundMethodCall(); virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent();
    virtual void* GetHandle();                  // 0x190
};

struct Binder;
struct Result;
void BSScript_UnlinkedTypes_Function_SetFromFunction(Result* result, Binder* binder, NameArray* names, void* handle);

struct Binder
{
    IFunction* source;          // 0x00

    bool BSScript_BuildUnlinkedFunction(ObjectTypeInfo** list, IVirtualMachine* target, Result* result_);
};

// Binds target: directly when the source is the default one, otherwise through the list node named like the source.
bool Binder::BSScript_BuildUnlinkedFunction(ObjectTypeInfo** apObjType, IVirtualMachine* akVM, Result* arkUnlinkedFunction)
{
    bool result = true;
    if (source->IsDefault())
    {
        BSScript_UnlinkedTypes_Function_SetFromFunction(arkUnlinkedFunction, this, 0, akVM->GetHandle());
    }
    else
    {
        NodePtr node(*apObjType);
        BSFixedString name(source->GetName());
        for (;;)
        {
            if (!node.object)
            {
                result = false;
                break;
            }
            if (node.object->sName.data == name.data)
            {
                NameArray kreverseMemberHash;
                BSScript_ObjectTypeInfo_GetVariableNameArray(node.object, &kreverseMemberHash);
                BSScript_UnlinkedTypes_Function_SetFromFunction(arkUnlinkedFunction, this, &kreverseMemberHash, akVM->GetHandle());
                break;
            }
            node = node.object->pParentTypeInfo;
        }
    }
    return result;
}
