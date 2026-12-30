// Functions of Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbPhysicsInterface.h"

// @f4 0x14198c0b0  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:75
class hkbContext;
class hkbGeneratorOutput;

struct hkbCharacterControllerControlData {
    char pad0[0x14];
    float m_displacementGain;
    char pad18[0x18];
    float m_controllerParameter;
};

class hkbCharacterController : public hkReferencedObject {
public:
    virtual void integrate(hkbContext& context, const hkbGeneratorOutput& inOut,
                           const hkVector4f& desiredVelocity, unsigned int controllerParameter,
                           float timestep, hkVector4f* modifiedVelocity);
    virtual void step(const hkVector4f& velocity, float timestep);
    virtual void setPosition(const hkVector4f& position);
    virtual void getPosition(hkVector4f& position);
    virtual void setVelocity(const hkVector4f& velocity);
    virtual void getVelocity(hkVector4f& velocity);
};

class hkbGeneratorOutput {
public:
    enum StandardTracks {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_CHARACTER_CONTROLLER_CONTROL_DATA = 12
    };

    struct TrackHeader {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        float m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    struct Tracks {
        int m_numBytes;
        int m_numTracks;
        char pad8[8];
        TrackHeader m_trackHeaders[1];
    };

    hkBool isTrackActive(int trackId) const {
        if (m_tracks->m_numTracks <= trackId) {
            return false;
        }
        const TrackHeader& track = m_tracks->m_trackHeaders[trackId];
        if (track.m_flags & 0x10) {
            return false;
        }
        return track.m_onFraction > 0.0f;
    }

    const void* getTrackData(int trackId) const {
        return reinterpret_cast<const char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset;
    }

    const hkQsTransformf& getWorldFromModel() const {
        return *static_cast<const hkQsTransformf*>(getTrackData(TRACK_WORLD_FROM_MODEL));
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbCharacter {
public:
    char pad0[0x30];
    hkbGeneratorOutput* m_output;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbPhysicsInterface* getPhysicsInterface() const;
    const hkVector4f& getWorldUpWS() const;
    void assertNotMultithreading() const;
    void unmarkPhysicsForWrite() const;
};

extern void hkbContext_markPhysicsForWrite(const hkbContext* context);
extern void hkbContext_assertNotMultithreading(const hkbContext* context);

class hkbCharacterControllerDriverUtils {
public:
    static void calculateDesiredVelocity(const hkbCharacterControllerControlData& controlData,
                                         const hkVector4f& worldUp, const hkVector4f& velocity,
                                         const hkVector4f& previousPosition,
                                         const hkQsTransformf& currentTransform,
                                         hkVector4f& desiredVelocity, float timestep);
};

class hkbCharacterControllerDriver : public hkReferencedObject {
public:
    void drive(float timestep, hkbContext& context, const hkbGeneratorOutput& inOut);
    void reset();

protected:
    void createController(hkbPhysicsInterface* physicsInterface, const hkbContext& context,
                          const hkQsTransformf& initialTransform);

    hkRefPtr<hkbCharacterController> m_controller;
    hkVector4f m_expectedPosition;
    hkVector4f m_horizontalDisplacement;
    float m_verticalDisplacement;
    hkBool m_isSupported;
    hkVector4f m_supportingNormal;
    hkVector4f m_storedPosition;
    hkVector4f m_storedLinearVelocity;
    hkBool m_isEnabled;
};

// src: PC_PDB_2019 0x14198c0b0
void hkbCharacterControllerDriver::drive(float timestep, hkbContext& context, const hkbGeneratorOutput& inOut) {
    const int trackId = hkbGeneratorOutput::TRACK_CHARACTER_CONTROLLER_CONTROL_DATA;
    if (inOut.isTrackActive(trackId) && m_isEnabled) {
        hkbPhysicsInterface* physicsInterface = context.getPhysicsInterface();
        if (!m_controller) {
            createController(physicsInterface, context, inOut.getWorldFromModel());
        }

        if (physicsInterface && m_controller && timestep > 0.0f) {
            const hkbCharacterControllerControlData& controlData =
                *static_cast<const hkbCharacterControllerControlData*>(inOut.getTrackData(trackId));
            hkVector4f oldPosition;
            hkVector4f velocity;
            hkVector4f modifiedVelocity;
            hkVector4f desiredVelocity;
            m_controller->getVelocity(velocity);
            const hkQsTransformf& currentTransform = inOut.getWorldFromModel();
            const hkVector4f& previousPosition = context.m_character->m_output->getWorldFromModel().getTranslation();
            hkbCharacterControllerDriverUtils::calculateDesiredVelocity(
                controlData, context.getWorldUpWS(), velocity, previousPosition, currentTransform, desiredVelocity, timestep);

            hkVector4f gain;
            gain.setAll(controlData.m_displacementGain / timestep);
            desiredVelocity.addMul(m_horizontalDisplacement, gain);

            hkbContext_markPhysicsForWrite(&context);
            hkbCharacterController* controller = m_controller;
            union {
                float value;
                unsigned int bits;
            } controllerParameter;
            controllerParameter.value = controlData.m_controllerParameter;
            controller->integrate(context, inOut, desiredVelocity, controllerParameter.bits, timestep, &modifiedVelocity);
            m_controller->getPosition(oldPosition);
            m_controller->step(modifiedVelocity, timestep);

            hkVector4f dt;
            dt.setAll(timestep);
            m_expectedPosition.setAddMul(oldPosition, modifiedVelocity, dt);
            context.unmarkPhysicsForWrite();
        }
    } else {
        hkbContext_assertNotMultithreading(&context);
        reset();
    }
}
