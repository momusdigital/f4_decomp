// Functions of Havok/common/serialize/util/hkStructureLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"

// @f4 0x1417fa4b0  Havok/common/serialize/util/hkStructureLayout.cpp:314
struct hkStructureLayout {
    struct LayoutRules {
        hkUint8 m_bytesInPointer;
        hkUint8 m_littleEndian;
        hkUint8 m_reusePaddingOptimization;
        hkUint8 m_emptyBaseClassOptimization;
    };
};


extern "C" hkClass* hkClassMember_getStructClass(const hkClassMember* m);
extern "C" hkClass* hkClass_getParent(hkClass* c);
extern "C" int hkClass_getNumDeclaredMembers(const hkClass* c);
extern "C" int getLayoutAlignment(const hkClassMember* m, int type, int bytesInPtr);
extern "C" void s_setOffset(const hkClassMember* m, int offset);
extern "C" void hkClass_setObjectSize(hkClass* c, int size);

int getMemberSize(const hkClassMember& member, const hkStructureLayout::LayoutRules& rules, hkClassMember::Type type);

static inline void alignOffset(int& offset, int align) {
    int rem = offset % align;
    if (rem) {
        offset += align - rem;
    }
}

extern "C" void retargetClassInplace(hkClass* topLevelClass, const hkStructureLayout::LayoutRules* rules, hkPointerMap<const hkClass*, int>* classesDone, hkBool32 recurse) {
    classesDone->insert(topLevelClass, 0);
    if (recurse) {
        int numMembers = topLevelClass->getNumMembers();
        for (int i = 0; i < numMembers; ++i) {
            hkClassMember& m = topLevelClass->getMember(i);
            if (*(void**)((char*)&m + 8) != 0) {
                if (!classesDone->hasKey(hkClassMember_getStructClass(&m))) {
                    retargetClassInplace(hkClassMember_getStructClass(&m), rules, classesDone, recurse);
                }
            }
        }
    }

    hkArray<hkClass*, hkContainerTempAllocator> hier;
    hier.reserve(16);
    for (hkClass* c = topLevelClass; c != 0; c = hkClass_getParent(c)) {
        hkClass* tmp = c;
        hier.insertAt(0, tmp);
    }

    int ptrBytes = rules->m_bytesInPointer;
    int offset = 0;
    int maxAlign = 1;
    for (int hi = 0; hi < hier.getSize(); ++hi) {
        hkClass* c = hier[hi];
        for (int i = 0; i < c->getNumDeclaredInterfaces(); ++i) {
            alignOffset(offset, ptrBytes);
            offset += ptrBytes;
            if (ptrBytes > maxAlign) {
                maxAlign = ptrBytes;
            }
        }
        for (int i = 0; i < hkClass_getNumDeclaredMembers(c); ++i) {
            const hkClassMember& m = c->getDeclaredMember(i);
            if (offset == 0 && hi != 0 && rules->m_emptyBaseClassOptimization == 0) {
                offset = 1;
            }
            int align = getLayoutAlignment(&m, m.getType(), rules->m_bytesInPointer);
            if (align > maxAlign) {
                maxAlign = align;
            }
            alignOffset(offset, align);
            hkUint16 curOff = *(const hkUint16*)((const char*)&m + 0x1e);
            if (curOff != offset) {
                s_setOffset(&m, offset);
            }
            offset += getMemberSize(m, *rules, (hkClassMember::Type)*(const hkUint8*)((const char*)&m + 0x18));
        }

        int padded = offset;
        alignOffset(padded, maxAlign);
        int objSize = padded ? padded : 1;
        if (c->getObjectSize() != objSize) {
            hkClass_setObjectSize(c, objSize);
        }
        if (rules->m_reusePaddingOptimization == 0) {
            offset = padded;
        }
    }
}
