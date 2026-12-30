// Functions of Havok/behavior/behavior/attachment/hkbAttachmentSetup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include "shared/Member10_Object.h"

// @f4 0x141fc8730  Havok/behavior/behavior/attachment/hkbAttachmentSetup.cpp:21
namespace ns_hkbAttachmentSetup_ctor {
extern "C" void* hkbAttachmentSetup_vftable;

struct hkbAttachmentSetup {
    void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t m_fixUpGain;
    uint32_t m_maxLinearDistance;
    uint32_t m_maxAngularDistance;
    uint8_t m_attachmentType_m_storage;
};

extern "C" hkbAttachmentSetup* hkbAttachmentSetup_ctor(hkbAttachmentSetup* self)
{
    self->vtable = &hkbAttachmentSetup_vftable;
    self->m_memSizeAndRefCount = 0xffff0001;
    self->unk10 = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0x3e99999aULL;
    self->m_fixUpGain = 0;
    self->m_maxLinearDistance = 0x3f800000;
    self->m_maxAngularDistance = 0x43340000;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->m_attachmentType_m_storage = 0;
    return self;
}
}   // namespace ns_hkbAttachmentSetup_ctor

// @f4 0x141fc8770  Havok/behavior/behavior/attachment/hkbAttachmentSetup.cpp:26
namespace ns_hkbAttachmentSetup_ctor_2 {
struct hkbAttachmentSetup;
struct Arg1;

struct hkbAttachmentSetup
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
	char pad0c[0x4];
	Member10_Object k10;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

extern void* hkbAttachmentSetup_vftable[];
void hkString_memCpy(void*, void*, unsigned int);

hkbAttachmentSetup* hkbAttachmentSetup_ctor_2(hkbAttachmentSetup* apThis, Arg1* setup)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = hkbAttachmentSetup_vftable;
	hkString_memCpy(&apThis->k10, &setup->k10, 0x1d);
	return apThis;
}
}   // namespace ns_hkbAttachmentSetup_ctor_2
