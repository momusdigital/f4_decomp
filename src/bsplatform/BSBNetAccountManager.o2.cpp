// Functions of bsplatform/BSBNetAccountManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdint>
#include <vector>
#include <stdint.h>
#include <new>
#include <xutility>
#include "Setting.h"
#include <stdlib.h>
#include "shared/CallbackSlot.h"
#include "shared/SourceStruct.h"

// @f4 0x1425c2600  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:362
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr1F(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x1f;
}

// @f4 0x1425c2620  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:362
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr3FF(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x3ff;
}

// @f4 0x1425c2640  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:362
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr5F(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x5f;
}

// @f4 0x1425c2660  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:279
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_capacity() const;
};

// The count from first to third, or 16 when the span is empty.
int64_t Span::bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_capacity() const
{
    return first != second ? third - first : 16;
}

// @f4 0x1425c2680  VC/vector:966
struct ObjectWithRange {
  const uint32_t *begin;
  void *unk08;
  const uint32_t *end;
};

int64_t std_vector_int_bnet_impl_StdAllocator_int_capacity(const ObjectWithRange *object) {
  return object->end - object->begin;
}

// @f4 0x1425c2690  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:248
struct Entry;

struct EntryBuffer
{
    Entry* begin;
    Entry* end;
    Entry* capacityEnd;
    size_t inlineCount;
    uint8_t inlineStorage[sizeof(void*)];

    Entry* bnet_impl_FixedVector_cbegin_LegalDocument();
};

Entry* EntryBuffer::bnet_impl_FixedVector_cbegin_LegalDocument()
{
    Entry* first = begin;
    if (first == end)
        first = reinterpret_cast<Entry*>(inlineStorage);
    return first;
}

// @f4 0x1425c26a0  VC/vector:1027
void* std_vector_cbegin(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}

// @f4 0x1425c26b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:269
uint64_t bnet_impl_FixedVector_cend_LegalDocument(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x128) + value2);
    }
    return (((value1 * 0x128) + 0x20) + self);
}

