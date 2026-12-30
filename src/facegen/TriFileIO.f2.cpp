// Functions of facegen/TriFileIO in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "types/ShortVert.h"

// @f4 0x142935730  facegen/TriFileIO.cpp:102
// Source: disassembly of 0x142935730 + PC_PDB_2019 (ShortVert layout, RunLengthEncode parameter names)
// + shared headers BSTArray.h, BSTArray_inst.h, BSScrapArray.h


// BSScrapArray<T> (BSScrapArray.h holds only its allocator): a BSTArray on the scrap-heap allocator
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }   // src: reasoned (indexed element access; auiIndex reasoned)
};

// true when any of the four vertices moves by at least 0.01 on an axis
static inline bool IsBlockMoving(BSScrapArray<ShortVert>& arDataA, unsigned int auiStart, float afMult)   // src: reasoned (the inner four-vertex test; auiStart reasoned)
{
    for (unsigned int j = 0; j < 4; ++j) {   // src: reasoned (vertex index in the block)
        const ShortVert& rVert = arDataA[auiStart + j];   // src: reasoned
        if (fabsf(rVert.sX * afMult) >= 0.01f || fabsf(rVert.sY * afMult) >= 0.01f || fabsf(rVert.sZ * afMult) >= 0.01f) {
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x142935730
void RunLengthEncode(BSScrapArray<ShortVert>& arDataA, unsigned int auiElements, BSScrapArray<char>& arCodeA, unsigned int& arVertCount, unsigned int& arByteCount, float afMult)
{
    const unsigned int uiBlockEnd = auiElements & ~3u;   // src: reasoned
    int iRun = 0;   // src: reasoned
    unsigned int uiByteCount = 0, uiVertCount = 0;   // src: reasoned
    bool bMoving = true;   // src: reasoned
    int iStep = 1;   // src: reasoned
    unsigned int i;   // src: reasoned (vertex index)
    for (i = 0; i < uiBlockEnd; i += 4) {
        const bool bBlockMoving = IsBlockMoving(arDataA, i, afMult);   // src: reasoned
        if (bBlockMoving != bMoving) {
            if (iRun > 0) {
                char cCode = 127;   // src: reasoned (the run byte, at most 127)
                while (iRun > 0) {
                    if (iRun < cCode) {
                        cCode = static_cast<char>(iRun);
                    }
                    arCodeA[uiByteCount++] = cCode;
                    iRun -= cCode;
                }
            } else if (iRun < 0) {
                char cCode = -127;   // src: reasoned (the run byte, at least -127)
                while (iRun < 0) {
                    if (iRun > cCode) {
                        cCode = static_cast<char>(iRun);
                    }
                    arCodeA[uiByteCount++] = cCode;
                    iRun -= cCode;
                }
            }
            iStep = bBlockMoving ? 1 : -1;
            bMoving = bBlockMoving;
        }
        iRun += iStep;
        if (iRun > 0) {
            memmove_s(&arDataA[uiVertCount], 4 * sizeof(ShortVert), &arDataA[i], 4 * sizeof(ShortVert));
            uiVertCount += 4;
        }
    }
    if (iRun) {
        if (iRun > 0) {
            char cCode = 127;   // src: reasoned (the run byte, at most 127)
            while (iRun > 0) {
                if (iRun < cCode) {
                    cCode = static_cast<char>(iRun);
                }
                arCodeA[uiByteCount++] = cCode;
                iRun -= cCode;
            }
        } else if (iRun < 0) {
            char cCode = -127;   // src: reasoned (the run byte, at least -127)
            while (iRun < 0) {
                if (iRun > cCode) {
                    cCode = static_cast<char>(iRun);
                }
                arCodeA[uiByteCount++] = cCode;
                iRun -= cCode;
            }
        }
    }
    if (i < auiElements) {
        const unsigned int uiRest = auiElements - i;   // src: reasoned
        const unsigned int uiRestBytes = uiRest * sizeof(ShortVert);   // src: reasoned
        memmove_s(&arDataA[uiVertCount], uiRestBytes, &arDataA[i], uiRestBytes);
        uiVertCount += uiRest;
    }
    arByteCount = uiByteCount;
    arVertCount = uiVertCount;
}
