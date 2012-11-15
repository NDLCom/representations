/**
 * @file include/representations/SensorCoordinates.h
 *
 * @author Peter Kampmann
 * @date August 2012
 */

#ifndef REPRESENTATIONS_REQUESTSENSORCOORDINATES_H
#define REPRESENTATIONS_REQUESTSENSORCOORDINATES_H

#include "representation.h"

struct RepresentationsRequestSensorCoordinates
{
  struct Representation mBase;

  uint8_t sensorId;

  uint8_t cameraId;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsRequestSensorCoordinates: public ::RepresentationsRequestSensorCoordinates {} __attribute__((packed));
}; //of namespace
#endif

#endif
