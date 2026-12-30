// Functions of facegen/FanFgFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string>
#include <vector>
#include <new>
#include <stdexcept>
#include <xmemory>
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>
#include <xutility>
#include <algorithm>
#include <cstring>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "types/FanFgResidualS.h"
#include "enums/FutErrorCodeE.h"

// @f4 0x14292f2a0  facegen/FanFgFile.cpp:187
namespace ns_fanReadFgFile_uint_FR2MatrixVTC {
extern "C" {
extern const char str_FRFG0001[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void* std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void* str, const char* src, unsigned __int64 count);
void MemoryManager_UpdateInitState(void* cbuffer, void* fence);
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool freeIt);
bool readCoordData(void* bfile, unsigned int* egmKey, unsigned int* egtKey,
                   unsigned int* dum1, unsigned int* dum2,
                   void* coordGs, void* coordGa, void* coordTs, void* coordTa);
}

union StringStorage {
    char buf[0x10];
    char* ptr;
};

struct LocalString {
    StringStorage storage;
    size_t len;
    size_t cap;
};

struct FutBinaryFileC {
    char data[0x48];
    FutBinaryFileC(const std::string& fileName);
    virtual bool openForRead(const std::string& fname);
    virtual ~FutBinaryFileC();
};

// src: PDB 1.10.155
template<class T> struct FR2MatrixVTC {
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

// src: PC_PDB_2019 0x14292f2a0
bool fanReadFgFile(std::string const& fname, unsigned int& egmKey, unsigned int& egtKey,
                   FR2MatrixVTC<float>& coordGs, FR2MatrixVTC<float>& coordGa,
                   FR2MatrixVTC<float>& coordTs, FR2MatrixVTC<float>& coordTa)
{
    LocalString fileId;
    fileId.cap = 15;
    fileId.len = 0;
    fileId.storage.buf[0] = 0;

    unsigned int dum1;
    unsigned int dum2;

    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&fileId, str_FRFG0001, 8);
    __nop();
    FutBinaryFileC bfile(reinterpret_cast<const std::string&>(fileId));

    if (fileId.cap >= 0x10) {
        char* oldPtr = fileId.storage.ptr;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldPtr, false);
    }
    fileId.cap = 15;
    fileId.len = 0;
    fileId.storage.buf[0] = 0;

    bool ok;
    if (!bfile.openForRead(fname))
        ok = false;
    else
        ok = readCoordData(&bfile, &egmKey, &egtKey, &dum1, &dum2,
                           &coordGs, &coordGa, &coordTs, &coordTa);
    return ok;
}
}   // namespace ns_fanReadFgFile_uint_FR2MatrixVTC

// @f4 0x142931af0  facegen/FanFgFile.cpp:336
namespace ns_readBuffer {
struct String {
    char buffer[16];
    uint64_t size;
    uint64_t capacity;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(String* str, const char* text, uint32_t length);
void futSetLastError(int code, String* str);

bool readBuffer(char* out, uint32_t unitSize, uint32_t numUnits, uint64_t* itr, uint32_t eof)
{
    uint32_t remaining = eof - (uint32_t)*itr;
    uint32_t needed = unitSize * numUnits;

    if (remaining < needed)
    {
        String message;
        message.capacity = 0xf;
        message.size = 0;
        message.buffer[0] = 0;
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&message, "string buffer", 0xd);
        futSetLastError(FUTERR_FILE_CORRUPT, &message);
        return false;
    }

    for (uint32_t row = 0; row < numUnits; row++)
    {
        for (uint32_t col = 0; col < unitSize; col++)
        {
            char* src = (char*)*itr;
            *out++ = *src;
            ++*itr;
        }
    }

    return true;
}
}   // namespace ns_readBuffer

// @f4 0x142931fc0  facegen/FanFgFile.cpp:732
namespace ns_appendToBuffer {
struct ByteVector;
void std_vector_char_std_allocator_char_Reallocate_BSFaceGenBinaryFile(ByteVector* bytes, size_t newCapacity);

struct ByteVector
{
    unsigned char* first;
    unsigned char* last;
    unsigned char* limit;

    __forceinline void ReserveForAppend()
    {
        if (static_cast<size_t>(limit - last) < 1)
        {
            const size_t maxSize = static_cast<size_t>(-1);
            if (maxSize - static_cast<size_t>(last - first) < 1)
                std::_Xlength_error("vector<T> too long");
            const size_t required = static_cast<size_t>(last - first) + 1;
            const size_t capacity = static_cast<size_t>(limit - first);
            const size_t growth = capacity / 2;
            const size_t expanded = maxSize - growth < capacity ? 0 : capacity + growth;
            std_vector_char_std_allocator_char_Reallocate_BSFaceGenBinaryFile(this, expanded < required ? required : expanded);
        }
    }

    __forceinline void Append(const unsigned char& value)
    {
        if (&value < last && first <= &value)
        {
            const size_t index = static_cast<size_t>(&value - first);
            if (last == limit)
                ReserveForAppend();
            new (last) unsigned char(first[index]);
            ++last;
        }
        else
        {
            if (last == limit)
                ReserveForAppend();
            new (last) unsigned char(value);
            ++last;
        }
    }
};

void appendToBuffer(ByteVector* buf, const unsigned char* val,
                   uint32_t unitSize, uint32_t numUnits)
{
    for (uint32_t group = 0; group < numUnits; ++group)
    {
        for (uint32_t index = 0; index < unitSize; ++index)
            buf->Append(val[index]);
        val += unitSize;
    }
}
}   // namespace ns_appendToBuffer

