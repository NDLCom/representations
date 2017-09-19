#ifndef REPRESENTATIONTIMESTAMP_H
#define REPRESENTATIONTIMESTAMP_H

#include "represupport/RepresentationSupport.h"

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/** forward decl */
struct RepresentationConfig;

/**
 * @brief timestamp handling
 *
 * All representation packets have timestamps at the beginning of the packet to
 * allow synchronization of multiple data streams after receiving them
 * centrally. The time is stored as 64bit value in microseconds since
 * "mission-start" of each local device. The timing-functions will also be used
 * by the "Ping" handler.
 *
 * It might be beneficial to provide a service of time synchronization for the
 * whole distributed system.
 *
 * These functions here handle setting of the value by calling a getter
 * function.
 *
 * For Linux-hosted implementations a default getter using "clock_gettime" is
 * provided.
 */

#ifdef __linux
/**
 * linux-implementation to return a timestamp in microseconds
 *
 * uses CLOCK_MONOTONIC in the background
 */
RepresentationTimestamp representationDefaultLinuxTimestampGet();
#endif

/**
 * @brief Getting the current mission time
 *
 * @param config The config to work on
 * @return Mission time in microseconds, zero in case no function is registered.
 */
RepresentationTimestamp
representationGetCurrentMissionTime(const struct RepresentationConfig *config);

/**
 * @brief Setting of current mission time
 *
 * Will set the given timestamp as current mission time into the config struct.
 *
 * @param config The config to work on
 * @param stamp The actual timevalue to use a current missing start
 */
void representationSetCurrentMissionStart(struct RepresentationConfig *config,
                                          const RepresentationTimestamp stamp);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONTIMESTAMP_H*/
