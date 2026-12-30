// Functions of bnet/CdpAuthenticationResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include <intrin.h>

// @f4 0x1426c02e0
struct DynBuffer {
    char* pFirst;
    char* pLast;
    char* pEnd;

    DynBuffer() : pFirst(0), pLast(0), pEnd(0) {}
    void Clear() { pLast = pFirst; }
    ~DynBuffer();
};

struct FixedString {
    DynBuffer kDynBuf;
    size_t ulLength;
    char cBuf[1];

    void Append(const char* apText, size_t aulLen);

    void Clear() {
        ulLength = 0;
        cBuf[0] = 0;
        kDynBuf.Clear();
    }

    FixedString(const FixedString& arOther) : ulLength(0) {
        Clear();
        size_t ulCount = arOther.ulLength;
        if (arOther.kDynBuf.pEnd == arOther.kDynBuf.pFirst) {
            Append(arOther.cBuf, ulCount);
        } else {
            Append(arOther.kDynBuf.pFirst, ulCount);
        }
    }
};

struct BnetString {
    FixedString impl;

    BnetString(const BnetString& other) : impl(other.impl) {}
    BnetString bnet_CdpAuthenticationResult_MoveAccessToken() const;
};

BnetString BnetString::bnet_CdpAuthenticationResult_MoveAccessToken() const
{
    return *this;
}

// @f4 0x1426dc470
void bnet_impl_detail_FixedString_ctor_char_1800(void* apThis);

void* bnet_CdpAuthenticationResult_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_1800(apThis);
	return apThis;
}

// @f4 0x1426dc550
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// Releases the owned block and clears the three pointers.
void bnet_CdpAuthenticationResult_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
