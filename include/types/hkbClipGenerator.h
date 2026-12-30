// hkbClipGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"
#include "types/hkStringPtr.h"
#include "types/hkbGenerator.h"

class hkQsTransformf;
class hkReferencedObject;
class hkStringPtr;
class hkaAnimation;
class hkaAnimationBinding;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlMapperData;
class hkaMirroredSkeleton;
class hkbAnimationBindingWithTriggers;
class hkbCharacter;
class hkbContext;
class hkbEventBase;
class hkbEventQueue;
class hkbGeneratorOutput;

class hkbClipGenerator : public hkbGenerator
{
public:
    virtual ~hkbClipGenerator();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual void setLocalTime(const hkbContext &, float);
    virtual void startEcho(float);
    void setAnimationControl(hkaDefaultAnimationControl *);
    hkaDefaultAnimationControl *getAnimationControl() const;
    float getDurationLocalTime() const;
    void addTrigger(float, const hkbEventBase &, bool, bool, bool);
    float offsetLocalTime(float) const;
    void removeAnnotationTriggers();
    void computeAnimationData(const hkbContext &, int);
    void resetBindingPointers(const hkbContext &);
    void setLocalLocalTime(float);
    float getLocalLocalTime() const;
    void processCyclicTriggers(float, float, int, hkbEventQueue &, const hkbContext &);
    void processAcyclicTriggers(float, float, hkbEventQueue &, const hkbContext &);
    void processCyclicTriggersNoLoop(float, float, bool, hkbEventQueue &, const hkbContext &);
    void computeBeginAndEndLocalTime(const float, float &, float &, float &, int &, bool &) const;
    void computeFinalFrameTimes(const float, const unsigned int, float &, float &) const;
    void computeMotion(const hkaMirroredSkeleton *, const float, const float, const float, const int, hkQsTransformf &) const;
    float computeSpeed() const;
    float computeStartTime() const;
    void sortTriggers();
    void activateInternal();
    void deactivateInternal();
    void checkAtEnd();
    void getNumTracksNumFloatTracksAndAnimation(const hkbContext &, int, int &, int &, hkaAnimation *&);
    void addTriggersFromBindingSet(const hkbContext &, hkbAnimationBindingWithTriggers *);
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    hkStringPtr m_animationBundleName;   // 0x88
    hkStringPtr m_animationName;   // 0x90
    __declspec(align(8)) uint8_t m_triggers[0x8];   // hkRefPtr<hkbClipTriggerArray>, 0x98
    unsigned int m_userPartitionMask;   // 0xa0
    float m_cropStartAmountLocalTime;   // 0xa4
    float m_cropEndAmountLocalTime;   // 0xa8
    float m_startTime;   // 0xac
    float m_playbackSpeed;   // 0xb0
    float m_enforcedDuration;   // 0xb4
    float m_userControlledTimeFraction;   // 0xb8
    short m_animationBindingIndex;   // 0xbc
    uint8_t m_mode[0x1];   // hkEnum<enum hkbClipGenerator::PlaybackMode,signed char>, 0xbe
    signed char m_flags;   // 0xbf
    __declspec(align(8)) uint8_t m_animDatas[0x10];   // hkArray<hkaAnimationSampleOnlyJob::AnimationData,hkContainerHeapAllocator>, 0xc0
    __declspec(align(8)) uint8_t m_animationControl[0x8];   // hkRefPtr<hkaDefaultAnimationControl>, 0xd0
    __declspec(align(8)) uint8_t m_originalTriggers[0x8];   // hkRefPtr<hkbClipTriggerArray>, 0xd8
    hkaDefaultAnimationControlMapperData *m_mapperData;   // 0xe0
    hkaAnimationBinding *m_binding;   // 0xe8
    int m_numAnimationTracks;   // 0xf0
    hkQsTransformf m_extractedMotion;   // 0x100
    __declspec(align(8)) uint8_t m_echos[0x10];   // hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>, 0x130
    float m_localTime;   // 0x140
    float m_time;   // 0x144
    float m_previousUserControlledTimeFraction;   // 0x148
    int m_bufferSize;   // 0x14c
    hkBool m_atEnd;   // 0x150
    hkBool m_ignoreStartTime;   // 0x151
    hkBool m_pingPongBackward;   // 0x152

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void resetInternalStateAfterLoad();
    float getEndOfClipLocalTime() const;
};   // 0x160
