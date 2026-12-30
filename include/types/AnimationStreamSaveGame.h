// AnimationStreamSaveGame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IAnimationStreamWrite.h"

class BGSSaveGameBuffer;
struct SubgraphIdentifier;
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;

class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    virtual ~AnimationStreamSaveGame();
    virtual bool WriteImpl(const SubgraphIdentifier &);
    virtual bool WriteImpl(const hkQsTransformf &);
    virtual bool WriteImpl(const hkQuaternionf &);
    virtual bool WriteImpl(const hkVector4f &);
    virtual bool WriteImpl(const float &);
    virtual bool WriteImpl(const bool &);
    virtual bool WriteImpl(const unsigned char &);
    virtual bool WriteImpl(const short &);
    virtual bool WriteImpl(const unsigned short &);
    virtual bool WriteImpl(const int &);
    virtual bool WriteImpl(const unsigned int &);
    virtual bool WriteImpl(const unsigned __int64 &);
    virtual bool WriteImpl(const char *&);

    BGSSaveGameBuffer *apSaveGameBuffer;   // 0x8
};   // 0x10
