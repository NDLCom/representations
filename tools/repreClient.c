#include "ndlcom/Node.h"
#include "ndlcom/Bridge.h"
#include "ndlcom/ExternalInterface.h"
#include "represupport/RepresentationSupport.h"
#include "representations/id.h"

/* some standard headers */
#include <unistd.h>
#include <stdio.h>
#include <sys/select.h>


// tooling function
int checkAvailableBytesOnStdin() {
    fd_set s_rd;
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    FD_ZERO(&s_rd);
    FD_SET(fileno(stdin), &s_rd);
    int r = select(fileno(stdin) + 1, &s_rd, NULL, NULL, &tv);
    return r;
}

void callbackFkt(void *context, const struct NDLComHeader *header,
                 const void *payload,
                 const struct NDLComExternalInterface *origin) {
    printf("got a ForceTorque packet\n");
}

// note: this demo-application will never receive anything, as there are not
// interfaces created

int main(int argc, char *argv[]) {

    /* NDLComBridge, responsible to carry data between registered
     * "ExternalInterface" and "BridgeHandler". */
    struct NDLComBridge bridge;
    ndlcomBridgeInit(&bridge);

    /* NDLComNode derived thing, which will register itself as a
     * "BridgeHandler" at the NDLComBridge. Will filter messages for the given
     * deviceId and only call the representation handler for messages actually
     * directed at us */
    struct NDLComNode node;
    ndlcomNodeInit(&node, 9); /* will listen to deviceId 9 */
    ndlcomNodeRegister(&node, &bridge);
    struct RepresentationConfig config;
    /* "1" is the "first dynamic register id", which cannot be zero due to the
     * implicit ndlcomNodeId register at 0: */
    representationConfigInitDefault(&config, 1);
    representationConfigRegister(&config, &node);

    // we do not need a "context" pointer, just use zero
    struct RepresentationPacketHandler handler;
    representationPacketHandlerInit(
        &handler, REPRESENTATIONS_REPRESENTATION_ID_ForceTorque, callbackFkt,
        0);
    representationPacketHandlerRegister(&config, &handler);

    printf("setup done, press any key to exit\n");

    /* runs until key is pressed */
    int cnt = 0;
    while (!checkAvailableBytesOnStdin()) {
        printf("entering loop %i\n", cnt++);

        /* Repeat every 100ms, or in other words: 10Hz */
        usleep(100000);
        /* Check for new data. This will trigger the callback in the
         * ExampleHandler on a received message.  */
        ndlcomBridgeProcess(&bridge);

    }

    printf("cleaning up\n");

    // very important: proper cleanup!
    representationConfigDeregister(&config);
    ndlcomNodeDeregister(&node);

    return 0;
}
