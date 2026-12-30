// Functions of Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141f96c10  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.cpp:90
// src: Havok Content Tools 2012.1.0

struct hknpVehicleData
{
	char m_reserved0[32];
	signed char m_numWheels;
	char m_reserved1[43];
};

struct hkArrayFloat
{
	float* m_data;
	int m_size;
	int m_capacity;
};

struct hknpVehicleTransmission
{
	struct TransmissionOutput
	{
		float m_transmissionRPM;
		float m_mainTransmittedTorque;
		float* m_wheelsTransmittedTorque;
		char m_numWheelsTramsmittedTorque;
		signed char m_isReversing;
		char m_currentGear;
		signed char m_delayed;
		float m_clutchDelayCountdown;
	};

	virtual void hkVirtual0() {}
	virtual void hkVirtual1() {}
	virtual void hkVirtual2() {}
	virtual void hkVirtual3() {}

	char m_reservedBase[8];
};

class hknpWorld;
class hknpVehicleInstance
{
public:
	struct WheelInfo
	{
		char m_reserved0[0xa4];
		float m_angularVelocity;
		char m_reserved1[0xc0 - 0xa8];
	};

	char m_reserved0[32];
	hknpWorld* m_world;
	hknpVehicleData* m_data;
	char m_reserved1[128 - 48];
	WheelInfo* m_wheelsInfoData;
	int m_wheelsInfoSize;
	int m_wheelsInfoCapacity;
	char m_reserved2[288 - 144];
};

struct hknpVehicleDefaultTransmission : hknpVehicleTransmission
{
	float m_downshiftRPM;
	float m_upshiftRPM;
	float m_primaryTransmissionRatio;
	float m_clutchDelayTime;
	float m_reverseGearRatio;
	char m_reserved0[4];
	hkArrayFloat m_gearsRatio;
	hkArrayFloat m_wheelsTorqueRatio;

	virtual void calcTransmission(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) {}
	virtual void calcMainTransmittedTorque(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) {}

	// src: PC_PDB_2019 0x141f96c10
	virtual float calcTransmissionRPM(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) const;
	virtual signed char calcIsReversing(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) const { return 0; }
	virtual void updateCurrentGear(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) {}
	virtual float calcGearRatio(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) const { return 1.0f; }
};

// src: PC_PDB_2019 0x141f96c10
float hknpVehicleDefaultTransmission::calcTransmissionRPM(hknpVehicleInstance const* vehicle, TransmissionOutput& transmissionOut) const
{
	const float sec_min = 60.0f;
	const float rev_rad = 0.15915493667125702f;

	int numWheels = vehicle->m_data->m_numWheels;
	float rpm = 0.0f;
	for (int i = 0; i < numWheels; ++i)
	{
		rpm += vehicle->m_wheelsInfoData[i].m_angularVelocity * sec_min * rev_rad * m_wheelsTorqueRatio.m_data[i];
	}

	float gearRatio = calcGearRatio(vehicle, transmissionOut);
	float result = gearRatio * rpm;
	float val = result;
	float zero = 0.0f;
	return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&zero), _mm_load_ss(&val)));
}
