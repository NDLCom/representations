#include "represupport/RoutingTableHandler.h"

#include "representations/RoutingTable.h"
#include "representations/id.h"

#include "ndlcom/ExternalInterface.h"
#include "ndlcom/Node.h"

#include <stdio.h>
#include <unistd.h>
#include <string.h>

#include "minunit.h"
int tests_run;

// alotta datastructures...:
struct NDLComBridge bridge;
struct NDLComNode nodeSenderOfRequests;
struct NDLComNode node;
struct RepresentationConfig configSenderOfRequests;
struct RepresentationConfig config;
struct RepresentationPacketHandler requestHandler;

/** this datastructure shall move to "RoutingTableSupport.h" */
struct CollectedRoutingTables {
    /**
     * Try to store the RoutingTable for every possible device. Not dynamic
     * memory...
     */
    RepresentationsRoutingInterfaceId
        table[NDLCOM_MAX_NUMBER_OF_DEVICES][NDLCOM_MAX_NUMBER_OF_DEVICES];
    /**
     * Additionally, provide memory to mark when we got a message. Try to keep
     * track of lost packages. One RepresentationsRoutingTable message only
     * transports half of the routing table.
     *
     * Used, by design, a counter instead of a flag byte, to be able to overve
     * devices behaving unexpected.
     */
    uint8_t sawLower[NDLCOM_MAX_NUMBER_OF_DEVICES];
    uint8_t sawUpper[NDLCOM_MAX_NUMBER_OF_DEVICES];
};

// the actual datastructure:
struct CollectedRoutingTables collectedTables = {{{0}}};

/**
 * TODO:
 * - devices configured with a different "NDLCOM_MAX_NUMBER_OF_DEVICES"?
 */
void routingTableHandleResponse(void *context,
                                const struct NDLComHeader *header,
                                const void *payload,
                                const struct NDLComExternalInterface *origin) {

    struct CollectedRoutingTables *collTabl =
        (struct CollectedRoutingTables *)context;
    struct RepresentationsRoutingTable *message =
        (struct RepresentationsRoutingTable *)payload;

    NDLComId idOffset;
    if (message->type == REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF) {
        idOffset = 0;
        collTabl->sawLower[header->mSenderId]++;
    } else if (message->type ==
               REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF) {
        idOffset = 128;
        collTabl->sawUpper[header->mSenderId]++;
    } else {
        return;
    }

    int id = idOffset;
    for (; id < idOffset + 128; id++) {
        collTabl->table[header->mSenderId][id] =
            message->halfOfRoutingTable[id - idOffset];
    }
}

char *generalTest() {

    mu_assert("nodeSenderOfRequests was setup",
              nodeSenderOfRequests.headerConfig.mOwnSenderId == 1);
    const NDLComId senderId = nodeSenderOfRequests.headerConfig.mOwnSenderId;

    int id;
    /* just loop over all deviceIds */
    for (id = 0; id < NDLCOM_MAX_NUMBER_OF_DEVICES; id++) {
        // this test does not make sense when sender and receiver have the same
        // node. each node connected to a bridge needs to have a unique id!
        if (id == senderId) {
            continue;
        }
        /* don't handle broadcast, which is handled differently */
        if (id == NDLCOM_ADDR_BROADCAST) {
            continue;
        }

        // modify the node which will be queried:
        ndlcomNodeSetOwnSenderId(&node, id);

        // this will be the request
        struct RepresentationsRoutingTable msg = {{0}};
        msg.type = REPRESENTATIONS_ROUTINGTABLE_REQUEST;
        const NDLComId destinationId = node.headerConfig.mOwnSenderId;

        // and send it:
        representationSend(
            &configSenderOfRequests,
            REPRESENTATIONS_REPRESENTATION_ID_RepresentationsRoutingTable,
            destinationId, &msg, sizeof(struct RepresentationsRoutingTable));

        // check that we got two responses:
        mu_assert("collectedTables saw lower message",
                  collectedTables.sawLower[destinationId] == 1);
        mu_assert("collectedTables saw upper message",
                  collectedTables.sawUpper[destinationId] == 1);
        // in this particular case, no actual external interfaces are present.
        // thus, the only entry in the returned routing table are two "ourself"
        // entries: the "destinationId" of the "node" and the id of the
        // "nodeSenderOfRequests"
        mu_assert("collectedTables contains two self-entries",
                  (collectedTables.table[destinationId][destinationId] ==
                   REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION) &&
                      (collectedTables.table[destinationId][senderId] ==
                       REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION));
    }

    return 0;
}

char *RoutingTableHandlerTest() {
    ndlcomBridgeInit(&bridge);
    ndlcomNodeInit(&nodeSenderOfRequests, 1);
    ndlcomNodeInit(&node, 2);
    ndlcomNodeRegister(&nodeSenderOfRequests, &bridge);
    ndlcomNodeRegister(&node, &bridge);
    representationConfigInitDefault(&config, 1);
    representationConfigInitDefault(&configSenderOfRequests, 1);
    representationConfigRegister(&config, &node);
    representationConfigRegister(&configSenderOfRequests,
                                 &nodeSenderOfRequests);

    representationPacketHandlerInit(
        &requestHandler,
        REPRESENTATIONS_REPRESENTATION_ID_RepresentationsRoutingTable,
        routingTableHandleResponse, &collectedTables);
    representationPacketHandlerRegister(&configSenderOfRequests,
                                        &requestHandler);

    mu_run_test(generalTest);
    return 0;
}
