#include "f4_common.h"

class BGSMessage;
namespace BSStringPool { class Entry; }
class BSFixedString {
    BSStringPool::Entry* pData;
public:
    explicit BSFixedString(const char*);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
};
inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}
// Function-local static of QEmptyString bound by hand (guard, object, literal, atexit thunk).
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[1];
extern "C" void atexit_BSFixedString_QEmptyString_empty();
inline const BSFixedString& BSFixedString::QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        ::new(&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
template<class T, class U> struct BSTTuple;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { T* pPtr; };

namespace BSScript {
class IComplexType;
class ObjectTypeInfo;
class TypeInfo {
public:
    enum RawType { Integer = 3, Float = 4 };
    RawType GetRawType() const;
private:
    union { RawType rawType; IComplexType* complexType; };
};
class Variable {
public:
    TypeInfo VarType;
    union { uint64_t uiValue; float floatValue; };
    const BSFixedString& AsStringReference() const;
    float AsFloat() const {
        float fResult;
        if (VarType.GetRawType() == TypeInfo::Float)
            fResult = floatValue;
        else
            fResult = 0.0f;
        return fResult;
    }
    int AsInt() const {
        int iResult;
        if (VarType.GetRawType() == TypeInfo::Integer)
            iResult = static_cast<int>(uiValue);
        else
            iResult = 0;
        return iResult;
    }
};

class IFunction {
public:
    virtual ~IFunction();
private:
    unsigned int uiRefCount;
};

class StackFrame;
class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame*) const;
    Variable& GetStackFrameVariable(const StackFrame*, unsigned int, unsigned int);
};
class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    BSTSmartPointer<IFunction> pOwningFunction;
    BSTSmartPointer<ObjectTypeInfo> pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
};

class IVirtualMachine {};
namespace Internal {
class VirtualMachine : public IVirtualMachine {};
class VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};
}
namespace NF_util {
// Member names inferred from construction and the function metadata accessors.
class NativeFunctionBase : public IFunction {
    BSFixedString functionName;
    BSFixedString objectName;
    BSFixedString stateName;
    TypeInfo returnType;
    Internal::VDescTable variables;
    bool isStatic;
    bool uiUnknown41; // meaning unknown
    bool uiUnknown42; // meaning unknown
    unsigned int userFlags;
    BSFixedString docString;
};
}

template<class T> class TypeTraits {
public:
    static T ExtractFromVariable(const Variable&, IVirtualMachine&);
};


template<class Self, class R, class A, class B, class C, class D, class E, class F>
class NativeFunction6 : public NF_util::NativeFunctionBase {
protected:
    virtual bool MarshallAndDispatch(Variable&, Internal::VirtualMachine&, unsigned int,
                                     Variable&, const StackFrame&) const;
private:
    typedef R (*Callback)(IVirtualMachine*, unsigned int, Self*, A, B, C, D, E, F);
    Callback callback; // Name inferred from its use by CallStub.
    struct DummyStruct;
    template<class Result, class A1, class A2, class A3, class A4, class A5, class A6, int Kind, class Tag>
    struct StubHandler {
        static bool CallStub(Variable&, Callback, A1, A2, A3, A4, A5, A6,
                             Internal::VirtualMachine*, unsigned int, Variable&);
    };
};

// src: PC_PDB_2019 0x1413b0c20
template<> bool NativeFunction6<BGSMessage, void, const BSFixedString&, float, float, int,
                                const BSFixedString&, int>::MarshallAndDispatch(
    Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
    Variable& arRetVal, const StackFrame& arStackFrame) const
{
    const unsigned int page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    const BSFixedString& p1 = arStackFrame.uiSize > 0
        ? arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, page).AsStringReference()
        : BSFixedString::QEmptyString();
    const float p2 = arStackFrame.uiSize > 1
        ? arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, page).AsFloat() : 0.0f;
    const float p3 = arStackFrame.uiSize > 2
        ? arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 2, page).AsFloat() : 0.0f;
    const int p4 = arStackFrame.uiSize > 3
        ? arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 3, page).AsInt() : 0;
    const BSFixedString& p5 = arStackFrame.uiSize > 4
        ? arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 4, page).AsStringReference()
        : BSFixedString::QEmptyString();
    const int p6 = arStackFrame.uiSize > 5
        ? arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 5, page).AsInt() : 0;

    typedef StubHandler<void, const BSFixedString&, float, float, int, const BSFixedString&, int,
                        0, DummyStruct> Handler;
    return Handler::CallStub(arSelf, callback, p1, p2, p3, p4, p5, p6,
                             &arVM, auiStackID, arRetVal);
}
}
