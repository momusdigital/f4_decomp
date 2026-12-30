// hkbBehaviorLinkingUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkStringBuf;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterSetup;
class hkbCharacterStringData;
class hkbContext;
class hkbSequence;
class hkbSymbolLinker;

class hkbBehaviorLinkingUtils
{
public:
    static void linkCharacterAndBehaviors(hkbCharacter &, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    static void linkCharacterAndBehaviors(hkbCharacter &, hkbBehaviorGraph *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    static void unlinkCharacterAndBehaviors(hkbCharacter &);
    static void unlinkCharacterAndBehaviors(hkbCharacter &, hkbBehaviorGraph *);
    static void allocateBehaviorDataAndStringData(hkbBehaviorGraph &);
    static void linkBehavior(hkbBehaviorGraph &, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    static void linkBehaviorAttributes(hkbBehaviorGraph &, hkbSymbolLinker &);
    static void linkBehaviorVariables(hkbBehaviorGraph &, hkbSymbolLinker &);
    static void linkBehaviorEvents(hkbBehaviorGraph &, hkbSymbolLinker &);
    static void linkSequenceVariables(hkbSequence &, hkbSymbolLinker &);
    static void linkSequenceEvents(hkbSequence &, hkbSymbolLinker &);
    static void linkCharacterProperties(hkbCharacterSetup &, hkbSymbolLinker &);
    static void linkBehaviorCharacterProperties(hkbBehaviorGraph &, hkbSymbolLinker &);
    static void unlinkBehavior(hkbBehaviorGraph &);
    static unsigned int SplitAnnotationToEventAndPayload(const char *, hkStringBuf &, hkStringBuf &);
    static void initAnimationBindingSet(const hkbCharacterStringData *, hkbAnimationBindingSet *);
    static void compileExpressions(hkbBehaviorGraph *, bool);
    static void precomputeNodeTemplates(hkbContext &, hkbBehaviorGraph *);
    static void linkSubBehavior(hkbBehaviorGraph &, hkbBehaviorGraph &, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void removeAnnotationTriggers(hkbBehaviorGraph &);
    static void copyIdMappersAndAnimationBindings(hkbBehaviorGraph *, hkbBehaviorGraph *);
};   // 0x1
