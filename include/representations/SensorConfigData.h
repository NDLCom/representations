/**
 * @file include/representations/SensorConfigData.h
 *
 * @author Peter Kampmann
 * @date October 2012
 */

#ifndef REPRESENTATIONS_SENSORCONFIGDATA_H
#define REPRESENTATIONS_SENSORCONFIGDATA_H

#include "representation.h"

struct RepresentationsSensorConfigData
{
  struct Representation mBase;

  uint8_t sensorId;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsSensorConfigData: public RepresentationsSensorConfigData {} __attribute__((packed));
}; //of namespace
#endif

#endif
