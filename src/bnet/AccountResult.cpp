// Functions of bnet/AccountResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1426bef50

struct OwnedPointer
{
    ~OwnedPointer()
    {
        if (release)
            release(pointer);
        pointer = 0;
    }

    void* pointer;
    void (*release)(void*);
};

struct Holder
{
    __forceinline ~Holder() {}

    OwnedPointer pointer;
    OwnedPointer b;
};

void bnet_AccountResult_dtor(Holder* h)
{
    h->~Holder();
}

