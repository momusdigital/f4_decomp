// Functions of gamebryo/corelibs/nianimation/NiControllerManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "types/NiTimeController.h"

// @f4 0x141c0f030  gamebryo/corelibs/nianimation/NiControllerManager.cpp:744
void BSCRC32_GenerateCRC_uint64(uint32_t* crc, const void* value, uint32_t seed);

// A node the map holds; the class is not identified yet.
struct NiControllerSequence {
    void* unk00;
    void* unk08;
    void* m_kName;
    void* unk18;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float weight;
};

// A map key: the address of a pooled string.
struct BSFixedString {
    const char* pData;
};

// One slot of the map.
struct Unknown_Entry {
    const char* key;
    NiControllerSequence* value;
    Unknown_Entry* next;
};

// A hash map from pooled strings to nodes.  src: modding community (BSTScatterTable layout)
struct Unknown_Map {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;

    bool Find(const BSFixedString& key, NiControllerSequence*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.pData, 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != nullptr;
        if (result) {
            value = found->value;
        }
        return result;
    }
};

// The owner of the map; the class is not identified yet.
class NiObjectNET;
class NiControllerManager {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
    void* unk48;
    void* m_kSequenceArray_m_pBase;
    void* unk58;
    void* m_kActiveSequences_m_pBase;
    void* unk68;
    Unknown_Map nodes;

    bool NiControllerManager_SetSumWeight(const BSFixedString& first, const BSFixedString& second, float weight);
};

// Splits a weight between two named nodes: the first gets weight, the second the rest of 1, neither below zero.
bool NiControllerManager::NiControllerManager_SetSumWeight(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fWeight)
{
    NiControllerSequence* firstNode;
    NiControllerSequence* secondNode;
    if (nodes.Find(kSourceSequenceName, firstNode) && nodes.Find(kDestSequenceName, secondNode)) {
        firstNode->weight = fWeight;
        if (firstNode->weight < 0.0f) {
            firstNode->weight = 0.0f;
        }
        secondNode->weight = 1.0f - fWeight;
        if (secondNode->weight < 0.0f) {
            secondNode->weight = 0.0f;
        }
        return true;
    }
    return false;
}

// @f4 0x141c11720  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.inl:84
extern "C" float real_ff7fffff;

// The source values.  src: reasoned name
struct NiQuatTransform
{
    float m_kTranslate_x;
    float m_kTranslate_y;
    float m_kTranslate_z;
    float m_kRotate_m_fW;
    float m_kRotate_m_fX;
    float m_kRotate_m_fY;
    float m_kRotate_m_fZ;
    float m_fScale;
};

// The destination values.  src: reasoned name
struct NiBlendAccumTransformInterpolator
{
    uint8_t m_auGap00[0x48];
    float m_kAccumulatedTransformValue_m_kTranslate_x;  // 0x48
    float m_kAccumulatedTransformValue_m_kTranslate_y;  // 0x4c
    float m_kAccumulatedTransformValue_m_kTranslate_z;  // 0x50
    float m_kAccumulatedTransformValue_m_kRotate_m_fW;  // 0x54
    float m_kAccumulatedTransformValue_m_kRotate_m_fX;  // 0x58
    float m_kAccumulatedTransformValue_m_kRotate_m_fY;  // 0x5c
    float m_kAccumulatedTransformValue_m_kRotate_m_fZ;  // 0x60
    float m_kAccumulatedTransformValue_m_fScale;  // 0x64
    uint8_t m_auGap68[8];
    volatile uint8_t m_uField70; // 0x70
    void SetAccumulatedTransform(const NiQuatTransform& source);
};

// src: reasoned name — copies the set values, skipping the unset sentinel.
void NiBlendAccumTransformInterpolator::SetAccumulatedTransform(const NiQuatTransform& kTransform)
{
    float fField00 = kTransform.m_kTranslate_x;
    float sentinel = real_ff7fffff;
    if (fField00 != sentinel)
    {
        m_kAccumulatedTransformValue_m_kTranslate_x = fField00;
        m_kAccumulatedTransformValue_m_kTranslate_y = kTransform.m_kTranslate_y;
        m_kAccumulatedTransformValue_m_kTranslate_z = kTransform.m_kTranslate_z;
    }

    if (kTransform.m_kRotate_m_fX != sentinel)
    {
        m_kAccumulatedTransformValue_m_kRotate_m_fW = kTransform.m_kRotate_m_fW;
        m_kAccumulatedTransformValue_m_kRotate_m_fX = kTransform.m_kRotate_m_fX;
        m_kAccumulatedTransformValue_m_kRotate_m_fY = kTransform.m_kRotate_m_fY;
        m_kAccumulatedTransformValue_m_kRotate_m_fZ = kTransform.m_kRotate_m_fZ;
    }

    if (kTransform.m_fScale != sentinel)
        m_kAccumulatedTransformValue_m_fScale = kTransform.m_fScale;

    m_uField70 = 1;
}

// @f4 0x142af0790  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiControllerManager;

void init_ISQRT_ADDITIVE_CONSTANT_NiControllerManager()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiControllerManager = result;
}

// @f4 0x142af07b0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiControllerManager;

void init_ISQRT_FACTOR_NiControllerManager()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiControllerManager = result;
}
