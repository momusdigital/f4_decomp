// Functions of bsscript/BSScriptInternalIFuncCallQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "types/ScrapHeap.h"

// @f4 0x142794710  bsscript/BSScriptInternalIFuncCallQuery.cpp:22
// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    ScrapHeap* allocator;  // src: reasoned name
    void* data;
    uint32_t capacity;
};

// The out-of-line constructor and destructor of the array base (see BSTArray.h).
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
    }

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}

    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* object;
};

namespace BSScript {

class IVMSaveLoadInterface;

// A Papyrus type id; the low word holds the raw type.
class TypeInfo {
public:
    enum RawType {
        kNone = 0
    };

    TypeInfo() { data = 0; }
    explicit TypeInfo(uint32_t type)
    {
        data = 0;
        rawType = type;
    }

    union {
        uint32_t rawType;
        uint64_t data;
    };
};

// src: PC_PDB_2019 (class name)
class Variable {
public:
    Variable() : type(TypeInfo::kNone), value(0) {}
    ~Variable() { Cleanup(); }

    // src: PC_PDB_2019 0x1426ef530
    void PreSave(IVMSaveLoadInterface& saveLoad) const;

    TypeInfo type;
    uint64_t value;

private:
    // src: PC_PDB_2019 0x1426f0960
    void Cleanup();
};

// src: PC_PDB_2019 (class name)
class ObjectTypeInfo {
public:
    virtual void DeleteThis(uint32_t flags);

    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
    BSFixedString name;
};

namespace Internal {

// src: PC_PDB_2019 (class name)
class WritableStringTable {
public:
    // src: PC_PDB_2019 0x14270e710
    void AddToStringTable(const BSFixedString& string);
};

}  // namespace Internal

// src: PC_PDB_2019 (class name)
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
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
    // src: reasoned name
    virtual Internal::WritableStringTable* GetWritableStringTable() = 0;
};

namespace Internal {

// src: PC_PDB_2019 (class name)
class IFuncCallQuery {
public:
    enum CallType {
        kMember = 0
    };

    virtual ~IFuncCallQuery();
    // src: PC_PDB_2019 0x14276e380 (CodeTasklet override)
    virtual bool GetFunctionCallInfo(CallType& callType, BSTSmartPointer<ObjectTypeInfo>& objectType, BSFixedString& name,
                                     Variable& self, BSScrapArray<Variable>& args) const = 0;

    void PreSave(IVMSaveLoadInterface& saveLoad) const;
};

// src: PC_PDB_2019 0x142794710
void IFuncCallQuery::PreSave(IVMSaveLoadInterface& saveLoad) const
{
    CallType ecallType = kMember;
    BSTSmartPointer<ObjectTypeInfo> pobjType;
    BSFixedString name;
    Variable kself;
    BSScrapArray<Variable> kargs;
    WritableStringTable* table = saveLoad.GetWritableStringTable();
    bool ok = GetFunctionCallInfo(ecallType, pobjType, name, kself, kargs);
    if (pobjType.object) {
        table->AddToStringTable(pobjType.object->name);
    }
    table->AddToStringTable(name);
    kself.PreSave(saveLoad);
    for (uint32_t i = 0; i < kargs.size && ok; ++i) {
        kargs[i].PreSave(saveLoad);
    }
}

}  // namespace Internal
}  // namespace BSScript
