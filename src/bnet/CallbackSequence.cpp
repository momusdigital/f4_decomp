// Functions of bnet/CallbackSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <atomic>
#include <new>

// @f4 0x142661930
extern void* bnet_CallbackSequence_vftable_Job[];
extern void* bnet_CallbackSequence_vftable_IJobCollection[];
void bnet_BaseCallbackJob_ctor(void* apThis);

void** bnet_CallbackSequence_ctor(void** apThis)
{
	bnet_BaseCallbackJob_ctor(apThis);
	apThis[0] = bnet_CallbackSequence_vftable_Job;
	apThis[3] = bnet_CallbackSequence_vftable_IJobCollection;
	return apThis;
}

// @f4 0x142661d20
void bnet_BaseCallbackJob_dtor();

void bnet_CallbackSequence_dtor(void)
{
    bnet_BaseCallbackJob_dtor();
    return;
}

// @f4 0x1426624e0
class StreamSource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int64_t GetPosition();
};

class StreamReader
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual StreamSource* GetSource();

    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    int64_t unk30;
    int64_t offset;
    uint8_t unk40;
    long& GetState() { return *reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x17c); }

    bool bnet_CallbackSequence_IsCallbackReady();
};

bool StreamReader::bnet_CallbackSequence_IsCallbackReady()
{
    if (_InterlockedOr(&GetState(), 0) != 0)
    {
        StreamSource* source = GetSource();
        int64_t start = offset;
        if (start + source->GetPosition() == 0)
            return true;
    }
    return false;
}
