#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include "ActorValueOwner.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "BSScrapArray.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockRead

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }

    BSReadWriteLock* pLock;
};

class ActorValueInfo;


// src: PC_PDB_2019 (ActorValue: the singleton of the actor value forms; health at 0xd8)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:

    char cData00[0xd8];
    ActorValueInfo* pHealth;   // 0xd8
};

// src: PC_PDB_2019 (Actor: its actor values at 0x58, its position at 0xd0, its bound radius in slot 229)
class Actor
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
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
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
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
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual float GetBoundRadius() const;   // slot 229 (+0x728)

    char cData08[0x58 - 0x8];
    ActorValueOwner kActorValues;   // 0x58
    char cData60[0xd0 - 0x60];
    NiPoint3 kPosition;   // 0xd0
};

class TESObjectREFR;

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

namespace CombatMathUtilities
{
    class Shape;

    // src: PC_PDB_2019 (CombatMathUtilities::Capsule: two end points and a radius)
    class Capsule
    {
    };

    // src: PC_PDB_2019 (SweptShape<Capsule>: the shape swept along a movement; layout from its use)
    template <class T>
    class SweptShape
    {
    public:
        SweptShape()
            : usFlags0(0), ucType0(CombatMathUtilities_ShapeT_uiShapeType_Capsule), ucPad3(0), usFlags4(0), ucType4(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), ucPad7(0), uiData20(0), uiData24(0)
        {
            kStart = NiPoint3_ZERO;
            kEnd = NiPoint3_ZERO;
            kMovement = NiPoint3_ZERO;
        }

        unsigned short usFlags0;   // 0x00
        unsigned char ucType0;     // 0x02
        unsigned char ucPad3;      // 0x03
        unsigned short usFlags4;   // 0x04
        unsigned char ucType4;     // 0x06
        unsigned char ucPad7;      // 0x07
        NiPoint3 kStart;           // 0x08
        NiPoint3 kEnd;             // 0x14
        unsigned int uiData20;     // 0x20
        unsigned int uiData24;     // 0x24
        NiPoint3 kMovement;        // 0x28
    };

    void CreateMovingCapsule(Actor* apActor, const NiPoint3& arMovement, SweptShape<Capsule>& arShape);
}

// src: PC_PDB_2019 (CombatThreat: the sort key at 0x34)
class CombatThreat : public NiRefObject
{
public:
    char cData10[0x34 - 0x10];
    float fPriority;   // 0x34
};



// src: PC_PDB_2019 (BSTArray over the scrap allocator: data at 8, size at 0x18)
template <class T, class Allocator>
class BSTArray
{
public:
    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }
    void clear()
    {
        if (pData)
        {
            const unsigned int uiCount = uiSize;
            T* pElement = pData;
            for (unsigned int i = 0; i < uiCount; ++i, ++pElement)
                pElement->~T();
            uiSize = 0;
        }
    }

    void* pAllocator00;   // 0x00
    T* pData;             // 0x08
    unsigned int uiCapacity;   // 0x10
    unsigned int uiPad14;      // 0x14
    unsigned int uiSize;       // 0x18
};

// The lambda in the combat threat map that collects the threats aimed at the actor, sorted by priority.
class lambda_9c04280e47993e33d810220192b6c744
{
public:
    BSContainer::ForEachResult CombatThreatMap_lambda_9c04280e_operator_call(unsigned int auiIndex, const NiPointer<CombatThreat>& arspThreat) const;   // operator()
    BSContainer::ForEachResult operator()(unsigned int auiIndex, const NiPointer<CombatThreat>& arspThreat) const { return CombatThreatMap_lambda_9c04280e_operator_call(auiIndex, arspThreat); }

    const CombatThreat* const& rpIgnoredThreat;
    Actor* const& rpActor;
    const float& rfStartTime;
    const float& rfEndTime;
    const float& rfRadius;
    const CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule>& rShape;
    BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& rThreats;
};

// A hash map of threats by id: 24-byte entries, a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap<unsigned int, NiPointer<CombatThreat> >; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;         // 0x00
        Value kValue;     // 0x08
        Entry* pNext;     // 0x10
    };

    unsigned int size() const { return uiCapacity - uiFree; }

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        iterator& operator++()
        {
            ++pEntry;
            SkipEmpty();
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEntry = pEntries;
            it.pEnd = pEntries + uiCapacity;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        if (pEntries)
            it.pEntry = pEntries + uiCapacity;
        return it;
    }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (it != itEnd && eResult == BSContainer::Continue)
        {
            eResult = arFunctor(it->kKey, it->kValue);
            ++it;
        }
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

// src: PC_PDB_2019 (CombatThreatMap: the threats by id at 0x10, their lock at 0x38)
class CombatThreatMap
{
public:
    float FindAnticipatedThreats(Actor* apActor, float afStartTime, float afEndTime, BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& arThreatArray, const CombatThreat* apIgnoreThreat) const;

    char cData00[0x10];
    BSTHashMap<unsigned int, NiPointer<CombatThreat> > kThreats;   // 0x10
    mutable BSReadWriteLock kLock;   // 0x38
};

// src: PC_PDB_2019 0x1410a86e0
// Collects the threats that may hit the actor between the two times, sorted by priority, and returns their summed
// priority relative to the actor's health.
float CombatThreatMap::FindAnticipatedThreats(Actor* apActor, float afStartTime, float afEndTime, BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& arThreatArray, const CombatThreat* apIgnoreThreat) const
{
    arThreatArray.clear();
    float fTotalPriority = 0.0f;
    if (kThreats.size())
    {
        NiPoint3 anticipatedLocation;
        CombatUtilities::CalculateAnticipatedLocation(reinterpret_cast<TESObjectREFR*>(apActor), afEndTime, anticipatedLocation);
        NiPoint3 actorMovementVector;
        actorMovementVector = anticipatedLocation - apActor->kPosition;
        CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> movingActorCapsule;
        CombatMathUtilities::CreateMovingCapsule(apActor, actorMovementVector, movingActorCapsule);
        const float factorHeading = apActor->GetBoundRadius();
        lambda_9c04280e47993e33d810220192b6c744 kCollect = { apIgnoreThreat, apActor, afStartTime, afEndTime, factorHeading, movingActorCapsule, arThreatArray };
        {
            BSAutoReadLock kAutoLock(&kLock);
            kThreats.ForEach(kCollect);
        }
        for (unsigned int i = 0; i < arThreatArray.size(); ++i)
            fTotalPriority += arThreatArray[i]->fPriority;
        ActorValueInfo* pHealth = ActorValue::QInstance().pHealth;
        fTotalPriority /= apActor->kActorValues.GetActorValue(*pHealth);
    }
    return fTotalPriority;
}