// @f4 0x142932150  VC/xmemory0:22
namespace ns_std_Allocate_unsigned_char {
class MemoryManager;

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool zeroFill);

    friend unsigned char* AllocateCharArray(unsigned __int64 count);

protected:
    static void UpdateInitState(char* pState, unsigned int* pInitState);
};

// src: reasoned equivalent of std::_Allocate<unsigned char> (no PDB name in the pack)
unsigned char* AllocateCharArray(unsigned __int64 _Count)
{
    unsigned char* pResult = 0;
    if (_Count != 0)
    {
        void* pObject = 0;
        if (_Count <= static_cast<unsigned __int64>(-1))
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            pObject = MemoryManager_Instance_cbuffer.Allocate(_Count, 0, false);
        }

        if (pObject)
            pResult = static_cast<unsigned char*>(pObject);
        else
            std::_Xbad_alloc();
    }
    return pResult;
}
}   // namespace ns_std_Allocate_unsigned_char

// @f4 0x1429321b0  VC/xmemory0:22
namespace ns_std_Allocate_short {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

void* std_Allocate_short(uint64_t _Count)
{
    void* result = 0;
    if (_Count != 0 && _Count <= 0x7fffffffffffffffULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        result = MemoryManager_Instance_cbuffer.Allocate(_Count * 2, 0, false);
    }
    if (result == 0 && _Count != 0)
        std::_Xbad_alloc();
    return result;
}
}   // namespace ns_std_Allocate_short

// @f4 0x142932220  VC/xmemory0:22
namespace ns_std_Allocate_FanFgResidualS {
// std_Allocate_FanFgResidualS: allocates room for a_count 136-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use


// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

FanFgResidualS* std_Allocate_FanFgResidualS(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(FanFgResidualS) < _Count ||
               (block = HeapAllocate(_Count * sizeof(FanFgResidualS))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<FanFgResidualS*>(block);
}
}   // namespace ns_std_Allocate_FanFgResidualS

// @f4 0x1429322e0  VC/xutility:2485
uint16_t* std_Move_short_short_FanFgFile(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}

// @f4 0x142932320  VC/xutility:2474
uint16_t* std_Move_short_short_Scalar_ptr_iterator_tag(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}

// @f4 0x142932370  VC/xutility:2464
#pragma push_macro("_HAS_EXCEPTIONS")
namespace ns_std_Move_FanFgResidualS_FanFgResidualS {
#define _HAS_EXCEPTIONS 0

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// The engine routes global new/delete to its MemoryManager in this unit.
inline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

// A dense matrix over a vector of values.  src: PC_PDB_2019 (class name).  Reasoned members.
template <class T>
class FR2MatrixVTC {
public:
    FR2MatrixVTC(const FR2MatrixVTC& arOther);
    ~FR2MatrixVTC();

    FR2MatrixVTC& operator=(const FR2MatrixVTC& arOther)
    {
        if (this != &arOther) {
            uiRows = arOther.uiRows;
            uiCols = arOther.uiCols;
            kData.resize(uiRows * uiCols);
            memcpy(&kData[0], &arOther.kData[0], uiCols * uiRows * sizeof(T));
        }
        return *this;
    }

