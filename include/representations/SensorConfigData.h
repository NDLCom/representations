/**
 * @file include/representations/SensorConfigData.h
 *
 * @author Peter Kampmann
 * @date October 2012
 */

#ifndef REPRESENTATIONS_SENSORCONFIGDATA_H
#define REPRESENTATIONS_SENSORCONFIGDATA_H

#include "Representation.h"

struct RepresentationsSensorConfigData
{
  struct Representation mBase;

  /**
   * unique identifier of each sensor module unless
   * we build more than 255 of them ...
   */
  uint8_t sensorId;

  /** 
   * number of columns of the sensor module
   *
   */
  uint8_t numCols;

  /**
   * number of rows of the sensor module
   */
  uint8_t numRows;

  /**
   * fingerId where the sensor module will be placed
   */
  uint8_t fingerId;

  /**
   * limbId where the sensor module will be placed
   */
  uint8_t limbId;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsSensorConfigData: public :: RepresentationsSensorConfigData {} __attribute__((packed));
}; //of namespace
#endif

#endif
