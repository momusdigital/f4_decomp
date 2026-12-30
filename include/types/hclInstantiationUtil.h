// hclInstantiationUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hclBuffer;
class hclBufferDefinition;
struct hclInstantiationInput;
struct hclInstantiationOutput;

class hclInstantiationUtil : public hkReferencedObject
{
public:
    virtual ~hclInstantiationUtil();
    virtual hclBuffer *getUserDisplayBuffer(const hclBufferDefinition *);
    virtual hclBuffer *getUserStaticBuffer(const hclBufferDefinition *);
    virtual void addDisplayBuffer(unsigned int, hclBuffer *);
    virtual void addStaticBuffer(unsigned int, hclBuffer *);
    virtual void preInstantiate();
    virtual void postInstantiate();
    virtual void handleBufferVerificationError(unsigned int);
    virtual void handleBufferInstantiationError(unsigned int);
    void addCurrentPositionsBuffer(unsigned int, hclBuffer *);
    void addPreviousPositionsBuffer(unsigned int, hclBuffer *);

    hclInstantiationInput *m_input;   // 0x10
    hclInstantiationOutput *m_output;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void instantiateBuffers();
    void addScratchBuffer(unsigned int, hclBuffer *);
    void addShadowBuffer(unsigned int, hclBuffer *);
    void addStaticShadowBuffer(unsigned int, hclBuffer *);
};   // 0x20
