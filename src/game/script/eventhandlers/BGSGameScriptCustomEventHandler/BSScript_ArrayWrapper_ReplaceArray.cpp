#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {

// src: reasoned (Papyrus raw types: 6 = var, array types are 10 above their element type)
class TypeInfo {
public:
    enum RawType { kNone = 0, kVar = 6, kArrayStart = 10, kObjectArray = 11, kVarArray = 16, kArrayEnd = 18 };   // src: reasoned
    TypeInfo(RawType aType) { data = 0; rawType = aType; }   // src: reasoned (the game zeroes the whole word, then stores the raw type)
    bool IsPrimitiveArray() const { return uint32_t(rawType - kObjectArray) <= uint32_t(kVarArray - kObjectArray); }   // src: reasoned
    void SetArray(bool abArray)   // src: reasoned
    {
        if (abArray && !IsPrimitiveArray()) {
            if (rawType < kArrayEnd) {
                if (!IsPrimitiveArray())
                    rawType = RawType(rawType + kArrayStart);
            } else if (!(data & 1)) {
                data |= 1;
            }
        }
    }
    union {
        uint64_t data;    // src: reasoned
        RawType rawType;  // src: reasoned
    };
};

class Array;

class Variable {
public:
    Variable(const TypeInfo& aType) : varType(aType) { value = 0; }   // src: reasoned
    Variable(const Variable& aRhs) : varType(TypeInfo::kNone) { value = 0; Assign(aRhs); }   // src: reasoned (empty, then Assign)
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& aRhs)   // src: reasoned (move by swap; the old value dies with the temporary)
    {
        TypeInfo t = aRhs.varType; aRhs.varType = varType; varType = t;   // Q14: the source's fields are written first, as in the game's store order
        uint64_t v = aRhs.value; aRhs.value = value; value = v;   // Q14: as above
        return *this;
    }
    void FromArray(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arArray);   // shared symbol map

private:
    void Cleanup();                      // shared symbol map
    void Assign(const Variable& aRhs);   // shared symbol map

    TypeInfo varType;   // src: reasoned (raw type at +0)
    uint64_t value;     // src: reasoned (value at +8)
};

// src: reasoned (Papyrus array object: reference count, element type, lock, elements at +0x18)
class Array {
public:
    ~Array();   // shared symbol map
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }   // src: reasoned (the game frees through the memory manager)
    Variable& operator[](uint32_t auiIndex) { return static_cast<Variable*>(elements.QBuffer())[auiIndex]; }   // src: reasoned

    uint32_t refCount;                                   // src: reasoned
    TypeInfo elementType;                                // src: reasoned
    BSSpinLock elementsLock;                             // src: reasoned
    BSTArray<Variable, BSTArrayHeapAllocator> elements;  // src: reasoned
};

}  // namespace BSScript

// src: PC_PDB_2019 class layout BSTSmartPointer (one pointer)
template <>
class BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSScript::Array* p = pPtr;   // Q14: a local copy lets the delete skip its second null test, as the game does
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->refCount)) == 0)
            delete p;
    }
    BSScript::Array& operator*() const { return *pPtr; }   // src: reasoned

    BSScript::Array* pPtr;
};

namespace BSScript {

// src: exe vtable of VirtualMachine (slot 26 is CreateArray by raw type; slot 25 is its overload by type info, name reasoned)
class IVirtualMachine {
public:
    typedef bool (*CreateArrayFn)(IVirtualMachine*, const TypeInfo&, uint32_t, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&);   // src: reasoned
    void** vtable;   // src: reasoned (vtable pointer)
};

template <class T>
struct TypeTraits {
    static Variable CreateVarFromValue(T aValue, IVirtualMachine& aVM);   // shared symbol map
    static TypeInfo QTypeInfo(IVirtualMachine& aVM);   // src: reasoned (the element's script type)
};

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& aVM);   // shared symbol map (other instances)
    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& aVM);

    Variable wrappedVar;   // src: reasoned (the wrapped variable at +0)
};

template <>
inline TypeInfo TypeTraits<Variable>::QTypeInfo(IVirtualMachine&)
{
    return TypeInfo(TypeInfo::kVar);
}

template <>
inline TypeInfo ArrayWrapper<Variable>::QTypeInfo(IVirtualMachine& aVM)
{
    const TypeInfo& elementType = TypeTraits<Variable>::QTypeInfo(aVM);   // Q14: bound by reference, the element type keeps its own stack slot as in the game
    TypeInfo arrayType(elementType);
    arrayType.SetArray(true);
    return arrayType;
}

template <class T>
template <class Allocator>
void ArrayWrapper<T>::ReplaceArray(const BSTArray<T, Allocator>& arsNewArray, IVirtualMachine& arVM)
{
    const TypeInfo& arrayType = QTypeInfo(arVM);   // Q14: bound by reference, as above (src: reasoned name)
    wrappedVar = Variable(arrayType);
    if (arsNewArray.size) {
        BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> pnewArray;
        // Q14: virtual slot 25 called through the vtable (the interface's earlier slots are not modelled)
        if (reinterpret_cast<IVirtualMachine::CreateArrayFn>(arVM.vtable[25])(&arVM, QTypeInfo(arVM), arsNewArray.size, pnewArray) && pnewArray.pPtr) {
            for (uint32_t i = 0; i < arsNewArray.size; ++i)
                (*pnewArray)[i] = TypeTraits<T>::CreateVarFromValue(static_cast<const T*>(arsNewArray.data)[i], arVM);
            wrappedVar.FromArray(pnewArray);
        }
    }
}

// src: PC_PDB_2019 0x141317920
template void ArrayWrapper<Variable>::ReplaceArray<BSScrapArrayAllocator>(const BSTArray<Variable, BSScrapArrayAllocator>&, IVirtualMachine&);

}  // namespace BSScript
