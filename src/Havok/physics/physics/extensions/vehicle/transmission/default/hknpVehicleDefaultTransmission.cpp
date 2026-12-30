// Functions of Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f96aa0  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.cpp:56
namespace ns_hknpVehicleDefaultTransmission_calcTransmission {

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpVehicleInstance;

class hknpVehicleTransmission
{
public:
    struct TransmissionOutput
    {
        float m_transmissionRPM;                // 0x00
        float m_mainTransmittedTorque;          // 0x04
        float* m_wheelsTransmittedTorque;       // 0x08
        char m_numWheelsTramsmittedTorque;      // 0x10
        hkBool m_isReversing;                   // 0x11
        char m_currentGear;                     // 0x12
        hkBool m_delayed;                       // 0x13
        float m_clutchDelayCountdown;           // 0x14
    };

    virtual ~hknpVehicleTransmission();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void calcTransmission(float deltaTime, const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut) = 0;
    virtual float calcMainTransmittedTorque(const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut);   // 5
    virtual float calcTransmissionRPM(const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut);         // 6
    virtual hkBool isReversing();                                                                                       // 7
    virtual void calcFinal(float deltaTime, const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut);   // 8
};

class hknpVehicleDefaultTransmission : public hknpVehicleTransmission
{
public:
    virtual void calcTransmission(float deltaTime, const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut);

    float m_downshiftRPM;                       // 0x10
    float m_upshiftRPM;
    float m_primaryTransmissionRatio;
    float m_clutchDelayTime;
    float m_reverseGearRatio;                   // 0x20
    char pad24[4];
    hkArray<float> m_gearsRatio;                // 0x28
    hkArray<float> m_wheelsTorqueRatio;         // 0x38
};

// src: PC_PDB_2019 0x141f96aa0
void hknpVehicleDefaultTransmission::calcTransmission(float deltaTime, const hknpVehicleInstance* vehicle, TransmissionOutput& transmissionOut)
{
    transmissionOut.m_isReversing = isReversing();
    transmissionOut.m_mainTransmittedTorque = calcMainTransmittedTorque(vehicle, transmissionOut);
    transmissionOut.m_transmissionRPM = calcTransmissionRPM(vehicle, transmissionOut);
    for (int i = 0; i < m_wheelsTorqueRatio.m_size; ++i)
        transmissionOut.m_wheelsTransmittedTorque[i] = m_wheelsTorqueRatio.m_data[i] * transmissionOut.m_mainTransmittedTorque;
    calcFinal(deltaTime, vehicle, transmissionOut);
}
}   // namespace ns_hknpVehicleDefaultTransmission_calcTransmission

// @f4 0x141f96b70  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.cpp:35
namespace ns_hknpVehicleDefaultTransmission_calculatePrimaryTransmissionRatio {
class hknpVehicleDefaultTransmission
{
public:
    static float calculatePrimaryTransmissionRatio(float, float, float, float);
};

// src: PC_PDB_2019 0x141f96b70 (function name)
// src: PDB 1.10.155 (parameter names)
float hknpVehicleDefaultTransmission::calculatePrimaryTransmissionRatio(float vehicleTopSpeedMPH, float wheelRadius, float maxEngineRpm, float topGearRatio)
{
    return maxEngineRpm / (vehicleTopSpeedMPH * 1.609f * 0.2777778f / wheelRadius * 60.0f * 0.15915494f) / topGearRatio;
}
}   // namespace ns_hknpVehicleDefaultTransmission_calculatePrimaryTransmissionRatio

// @f4 0x141f96bb0  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.cpp:50
// src: PC_PDB_2019 0x141f96bb0

class hknpVehicleDefaultTransmission
{
public:
    static float calculatePrimaryTransmissionRatio(
        float vehicleTopSpeed, float wheelRadius, float maxEngineRpm, float topGearRatio);

    // Vehicle top speed arrives in km/h; the ratio itself is computed from mph.
    static float calculatePrimaryTransmissionRatioKPH(
        float vehicleTopSpeedKPH, float wheelRadius, float maxEngineRpm, float topGearRatio);
};

float hknpVehicleDefaultTransmission::calculatePrimaryTransmissionRatioKPH(
    float vehicleTopSpeedKPH, float wheelRadius, float maxEngineRpm, float topGearRatio)
{
    return calculatePrimaryTransmissionRatio(
        vehicleTopSpeedKPH * 0.621f, wheelRadius, maxEngineRpm, topGearRatio);
}

