#ifndef REPRESENTATIONS_CLOCK_INFO_H
#define REPRESENTATIONS_CLOCK_INFO_H

#include "Representation.h"

struct ClockInfo
{
  /**
   * Struct inheritance the c way: it is always possible to
   * cast a struct Timestamp pointer to struct Representation pointer
   * and access the members (base.mId).
   */
  struct Representation mBase;

  uint8_t  node;            /*< all following values are associated with this node*/
  uint64_t rtt;             /*< average round trip time from master to slave node*/
  uint64_t forwardDelay;    /*< estimated forward delay to slave node*/
  int64_t  clockError;      /*< average clock error of remote clock with respect to master clock*/
  int64_t  clockDrift;      /*< average clock drift of remote clock with respect to master clock*/

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
  struct ClockInfo: public ::ClockInfo {} __attribute__((packed));
}; //of namespace
#endif

#endif
