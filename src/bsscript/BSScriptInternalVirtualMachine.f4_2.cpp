// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14275a510  bsscript/BSScriptObjectTypeInfo.h:230
namespace ns_BSScript_ObjectTypeInfo_ctor {
class BSFixedString {
public:
    const char* pData;
    BSFixedString(const char*);
    BSFixedString(const BSFixedString&);
};
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
inline const BSFixedString& EmptyString() {
    if(!(BSFixedString_QEmptyString_local_static_guard&1)) {
        BSFixedString_QEmptyString_local_static_guard|=1;
        new(&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
class ArrayAllocatorConstructor : public BSTArrayHeapAllocator {
public:ArrayAllocatorConstructor() { BSTArrayHeapAllocator_ctor(this); }
};
class ArrayBaseConstructor : public BSTArrayBase {
public:ArrayBaseConstructor() { BSTArrayBase_ctor(this); }
};
template<class T> class BSTArray : public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class BSIntrusiveRefCounted {
public:unsigned int uiRefCount;
    BSIntrusiveRefCounted():uiRefCount(0){}
};
namespace BSScript {
class IComplexType : public BSIntrusiveRefCounted {
public:virtual ~IComplexType();
};
class PropertyGroupInfo;
class ObjectTypeInfo : public IComplexType {
    BSFixedString sName;
    ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<PropertyGroupInfo*> kPropertyGroups;
    unsigned int eLinkedValid:2;
    unsigned int bConst:1;
    unsigned int uiUserFlagCount:5;
    unsigned int uiVariableCount:10;
    unsigned int uiVariableUserFlagCount:6;
    unsigned int uiInitialValueCount:10;
    unsigned int uiPropertyCount:10;
    unsigned int uiStaticFunctionCount:9;
    unsigned int uiEmptyStateMemberFunctionCount:11;
    unsigned int uiNamedStateCount:7;
    unsigned int uiInitialState:7;
    void* pData;
    ObjectTypeInfo(const BSFixedString& asName);
public:
    virtual ~ObjectTypeInfo();
};

// src: PC_PDB_2019 0x14275a510
ObjectTypeInfo::ObjectTypeInfo(const BSFixedString& asName)
    :sName(asName),pParentTypeInfo(0),sDocString(EmptyString()) {
    eLinkedValid=0;bConst=0;uiUserFlagCount=0;uiVariableCount=0;uiVariableUserFlagCount=0;
    uiInitialValueCount=0;uiPropertyCount=0;uiStaticFunctionCount=0;
    uiEmptyStateMemberFunctionCount=0;uiNamedStateCount=0;uiInitialState=0;
    pData=0;
}
}

}   // namespace ns_BSScript_ObjectTypeInfo_ctor

// @f4 0x14275c900
namespace ns_BSScript_LinkerProcessor_dtor {
// BSTArrayBase::~BSTArrayBase (not declared in BSTArray.h yet; called by placeholder).
void BSTArrayBase_dtor(BSTArrayBase* array);

class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A BSTArray that allocates from the thread's scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        if (data) {
            T* items = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSScript {

class IVirtualMachine;
class ErrorLogger;
class ILoader;
class ITypeLinkedCallback;

class IObjectProcessor {
public:
    virtual ~IObjectProcessor() {}
};

// Its destructor is the compiler-generated one: it destroys the three scrap arrays and resets the base vtable, without
// storing the class's own vtable first.
// src: PC_PDB_2019 0x14275c900
class LinkerProcessor : public IObjectProcessor {
public:
    IVirtualMachine* pVM;
    ErrorLogger* rErrorHandler;
    ILoader* pLoader;
    ITypeLinkedCallback* pTypeLinkedCallback;
    bool bForceReload;
    BSScrapArray<BSFixedString> LoadedParentsA;
    BSScrapArray<BSFixedString> ObjectsToTypecheckA;
    BSScrapArray<BSFixedString> ProcessQueueA;
    void* rClassMap;
    void* rStructMap;
};

// The virtual machine owns one linker; destroying its owner is what emits the linker's destructor in this unit.
template <class T>
struct LinkerOwner {
    ~LinkerOwner() {}
    T linker;
};
template struct LinkerOwner<LinkerProcessor>;

}  // namespace BSScript
}   // namespace ns_BSScript_LinkerProcessor_dtor
