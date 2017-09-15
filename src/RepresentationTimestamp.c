#include "represupport/RepresentationTimestamp.h"

#ifdef __linux
#include <time.h>

/* linux-implementation to return a timestamp in microseconds */
RepresentationTimestamp representationDefaultLinuxTimestampGet() {
    struct timespec timespec;
    int r = clock_gettime(CLOCK_MONOTONIC, &timespec);
    if (r == -1) {
        return 0;
    } else {
        return (RepresentationTimestamp)timespec.tv_sec * 1000000 +
               timespec.tv_nsec / 1000;
    }
}
#endif /* __linux */

RepresentationTimestamp
representationGetCurrentMissionTime(const struct RepresentationConfig *config) {
    if (config->getTimestamp) {
        return config->getTimestamp() - config->missionStart;
    } else {
        return 0;
    }
}

void representationSetCurrentMissionStart(struct RepresentationConfig *config,
                                          const RepresentationTimestamp stamp) {
    RepresentationTimestamp now = config->getTimestamp();
    config->missionStart = now - stamp;
}
