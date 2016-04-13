/**
 * @file include/representations/FiberOpticSensor_Array.h
 *
 * @author Peter Kampmann
 * @date October 2012
 */
#ifndef REPRESENTATIONS_FIBEROPTICSENSOR_H_
#define REPRESENTATIONS_FIBEROPTICSENSOR_H_

#include "Representation.h"

struct RepresentationsFiberOpticSensor
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    uint8_t sensorId;

    uint8_t frameCounter;
	
    struct {
      uint8_t cameraId;
      uint8_t numSenselsDetected;
      uint8_t sensorValues[60];
    } __attribute__((packed)) sensorData[3];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsFiberOpticSensor : public ::RepresentationsFiberOpticSensor {} __attribute__((packed));
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_GRIPPER_STATE_H*/

