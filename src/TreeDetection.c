#include <stdio.h>
#include <string.h>

#include "represupport/TreeDetection.h"

#define TABLE_VALID(tbl, deviceId)                                             \
    (tbl->devices[deviceId].gotLowerHalf && tbl->devices[deviceId].gotUpperHalf)

/**
 * @brief Count the number of valid enties left
 */
size_t numberOfValidDevicesInTable(const struct TableOfTables *tbl) {
    size_t cnt = 0;
    for (int id = 0; id < sizeof(tbl->devices) / sizeof(tbl->devices[0]);
         id++) {
        if (TABLE_VALID(tbl, id)) {
            cnt++;
        }
    }
    return cnt;
}

/**
 * @brief helper function: looks up the device-pointer for a given deviceId
 *
 * Will use the "valid" member to determine if a device in the array of
 * possible devices is present.
 */
const struct device *getDeviceForDeviceId(const struct tree *t,
                                          const NDLComId deviceId) {
    for (int i = 0; i < sizeof(t->devices) / sizeof(t->devices[0]); i++) {
        if (!t->devices[i].valid) {
            continue;
        }
        if (t->devices[i].deviceId == deviceId) {
            return &t->devices[i];
        }
    }
    printf("cannot find device %i in tree\n", deviceId);
    return 0;
}

/**
 * counts...
 */
size_t numberOfUniqueInterfaceIdsOfDevice(const struct TableOfTables *tbl,
                                          const NDLComId deviceId) {
    // a "boolean array". little bit inefficient to use whole bytes...
    uint8_t saw[NDLCOM_MAX_NUMBER_OF_INTERFACES] = {0};
    // iterate the routingTable of the given deviceId
    for (int targetId = 0;
         targetId < sizeof(tbl->devices[deviceId].table) /
                        sizeof(tbl->devices[deviceId].table[0]);
         targetId++) {
        // and then look at the value of the respective entry:
        const RepresentationsRoutingInterfaceId localInterfaceId =
            tbl->devices[deviceId].table[targetId];
        // broadcast destinations means the device does not know which interface
        // to use... as this stupid algorithm does query mode deviceIds than
        // there are real devices this can happen
        if (localInterfaceId ==
            REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION) {
            continue;
        }
        saw[localInterfaceId] = 1;
    }
    // check how often we have a non-zero value in the "saw" array
    size_t cnt = 0;
    for (int i = 0; i < sizeof(saw) / sizeof(saw[0]); i++) {
        if (saw[i] != 0) {
            cnt++;
        }
    }
    return cnt;
}

const struct interface *getInterfaceOfDeviceWithLocalId(
    struct tree *t, const NDLComId deviceId,
    const RepresentationsRoutingInterfaceId localInterfaceId) {

    const struct device *d = getDeviceForDeviceId(t, deviceId);
    int i = 0;
    // check if there is one already
    for (; i < sizeof(t->interfaces) / sizeof(t->interfaces[0]); i++) {
        // skip entries which are not there yet. only if the "device" pointer
        // is set the interface is properly initialized
        if (!t->interfaces[i].device) {
            // can use break as we only populate the array from the beginning,
            // no holes are present. we can then reuse the "i" index to already
            // have an empty slot in the array
            break;
        }
        // then check if its the device we are looking for
        if (t->interfaces[i].device != d) {
            continue;
        }
        // and then check if its the correct interface of the looked-for device
        if (t->interfaces[i].localInterfaceId == localInterfaceId) {
            return &t->interfaces[i];
        }
    }
    // found none so far. create one by setting the
    t->interfaces[i].device = d;
    t->interfaces[i].localInterfaceId = localInterfaceId;

    printf("created localInterfaceId %i for device %i (index %i)\n",
           localInterfaceId, deviceId, i);

    return &t->interfaces[i];
}

/**
 * @brief initialize all existing interface of the given deviceId
 *
 * by calling another function...
 */
