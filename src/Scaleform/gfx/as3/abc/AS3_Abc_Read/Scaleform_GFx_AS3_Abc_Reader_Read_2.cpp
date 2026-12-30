#include "f4_common.h"

// src: PC_PDB_2019 0x1421b2940

extern "C" void* Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_ctor(void*);

namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorLH_POD {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Reserve(unsigned __int64 newCapacity) {
        if (newCapacity > this->Policy.Capacity) {
            BaseType::Reserve(this, newCapacity);
        }
    }

    void PushBack(const ValueType& val) {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD {
public:
    ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;

    void Reserve(unsigned __int64 newCapacity) {
        Data.Reserve(newCapacity);
    }

    void PushBack(const T& val) {
        Data.PushBack(val);
    }
};

template <int MemType>
class NewOverrideBase {
};

namespace GFx {
namespace AS3 {
namespace Abc {

template <class T>
int ReadU30(const T*& data);

namespace MethodBodyInfo {

class ExceptionInfo {
public:
    ExceptionInfo() {
        Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_ctor(this);
    }
    unsigned long from;
    unsigned long to;
    unsigned long target;
    unsigned long exc_type_ind;
    unsigned long var_name_ind;
};

class Exception : public NewOverrideBase<338> {
public:
    ArrayLH_POD<ExceptionInfo, 338, ArrayDefaultPolicy> info;
};

} // namespace MethodBodyInfo

class Reader : public NewOverrideBase<338> {
public:
    const unsigned __int64 Size;
    const unsigned char* CP;

    bool Read(MethodBodyInfo::ExceptionInfo& obj) {
        obj.from = ReadU30<unsigned char>(CP);
        obj.to = ReadU30<unsigned char>(CP);
        obj.target = ReadU30<unsigned char>(CP);
        obj.exc_type_ind = ReadU30<unsigned char>(CP);
        obj.var_name_ind = ReadU30<unsigned char>(CP);
        return true;
    }

    bool Read(MethodBodyInfo::Exception& obj);
};

bool Reader::Read(MethodBodyInfo::Exception& obj)
{
    bool result = true;
    int size = ReadU30<unsigned char>(CP);
    obj.info.Reserve(size);
    for (int i = 0; result && i < size; ++i)
    {
        MethodBodyInfo::ExceptionInfo info;
        result = Read(info);
        if (result)
            obj.info.PushBack(info);
    }
    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
