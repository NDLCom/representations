#include "ndlcom/NodeHandler.h"
#include "represupport/DebugMessageSupport.h"
#include "represupport/RepresentationSupport.h"

#include <stdio.h>
#include <string.h>

#include "minunit.h"

int tests_run;

struct NDLComBridge bridge;
struct NDLComNode node;
struct RepresentationConfig config;

char *apiTest() {

    // to catch the actual packet which where created... write more code...
    representationsDebugMessage(&config, REPRESENTATIONS_DEBUG_MESSAGE_DEBUG,
                                "rumms");
    representationsDebugMessagePrint(&config, "bla %i", 1);
    representationsDebugMessagePrintLevel(
        &config, REPRESENTATIONS_DEBUG_MESSAGE_DEBUG, "blupp %i", 2);

    return 0;
}

int callbackWasCalled = 0;
char buffer[1024] = {0};
void callbackForReceivingDebugMessage(void *context,
                                      const struct NDLComHeader *header,
                                      const void *payload, const void *origin) {
    callbackWasCalled++;

    struct DebugMessage *msg = (struct DebugMessage *)payload;

    char *data = (char *)payload;
    strncpy(buffer, data + sizeof(struct DebugMessage),
            header->mDataLen - sizeof(struct DebugMessage));
    size_t length = strlen(buffer);

    mu_assert("level is as set",
              msg->mLevel == REPRESENTATIONS_DEBUG_MESSAGE_ERROR);
    mu_assert("receiver is as set",
              header->mReceiverId == config.debugMessageDestinationId);
    mu_assert("string length as expected",
              length == header->mDataLen - sizeof(struct DebugMessage));

    mu_assert("string is as expected", strcmp(buffer, "blabla1") == 0);
}

char *sendKnownStringAndCompareReceivedArtifact() {
    struct NDLComNodeHandler handler;
    ndlcomNodeHandlerInit(&handler, callbackForReceivingDebugMessage,
                          NDLCOM_NODE_HANDLER_FLAGS_DEFAULT, 0);
    ndlcomNodeRegisterNodeHandler(&node, &handler);

    representationsDebugMessagePrintLevel(
        &config, REPRESENTATIONS_DEBUG_MESSAGE_ERROR, "blabla%i", 1);

    // important: cleaning up!
    ndlcomNodeDeregisterNodeHandler(&node, &handler);

    mu_assert("callback was called", callbackWasCalled == 1);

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
    mu_run_test(sendKnownStringAndCompareReceivedArtifact);
    mu_run_test(apiTest);

    return 0;
}