void initializeInterfacesForDevice(const struct TableOfTables *tbl,
                                   struct tree *t, const NDLComId deviceId) {
    // hm
    for (int destId = 0; destId < sizeof(tbl->devices[deviceId].table) /
                                      sizeof(tbl->devices[deviceId].table[0]);
         destId++) {
        const RepresentationsRoutingInterfaceId localInterfaceId =
            tbl->devices[deviceId].table[destId];
        if (localInterfaceId ==
            REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION) {
            // skip...
        } else {
            // this fnuction will also create... FIXME: bad design
            getInterfaceOfDeviceWithLocalId(t, deviceId, localInterfaceId);
        }
    }
}

/**
 * go through TableOfTables and initialize all existing devices
 */
void initializeDevices(const struct TableOfTables *tbl, struct tree *t) {
    // every possible deviceId
    for (int deviceId = 0;
         deviceId < sizeof(tbl->devices) / sizeof(tbl->devices[0]);
         deviceId++) {
        // only valid entries!
        if (TABLE_VALID(tbl, deviceId)) {
            printf("initializing device %i\n", deviceId);
            t->devices[deviceId].valid = 1;
            t->devices[deviceId].deviceId = deviceId;
            // also the interfaces of the given device
            initializeInterfacesForDevice(tbl, t, deviceId);
        }
    }
}

/**
 * @brief looks for a device whose routing table is valid, but trivial
 *
 * Does not invalidate entries. returns the pointer to a device to allow an
 * error condition.
 */
const struct device *getLeafFromGlobalTable(const struct TableOfTables *tbl,
                                            const struct tree *t) {
    // iterate devices
    for (int deviceId = 0;
         deviceId < sizeof(tbl->devices) / sizeof(tbl->devices[0]);
         deviceId++) {
        // table is valid: saw lower+upper half
        if (!TABLE_VALID(tbl, deviceId)) {
            continue;
        }
        // table is trivial: contains only one distinct interfaceId
        if (numberOfUniqueInterfaceIdsOfDevice(tbl, deviceId) == 1) {
            printf("got valid and trivial table for device %i\n", deviceId);
            // translate the deviceId to an existing struct
            return getDeviceForDeviceId(t, deviceId);
        }
    }
    // hm, getting here probably hints to a problem...
    printf("found no 'leaf' in global table...\n");
    return 0;
}

/**
 * @brief Find the interfaceId of device "d" to reach the given targetId
 */
const struct interface *getInterfaceForDeviceId(const struct TableOfTables *tbl,
                                                const struct tree *t,
                                                const struct device *d,
                                                const NDLComId targetId) {
    // this is interfaceId of the source-device to reach the target-device,
    // which we are looking for
    const RepresentationsRoutingInterfaceId interfaceId =
        tbl->devices[d->deviceId].table[targetId];
    // tell whats happening
    printf("looking for interfaceId %i of device %i to reach device %i\n",
           interfaceId, d->deviceId, targetId);
    // FIXME: this blocks looks similar to the other FIXME location
    for (int i = 0; i < sizeof(t->interfaces) / sizeof(t->interfaces[0]); i++) {
        if (!t->interfaces[i].device) {
            continue;
        }
        if (t->interfaces[i].device != d) {
            continue;
        }
        if (t->interfaces[i].localInterfaceId == interfaceId) {
            return &t->interfaces[i];
        }
    }
    printf(
        "cannot find interfaceId %i of device %i which shall reach device %i\n",
        interfaceId, d->deviceId, targetId);
    return 0;
}

/**
 * @brief creates new connection between two devices
 *
 * looks up the two respective interfaces
 */
void createAndInsertConnection(struct tree *t, const struct TableOfTables *tbl,
                               const struct device *d1,
                               const struct device *d2) {
    // find an empty slot in the array of connections
    int i;
    for (i = 0; i < sizeof(t->connections) / sizeof(t->connections[0]); i++) {
        if (!t->connections[i].p1 && !t->connections[i].p2) {
            break;
        }
    }
    // store the interface-pointers as part of the connection
    t->connections[i].p1 = getInterfaceForDeviceId(tbl, t, d1, d2->deviceId),
    t->connections[i].p2 = getInterfaceForDeviceId(tbl, t, d2, d1->deviceId),
    printf("created new connection from device %i to device %i\n", d1->deviceId,
           d2->deviceId);
}

