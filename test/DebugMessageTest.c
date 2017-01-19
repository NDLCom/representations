#include "represupport/DebugMessageSupport.h"

#include <stdio.h>
#include <string.h>

#include "minunit.h"
int tests_run;

struct NDLComBridge bridge;
struct NDLComNode node;
struct RepresentationConfig config;

char *apiTest() {

    // to catch the actual packet which where created... write more code...
    message(&config, REPRESENTATIONS_DEBUG_MESSAGE_DEBUG, "rumms");
    messagePrint(&config, "bla %i", 1);
    messagePrintLevel(&config, REPRESENTATIONS_DEBUG_MESSAGE_DEBUG, "blupp %i", 2);

    return 0;
}

char *generalTypes() {
    mu_assert("destination inits to one, the commongui",
              config.debugMessageDestinationId == 1);

    return 0;
}

char *DebugMessageTest() {
    ndlcomBridgeInit(&bridge);
    ndlcomNodeInit(&node, 1);
    ndlcomNodeRegister(&node, &bridge);
    representationConfigInitDefault(&config, 1);
    representationConfigRegister(&config, &node);

    mu_run_test(generalTypes);
    mu_run_test(apiTest);

    return 0;
}
