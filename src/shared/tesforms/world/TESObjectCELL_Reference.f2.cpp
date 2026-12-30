// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/LOADED_CELL_DATA.h"

// @f4 0x1403e2d30  shared/tesforms/world/TESObjectCELL_Reference.cpp:2539
namespace ns_TESObjectCELL_FindParentMultiBoundNode {
class NiBound {
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    NiBound(const NiBound& rhs) {
        m_kCenter.x = rhs.m_kCenter.x;
        m_kCenter.y = rhs.m_kCenter.y;
        m_kCenter.z = rhs.m_kCenter.z;
        m_fRadius = rhs.m_fRadius;
        m_iRadiusAsInt = rhs.m_iRadiusAsInt;
    }
};
class NiAVObject : public NiRefObject {
public:
    char beforeWorldBound[0xa0];
    NiBound m_kWorldBound;
};
class TESObjectREFR;
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned int value = 0) { iHandle = value; }
    BSPointerHandle(const BSPointerHandle& rhs) { iHandle = rhs.iHandle; }

};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static ObjectRefHandle CreateHandle(T*);
};
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;
    TESObjectREFR* GetMultiBoundRef() const;
    ObjectRefHandle GetHandle() {
        if (!(m_uiRefCount & 0x3ff)) return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
};

class BSMultiBoundShape : public NiRefObject {
public:
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual float GetVolume() const;
    virtual void unresolved_vfunc_42();
    virtual int CheckBound(const NiBound&) const;
};
class BSMultiBound {
public:
    char beforeShape[0x18];
    BSMultiBoundShape* spShape;
};
class BSMultiBoundNode : public NiRefObject {
public:
    char beforeMultiBound[0x130];
    BSMultiBound* spMultiBound;
};
template<class T> class NiPointer { public: T* m_pObject; };
template<class K,class V,template<class,class> class Table> class BSTHashMap {
public:
    struct Entry { K key; V value; Entry* next; };
    char beforeCapacity[12];
    unsigned int capacity;
    char beforeEntries[24];
    Entry* entries;
    Entry* end() const { return entries ? entries + capacity : 0; }
    struct iterator_base { ~iterator_base() throw() {} };
    class iterator : public iterator_base {
    public:
        Entry* current;
        Entry* const limit;
        iterator(Entry* start, Entry* end) : current(start), limit(end) {}
        void advance() { do { ++current; } while (current < limit && !current->next); }
    };
    static bool IsEmpty(const Entry* current, const Entry* end) { return current < end && !current->next; }

};
typedef BSTHashMap<ObjectRefHandle, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> MultiBoundMap;
class TESObjectCELL : public TESForm {
public:
    char beforeLoadedData[0xb0];
    LOADED_CELL_DATA* pLoadedData;
    MultiBoundMap* GetMultiboundRefMap();
    BSMultiBoundNode* GetMultiBoundNode(ObjectRefHandle);
    BSMultiBoundNode* FindParentMultiBoundNode(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1403e2d30
BSMultiBoundNode* TESObjectCELL::FindParentMultiBoundNode(TESObjectREFR* apRef) {
    BSMultiBoundNode* parent = 0;
    if (pLoadedData) {
        TESObjectREFR* boundRef = apRef->GetMultiBoundRef();
        if (boundRef) {
            parent = GetMultiBoundNode(boundRef->GetHandle());
        }
        if (!parent) {
            NiBound refbound = apRef->Get3D()->m_kWorldBound;
            MultiBoundMap* map = GetMultiboundRefMap();
            MultiBoundMap::Entry* current = 0;
            MultiBoundMap::Entry* limit = 0;
            if (map->entries) {
                limit = map->entries + map->capacity;
                current = map->entries;
                while (MultiBoundMap::IsEmpty(current, limit)) ++current;
            }
            MultiBoundMap::iterator iter(current, limit);
            MultiBoundMap::Entry* end = map->end();
            float smallest = FLT_MAX;
            while (iter.current != end) {
                BSMultiBoundNode* node = 0;
                if (iter.current && iter.current->value.m_pObject) {
                    node = iter.current->value.m_pObject;
                    node->IncRefCount();
                }
                iter.advance();
                if (node) {
                    BSMultiBound* bound = node->spMultiBound;
                    float volume = bound->spShape ? bound->spShape->GetVolume() : 0.0f;
                    if (volume < smallest && bound->spShape->CheckBound(refbound) == 2) {
                        smallest = volume;
                        parent = node;
                    }
                    node->DecRefCount();
                }
            }
        }
    }
    return parent;
}
}   // namespace ns_TESObjectCELL_FindParentMultiBoundNode
