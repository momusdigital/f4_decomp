// Functions of bsmenu/DebugText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <cmath>
#include <math.h>
#include "shared/IDebugText.h"
#include "fields/DebugText.h"

// @f4 0x14211b780  bsmenu/DebugText.cpp:703
namespace ns_DebugText_GetDebugText_char {
// src: PC_PDB_2019 0x14211b780 (BSMenu/DebugText.cpp)
// DebugText::GetDebugText: copies the text printed at (afX, afY) with the given justification into apBuf, looking at
// the queued print data first and then at the fixed table of debug text lines.

// src: PC_PDB_2019 (BSStringT<char>)
class BSStringT
{
public:
    unsigned int GetLength() const { return sLen == 0xFFFF ? (unsigned int)strlen(pString) : sLen; }
    const char* c_str() const { return pString ? pString : ""; }

    char* pString;          // 00
    unsigned short sLen;    // 08
    unsigned short sMaxLen; // 0a
};

// src: PC_PDB_2019 (DebugTextData)
struct DebugTextData
{
    float fX;                // 00
    float fY;                // 04
    int iJustify;            // 08
    float fTimer;            // 0c
    unsigned int uiColor;    // 10
    BSStringT Text;          // 18
    float fRed;              // 28
    float fGreen;            // 2c
    float fBlue;             // 30
    float fAlpha;            // 34
    float fScale;            // 38
    float fTimeLeft;         // 3c
    int iFont;               // 40
    int iLine;               // 44

    bool Matches(float afX, float afY, int aiJustify) const
    {
        return fX == afX && fY == afY && iJustify == aiJustify;
    }
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return ((T*)data)[auiIndex]; }
};

// src: PC_PDB_2019 (DebugText)
class DebugText : public IDebugText
{
public:
    struct sPrintData
    {
        DebugTextData* pData;   // 00
    };

    bool GetDebugText(char* apBuf, float afX, float afY, int aiJustify);

    void* xFloatingTextList[3];            // 08 NiTList<DebugTextData*>
    BSTArray<sPrintData*> xPrintData;      // 20
};

extern DebugTextData pDebugTextList[200];   // the fixed table of debug text lines

// src: PC_PDB_2019 0x14211b780
bool DebugText::GetDebugText(char* apBuf, float afX, float afY, int aiJustify)
{
    bool bFound = false;
    *apBuf = 0;
    for (unsigned int i = 0; !bFound && i < xPrintData.size; ++i)
    {
        DebugTextData* pData = xPrintData[i]->pData;
        if (pData->Matches(afX, afY, aiJustify))
        {
            if (pData->Text.GetLength())
                strncpy(apBuf, pData->Text.c_str(), 0x7FE);
            bFound = true;
        }
    }
    for (int i = 0; !bFound && i < 200; ++i)
    {
        DebugTextData* pData = &pDebugTextList[i];
        if (pData->Matches(afX, afY, aiJustify))
        {
            if (pData->Text.GetLength())
                strncpy(apBuf, pData->Text.c_str(), 0x7FE);
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_DebugText_GetDebugText_char

// @f4 0x14211b8e0  bsmenu/DebugText.cpp:751
extern unsigned char str_empty[];
extern unsigned char pDebugTextList_0_fY[];
extern unsigned char pDebugTextList_at_18[];
extern unsigned char DebugText_GetDebugText_data[];

__int64 DebugText_GetDebugText(__int64 obj, float x, float afY, int value)
{
    unsigned int xPrintData_iSize2;
    unsigned int index;
    unsigned int index2;
    __int64 ptr;
    __int64 cursor;
    __int64 ptr2;
    __int64 cursor2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    xPrintData_iSize2 = *(int *)&((fields::DebugText *)obj)->xPrintData_iSize;
    index = 0;
    index2 = index;
    if (xPrintData_iSize2 != 0) {
        ptr = *(__int64 *)&((fields::DebugText *)obj)->xPrintData_pBuffer;
        cursor = ptr;
        do {
            ptr2 = *(__int64*)*(__int64*)cursor;
            if (!(x != *(float*)ptr2)) {
                if (!(afY != *(float*)(ptr2 + 4))) {
                    if (*(int*)(ptr2 + 8) == (int)(unsigned int)value) goto done;
                }
            }
            ++index2;
            cursor += 8;
        } while (index2 < xPrintData_iSize2);
    }
    cursor2 = (__int64)pDebugTextList_0_fY;
    do {
        if (!(x != *(float*)(cursor2 - 4))) {
            if (!(afY != *(float*)cursor2)) {
                if (*(int*)(cursor2 + 4) == (int)(unsigned int)value) goto done2;
            }
        }
        cursor2 += 72;
        ++index;
    } while (cursor2 < (__int64)DebugText_GetDebugText_data);
    return 0;
    done:
    value3 = *(__int64*)((char*)*(__int64*)*(__int64*)(ptr + (__int64)index2 * 8) + 0x18);
    return value3 != 0 ? value3 : (__int64)str_empty;
    done2:
    value4 = (int)index;
    value5 = *(__int64*)((char*)(__int64)pDebugTextList_at_18 + (value4 + (value4 << 3)) * 8);
    return value5 != 0 ? value5 : (__int64)str_empty;
}

// @f4 0x14211c190  bsmenu/DebugText.cpp:544
namespace ns_DebugText_lambda_dd3fcfe4_operator_call {
extern char str_empty[];

struct DrawText {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void notify(const char* id, uint64_t value);
};

struct MatchTarget {
    float value0;
    float value1;
    int32_t value2;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    DrawText* callback;
};

struct Source {
    int32_t* value0;
    int32_t* value1;
    int32_t* value2;
    uint8_t* flag;
};

extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* obj, const char* id, uint64_t value);

bool DebugText_lambda_dd3fcfe4_operator_call(Source* source, MatchTarget** apPrint)
{
    MatchTarget* target = *apPrint;
    if (target != 0 &&
        static_cast<float>(*source->value0) == target->value0 &&
        static_cast<float>(*source->value1) == target->value1 &&
        target->value2 == *source->value2)
    {
        if (target->callback != 0)
            target->callback->notify(str_empty, -1);

        BSStringT_char_1_DynamicMemoryManagementPol_Set(&(*apPrint)->unk18, str_empty, 0);
        *source->flag = 1;
    }

    return *source->flag == 0;
}
}   // namespace ns_DebugText_lambda_dd3fcfe4_operator_call

// @f4 0x142b15c10  gamebryo/corelibs/nimain/NiQuaternion.inl:220
// Two tuning constants and the slot the derived value is written back to.
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_DebugText;

// Divides the second constant by the square root of the first and stores the result.
void init_ISQRT_ADDITIVE_CONSTANT_DebugText() {
    ISQRT_ADDITIVE_CONSTANT_DebugText = real_3f800a31 / sqrtf(real_3f758559);
}

// @f4 0x142b15c30  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_DebugText;

void init_ISQRT_FACTOR_DebugText()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_DebugText = result;
}
