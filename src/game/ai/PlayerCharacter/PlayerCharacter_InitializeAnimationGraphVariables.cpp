#include "f4_common.h"
#include "shared/BSStaticStringT.h"

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

private:
    const char* data;
};

bool operator==(const BSFixedString&, const char*);
extern "C" const char str_empty[];


namespace FilePathUtilities {
bool SplitPath(const char*, BSStaticStringT<260>&, BSStaticStringT<260>&);
bool SplitExt(const char*, BSStaticStringT<260>&, BSStaticStringT<260>&);
}

class PlayerCharacter;
class BShkbAnimationGraph {
    friend class PlayerCharacter;
    const BSFixedString& GetProjectNameImpl() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

typedef BSTSmartPointer<BShkbAnimationGraph> GraphPtr;

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formAndReferenceData[0x40];
};

class IAnimationGraphManagerHolder {
protected:
    virtual bool InitializeAnimationGraphVariables(const GraphPtr&) const;
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
protected:
    bool InitializeAnimationGraphVariables(const GraphPtr&) const override;
};

class PlayerCharacter : public Actor {
protected:
    bool InitializeAnimationGraphVariables(const GraphPtr& graph) const override;
};

namespace BGSAnimationSystemUtils {
const char* GetProjectForActor(const Actor&);
}

namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char*, BSFixedString&);
}

extern "C" {
extern const BSFixedString FixedStrings_strIsPlayer;
extern const BSFixedString FixedStrings_strIsNPC;
extern const BSFixedString FixedStrings_striIsPlayer;
extern const BSFixedString FixedStrings_strIsFirstPerson;
bool BShkbAnimationGraph_SetVariableImpl_bool(BShkbAnimationGraph*, const BSFixedString&, bool);
bool BShkbAnimationGraph_SetVariableImpl_int(BShkbAnimationGraph*, const BSFixedString&, int);
}

// src: PC_PDB_2019 0x140ec0030
bool PlayerCharacter::InitializeAnimationGraphVariables(const GraphPtr& aspAnimGraph) const
{
    Actor::InitializeAnimationGraphVariables(aspAnimGraph);
    if (aspAnimGraph.get()) {
        BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.get(), FixedStrings_strIsPlayer, true);
        BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.get(), FixedStrings_strIsNPC, false);
        BShkbAnimationGraph_SetVariableImpl_int(aspAnimGraph.get(), FixedStrings_striIsPlayer, 1);

        BSStaticStringT<260> strprojectName;
        BSStaticStringT<260> strunused;
        BSFixedString graphName;
        if (AnimationSystemUtils::GetPotentialFirstPersonProject(BGSAnimationSystemUtils::GetProjectForActor(*this),
                                                               graphName) &&
            FilePathUtilities::SplitPath(graphName.QString(), strunused, strprojectName) &&
            FilePathUtilities::SplitExt(strprojectName.c_str(), strprojectName, strunused) &&
            aspAnimGraph->GetProjectNameImpl() == strprojectName.c_str()) {
            BShkbAnimationGraph_SetVariableImpl_bool(aspAnimGraph.get(), FixedStrings_strIsFirstPerson, true);
        }
        return true;
    }
    return false;
}
