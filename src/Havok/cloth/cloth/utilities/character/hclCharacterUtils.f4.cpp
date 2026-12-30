// Functions of Havok/cloth/cloth/utilities/character/hclCharacterUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dde680  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:325
class hkBitField {
public:
    hkArray<hkUint32> m_words;
    int m_numBits;

    __forceinline void orWith(const hkBitField& other) {
        hkUint32* dst = m_words.begin();
        const hkUint32* src = other.m_words.begin();
        for (int i = other.m_words.getSize(); i--; )
            dst[i] |= src[i];
    }
};

struct hclTransformSetUsage {
    struct TransformTracker {
        hkBitField m_read, m_readBeforeWrite, m_written;
    };
    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker> m_perComponentTransformTrackers;
};
class hclClothState : public hkReferencedObject {
public:
    struct TransformSetAccess {
        hkUint32 m_transformSetIndex;
        hclTransformSetUsage m_transformSetUsage;
    };
    hkStringPtr m_name;
    hkArray<int> m_operators;
    struct BufferAccess;
    hkArray<BufferAccess> m_usedBuffers;
    hkArray<TransformSetAccess> m_usedTransformSets;
};
class hclCharacterUtils {
public:
    static hkBool getTransformSetTransformUsage(const hclClothState*, unsigned, hkBitField&, hkBitField&, hkBitField&);
};

extern const char str_Did_not_get_the_cloth_instance_s_transfo[];
extern const char str_Utilities_Character_hclCharacterUtils_cp[];
extern int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 0x141dde680
hkBool hclCharacterUtils::getTransformSetTransformUsage(const hclClothState* clothState, unsigned transformSetIndex,
        hkBitField& transformsRead, hkBitField& invTransposesRead, hkBitField& transformsWritten) {
    if (clothState->m_usedTransformSets.getSize() == 0)
        return false;
    for (int i = 0; i < clothState->m_usedTransformSets.getSize(); ++i) {
        if (clothState->m_usedTransformSets[i].m_transformSetIndex == transformSetIndex) {

            // The search compares the index again when it retrieves the matching entry.
            if (clothState->m_usedTransformSets[i].m_transformSetIndex == transformSetIndex) {
                const hclTransformSetUsage::TransformTracker* usage =
                    clothState->m_usedTransformSets[i].m_transformSetUsage.m_perComponentTransformTrackers.begin();
                const hkBitField& normal = usage[0].m_read;
                const hkBitField& inverse = usage[1].m_read;
                const hkBitField& written = usage[0].m_written;
                if (normal.m_numBits != transformsRead.m_numBits) {
                    {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << str_Did_not_get_the_cloth_instance_s_transfo;
                        hkError_messageWarning(0xabbadcae, assertBuf, str_Utilities_Character_hclCharacterUtils_cp, 349);
                    }
                    return false;
                }
                transformsRead.orWith(normal);
                transformsRead.orWith(inverse);
                invTransposesRead.orWith(inverse);
                transformsWritten.orWith(written);
            }
            return true;
        }
    }
    return false;
}
