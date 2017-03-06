#include "minunit.h"
#include "represupport/RepresentationSupport.h"
#include "representations/id.h"

#include <unistd.h>

struct RepresentationConfig config;

char *test() {

    // need to wait a bit, so that the mission time can actually elapse
    usleep(100);
    RepresentationTimestamp time = representationGetCurrentMissionTime(&config);

    mu_assert("current time is not zero", time != 0);

    return 0;
}

RepresentationTimestamp customTimeStamper() { return 42; }
char *customTimestampFunction() {
    struct RepresentationConfig c;
    representationConfigInit(&c, 1, customTimeStamper);
    mu_assert("custom timestamp function", c.missionStart == 42);
    usleep(100);
    mu_assert("time does not progress",
              representationGetCurrentMissionTime(&c) == 0);

    // then change the current missing time
    representationSetCurrentMissionStart(&c, 13);
    mu_assert("time was set", c.missionStart == 13);
    mu_assert("time does progress now",
              representationGetCurrentMissionTime(&c) == (42 - 13));

    return 0;
}

char *initConfig() {
    mu_assert("number of per-id-callbacks",
              sizeof(config.table) / sizeof(config.table[0]) == 256);
    mu_assert(
        "minimum supported callbacks",
        config.table[REPRESENTATIONS_REPRESENTATION_ID_RESUME].callback &&
            config.table[REPRESENTATIONS_REPRESENTATION_ID_STOP].callback);

    return 0;
}

char *packetPrepare() {
    struct Representation repre = {0};
    representationPreparePacket(&config, 19, &repre, sizeof(repre));

    mu_assert("mId is set", repre.mId == 19);
    mu_assert("timestamp is set", repre.timestamp != 0);

    return 0;
}

char *RepresentationSupportTest() {

    // common "config" struct
    representationConfigInitDefault(&config, 1);

    mu_run_test(initConfig);
    mu_run_test(test);
    mu_run_test(packetPrepare);
    
    // this will use its own config-struct
    mu_run_test(customTimestampFunction);

    return 0;
}
