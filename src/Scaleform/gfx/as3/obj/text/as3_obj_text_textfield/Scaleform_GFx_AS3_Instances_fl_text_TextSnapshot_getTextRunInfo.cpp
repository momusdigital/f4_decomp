#include "f4_common.h"
#include <emmintrin.h>

extern __m128 xmm_0000000000000000000000003f800000;
extern __m128 xmm_00000000000000003f80000000000000;
extern void* Scaleform_GFx_AS3_TextSnapshotGlyphVisitor_vftable;
extern void* Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_vftable;

namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {

class StaticTextSnapshotData {
public:
    class GlyphVisitor {
    public:
        void* pVtable;
        uint64_t unk08;
        __m128 kRow0;
        __m128 kRow1;
        __m128 kZero;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;

    void Visit(GlyphVisitor* pvisitor, size_t startPos, size_t endPos) const;
};

namespace AS3 {

template <int STAT>
class RefCountBaseGC {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8fbfffffu;
    }

    void Release() const {
        if ((RefCount & 0x3fffffu) != 0) {
            const_cast<RefCountBaseGC*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(Pickable<T> v) : pObject(v.pV) {}

    ~SPtr() {
        if (pObject) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1) == 0) {
                pObject->Release();
            }
        }
    }

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            T* pOther = other.pObject;
            if (pOther) {
                pOther->AddRef();
            }
            T* pOld = pObject;
            if (pOld) {
                if ((reinterpret_cast<uintptr_t>(pOld) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pOld) - 1);
                } else {
                    pOld->Release();
                }
            }
            pObject = pOther;
        }
        return *this;
    }
};

class VM;

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
public:
    struct TraitsHolder {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        VM* pVM;
    };

    TraitsHolder* pTraits;
    uint64_t unk30;
    uint64_t unk38;
};

class Array : public Object {};

} // namespace fl

namespace fl_text {

class TextSnapshot : public fl::Object {
public:
    StaticTextSnapshotData SnapshotData;

    void getTextRunInfo(SPtr<fl::Array>& result, long beginIndex, long endIndex);
};

} // namespace fl_text
} // namespace Instances

class VM {
public:
    Pickable<Instances::fl::Array> MakeArray() const;
};

class TextSnapshotGlyphVisitor : public StaticTextSnapshotData::GlyphVisitor {
public:
    uint64_t unk60;
    VM* pVM;
    Instances::fl::Array* pArr;

    TextSnapshotGlyphVisitor(VM& vm, Instances::fl::Array* arr) {
        pVtable = &Scaleform_GFx_AS3_TextSnapshotGlyphVisitor_vftable;
        kRow0 = xmm_0000000000000000000000003f800000;
        kRow1 = xmm_00000000000000003f80000000000000;
        kZero = _mm_setzero_ps();
        pVM = &vm;
        pArr = arr;
    }

    ~TextSnapshotGlyphVisitor() {
        pVtable = &Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_vftable;
    }
};

namespace Instances {
namespace fl_text {

// src: PC_PDB_2019 0x1423b6590
void TextSnapshot::getTextRunInfo(SPtr<fl::Array>& result, long beginIndex, long endIndex) {
    VM& vm = *pTraits->pVM;
    SPtr<fl::Array> parr(vm.MakeArray());
    TextSnapshotGlyphVisitor visitor(vm, parr.pObject);
    SnapshotData.Visit(&visitor, static_cast<size_t>(beginIndex), static_cast<size_t>(endIndex));
    result = parr;
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
