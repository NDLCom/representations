#ifndef REPRESENTATIONS_TREEDETECTION_H
#define REPRESENTATIONS_TREEDETECTION_H

#include "ndlcom/list.h"
#include "ndlcom/Types.h"

#include "representations/RoutingTable.h"

#include "represupport/RepresentationSupport.h"

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/**
 * entry for one single device, which is defined by its deviceId
 */
struct device {
    NDLComId deviceId;
    /** needs a "valid" member because deviceId "0" is possible */
    uint8_t valid;
};

/**
 * Each ndlcom-node may have a number of "interfaces", defined by a local
 * identifier.
 */
struct interface {
    const struct device *device;
    RepresentationsRoutingInterfaceId localInterfaceId;
};

/**
 * A connection can only exist between two interfaces. Each interface can only
 * be part of one single connection.
 */
struct connection {
    const struct interface *p1;
    const struct interface *p2;
};

/**
 * The whole reconstructed tree of a NDLCom network
 *
 * Contains two separate lists, one for devices (vertex) and one for
 * connections between interfaces (edge). each device itself contains a list of
 * local intefaces. There may by globally only one connection per interface.
 */
#define NDLCOM_MAX_NUMBER_OF_CONNECTIONS (NDLCOM_MAX_NUMBER_OF_DEVICES - 1)
#define NDLCOM_MAX_NUMBER_OF_INTERFACES (2 * NDLCOM_MAX_NUMBER_OF_CONNECTIONS)
struct tree {
    // set if the reconstruction was successful...?
    uint8_t valid;
    // there can only a limited number of devices
    struct device devices[NDLCOM_MAX_NUMBER_OF_DEVICES];
    // the maximum amount of connections is one less than the number of devices
    struct connection connections[NDLCOM_MAX_NUMBER_OF_CONNECTIONS];
    // if we know the maximum number of connections we can infer the max number
    // of interfaces
    struct interface interfaces[NDLCOM_MAX_NUMBER_OF_INTERFACES];
};

/**
 * @brief the collected tables of tables
 *
 * contains the returned RepresentationRoutingTable from all devices which are
 * part of the tree. Take care to have the tables properly initialized by
 * sending broadcast-broadcast pings.
 */
struct TableOfTables {
    struct {
        /** remembers that we got a part of a table */
        uint8_t gotLowerHalf;
        uint8_t gotUpperHalf;
        RepresentationsRoutingInterfaceId table[NDLCOM_MAX_NUMBER_OF_DEVICES];
    } devices[NDLCOM_MAX_NUMBER_OF_DEVICES];
};

/**
 * @brief handle routing table responses
 *
 * Adapter-function to move information from the received representation packet
 * to the TableOfTables.
 *
 * @param origin expected to be a "TableOfTables"
 * @param header contains information about who sent us this pkt and how large
 *               the payload is
 * @param payload the RoutingTable packet
 * @param origin which interface sent this
 */
void routingTableResponseHandler(struct TableOfTables *tbl,
                                 const struct NDLComHeader *header,
                                 const void *payload,
                                 const struct NDLComExternalInterface *origin);

/**
 * @brief churn the data, baby
 *
 * - How to tell about success/error?
 * - what about cross-plattform printing?
 *
 * @param tbl the table of tables, will be modified
 */
struct tree reconstructTree(struct TableOfTables *tbl);

/**
 * @brief prints a graphviz representation of the tree to stdout
 * 
 * Output can be redirected into documents by pasing a custom function-pointer.
 */
void drawTreeAsDot(const struct tree *t, int (*printflike)(const char *, ...));

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONS_TREEDETECTION_H*/