/**
 * @brief Invalidate entries after they where used to reconstruct the tree
 *
 * It will lcear the column of the given device (mark its whole table
 * "invalid") and clear the row containing the destination for the deviceId in
 * each device.
 */
void clearEntriesForDeviceId(struct TableOfTables *tbl,
                             const NDLComId deviceId) {
    // clear the "row"
    for (int id = 0; id < sizeof(tbl->devices) / sizeof(tbl->devices[0]);
         id++) {
        if (id != deviceId) {
            tbl->devices[id].table[deviceId] =
                REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION;
        }
    }
    // clear the "column"
    tbl->devices[deviceId].gotUpperHalf = 0;
    tbl->devices[deviceId].gotLowerHalf = 0;
    printf("invalidated entries for device %i\n", deviceId);
}

/**
 * what this should do...
 * - go through all devices
 *   - get the localInterfaceId of a device which points to "d1->deviceId"
 *   - check that this localInterfaceId is not used anywhere else in the
 *     routingTable of the device
 */
const struct device *
findDeviceWithUniqueInterfaceEntryForDeviceId(const struct TableOfTables *tbl,
                                              const struct tree *t,
                                              const NDLComId targetId) {

    RepresentationsRoutingInterfaceId localInterfaceId =
        REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION;
    int deviceId = 0;
    for (deviceId = 0;
         deviceId < sizeof(tbl->devices) / sizeof(tbl->devices[0]);
         deviceId++) {
        // check for invalid table entries
        if (!TABLE_VALID(tbl, deviceId)) {
            continue;
        }
        const RepresentationsRoutingInterfaceId tempId =
            tbl->devices[deviceId].table[targetId];

        if (tempId == REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION) {
            continue;
        }

        int cnt = 0;
        for (int b = 0; b < sizeof(tbl->devices[deviceId].table) /
                                sizeof(tbl->devices[deviceId].table[0]);
             b++) {
            if (tbl->devices[deviceId].table[b] == tempId)
                cnt++;
        }
        printf("entry count for device %i is %i\n", deviceId, cnt);
        if (cnt == 1) {
            localInterfaceId = tempId;
            break;
        }
    }
    if (localInterfaceId == REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION) {
        printf(
            "could not find device with unique interface entry for device %i\n",
            targetId);
        return 0;
    }
    // huuuray!
    printf("got %i as device with unique interfaceId %i to reach device %i\n",
           deviceId, localInterfaceId, targetId);
    // returns the pointer instead of the deviceId
    return getDeviceForDeviceId(t, deviceId);
}

/**
 * this is the main-function, orchestrating the hard work
 */
struct tree reconstructTree(struct TableOfTables *tbl) {
    struct tree t = {0};
    // will initialize devices _and_ connections
    initializeDevices(tbl, &t);

    while (numberOfValidDevicesInTable(tbl) > 1) {
        const struct device *d1 = getLeafFromGlobalTable(tbl, &t);
        if (!d1) {
            goto getout;
        }
        const struct device *d2 = findDeviceWithUniqueInterfaceEntryForDeviceId(
            tbl, &t, d1->deviceId);
        if (!d2) {
            goto getout;
        }
        createAndInsertConnection(&t, tbl, d1, d2);
        clearEntriesForDeviceId(tbl, d1->deviceId);
    };
    t.valid = 1;
getout:
    return t;
}

/**
 * a "device" having a number of "interfaces" is a "record" in dot-parlance.
 * the "connections" between two interfaces are edges in the graph.  and this
 * is how a "y-shaped" tree (one device connecting to two devices" would look
 * like:

    digraph ndlcomTree {
        node [shape=record];
        device1 [label="device1 | { <interface1> 1 | <interface2> 2 }"];
        device2 [label="device2 | { <interface1> 1 }"];
        device3 [label="device3 | { <interface1> 1 }"];
        device1:interface1 -> device2:interface1;
        device1:interface2 -> device3:interface1;
    }

 */
