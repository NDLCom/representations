/**
 * @file include/representations/SensorCoordinates.h
 *
 * @author Peter Kampmann
 * @date August 2012
 */

#ifndef REPRESENTATIONS_SENSORCOORDINATES_H
#define REPRESENTATIONS_SENSORCOORDINATES_H

#include "Representation.h"

struct RepresentationsSensorCoordinates
{
  struct Representation mBase;
  
  uint8_t sensorId;

  uint8_t cameraId;

  uint8_t numSenselsDetected;

  struct {
    uint16_t coordinateX;
    uint16_t coordinateY;
  } __attribute((packed)) coordinates[60]; 
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct SensorCoordinates: public RepresentationsSensorCoordinates {} __attribute__((packed));
}; //of namespace
#endif

#endif
