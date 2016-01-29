/**
 * @file include/representations/PiezoSensor_Array.h
 *
 * @author Peter Kampmann
 * @date March 2013
 */
#ifndef REPRESENTATIONS_PIEZOSENSOR_H_
#define REPRESENTATIONS_PIEZOSENSOR_H_

#include "Representation.h"

struct RepresentationsPiezoSensor
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    uint8_t sensorId;

    uint8_t frameCounter;
	
    uint32_t sensorValues[20];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsPiezoSensor : public ::RepresentationsPiezoSensor {} __attribute__((packed));
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_GRIPPER_STATE_H*/

