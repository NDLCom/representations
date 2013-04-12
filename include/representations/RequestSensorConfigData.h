/**
 * @file include/representations/RequestSensorConfigData.h
 *
 * @author Peter Kampmann
 * @date October 2012
 */

#ifndef REPRESENTATIONS_REQUESTSENSORCONFIGDATA_H
#define REPRESENTATIONS_REQUESTSENSORCONFIGDATA_H

#include "Representation.h"

struct RepresentationsRequestSensorConfigData
{
  struct Representation mBase;

  uint8_t sensorId;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsRequestSensorConfigData: public :: RepresentationsRequestSensorConfigData {} __attribute__((packed));
}; //of namespace
#endif

#endif