    std::vector<T> kData;
    unsigned int uiRows;
    unsigned int uiCols;
};

// src: PC_PDB_2019 (class name).  Reasoned fields: two header values, then four residual matrices.
struct FanFgResidualS {
    float fData00;
    float fData04;
    FR2MatrixVTC<float> kResiduals[4];
};

// src: PC_PDB_2019 0x142932370
template FanFgResidualS* std::_Move(ns_std_Move_FanFgResidualS_FanFgResidualS::FanFgResidualS* _First, ns_std_Move_FanFgResidualS_FanFgResidualS::FanFgResidualS* _Last, ns_std_Move_FanFgResidualS_FanFgResidualS::FanFgResidualS* _Dest, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Move_FanFgResidualS_FanFgResidualS
#pragma pop_macro("_HAS_EXCEPTIONS")

// @f4 0x142932470  VC/vector:1557
// Moves [first, last) to destination and returns the end of the moved range.
char* std_vector_unsigned_char_std_allocator_unsigned_char_Umove_unsigned_char(void* unused, const char* first, const char* last, char* destination)
{
    size_t count = last - first;
    return static_cast<char*>(memmove(destination, first, count)) + count;
}

// @f4 0x142932590  VC/xmemory:659
// Zero-fills count 16-bit elements.
void std_Uninit_def_fill_n_short_unsigned_int64_short(int16_t* dst, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        dst[i] = 0;
    }
}

// @f4 0x1429325c0  VC/xmemory:623
namespace ns_std_Uninit_def_fill_n_FanFgResidualS {
// src: PC_PDB_2019 0x1429325c0
// std::_Uninit_def_fill_n<FanFgResidualS *,unsigned __int64,std::allocator<FanFgResidualS>,FanFgResidualS>

template <class T>
class FR2MatrixVTC
{
public:
    float m[8];
    FR2MatrixVTC();
    FR2MatrixVTC(const FR2MatrixVTC& o);
    ~FR2MatrixVTC();
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[4];
};

// src: PC_PDB_2019 0x1429325c0
void std_Uninit_def_fill_n_FanFgResidualS(FanFgResidualS* _First, unsigned __int64 _Count)
{
    for (; 0 < _Count; --_Count, ++_First)
        ::new (_First) FanFgResidualS();
}
}   // namespace ns_std_Uninit_def_fill_n_FanFgResidualS

// @f4 0x142932640  VC/xmemory:458
char* std_Uninit_move_unsigned_char_unsigned_char_unsigned_char(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}

// @f4 0x142932670  VC/xmemory:458
extern void* (*imp_memmove)(void*, const void*, size_t);

uint16_t* std_Uninit_move_short_short_short(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    size_t byteCount = count + count;
    uint16_t* result = (uint16_t*)imp_memmove(destination, sourceBegin, byteCount);
    return result + count;
}

// @f4 0x142932760  VC/xmemory:668
// Zero-fills count 16-bit elements.
void std_Uninitialized_default_fill_n_short(int16_t* dst, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        dst[i] = 0;
    }
}

// @f4 0x142932790  VC/xmemory:668
namespace ns_std_Uninitialized_default_fill_n_FanFgResidualS {
struct Tag
{
};
void std_Uninit_def_fill_n_FanFgResidualS(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_FanFgResidualS(void* _First, void* _Count, void* _Al)
{
	Tag kTag;
	std_Uninit_def_fill_n_FanFgResidualS(_First, _Count, _Al, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_FanFgResidualS

// @f4 0x1429327b0  VC/xmemory:471
char* std_Uninitialized_move_uchar(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}

// @f4 0x1429327e0  VC/xmemory:471
extern void* (*imp_memmove)(void*, const void*, size_t);

uint16_t* std_Uninitialized_move_short_short_std_Wrap_alloc_std_allocator_short(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    size_t byteCount = count + count;
    uint16_t* result = (uint16_t*)imp_memmove(destination, sourceBegin, byteCount);
    return result + count;
}

// @f4 0x142932810  VC/xmemory:471
namespace ns_std_Uninitialized_move_FanFgResidualS {
// std_Uninitialized_move_FanFgResidualS: passes its four arguments on to std_Uninit_move_FanFgResidualS with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_FanFgResidualS(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_FanFgResidualS(void* _First, void* _Last, void* _Dest, void* _Al)
{
    Tag tag;
    std_Uninit_move_FanFgResidualS(_First, _Last, _Dest, _Al, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_FanFgResidualS

// @f4 0x142932a70  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_FanFgResidualS {
// src: PC_PDB_2019 0x140692d30
void FR2MatrixVTC_float_ctor_BSFaceGenUtils(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FR2MatrixVTC_float_dtor(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void eh_vector_copy_constructor_iterator(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    eh_vector_copy_constructor_iterator(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FR2MatrixVTC_float_ctor_BSFaceGenUtils),
        reinterpret_cast<EhVecDtor>(&FR2MatrixVTC_float_dtor));
}

namespace std {

template <class T>
class allocator
{
};

template <class Alloc>
class _Wrap_alloc : public Alloc
{
public:
    // src: PC_PDB_2019 0x142932a70
    template <class _Ty, class _TArg>
    void construct(_Ty* _Ptr, _TArg&& _V0)
    {
        ::new (_Ptr) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932a70
template void std::_Wrap_alloc<std::allocator<FanFgResidualS> >::construct<FanFgResidualS, FanFgResidualS>(
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace ns_std_Wrap_alloc_construct_FanFgResidualS

// @f4 0x142932ad0  VC/xmemory0:617
namespace ns_std_allocator_FanFgResidualS_construct_FanFgResidualS_FanFgResidualS {
// src: PC_PDB_2019 0x140692d30
void FR2MatrixVTC_float_ctor_BSFaceGenUtils(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FR2MatrixVTC_float_dtor(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void eh_vector_copy_constructor_iterator(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    eh_vector_copy_constructor_iterator(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FR2MatrixVTC_float_ctor_BSFaceGenUtils),
        reinterpret_cast<EhVecDtor>(&FR2MatrixVTC_float_dtor));
}

namespace std {

template <class T>
class allocator
{
public:
    // src: PC_PDB_2019 0x142932ad0
    template <class _Ty, class _TArg>
    void construct(_Ty* _Ptr, _TArg&& _V0)
    {
        ::new (_Ptr) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932ad0
template void std::allocator<FanFgResidualS>::construct<FanFgResidualS, FanFgResidualS>(
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace ns_std_allocator_FanFgResidualS_construct_FanFgResidualS_FanFgResidualS

// @f4 0x142932b30  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_FanFgResidualS_FanFgFile_2 {
// src: PC_PDB_2019 0x140692d30
void FR2MatrixVTC_float_ctor_BSFaceGenUtils(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FR2MatrixVTC_float_dtor(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void eh_vector_copy_constructor_iterator(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    eh_vector_copy_constructor_iterator(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FR2MatrixVTC_float_ctor_BSFaceGenUtils),
        reinterpret_cast<EhVecDtor>(&FR2MatrixVTC_float_dtor));
}

namespace std {

template <class T>
class allocator
{
};

template <class _Alloc>
struct allocator_traits
{
    // src: PC_PDB_2019 0x142932b30
    template <class _Ty, class _TArg>
    static void construct(_Alloc& _Al, _Ty* _Ptr, _TArg&& _V0)
    {
        (void)_Al;
        ::new (_Ptr) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932b30
template void std::allocator_traits<std::allocator<FanFgResidualS> >::construct<FanFgResidualS, FanFgResidualS>(
    std::allocator<FanFgResidualS>& _Al,
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace ns_std_allocator_traits_construct_FanFgResidualS_FanFgFile_2

// @f4 0x142932cd0
namespace ns_FanFgResidualS_ctor_FanFgFile {
// Copy constructor of a record holding two counters and four 32-byte elements; the elements are copied through the
// compiler's vector copy-constructor helper with the element copy constructor and destructor.
// src: reasoned name unknown; kept as the placeholder.

struct Element {
    uint8_t unk00[0x20];
};

struct FanFgResidualS {
    uint32_t resOffset;
    uint32_t resScale;
    Element items[4];
};

void FR2MatrixVTC_float_ctor_BSFaceGenUtils(Element* element, const Element* other);   // element copy constructor
void FR2MatrixVTC_float_dtor(Element* element);                                  // element destructor
void eh_vector_copy_constructor_iterator(void* destination, const void* source, uint64_t size, int32_t count,
                   void (*copy)(Element*, const Element*), void (*destroy)(Element*));

FanFgResidualS* FanFgResidualS_ctor_FanFgFile(FanFgResidualS* record, const FanFgResidualS& other)
{
    record->resOffset = other.resOffset;
    record->resScale = other.resScale;
    eh_vector_copy_constructor_iterator(record->items, other.items, sizeof(Element), 4, FR2MatrixVTC_float_ctor_BSFaceGenUtils, FR2MatrixVTC_float_dtor);
    return record;
}
}   // namespace ns_FanFgResidualS_ctor_FanFgFile

// @f4 0x142932d20
namespace ns_FanFgResidualS_ctor_FanFgFile_2 {
struct FanFgResidualS {
    char pad00[8];
    char items[4][0x20];  // 08
};
void FR2MatrixVTC_float_ctor_BSFaceGenDB(void* item);
void FR2MatrixVTC_float_dtor(void* item);
void eh_vector_constructor_iterator(void* items, size_t size, int count, void (*construct)(void*), void (*destroy)(void*));

// Constructs the four 0x20-byte items at +8.
FanFgResidualS* FanFgResidualS_ctor_FanFgFile_2(FanFgResidualS* object)
{
    eh_vector_constructor_iterator(object->items, 0x20, 4, FR2MatrixVTC_float_ctor_BSFaceGenDB, FR2MatrixVTC_float_dtor);
    return object;
}
}   // namespace ns_FanFgResidualS_ctor_FanFgFile_2

// @f4 0x142932d70  VC/vector:899
namespace ns_std_vector_short_std_allocator_short_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager instance
extern int MemoryManager_Instance_uiinitFence;            // its one-time initialisation state (2 once it is ready)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A heap buffer: the block pointer followed by two fields that are cleared when the block is released.
struct HeapBuffer {
    void* data;
    uint64_t unk08;
    uint64_t unk10;
};

// std_vector_short_std_allocator_short_dtor: releases the heap block of a buffer and clears the buffer.  src: reasoned name (placeholder kept)
void std_vector_short_std_allocator_short_dtor(HeapBuffer* buffer)
{
    void* block = buffer->data;
    if (block) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
        buffer->data = 0;
        buffer->unk08 = 0;
        buffer->unk10 = 0;
    }
}
}   // namespace ns_std_vector_short_std_allocator_short_dtor

// @f4 0x142932dd0
namespace ns_FanFgResidualS_operator_assign {
namespace std
{
template <class T>
class allocator
{
};

template <class T, class A>
class vector
{
 public:
    T* data;
    uint64_t unk08;
    int64_t unk10;

    void resize(uint64_t count);
    T* data_ptr() const { return data; }
};
}

struct FR2MatrixVTC_float_64B_128B
{
    std::vector<float, std::allocator<float> > values;
    uint32_t cols;
    unsigned int rows;
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC_float_64B_128B resMode[4];

    FanFgResidualS& operator=(FanFgResidualS const& __that);
};

void std_vector_float_std_allocator_float_resize(void* vector, uint64_t count);
void memcpy_2(void* dst, void const* src, int64_t size);

// src: PC_PDB_2019 0x142932dd0
FanFgResidualS& FanFgResidualS::operator=(FanFgResidualS const& __that)
{
    resOffset = __that.resOffset;
    resScale = __that.resScale;
    for (int32_t i = 0; 4 != i; ++i)
    {
        FR2MatrixVTC_float_64B_128B& dst = resMode[i];
        FR2MatrixVTC_float_64B_128B const& src = __that.resMode[i];
        if (&dst != &src)
        {
            dst.cols = src.cols;
            dst.rows = src.rows;
            std_vector_float_std_allocator_float_resize(&dst.values, (uint64_t)(dst.cols * dst.rows));
            memcpy_2(dst.values.data_ptr(), src.values.data_ptr(), (uint64_t)((&dst.rows)[0] * dst.cols) * 4);
        }
    }
    return *this;
}
}   // namespace ns_FanFgResidualS_operator_assign

// @f4 0x142933200  VC/xutility:2698
uint64_t memset_2(uint64_t, uint32_t, uint64_t);

uint64_t std_Fill_n_uchar(uint64_t _Dest, uint64_t _Count, uint64_t _Val)
{
    memset_2(_Dest, static_cast<uint32_t>(static_cast<uint8_t>(_Val)), _Count);
    return _Dest + _Count;
}

// @f4 0x1429332c0  VC/vector:1484
size_t std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Grow_to(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 136);
    const size_t maxSize = 0x1e1e1e1e1e1e1e1ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}

// @f4 0x142933320  VC/vector:1495
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_char_std_allocator_char_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }

// @f4 0x142933340  VC/vector:1001
namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_Make_iter {
// std_vector_unsigned_char_std_allocator_unsigned_char_Make_iter: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_unsigned_char_std_allocator_unsigned_char_Make_iter(void* a_value);
};

Result Object::std_vector_unsigned_char_std_allocator_unsigned_char_Make_iter(void* _Where)
{
    return Result(_Where);
}
}   // namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_Make_iter

// @f4 0x142933350  VC/vector:1001
namespace ns_std_vector_short_std_allocator_short_Make_iter {
// std_vector_short_std_allocator_short_Make_iter: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_short_std_allocator_short_Make_iter(void* a_value);
};

Result Object::std_vector_short_std_allocator_short_Make_iter(void* _Where)
{
    return Result(_Where);
}
}   // namespace ns_std_vector_short_std_allocator_short_Make_iter

// @f4 0x142933360  VC/vector:1001
namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Make_iter {
// An eight-byte result returned through memory.
struct Result
{
    Result(void* value) : value(value) {}

    void* value;
};

struct Object
{
    Result std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Make_iter(void* value);
};

// Wraps the value.
Result Object::std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Make_iter(void* _Where)
{
    return Result(_Where);
}
}   // namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Make_iter

// @f4 0x142933370  VC/vector:1693
// Does nothing (an empty override or callback).
void std_vector_char_std_allocator_char_Orphan_range()
{
}

// @f4 0x1429336d0  VC/vector:1525
namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_Reserve {
// std::vector<uchar>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct uchar_Vector {
    // uchar: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_unsigned_char_std_allocator_unsigned_char_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void uchar_Vector::_Reserve(size_t _Count)
{
    if (_Unused_capacity() < _Count) {
        if (max_size() - size() < _Count)
            std::_Xlength_error("vector<T> too long");
        std_vector_unsigned_char_std_allocator_unsigned_char_Reallocate(_Grow_to(size() + _Count));
    }
}
}   // namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_Reserve

// @f4 0x142933750  VC/vector:1525
namespace ns_std_vector_short_std_allocator_short_Reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x2];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_short_std_allocator_short_Reallocate(Vector* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x2-byte elements (reallocation by std_vector_short_std_allocator_short_Reallocate).
void std_vector_short_std_allocator_short_Reserve(Vector* vector, size_t _Count)
{
    if (static_cast<size_t>(vector->end - vector->last) < _Count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFFF - size < _Count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_short_std_allocator_short_Reallocate(vector, GrowTo(vector, size + _Count));
    }
}
}   // namespace ns_std_vector_short_std_allocator_short_Reserve

// @f4 0x1429337e0  VC/vector:1525
namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    FanFgResidualS* first;
    FanFgResidualS* last;
    FanFgResidualS* end;
};
size_t std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Grow_to(Vector* vector, size_t count);
void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Reallocate(Vector* vector, size_t capacity);

// Makes room for count more 0x88-byte elements (growth from std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Grow_to, reallocation by std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Reallocate).
void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Reserve(Vector* vector, size_t _Count)
{
    if (static_cast<size_t>(vector->end - vector->last) < _Count) {
        size_t size = vector->last - vector->first;
        if (0x1E1E1E1E1E1E1E1 - size < _Count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Reallocate(vector, std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Grow_to(vector, size + _Count));
    }
}
}   // namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Reserve

// @f4 0x142933880  VC/vector:1535
namespace ns_std_vector_short_std_allocator_short_Tidy {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void std_vector_short_std_allocator_short_Tidy(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	}
}
}   // namespace ns_std_vector_short_std_allocator_short_Tidy

// @f4 0x142933930  VC/vector:1666
// std_vector_unsigned_char_std_allocator_unsigned_char_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_unsigned_char_std_allocator_unsigned_char_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142933950  VC/vector:1666
// std_vector_short_std_allocator_short_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_short_std_allocator_short_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142933970  VC/vector:1666
// std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142933990  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_unsigned_char_allocate {
namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

class MemoryManager {
protected:
    static void UpdateInitState(char* cbuffer, unsigned int* fence);

public:
    void* Allocate(unsigned __int64 count, unsigned int flags, bool zero);
    unsigned char* std_Wrap_alloc_std_allocator_unsigned_char_allocate(unsigned __int64 count);
};

extern "C" {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
}

unsigned char* MemoryManager::std_Wrap_alloc_std_allocator_unsigned_char_allocate(unsigned __int64 _Count)
{
    unsigned char* block = nullptr;
    if (_Count != 0 && _Count <= (unsigned __int64)-1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        block = static_cast<unsigned char*>(MemoryManager_Instance_cbuffer.Allocate(_Count, 0, false));
    }
    if (_Count != 0 && block == nullptr)
        std::_Xbad_alloc();
    return block;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_unsigned_char_allocate

// @f4 0x1429339f0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_short_allocate {
// The global allocator's one-time initialisation guard and the manager it guards.
// src: modding community (engine memory manager)
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* object, uint32_t* guard);
extern "C" void* MemoryManager_Allocate(void* manager, size_t bytes, unsigned int align, uint8_t aligned);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// Allocate storage for a run of two-byte elements through the engine's global
// allocator, returning null for an empty run and throwing on failure.
// src: reasoned name
void* AllocateWordRun(void* /*manager, unused*/, size_t _Count)
{
    void* block = nullptr;
    if (_Count != 0) {
        if (_Count <= 0x7fffffffffffffffull) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * 2, 0, 0);
        }
        if (block == nullptr)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_short_allocate

// @f4 0x142933a60  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_FanFgResidualS_allocate {
// std_Wrap_alloc_std_allocator_FanFgResidualS_allocate: allocates room for a_count 136-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use


// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    FanFgResidualS* std_Wrap_alloc_std_allocator_FanFgResidualS_allocate(size_t a_count);
};

FanFgResidualS* Allocator::std_Wrap_alloc_std_allocator_FanFgResidualS_allocate(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(FanFgResidualS) < _Count ||
               (block = HeapAllocate(_Count * sizeof(FanFgResidualS))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<FanFgResidualS*>(block);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_FanFgResidualS_allocate

// @f4 0x142933ad0  VC/xmemory0:590
namespace ns_std_allocator_unsigned_char_allocate {
namespace std {

template <class T>
class allocator;

__declspec(noreturn, dllimport) void _Xbad_alloc();

} // namespace std

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool clear);

protected:
    static void UpdateInitState(char* manager, unsigned int* fence);

    friend class std::allocator<unsigned char>;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace std {

template <class T>
class allocator {
public:
    T* allocate(unsigned __int64 count);
};

// src: PC_PDB_2019 0x142933ad0
template <>
unsigned char* allocator<unsigned char>::allocate(unsigned __int64 _Count)
{
    unsigned char* block = 0;
    if (_Count != 0) {
        if (_Count > (unsigned __int64)-1) {
            goto bad_alloc;
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        block = static_cast<unsigned char*>(MemoryManager_Instance_cbuffer.Allocate(_Count, 0, false));
        if (block == 0) {
            goto bad_alloc;
        }
    }
    return block;

bad_alloc:
    _Xbad_alloc();
}

} // namespace std
}   // namespace ns_std_allocator_unsigned_char_allocate

// @f4 0x142933b30  VC/xmemory0:590
namespace ns_std_allocator_short_allocate {
// src: PC_PDB_2019 0x142933b30
// short* std::allocator<short>::allocate(unsigned __int64 _Count)
// Original source file: FaceGen/FanFgFile.cpp

extern "C" void MemoryManager_UpdateInitState(char* pManager, unsigned int* pInitState);

namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

extern char         MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

extern "C" short* std_allocator_short_allocate(void* self, unsigned __int64 _Count);

short* std_allocator_short_allocate(void*, unsigned __int64 _Count)
{
	short* pResult = 0;
	if (_Count != 0) {
		if (_Count <= (unsigned __int64)(size_t(-1) / sizeof(short))) {
			if (MemoryManager_Instance_uiinitFence != 2) {
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			}
			pResult = (short*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(_Count * sizeof(short), 0, false);
		}
		if (pResult == 0) {
			std::_Xbad_alloc();
		}
	}

	return pResult;
}
}   // namespace ns_std_allocator_short_allocate

// @f4 0x142933ba0  VC/xmemory0:590
namespace ns_std_allocator_FanFgResidualS_allocate {
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* instance, void* state);

// One 0x88-byte array element.  src: reasoned name
struct Element
{
    uint8_t m_auBytes[0x88];
};

// src: reasoned name — allocates an element array through the engine manager.
void* std_allocator_FanFgResidualS_allocate(void* unused, size_t _Count)
{
    (void)unused;

    void* block = NULL;
    if (_Count != 0)
    {
        if (_Count > (size_t)-1 / sizeof(Element))
            goto fail;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        block = ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(_Count * sizeof(Element), 0, false);
        if (block == NULL)
            goto fail;
    }

    return block;

fail:
    std::_Xbad_alloc();
}
}   // namespace ns_std_allocator_FanFgResidualS_allocate

// @f4 0x142933cb0  VC/vector:1413
namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_clear {
struct FanFgResidualS
{
    uint64_t unk00;
    uint8_t body[0x80];
};

struct EntryList
{
    FanFgResidualS* begin;
    FanFgResidualS* end;
};

void eh_vector_destructor_iterator(void* item, uint32_t count, uint32_t stride, void* destructor);
void FR2MatrixVTC_float_dtor();

void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_clear(EntryList* list)
{
    FanFgResidualS* end = list->end;
    FanFgResidualS* current = list->begin;

    if (current != end)
    {
        do
        {
            eh_vector_destructor_iterator(&current->body, 0x20, 0x20 - 0x1c, (void*)&FR2MatrixVTC_float_dtor);
            current = (FanFgResidualS*)((char*)current + 0x88);
        } while (current != end);
        list->begin = list->begin;
    }
    list->end = list->begin;
}
}   // namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_clear

// @f4 0x142933d70  VC/xmemory0:600
namespace ns_std_allocator_FanFgResidualS_construct {
// src: PC_PDB_2019 0x142933d70

template <class T>
class FR2MatrixVTC
{
public:
	FR2MatrixVTC();
	~FR2MatrixVTC();

	T _data[8];
};

struct FanFgResidualS
{
	float resOffset;
	float resScale;
	FR2MatrixVTC<float> resMode[4];
};

namespace std
{
	template <class T>
	class allocator;

	template <>
	class allocator<FanFgResidualS>
	{
	public:
		void construct(FanFgResidualS* _Ptr);
	};

	void allocator<FanFgResidualS>::construct(FanFgResidualS* _Ptr)
	{
		new (_Ptr) FanFgResidualS;
	}
}
}   // namespace ns_std_allocator_FanFgResidualS_construct

// @f4 0x142933dc0  VC/xmemory0:886
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_short_deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x142933e00  VC/xmemory0:585
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_short_deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x142933fa0  VC/vector:1381
namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_erase {
struct FanFgResidualS {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    FanFgResidualS* position;
    Iterator() : position(0) {}
    Iterator(FanFgResidualS* start) : position(start) {}
};

struct EntryArray {
    FanFgResidualS* first;
    FanFgResidualS* last;
    Iterator std_vector_FanFgResidualS_std_allocator_FanFgResidualS_erase(Iterator from, Iterator to);
};

FanFgResidualS* std_Move_FanFgResidualS_FanFgResidualS(FanFgResidualS* from, FanFgResidualS* to, FanFgResidualS* dest, IteratorTag tag);
void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Destroy(EntryArray* array, FanFgResidualS* from, FanFgResidualS* to);
void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_clear(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_FanFgResidualS_std_allocator_FanFgResidualS_erase(Iterator _First_arg, Iterator _Last_arg)
{
    if (_First_arg.position == first && _Last_arg.position == last) {
        std_vector_FanFgResidualS_std_allocator_FanFgResidualS_clear(this);
        return _First_arg;
    }
    if (_First_arg.position != _Last_arg.position) {
        FanFgResidualS* newLast = std_Move_FanFgResidualS_FanFgResidualS(_Last_arg.position, last, _First_arg.position, _First_arg);
        std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Destroy(this, newLast, last);
        last = newLast;
        return _First_arg;
    }
    return _First_arg;
}
}   // namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_erase

// @f4 0x142934130  VC/vector:1184
// std_vector_char_std_allocator_char_push_back_FanFgFile: appends a byte to a vector of chars, growing it by one when full. Handles a value
// that lives inside the vector itself by re-reading it from its index after growing.

struct CharVector
{
    void std_vector_char_std_allocator_char_push_back_FanFgFile(const char& a_value);
    void std_vector_char_std_allocator_char_Reserve_BSFaceGenBinaryFile(size_t a_count);

    char* first;
    char* last;
    char* end;
};

void CharVector::std_vector_char_std_allocator_char_push_back_FanFgFile(const char& a_value)
{
    if (&a_value < last && first <= &a_value) {
        size_t index = &a_value - first;
        if (last == end) {
            std_vector_char_std_allocator_char_Reserve_BSFaceGenBinaryFile(1);
        }
        if (last) {
            *last = first[index];
        }
        ++last;
    } else {
        if (last == end) {
            std_vector_char_std_allocator_char_Reserve_BSFaceGenBinaryFile(1);
        }
        if (last) {
            *last = a_value;
        }
        ++last;
    }
}

// @f4 0x1429341c0  VC/vector:1059
namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_resize {
// src: PC_PDB_2019 0x1429341c0
// Resizes a byte vector, shrinking or zero-filling new elements as needed.

struct ByteVector;
extern void std_vector_unsigned_char_std_allocator_unsigned_char_Reallocate(ByteVector* vec, size_t count);

struct ByteVector
{
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;

    struct Iter
    {
        uint8_t* ptr;
        Iter(uint8_t* p) : ptr(p) {}
        Iter operator+(size_t n) const { return Iter(ptr + n); }
        bool operator==(const Iter& other) const { return ptr == other.ptr; }
        bool operator!=(const Iter& other) const { return ptr != other.ptr; }
    };

    Iter Begin() { return Iter(first); }
    Iter End() { return Iter(last); }

    size_t Size() const
    {
        return static_cast<size_t>(last - first);
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(end - first);
    }

    size_t GrowTo(size_t count) const
    {
        size_t cap = Capacity();
        cap = (static_cast<size_t>(-1) - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
        if (cap < count)
            cap = count;
        return cap;
    }

    void ReserveExtra(size_t count)
    {
        if (static_cast<size_t>(end - last) < count)
        {
            if (static_cast<size_t>(-1) - Size() < count)
                std::_Xlength_error("vector<T> too long");
            std_vector_unsigned_char_std_allocator_unsigned_char_Reallocate(this, GrowTo(Size() + count));
        }
    }

    void std_vector_unsigned_char_std_allocator_unsigned_char_resize(size_t newSize);
};

void ByteVector::std_vector_unsigned_char_std_allocator_unsigned_char_resize(size_t _Newsize)
{
    if (_Newsize < Size())
    {
        Iter pos = Begin() + _Newsize;
        Iter finish = End();
        if (pos == Begin() && finish == End())
        {
            last = first;
        }
        else if (pos != finish)
        {
            last = std::move(finish.ptr, last, pos.ptr);
        }
    }
    else if (Size() < _Newsize)
    {
        ReserveExtra(_Newsize - Size());
        memset(last, 0, _Newsize - Size());
        last += _Newsize - Size();
    }
}
}   // namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_resize

// @f4 0x1429342c0  VC/vector:1059
namespace ns_std_vector_short_std_allocator_short_resize {
struct ShortVec : std::vector<short, std::allocator<short> >
{
    void std_vector_short_std_allocator_short_resize(size_t _Newsize);
};

void ShortVec::std_vector_short_std_allocator_short_resize(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        std::_Uninitialized_default_fill_n(this->_Mylast, _Newsize - size(), _Alval);
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_short_std_allocator_short_resize

// @f4 0x142934400  VC/vector:1059
namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_resize {
template <class T>
struct FR2MatrixVTC
{
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;

    FR2MatrixVTC();
    ~FR2MatrixVTC();
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[4];
};

struct ResidualVec : std::vector<FanFgResidualS, std::allocator<FanFgResidualS> >
{
    void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_resize(size_t _Newsize);
};

void ResidualVec::std_vector_FanFgResidualS_std_allocator_FanFgResidualS_resize(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        size_t _Count = _Newsize - size();
        FanFgResidualS* _First = this->_Mylast;
        for (; 0 < _Count; --_Count, ++_First)
            _Alval.construct(_First);
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_resize

// @f4 0x142b50d60  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_FanFgFile();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_Generic_object_FanFgFile()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_FanFgFile);
}

// @f4 0x142b50d70  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_FanFgFile();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_Iostream_object_FanFgFile()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_FanFgFile);
}

// @f4 0x142b50d80  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_FanFgFile();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_System_object_FanFgFile()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_FanFgFile);
}

// @f4 0x142b50d90  VC/xmemory0:627
extern __int64 std_num_put_id_char;

void init_std_num_put_id_char_FanFgFile()
{
	std_num_put_id_char = 0;
}

// @f4 0x142b50da0  VC/xmemory0:627
extern __int64 std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_FanFgFile()
{
	std_num_put_id_wchar_t = 0;
}

// @f4 0x142b50db0  bscore/bscoremath.h:46
extern float DEG_1_FanFgFile;
extern float real_41200000;
extern float DEG_10_FanFgFile;

void init_DEG_10_FanFgFile()
{
	DEG_10_FanFgFile = real_41200000 * DEG_1_FanFgFile;
}

// @f4 0x142b50dd0  bscore/bscoremath.h:53
extern float DEG_1_FanFgFile;
extern float real_42f00000;
extern float DEG_120_FanFgFile;

void init_DEG_120_FanFgFile()
{
	DEG_120_FanFgFile = real_42f00000 * DEG_1_FanFgFile;
}

// @f4 0x142b50df0  bscore/bscoremath.h:54
extern float DEG_1_FanFgFile;
extern float real_43070000;
extern float DEG_135_FanFgFile;

void init_DEG_135_FanFgFile()
{
	DEG_135_FanFgFile = real_43070000 * DEG_1_FanFgFile;
}

// @f4 0x142b50e10  bscore/bscoremath.h:55
extern float DEG_1_FanFgFile;
extern float real_43160000;
extern float DEG_150_FanFgFile;

void init_DEG_150_FanFgFile()
{
	DEG_150_FanFgFile = real_43160000 * DEG_1_FanFgFile;
}

// @f4 0x142b50e30  bscore/bscoremath.h:47
extern float DEG_1_FanFgFile;
extern float real_41700000;
extern float DEG_15_FanFgFile;

void init_DEG_15_FanFgFile()
{
	DEG_15_FanFgFile = real_41700000 * DEG_1_FanFgFile;
}

// @f4 0x142b50e50  bscore/bscoremath.h:56
extern float DEG_1_FanFgFile;
extern float real_43340000;
extern float DEG_180_FanFgFile;

void init_DEG_180_FanFgFile()
{
	DEG_180_FanFgFile = real_43340000 * DEG_1_FanFgFile;
}

// @f4 0x142b50e70  bscore/bscoremath.h:44
extern float DEG_TO_RAD_FanFgFile;
extern float DEG_1_FanFgFile;

void init_DEG_1_FanFgFile()
{
    DEG_1_FanFgFile = DEG_TO_RAD_FanFgFile;
}

// @f4 0x142b50e90  bscore/bscoremath.h:57
extern float DEG_1_FanFgFile;
extern float DEG_270_FanFgFile;

// Derives DEG_270_FanFgFile as 270 times DEG_1_FanFgFile.
void init_DEG_270_FanFgFile()
{
    DEG_270_FanFgFile = DEG_1_FanFgFile * 270.0f;
}

// @f4 0x142b50eb0  bscore/bscoremath.h:48
extern float DEG_1_FanFgFile;
extern float real_41f00000;
extern float DEG_30_FanFgFile;

void init_DEG_30_FanFgFile()
{
	DEG_30_FanFgFile = real_41f00000 * DEG_1_FanFgFile;
}

// @f4 0x142b50ed0  bscore/bscoremath.h:58
extern float DEG_1_FanFgFile;
extern float real_43b40000;
extern float DEG_360_FanFgFile;

void init_DEG_360_FanFgFile()
{
	DEG_360_FanFgFile = real_43b40000 * DEG_1_FanFgFile;
}

// @f4 0x142b50ef0  bscore/bscoremath.h:49
extern float DEG_1_FanFgFile;
extern float real_42340000;
extern float DEG_45_FanFgFile;

void init_DEG_45_FanFgFile()
{
	DEG_45_FanFgFile = real_42340000 * DEG_1_FanFgFile;
}

// @f4 0x142b50f10  bscore/bscoremath.h:45
extern float DEG_5_FanFgFile;
extern float DEG_1_FanFgFile;
extern const float real_40a00000;

// Initialises the scaled value from its base setting.
void init_DEG_5_FanFgFile()
{
    DEG_5_FanFgFile = real_40a00000 * DEG_1_FanFgFile;
}

// @f4 0x142b50f30  bscore/bscoremath.h:50
extern float DEG_60_FanFgFile;
extern float DEG_1_FanFgFile;

// src: PDB 1.10.155 - dynamic initializer for 'DEG_60'
void init_DEG_60_FanFgFile()
{
    DEG_60_FanFgFile = DEG_1_FanFgFile * 60.0f;
}

// @f4 0x142b50f50  bscore/bscoremath.h:51
extern float DEG_1_FanFgFile;
extern float real_42960000;
extern float DEG_75_FanFgFile;

void init_DEG_75_FanFgFile()
{
	DEG_75_FanFgFile = real_42960000 * DEG_1_FanFgFile;
}

// @f4 0x142b50f70  bscore/bscoremath.h:52
extern float DEG_1_FanFgFile;
extern float real_42b40000;
extern float DEG_90_FanFgFile;

void init_DEG_90_FanFgFile()
{
	DEG_90_FanFgFile = real_42b40000 * DEG_1_FanFgFile;
}

// @f4 0x142c0beb0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_FanFgFile()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c0bec0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_FanFgFile()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c0bed0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_FanFgFile()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
