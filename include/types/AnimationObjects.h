// AnimationObjects: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class QueuedAnimationObject;

class AnimationObjects : public BSTSingletonSDM<AnimationObjects,BSTSingletonSDMOpStaticBuffer>
{
public:
    void ReleaseAnimationObjects();
    bool Loaded(QueuedAnimationObject *, bool);
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    void SaveAnimation(BGSSaveGameBuffer *);
    void LoadAnimation(BGSLoadGameBuffer *);

    __declspec(align(8)) uint8_t AnimObject[0x18];   // BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAll, 0x8
    __declspec(align(8)) uint8_t pInputEnableLayer[0x8];   // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, 0x20
    unsigned int iInputLayerID;   // 0x28
    BSNonReentrantSpinLock ObjectALock;   // 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FinishLoadGame();
    void Update();
};   // 0x30