// @f4 0x141f96bd0  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.cpp:75
namespace ns_hknpVehicleDefaultTransmission_calcMainTransmittedTorque {
struct TransmissionOutput
{
    uint8_t unk00[0x13];
    uint8_t flag;
};

struct hknpVehicleInstance
{
    uint8_t unk00[0xf8];
    float m_torque;
};

struct hknpVehicleDefaultTransmission
{
    void** vtable;
};

float hknpVehicleDefaultTransmission_calcMainTransmittedTorque(hknpVehicleDefaultTransmission* object, const hknpVehicleInstance* vehicle, TransmissionOutput* transmissionOut)
{
    if (transmissionOut->flag)
        return 0.0f;

    float scale = vehicle->m_torque;
    typedef float (*GetBaseScaleFn)(hknpVehicleDefaultTransmission*);
    float baseScale = ((GetBaseScaleFn)object->vtable[0x48 / sizeof(void*)])(object);
    return baseScale * scale;
}
}   // namespace ns_hknpVehicleDefaultTransmission_calcMainTransmittedTorque

// @f4 0x141f96e20  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.cpp:145
struct FlagHolder {
    uint8_t unk00[0xf4];
    uint8_t flag;
};

struct SignedHolder {
    uint8_t unk00[0x12];
    int8_t value;
};

uint8_t* hknpVehicleDefaultTransmission_calcIsReversing(uint8_t* unused, uint8_t* out, FlagHolder* holder, SignedHolder* signedHolder)
{
    if (holder->flag == 0) {
        *out = 0;
        return out;
    }

    if (signedHolder->value > 0) {
        *out = 0;
        return out;
    }

    *out = 1;
    return out;
}

// @f4 0x141f96e50  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.cpp:116
namespace ns_hknpVehicleDefaultTransmission_updateCurrentGear {
// src: PC_PDB_2019 0x141f96e50

struct hkArrayFloat
{
	void* m_data;
	int m_size;
	int m_capacity;
};

class hknpVehicleTransmission
{
	char m_reserved[16];
public:
	struct TransmissionOutput
	{
		float m_transmissionRPM;
		float m_mainTransmittedTorque;
		float* m_wheelsTransmittedTorque;
		char m_numWheelsTramsmittedTorque;
		char m_isReversing;
		char m_currentGear;
		char m_delayed;
		float m_clutchDelayCountdown;
	};
};

class hknpVehicleInstance;

class hknpVehicleDefaultTransmission : public hknpVehicleTransmission
{
public:
	float m_downshiftRPM;
	float m_upshiftRPM;
	float m_primaryTransmissionRatio;
	float m_clutchDelayTime;
	float m_reverseGearRatio;
	char m_pad0[4];
	hkArrayFloat m_gearsRatio;
	hkArrayFloat m_wheelsTorqueRatio;

	void updateCurrentGear(float deltaTime, hknpVehicleInstance const* vehicle,
	                       hknpVehicleTransmission::TransmissionOutput& transmissionOut);
};

void hknpVehicleDefaultTransmission::updateCurrentGear(float deltaTime, hknpVehicleInstance const* vehicle,
                                                       hknpVehicleTransmission::TransmissionOutput& transmissionOut)
{
	transmissionOut.m_clutchDelayCountdown -= deltaTime;
	if (transmissionOut.m_delayed && !(transmissionOut.m_clutchDelayCountdown > 0.0f))
		transmissionOut.m_delayed = false;

	if (transmissionOut.m_isReversing)
		return;

	float rpm = transmissionOut.m_transmissionRPM;
	if (!(rpm >= m_downshiftRPM) && transmissionOut.m_currentGear > 0)
	{
		--transmissionOut.m_currentGear;
		transmissionOut.m_clutchDelayCountdown = m_clutchDelayTime;
		transmissionOut.m_delayed = true;
	}

	if (rpm > m_upshiftRPM && transmissionOut.m_currentGear + 1 < m_gearsRatio.m_size)
	{
		++transmissionOut.m_currentGear;
		transmissionOut.m_clutchDelayCountdown = m_clutchDelayTime;
		transmissionOut.m_delayed = true;
	}
}
}   // namespace ns_hknpVehicleDefaultTransmission_updateCurrentGear

// @f4 0x141f96ed0  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.cpp:25
struct Param
{
    uint8_t unk00[0x11];
    uint8_t flag;
    int8_t index;
};

struct Data
{
    uint8_t unk00[0x18];
    float scale;
    uint8_t unk1c[0x20 - 0x1c];
    float value;
    uint8_t unk24[0x28 - 0x24];
    float* table;
};


float hknpVehicleDefaultTransmission_getCurrentRatio(Data* data, void* unused, Param* param)
{
    if (param->flag != 0)
    {
        float v = data->value;
        v = -v;
        return v * data->scale;
    }

    int index = param->index;
    return data->table[index] * data->scale;
}

// @f4 0x141f96f00  Havok/physics/physics/extensions/vehicle/transmission/hknpVehicleTransmission.h:69
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hknpVehicleTransmission_vftable[];

Object* hknpVehicleTransmission_ctor_hknpVehicleDefaultTransmission(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hknpVehicleTransmission_vftable;
    return apArg1;
}
