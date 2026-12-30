#include "f4_common.h"
#include "BSTArray.h"
#include "shared/BSTArrayConstIterator.h"

namespace BSContainer {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};
}

struct DumpVarsFunctor;

namespace BSScript {

class ErrorLogger;

class Object {
private:
    friend struct ::DumpVarsFunctor;
    void DumpVarsPointingAtObjToLog(const char* apName, uint64_t aHandle, ErrorLogger& arLogger) const;
};

}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (!size) return nullptr;
        return static_cast<const T*>(this->data);
    }
    BSTArrayConstIterator<T> end() const {
        return size ? static_cast<const T*>(this->data) + size : nullptr;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

struct BSFixedString {
    const char* data;
    const char* c_str() const { return data ? data : ""; }
};

struct TargetInfo {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    BSFixedString name;
};

struct VirtualMachineContext {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    BSScript::ErrorLogger* pErrorLogger;
};

struct DumpVarsFunctor {
    uint64_t handle;
    VirtualMachineContext* pVM;
    TargetInfo* pTarget;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObject) const {
        if (arObject) {
            arObject->DumpVarsPointingAtObjToLog(pTarget->name.c_str(), handle, *pVM->pErrorLogger);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x142750570
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<DumpVarsFunctor>(
    const DumpVarsFunctor& functor) const
{
    for (const auto& item : *this) {
        if (functor(item) == BSContainer::kAbort)
            return BSContainer::kAbort;
    }
    return BSContainer::kContinue;
}
