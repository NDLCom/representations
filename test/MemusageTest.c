#include "represupport/RepresentationSupport.h"
#include "represupport/TreeDetection.h"

#include "ndlcom/ExternalInterface.h"
#include "ndlcom/NodeHandler.h"
#include "ndlcom/BridgeHandler.h"
#include "ndlcom/Bridge.h"
#include "ndlcom/Node.h"

#include <stdio.h>
#include <string.h>

#include "minunit.h"
int tests_run;

char *testVariousSizesInC() {

    mu_assert("sizeof(struct NDLComBridgeHandler) == 48",
              sizeof(struct NDLComBridgeHandler) == 48);
    mu_assert("sizeof(struct NDLComNodeHandler) == 48",
              sizeof(struct NDLComNodeHandler) == 48);
    mu_assert("sizeof(struct NDLComExternalInterface) == 344",
              sizeof(struct NDLComExternalInterface) == 344);
    mu_assert("sizeof(struct NDLComNode) == 328",
              sizeof(struct NDLComNode) == 328);
    mu_assert("sizeof(struct NDLComBridge) == 2088",
              sizeof(struct NDLComBridge) == 2088);

    mu_assert("sizeof(struct RepresentationConfig) == 4272",
              sizeof(struct RepresentationConfig) == 4272);
    // this is a real fatty... not sure if this will fit into a threaded
    // chibios env...
    mu_assert("sizeof(struct TableOfTables) == 66048",
              sizeof(struct TableOfTables) == 66048);

    return 0;
}

char *MemusageTest() {
    mu_run_test(testVariousSizesInC);
    return 0;
}