// @f4 0x1425c26d0  VC/vector:1032
namespace ns_std_vector_cend {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_cend(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_cend

// @f4 0x1425c26e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:287
namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_clear {
struct Vector;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(Vector* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer with an extra field at 0x18.
struct Vector
{
    void bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_clear(); // clear

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
    void* unk18; // 0x18
};

void Vector::bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_clear()
{
    if (first != last)
    {
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        last = first;
    }
    unk18 = NULL;
}
}   // namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_clear

// @f4 0x1425c2720  VC/vector:1413
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_clear {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Vector : public std::_Container_base0 {
    void* first;
    void* last;
};

// Clears the vector: orphans its iterators and sets its end to its start.
void std_vector_int_bnet_impl_StdAllocator_int_clear(Vector* vector)
{
    vector->_Orphan_all();
    vector->last = vector->first;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_clear

// @f4 0x1425c2790  VC/xmemory0:585
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_fb41d256(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1425c27d0  VC/xmemory0:585
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSEntitlement(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1425c2810  VC/xmemory0:585
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSBNetAccountManager_BSLegalDocument(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1425c2850  VC/xmemory0:585
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Bind_BSBNetAccountManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1425c28c0  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset << 4);
    }

    return dest;
}

// @f4 0x1425c28f0  VC/vector:996
namespace ns_std_vector_end_Entitlements {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end_Entitlements(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_end_Entitlements

// @f4 0x1425c2900  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:60
namespace ns_bnet_UniquePtr_get_LegalDocument {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_LegalDocument(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_LegalDocument

// @f4 0x1425c2910  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:60
__int64 bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_get(const __int64* value)
{
    return *value;
}

// @f4 0x1425c2920  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:60
__int64 bnet_UniquePtr_bnet_AccountLinkingResult_get(const __int64* value)
{
    return *value;
}

// @f4 0x1425c2930  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:60
__int64 bnet_UniquePtr_bnet_AccountResult_get(const __int64* value)
{
    return *value;
}

// @f4 0x1425c2940  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:60
namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_get {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_bnet_ExternalAccountInfo_get(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_get

// @f4 0x1425c2950  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:60
__int64 bnet_UniquePtr_bnet_User_get(const __int64* value)
{
    return *value;
}

// @f4 0x1425c2960  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:352
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockL {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* bnet_impl_detail_FixedString_length_32(OwnedBlockL* self)
{
    return self->unk18;
}

// @f4 0x1425c2970  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:352
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockM {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* bnet_impl_detail_FixedString_length_1024(OwnedBlockM* self)
{
    return self->unk18;
}

// @f4 0x1425c2980  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:352
struct PointerView
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *bnet_impl_detail_FixedString_length_96(const PointerView *object)
{
    return object->value;
}

// @f4 0x1425c2990  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/StdAllocator.h:73
// Returns the constant.
uint64_t bnet_impl_StdAllocator_int_max_size()
{
    return 0x3fffffffffffffffULL;
}

// @f4 0x1425c29a0  VC/xmemory0:913
// Returns the constant.
uint64_t std_Wrap_alloc_bnet_impl_StdAllocator_int_max_size()
{
    return 0x3fffffffffffffffULL;
}

// @f4 0x1425c29b0  VC/xmemory0:490
// Returns the constant.
uint64_t std_allocator_traits_bnet_impl_StdAllocator_int_max_size()
{
    return 0x3fffffffffffffffULL;
}

// @f4 0x1425c29c0  VC/vector:1091
// Returns the constant.
uint64_t std_vector_int_bnet_impl_StdAllocator_int_max_size()
{
    return 0x3fffffffffffffffULL;
}

// @f4 0x1425c29d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:388
namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_push_back {
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_int_16(void* self, uint64_t count);
extern "C" void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(void* self, void* value);

struct Cls {
    void* begin;
    void* end;
    uint8_t unk10[8];
    uint64_t count;
    uint8_t unk20[0x1c];
    uint32_t inlineData[1];
};

extern "C" void bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_push_back(Cls* self, uint32_t* val)
{
    void* end = self->end;
    if (self->begin == end) {
        uint64_t next = self->count + 1;
        if (next > 0x10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_int_16(self, next);
            std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(self, val);
            self->count = (reinterpret_cast<uint8_t*>(self->end) - reinterpret_cast<uint8_t*>(self->begin)) >> 2;
            return;
        }
        uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c + next * 4);
        if (slot != nullptr) {
            *slot = *val;
        }
        self->count += 1;
        return;
    }
    std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(self, val);
    self->count = (reinterpret_cast<uint8_t*>(self->end) - reinterpret_cast<uint8_t*>(self->begin)) >> 2;
}
}   // namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_push_back

// @f4 0x1425c2a50  VC/vector:836
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_int_bnet_impl_StdAllocator_int_Reserve(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager(const uint32_t& _Val)
{
    if (&_Val < last && first <= &_Val)
    {
        size_t index = &_Val - first;
        if (last == end)
        {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
        }
        new (last) uint32_t(_Val);
        ++last;
    }
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager

// @f4 0x1425c2ae0  VC/vector:1184
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_int_bnet_impl_StdAllocator_int_Reserve(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(const uint32_t& _Val)
{
    if (&_Val < last && first <= &_Val)
    {
        size_t index = &_Val - first;
        if (last == end)
        {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
        }
        new (last) uint32_t(_Val);
        ++last;
    }
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2

// @f4 0x1425c2b70  VC/vector:956
struct IndexVector
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* capacityEnd;
};

void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(IndexVector* vector, size_t capacity);

void std_vector_int_bnet_impl_StdAllocator_int_reserve(IndexVector* vector, size_t capacity)
{
    if (static_cast<size_t>(vector->capacityEnd - vector->begin) < capacity) {
        if (capacity > SIZE_MAX / sizeof(*vector->begin))
            std::_Xlength_error("vector<T> too long");
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(vector, capacity);
    }
}

// @f4 0x1425c2bb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
typedef void (*ReleaseFunction)(void* handle);

// Handle paired with the function that releases it.
struct ManagedHandle
{
    void* handle;
    ReleaseFunction release;  // 0x08

    void bnet_UniquePtr_bnet_ExternalAuthInfo_reset();
};

// Releases the handle (when a release function is set) and clears it.
void ManagedHandle::bnet_UniquePtr_bnet_ExternalAuthInfo_reset()
{
    if (release)
        release(handle);
    handle = 0;
}

// @f4 0x1425c2bf0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_SteamExternalAuthInfo_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2c30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_Callback_FixedVector_LegalDocument(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2c70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_Vector_Entitlements_Item_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2cb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_AccountLinkingResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2cf0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_Callback_AccountResult_AccountAuthenticationStatus(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2d30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2d70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_bnet_std_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2db0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_LegalDocument_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2df0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_Vector_Entitlements_Item_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2e30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_AccountLinkingResult_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2e70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2eb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_bool(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2ef0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_FixedVector_LegalDocument(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2f30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2f70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_AccountLinkingResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2fb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_AccountResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425c2ff0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_User_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142b428e0  bscore/bscoremath.h:46
extern float DEG_1_BSBNetAccountManager;
extern float real_41200000;
extern float DEG_10_BSBNetAccountManager;

void init_DEG_10_BSBNetAccountManager()
{
	DEG_10_BSBNetAccountManager = real_41200000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42900  bscore/bscoremath.h:53
extern float DEG_1_BSBNetAccountManager;
extern float real_42f00000;
extern float DEG_120_BSBNetAccountManager;

void init_DEG_120_BSBNetAccountManager()
{
	DEG_120_BSBNetAccountManager = real_42f00000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42920  bscore/bscoremath.h:54
extern float DEG_1_BSBNetAccountManager;
extern float real_43070000;
extern float DEG_135_BSBNetAccountManager;

void init_DEG_135_BSBNetAccountManager()
{
	DEG_135_BSBNetAccountManager = real_43070000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42940  bscore/bscoremath.h:55
extern float DEG_1_BSBNetAccountManager;
extern float real_43160000;
extern float DEG_150_BSBNetAccountManager;

void init_DEG_150_BSBNetAccountManager()
{
	DEG_150_BSBNetAccountManager = real_43160000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42960  bscore/bscoremath.h:47
extern float DEG_1_BSBNetAccountManager;
extern float real_41700000;
extern float DEG_15_BSBNetAccountManager;

void init_DEG_15_BSBNetAccountManager()
{
	DEG_15_BSBNetAccountManager = real_41700000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42980  bscore/bscoremath.h:56
extern float DEG_1_BSBNetAccountManager;
extern float real_43340000;
extern float DEG_180_BSBNetAccountManager;

void init_DEG_180_BSBNetAccountManager()
{
	DEG_180_BSBNetAccountManager = real_43340000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b429a0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSBNetAccountManager;
extern float DEG_1_BSBNetAccountManager;

void init_DEG_1_BSBNetAccountManager()
{
    DEG_1_BSBNetAccountManager = DEG_TO_RAD_BSBNetAccountManager;
}

// @f4 0x142b429c0  bscore/bscoremath.h:57
extern float DEG_1_BSBNetAccountManager;
extern float real_43870000;
extern float DEG_270_BSBNetAccountManager;

void init_DEG_270_BSBNetAccountManager()
{
	DEG_270_BSBNetAccountManager = real_43870000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b429e0  bscore/bscoremath.h:48
extern float DEG_1_BSBNetAccountManager;
extern float real_41f00000;
extern float DEG_30_BSBNetAccountManager;

void init_DEG_30_BSBNetAccountManager()
{
	DEG_30_BSBNetAccountManager = real_41f00000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42a00  bscore/bscoremath.h:58
extern float DEG_1_BSBNetAccountManager;
extern float real_43b40000;
extern float DEG_360_BSBNetAccountManager;

void init_DEG_360_BSBNetAccountManager()
{
	DEG_360_BSBNetAccountManager = real_43b40000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42a20  bscore/bscoremath.h:49
extern float DEG_1_BSBNetAccountManager;
extern float real_42340000;
extern float DEG_45_BSBNetAccountManager;

void init_DEG_45_BSBNetAccountManager()
{
	DEG_45_BSBNetAccountManager = real_42340000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42a40  bscore/bscoremath.h:45
extern float DEG_1_BSBNetAccountManager;
extern float real_40a00000;
extern float DEG_5_BSBNetAccountManager;

void init_DEG_5_BSBNetAccountManager()
{
	DEG_5_BSBNetAccountManager = real_40a00000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42a60  bscore/bscoremath.h:50
extern float DEG_1_BSBNetAccountManager;
extern float real_42700000;
extern float DEG_60_BSBNetAccountManager;

void init_DEG_60_BSBNetAccountManager()
{
	DEG_60_BSBNetAccountManager = real_42700000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42a80  bscore/bscoremath.h:51
extern float DEG_1_BSBNetAccountManager;
extern float real_42960000;
extern float DEG_75_BSBNetAccountManager;

void init_DEG_75_BSBNetAccountManager()
{
	DEG_75_BSBNetAccountManager = real_42960000 * DEG_1_BSBNetAccountManager;
}

// @f4 0x142b42aa0  bscore/bscoremath.h:52
extern float DEG_1_BSBNetAccountManager;
extern float real_42b40000;
extern float DEG_90_BSBNetAccountManager;

void init_DEG_90_BSBNetAccountManager()
{
	DEG_90_BSBNetAccountManager = real_42b40000 * DEG_1_BSBNetAccountManager;
}
