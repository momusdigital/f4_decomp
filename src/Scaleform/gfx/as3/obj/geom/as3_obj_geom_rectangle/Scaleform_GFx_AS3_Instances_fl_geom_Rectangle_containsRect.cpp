#include "f4_common.h"

namespace Scaleform { namespace GFx {

class ASStringManager;

class ASStringNode
{
public:
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
};

class ASString
{
public:
    ASStringNode* pNode;

    ~ASString()
    {
        pNode->Release();
    }
};

namespace AS3 {

class VM
{
public:
    enum ErrorID
    {
        NullReference = 1009
    };

    class Error
    {
    public:
        ErrorID ID;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    void ThrowUninitializedError(const Error& err);
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    union
    {
        RefCountCollector<Stat>* pRCC;
        uint64_t pRCCRaw;
    };
    union
    {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union
    {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traits : public GASRefCountBase
{
public:
    uint64_t firstOwnSlotInd;
    uint64_t firstOwnSlotNum;
    uint64_t fixedMemSize;
    uint64_t memSize;
    uint64_t flags;
    void* pVTable;
    void* pParent;
    void* pClass;
    void* pConstructor;
    void* pSlots;
    void* pScopeStack;
    VM* pVM;

    VM& GetVM() const
    {
        return *pVM;
    }
};

template <class T>
struct SPtr
{
    T* pObject;
};

class Object : public GASRefCountBase
{
public:
    SPtr<Traits> pTraits;
    struct DynamicAttributes
    {
        void* pTable;
    } DynAttrs;
    class UserDataHolder;
    UserDataHolder* pUserDataHolder;

    VM& GetVM() const
    {
        return pTraits.pObject->GetVM();
    }
};

class Instance : public Object
{
};

namespace Instances {

namespace fl {
class Object : public Instance
{
};
}

namespace fl_geom {

class Rectangle : public fl::Object
{
public:
    double height;
    double width;
    double x;
    double y;

    void containsRect(bool& result, Rectangle* rect);
};

// src: PC_PDB_2019 0x1423ceb60
void Rectangle::containsRect(bool& result, Rectangle* rect)
{
    if (!rect)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::NullReference, vm));
        return;
    }

    if (rect->height == 0.0 && rect->width == 0.0)
    {
        if (rect->x > x && rect->y > y)
        {
            result = true;
        }
        else
        {
            result = false;
        }
        return;
    }

    double rectX = rect->x;
    double rectY = rect->y;
    double curY = y;
    result = (x + width >= rectX + rect->width &&
              curY + height >= rect->height + rectY &&
              rectX >= x &&
              rectY >= curY);
}

}
}
}
}
}
