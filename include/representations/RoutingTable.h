#ifndef REPRESENTATIONS_ROUTINGTABLE_H
#define REPRESENTATIONS_ROUTINGTABLE_H

#include "representations/Representation.h"

/**
 * The possible values for the flag-byte
 *
 * As the same messageId is reused for different sub-message-types to reduce
 * need of representationIds, the flag byte indicates further propertier of
 * this message.
 */
#define REPRESENTATIONS_ROUTINGTABLE_REQUEST 0x01
#define REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF 0x02
#define REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF 0x04

/**
 * Type of identifier for each local interface, to be stored in the array sent
 * upstream
 */
typedef uint8_t RepresentationsRoutingInterfaceId;

/**
 * The special entries which can be used
 */
#define REPRESENTATIONS_ROUTINGTABLE_SELF (RepresentationsRoutingInterfaceId)(-1)
#define REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION 0

/**
 * @brief The response-packet to transmit the dynamic routing table
 *
 * To be used to reconstruct the global device-tree.
 *
 * To be sent aber receiving a corresponding query
 */
struct RepresentationsRoutingTable {
    /** always needed for "representations"... */
    struct Representation mBase;
    /**
     * @brief flag-byte
     *
     * Request or Response? Lower or Upper half of the routing table?
     */
    uint8_t type;
    /**
     * @brief Part of the routing table of the sending device
     *
     * The possible entries are:
     *   0: Unknown destination
     * >=1: Local interfaceId where the respective deviceId can be reached
     *  -1: Self, at the location of the devices own deviceId
     *
     * NOTE:
     * - Using less than 8bit for the interfaceId in order to fit both halfes
     *   into one packet does only work when using 3bits or less... Which means
     *   not more than 8 local external interfaces. Sounds plenty in the
     *   moment, but...
     * - Using two distinct messageIds for query and response would make
     *   implementation easier and message sizes more efficient...
     *
     * TODO:
     * - Listen to Tobi...: What do the FPGA want/need?
     */
    RepresentationsRoutingInterfaceId halfOfRoutingTable[128];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct RoutingTable : public ::RepresentationsRoutingTable {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif
