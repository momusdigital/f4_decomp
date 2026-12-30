#include "f4_common.h"
#include <string>
#include <new>

template<class T> class FR2MatrixVTC { unsigned char matrixStorage[32]; };
class FutBinaryFileC {
    unsigned char fileState[72];
public:
    explicit FutBinaryFileC(const std::string&);
    virtual ~FutBinaryFileC();
    virtual bool openForOverwrite(const std::string&);
};

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
}
extern bool writeCoordData(FutBinaryFileC& file, unsigned int egmKey, unsigned int egtKey,
                          unsigned int a4, unsigned int a5,
                          const FR2MatrixVTC<float>& m00, const FR2MatrixVTC<float>& m01,
                          const FR2MatrixVTC<float>& m10, const FR2MatrixVTC<float>& m11);

// Game's global operator delete override: routes through MemoryManager.
__forceinline void operator delete(void* p) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}

// src: PC_PDB_2019 0x1429305e0
bool fanWriteFgFile(const std::string& fname, unsigned int egmKey, unsigned int egtKey,
                    const FR2MatrixVTC<float> (*const coord)[2])
{
    FutBinaryFileC bfile(std::string("FRFG0001"));

    bool result;
    if (!bfile.openForOverwrite(fname))
        result = false;
    else
        result = writeCoordData(bfile, egmKey, egtKey, 0, 0,
                               coord[0][0], coord[0][1], coord[1][0], coord[1][1]);
    return result;
}
