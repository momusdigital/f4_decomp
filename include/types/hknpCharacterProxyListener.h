// hknpCharacterProxyListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkContactPoint;
struct hknpBodyId;
struct hknpCharacterObjectInteractionEvent;
struct hknpCharacterObjectInteractionResult;
class hknpCharacterProxy;

class hknpCharacterProxyListener : public hkReferencedObject
{
public:
    virtual ~hknpCharacterProxyListener();
    virtual void processConstraintsCallback();
    virtual void contactAddedCallback();
    virtual void contactRemovedCallback();
    virtual void characterInteractionCallback(hknpCharacterProxy *, hknpCharacterProxy *, const hkContactPoint &);
    virtual void objectInteractionCallback(hknpCharacterProxy *, const hknpCharacterObjectInteractionEvent &, hknpCharacterObjectInteractionResult &);
    virtual void shapeChangedCallback(const hknpCharacterProxy *);
    virtual void characterCallback(hknpCharacterProxy *);
    virtual void triggerVolumeInteractionCallback(const hknpCharacterProxy *, hknpBodyId, unsigned int, int);
};   // 0x10