void drawTreeAsDot(const struct tree *t, int (*printflike)(const char *, ...)) {
    if (!t->valid) {
        return;
    }
    // some preleminarities:
    printflike("graph ndlcomTree {\n");
    printflike("  node [shape=record];\n");
    // at first define all the "devices" with their interfaces:
    for (int j = 0; j < sizeof(t->devices) / sizeof(t->devices[0]); j++) {
        const struct device *d = &t->devices[j];
        if (!d->valid) {
            continue;
        }
        printflike("  device%i [label=\"device%i | {", d->deviceId,
                   d->deviceId);
        int isFirstInterface = 1;
        for (int jj = 0; jj < sizeof(t->interfaces) / sizeof(t->interfaces[0]);
             jj++) {
            const struct interface *i = &t->interfaces[jj];
            if (!i->device) {
                continue;
            }
            if (i->device->deviceId == d->deviceId) {
                if (!isFirstInterface) {
                    printflike(" | ");
                }
                printflike(" <interface%i> %i ", i->localInterfaceId,
                           i->localInterfaceId);
                isFirstInterface = 0;
            }
        }
        printflike("}\"]\n");
    }
    // now create the connections between them:
    for (int j = 0; j < sizeof(t->connections) / sizeof(t->connections[0]);
         j++) {
        const struct connection *c = &t->connections[j];
        if (!c->p1 || !c->p2) {
            continue;
        }

        printflike("  device%i:interface%i -- device%i:interface%i;\n",
                   c->p1->device->deviceId, c->p1->localInterfaceId,
                   c->p2->device->deviceId, c->p2->localInterfaceId);
    }
    printflike("}\n");
}

/**
 * responsible to handle responses...
 */
void routingTableResponseHandler(struct TableOfTables *tbl,
                                 const struct NDLComHeader *header,
                                 const void *payload,
                                 const struct NDLComExternalInterface *origin) {
    // not sure if this happens too often. well. better safe than sorry
    if (header->mSenderId == NDLCOM_ADDR_BROADCAST) {
        return;
    }

    const struct RepresentationsRoutingTable *r =
        (const struct RepresentationsRoutingTable *)payload;

    if (r->type == REPRESENTATIONS_ROUTINGTABLE_REQUEST) {
        return;
    }

    // either the lower or the upper half
    if (r->type == REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF) {
        // In case we already got this part: just compare really quick, and
        // issue a warning if they are different. If they are different we take
        // the more recent version!
        if (tbl->devices[header->mSenderId].gotLowerHalf) {
            if (memcmp(tbl->devices[header->mSenderId].table,
                       r->halfOfRoutingTable, sizeof(r->halfOfRoutingTable))) {
                printf("receiving different versions of the same "
                       "LowerRoutingTable for device %i\n",
                       header->mSenderId);
            }
        }
        // copy the content into our own datastructure
        memcpy(tbl->devices[header->mSenderId].table, r->halfOfRoutingTable,
               sizeof(r->halfOfRoutingTable));
        tbl->devices[header->mSenderId].gotLowerHalf = 1;
    } else if (r->type == REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF) {
        if (tbl->devices[header->mSenderId].gotUpperHalf) {
            if (memcmp(tbl->devices[header->mSenderId].table +
                           sizeof(r->halfOfRoutingTable),
                       r->halfOfRoutingTable, sizeof(r->halfOfRoutingTable))) {
                printf("receiving different versions of the same "
                       "UpperRoutingTable for device %i\n",
                       header->mSenderId);
            }
        }
        memcpy(tbl->devices[header->mSenderId].table +
                   sizeof(r->halfOfRoutingTable),
               r->halfOfRoutingTable, sizeof(r->halfOfRoutingTable));
        tbl->devices[header->mSenderId].gotUpperHalf = 1;
    }
}
