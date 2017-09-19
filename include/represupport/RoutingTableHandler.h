#ifndef REPRESENTATIONS_ROUTINGTABLE_HANDLER_H
#define REPRESENTATIONS_ROUTINGTABLE_HANDLER_H

#include "representations/RoutingTable.h"

#include "represupport/RepresentationSupport.h"

/**
 * Does only handle routing table requests
 *
 * TODO: when called as a handler to receive and handle routing-table
 * "responses" - how to store the information? handle the messages elsewhere?
 *
 */
void routingTableRequestHandler(void *context,
                                const struct NDLComHeader *header,
                                const void *payload,
                                const struct NDLComExternalInterface *origin);

#endif /*REPRESENTATIONS_ROUTINGTABLE_HANDLER_H*/
