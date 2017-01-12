#ifndef REPRESENTATIONS_ROUTINGTABLE_H
#define REPRESENTATIONS_ROUTINGTABLE_H

#include "representations/Representation.h"

/**
 * The possible values for the flag-byte "type"
 *
 * As the same messageId is reused for different sub-message-types to reduce
 * need of representationIds, the flag byte indicates further propertier of
 * this message.
 *
 * Additional ideas:
 * - write_lowerhalf + write_upperhalf
 * - reset
 */
#define REPRESENTATIONS_ROUTINGTABLE_REQUEST 0x01
#define REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF 0x02
#define REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF 0x04

/**
 * Type of identifier for a local interface in a device. It shall be stored in
 * the array which is sent upstream. By using one byte, each device can have up
 * to 254 distinct interfaces. Should be enough.
 */
typedef uint8_t RepresentationsRoutingInterfaceId;

/**
 * The reserved values which shall be used in the array sent upstream. Valid
 * interfaceIds are [0..254]. If a sending device has no information which of
 * its own interfaces to use to reach a deviceId the interfaceId is "unknown".
 *
 * For the "self entry", eg which interface to use to reach _its_own_ deviceId
 * the "unknown" values is also to be used.
 */
#define REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION                       \
    (RepresentationsRoutingInterfaceId - 1)

/**
 * @brief A packet to transmit the local routing table of a device
 *
 * To be used to reconstruct the global device-tree somewhere centrally
 *
 * To be sent after receiving a corresponding packet with "query"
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
     *  < 0xff: arbritrary "interface id"
     *    0xff: Unknown destination or "self entry"
     *
     * NOTE:
     * - It might be possible to use less than 8bit for the interfaceId in
     *   order to fit both halfes into one packet. This would work when using
     *   3bits or less... Which means not more than 8 local external
     *   interfaces...
     * - Using two distinct messageIds for query and response would make
     *   message sizes more efficient...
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
