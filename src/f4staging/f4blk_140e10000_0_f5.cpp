// src/f4staging/f4blk_140e10000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"


// @f4 0x140e10bc0
namespace f4m_140e10bc0 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

// Holds a read lock for its scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList {
public:
    bool HasExtra(uint8_t aeType) const;
};

// src: PC_PDB_2019 (ExtraDataList: the list at 8, its lock at 0x20)
class ExtraDataList {
public:
    void* vtable;
    BaseExtraList kList;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    BSReadWriteLock kLock;
};

// The refraction strength kept in the extra data.
class ExtraRefractionProperty : public BSExtraData {
public:
    float fRefraction;
};

BSExtraData* GetRefractionPropertyExtraData(const ExtraDataList* apList);

class ActorValueInfo;

// src: PC_PDB_2019 (ActorValue: the engine's actor value forms)
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* QInvisibility() const { return *(ActorValueInfo* const*)((const char*)this + 0x108); }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo* apInfo);
};

class AIProcess {
public:
    float GetAlphaMult() const;
    float GetFadeAlpha() const;
    void FUN_140e77fd0(float afAlphaMult);
};

// src: PC_PDB_2019 (Actor; the slots before SetRefraction are not modelled yet)
class Actor {
public:
    virtual ~Actor();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual void Unknown140();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual void Unknown169();
    virtual void Unknown170();
    virtual void Unknown171();
    virtual void Unknown172();
    virtual void Unknown173();
    virtual void Unknown174();
    virtual void Unknown175();
    virtual void Unknown176();
    virtual void Unknown177();
    virtual void Unknown178();
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void Unknown183();
    virtual void Unknown184();
    virtual void Unknown185();
    virtual void Unknown186();
    virtual void Unknown187();
    virtual void Unknown188();
    virtual void Unknown189();
    virtual void Unknown190();
    virtual void Unknown191();
    virtual void Unknown192();
    virtual void Unknown193();
    virtual void Unknown194();
    virtual void Unknown195();
    virtual void Unknown196();
    virtual void Unknown197();
    virtual void Unknown198();
    virtual void Unknown199();
    virtual void Unknown200();
    virtual void Unknown201();
    virtual void Unknown202();
    virtual void Unknown203();
    virtual void Unknown204();
    virtual void Unknown205();
    virtual void Unknown206();
    virtual void Unknown207();
    virtual void Unknown208();
    virtual void Unknown209();
    virtual void Unknown210();
    virtual void Unknown211();
    virtual void Unknown212();
    virtual void Unknown213();
    virtual void Unknown214();
    virtual void Unknown215();
    virtual void Unknown216();
    virtual void Unknown217();
    virtual void Unknown218();
    virtual void Unknown219();
    virtual void Unknown220();
    virtual void Unknown221();
    virtual void Unknown222();
    virtual void Unknown223();
    virtual void Unknown224();
    virtual void Unknown225();
    virtual void Unknown226();
    virtual void Unknown227();
    virtual void Unknown228();
    virtual void Unknown229();
    virtual void Unknown230();
    virtual void Unknown231();
    virtual void SetRefraction(bool abEnable, float afRefraction);
    virtual void Unknown233();
    virtual void Unknown234();
    virtual void Unknown235();
    virtual void Unknown236();
    virtual void Unknown237();
    virtual void Unknown238();
    virtual void Unknown239();
    virtual void Unknown240();
    virtual void Unknown241();
    virtual void Unknown242();
    virtual void Unknown243();
    virtual void Unknown244();
    virtual void Unknown245();
    virtual void Unknown246();
    virtual void Unknown247();
    virtual void Unknown248();
    virtual void Unknown249();
    virtual void Unknown250();
    virtual void Unknown251();
    virtual void SetAlpha(float afAlpha);

    void UpdateAlpha();
    int FUN_140db8920();

    ActorValueOwner* QActorValueOwner() { return (ActorValueOwner*)((char*)this + 0x58); }
    ExtraDataList* QExtraList() const { return *(ExtraDataList* const*)((const char*)this + 0x100); }
    AIProcess* QCurrentProcess() const { return *(AIProcess* const*)((const char*)this + 0x300); }
};

// The engine's float constants this function reads.
extern const float DAT_142c48d60;   // 1.0
extern const float DAT_142c4b198;   // 0.01
extern const float DAT_142c4b1ac;   // 1.5
extern const float DAT_142c49180;   // 2.0
extern const float DAT_142c54444;   // -2.0

// Applies refraction, or the alpha from invisibility, fading and the process's alpha multiplier.
// src: PC_PDB_2019 0x140e10bc0
void Actor::UpdateAlpha()
{
    bool bRefractive;
    {
        ExtraDataList* pList = QExtraList();
        BSAutoReadLock lock(&pList->kLock);
        bRefractive = pList->kList.HasExtra(0x47);
    }
    if (bRefractive) {
        return SetRefraction(true, static_cast<ExtraRefractionProperty*>(GetRefractionPropertyExtraData(QExtraList()))->fRefraction);
    }

    float fInvisible = DAT_142c48d60 - QActorValueOwner()->GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().QInvisibility()) * DAT_142c4b198;
    if (fInvisible < 0.0f)
        fInvisible = 0.0f;
    else if (fInvisible > DAT_142c48d60)
        fInvisible = DAT_142c48d60;

    float fFade = DAT_142c48d60;
    float fAlphaMult = DAT_142c48d60;
    float fBase = 0.0f;
    if (!FUN_140db8920()) {
        fAlphaMult = QCurrentProcess()->GetAlphaMult();
        if (fAlphaMult > DAT_142c4b1ac) {
            fBase = DAT_142c49180;
            fAlphaMult += DAT_142c54444;
        }
        fFade = QCurrentProcess()->GetFadeAlpha();
    }
    SetAlpha(fFade * fInvisible * fAlphaMult + fBase);
    if (fBase == DAT_142c49180)
        QCurrentProcess()->FUN_140e77fd0(fAlphaMult);
}
}   // namespace f4m_140e10bc0
