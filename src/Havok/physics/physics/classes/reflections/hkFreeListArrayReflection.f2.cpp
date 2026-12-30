// Functions of Havok/physics/physics/classes/reflections/hkFreeListArrayReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141994b40
struct Object;
struct hkMemoryAllocator;
struct Object4;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int32_t mc;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(Object*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);
void hkStringPtr_dtor(void*);

Object* hkFreeListArray_scalar_deleting_dtor_hknpMaterial(Object* apArg1, int apArg2)
{
    int count = apArg1->m8;
    int i = 0;
    if (count > 0)
    {
        int64_t offset = 0;
        do
        {
            float* pf = (float*)((uint8_t*)apArg1->m0 + offset + 0x1c);
            if (*pf >= 0.0f)
            {
                hkStringPtr_dtor((uint8_t*)apArg1->m0 + offset);
            }
            i++;
            offset += 0x50;
        } while (i < (&apArg1->m8)[0]);
    }
    (&apArg1->m8)[0] = 0;
    int c = apArg1->mc;
    if (c >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m0, (c & 0x3fffffff) * 0x50);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, 0x18);
    }
    return apArg1;
}
