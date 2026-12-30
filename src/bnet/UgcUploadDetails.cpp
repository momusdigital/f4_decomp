// Functions of bnet/UgcUploadDetails in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <memory>
#include <new>
#include <vector>

// @f4 0x14262a6a0
namespace ns_bnet_UgcUploadDetails_ctor {
struct Pool {
    uint64_t data;
    uint64_t cursor;
    uint64_t end;
    uint64_t limit;
    uint8_t flag;
    void Init() throw() { uint64_t* d = &data; *d = 0; cursor = 0; end = 0; limit = 0; flag = 0; cursor = *d; }
};

struct Obj {
    uint32_t kind;                  // 0x00
    char pad04[4];
    Pool pool0;           // 0x08
    char pad30[0x50 - 0x30];
    uint64_t f50;                   // 0x50
    uint64_t f58;                   // 0x58
    Pool pool1;           // 0x60
    char pad88[0xc8 - 0x88];
    Pool pool2;           // 0xc8
    char padF0[0x1e8 - 0xf0];
    uint64_t f1e8;
    uint64_t f1f0;
    uint64_t f1f8;
    Pool pool3;           // 0x200
};

extern "C" Obj* bnet_UgcUploadDetails_ctor(Obj* self)
{
    self->kind = 0x17;
    self->pool0.Init();
    self->f50 = 0;
    self->f58 = 0;
    self->pool1.Init();
    self->pool2.Init();
    self->f1e8 = 0;
    self->f1f0 = 0;
    self->f1f8 = 0x1000000000000ULL;
    self->pool3.Init();
    return self;
}
}   // namespace ns_bnet_UgcUploadDetails_ctor

// @f4 0x14262a8b0
typedef void (*deleter_t)(void*);
extern deleter_t bnet_impl_detail_ToValue_ctor_helper;

struct UgcUploadDetails // src: PDB 1.10.155
{
    char pad_0[8];
    void* field_8;
    char pad_10[0x50];
    void* field_60;
    char pad_68[0x60];
    void* field_c8;
    char pad_d0[0x130];
    void* field_200;
};

void bnet_UgcUploadDetails_dtor(UgcUploadDetails* thisPtr) // src: PDB 1.10.155 bnet::UgcUploadDetails::~UgcUploadDetails
{
    void* ptr = thisPtr->field_200;
    if (ptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        thisPtr->field_200 = 0;
        *(void**)((char*)thisPtr + 0x208) = 0;
        *(void**)((char*)thisPtr + 0x210) = 0;
    }
    ptr = thisPtr->field_c8;
    if (ptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        thisPtr->field_c8 = 0;
        *(void**)((char*)thisPtr + 0xd0) = 0;
        *(void**)((char*)thisPtr + 0xd8) = 0;
    }
    ptr = thisPtr->field_60;
    if (ptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        thisPtr->field_60 = 0;
        *(void**)((char*)thisPtr + 0x68) = 0;
        *(void**)((char*)thisPtr + 0x70) = 0;
    }
    ptr = thisPtr->field_8;
    if (ptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        thisPtr->field_8 = 0;
        *(void**)((char*)thisPtr + 0x10) = 0;
        *(void**)((char*)thisPtr + 0x18) = 0;
    }
}

// @f4 0x1426b06d0
namespace ns_bnet_UgcUploadDetails_GetRefBytesUploaded {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
};

void* bnet_UgcUploadDetails_GetRefBytesUploaded(UnkObject* self) {
    return &self->unk58;
}
}   // namespace ns_bnet_UgcUploadDetails_GetRefBytesUploaded

// @f4 0x1426b06e0
namespace ns_bnet_UgcUploadDetails_GetRefChecksum {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

void* bnet_UgcUploadDetails_GetRefChecksum(UnkObject* self) {
    return &self->unk60;
}
}   // namespace ns_bnet_UgcUploadDetails_GetRefChecksum

// @f4 0x1426b0730
void* bnet_UgcUploadDetails_GetRefContentId(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x1426b0820
namespace ns_bnet_UgcUploadDetails_GetRefFilename {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcUploadDetails_GetRefFilename(Obj* self) { return (Obj*)(self + 0xc8); }
}   // namespace ns_bnet_UgcUploadDetails_GetRefFilename

// @f4 0x1426b0870
namespace ns_bnet_UgcUploadDetails_GetRefPartCount {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcUploadDetails_GetRefPartCount(Obj* self) { return (Obj*)(self + 0x1f0); }
}   // namespace ns_bnet_UgcUploadDetails_GetRefPartCount

// @f4 0x1426b08f0
namespace ns_bnet_UgcUploadDetails_GetRefSize {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
};

void* bnet_UgcUploadDetails_GetRefSize(UnkObject* self) {
    return &self->unk50;
}
}   // namespace ns_bnet_UgcUploadDetails_GetRefSize

// @f4 0x1426b0900
namespace ns_bnet_UgcUploadDetails_GetRefStartTime {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* bnet_UgcUploadDetails_GetRefStartTime(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_bnet_UgcUploadDetails_GetRefStartTime

// @f4 0x1426b0910
// Returns its argument unchanged.
void* bnet_UgcUploadDetails_GetRefStatus(void* object)
{
    return object;
}

// @f4 0x1426b0960
namespace ns_bnet_UgcUploadDetails_GetRefUploadId {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcUploadDetails_GetRefUploadId(Obj* self) { return (Obj*)(self + 0x1e8); }
}   // namespace ns_bnet_UgcUploadDetails_GetRefUploadId
