#include "represupport/RoutingTableHandler.h"
#include "representations/Ping.h"
#include "representations/id.h"

#include <string.h>

#include "ndlcom/Bridge.h"
#include "ndlcom/Node.h"
#include "ndlcom/ExternalInterface.h"

/**
 * helper function:
 *
 * Goes through the given NDLComRoutingTable and checks for occurences of
 * "toCompare". When found, the respective entry in one of the two given
 * response-packages is set to the identifier given as "toInsertInResponse".
 *
 * Note that this function uses one given NDLComRoutingTable to fill two
 * RepresentationsRoutingTable response packets.
 */
void checkInTable(const struct NDLComRoutingTable *table, const void *toCompare,
                  struct RepresentationsRoutingTable responses[],
                  RepresentationsRoutingInterfaceId toInsertInResponse) {

    int id;
    // first half:
    for (id = 0; id < 128; id++) {
        if (table->table[id] == toCompare) {
            responses[0].halfOfRoutingTable[id] = toInsertInResponse;
        }
    }
    // second half:
    for (id = 128; id < NDLCOM_MAX_NUMBER_OF_DEVICES; id++) {
        if (table->table[id] == toCompare) {
            responses[1].halfOfRoutingTable[id - 128] = toInsertInResponse;
        }
    }
}

void routingTableRequestHandler(void *context,
                                const struct NDLComHeader *header,
                                const void *payload,
                                const struct NDLComExternalInterface *origin) {
    (void)origin;

    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    struct RepresentationsRoutingTable *request =
        (struct RepresentationsRoutingTable *)payload;
    struct RepresentationsRoutingTable responses[2];
    // null-null-null:
    memset(responses, 0, sizeof(responses));

    // TODO: handle later, but handle here?
    if (request->type == REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF ||
        request->type == REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF) {
        return;
    }

    if (request->type == REPRESENTATIONS_ROUTINGTABLE_REQUEST) {
        // convenience pointer:
        const struct NDLComBridge *bridge =
            config->handler.node->bridgeHandler.bridge;

        // initialize memory with "unknown"
        memset(responses, REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION,
               sizeof(responses));

        responses[0].type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF;
        responses[1].type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF;

        /* mandatory first check: where is "bridge" located in the routing
         * table? this is the "self" entry, aka: unknown */
        checkInTable(&bridge->routingTable, bridge, responses,
                     REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION);

        /* then iterate over all external interfaces of the bridge */
        int ifIdCnt = 0;
        struct NDLComExternalInterface *externalInterface;
        /* this is going deep into the bridges memory structure... well. */
        list_for_each_entry(externalInterface, &bridge->externalInterfaceList,
                            list) {

            /* call this small helper function */
            checkInTable(&bridge->routingTable, externalInterface, responses,
                         ifIdCnt);
            /* and increment the id-value */
            ifIdCnt++;
        }

        /* sending of both packages at the same. could lead to problems on
         * devices with small buffers as these packages are rather large. well
         * do not care yet... */
        representationSend(
            config,
            REPRESENTATIONS_REPRESENTATION_ID_RepresentationsRoutingTable,
            header->mSenderId, &responses[0],
            sizeof(struct RepresentationsRoutingTable));
        representationSend(
            config,
            REPRESENTATIONS_REPRESENTATION_ID_RepresentationsRoutingTable,
            header->mSenderId, &responses[1],
            sizeof(struct RepresentationsRoutingTable));

        return;
    }
}
