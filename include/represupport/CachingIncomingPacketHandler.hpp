#ifndef REPRESENTATION_CACHING_INCOMING_PACKET_HANDLER_HPP
#define REPRESENTATION_CACHING_INCOMING_PACKET_HANDLER_HPP

#include "ndlcom/Payload.hpp"
#include "ndlcom/NodeHandler.hpp"

#include "representations/Representation.h"
#include "representations/id.hpp"

#include <tuple>
#include <deque>
#include <unordered_map>

namespace represupport {

/**
 * store not only the single last packet in the map, but a deque of specified
 * time-range. discard very old packets at the end, prepend each new packet at
 * the front. or something. this allows to query for "time windows" with maxAge
 * and minAge, to return a vector of packets. could look like this:

    std::deque<ndlcom::IncomingPayload> getTimeWindowedPacket(
        const NDLComId fromDeviceId, const RepresentationId packetId,
        std::chrono::milliseconds maxAge,
        std::chrono::milliseconds minAge = std::chrono::milliseconds(0));

 */

/**
 * Provides a map of "NDLComId+RepreId" to "last received Packet".
 *
 * TODO: move this block into separate header? makes this one smaller, but
 * scatters knowledge around...
 */
typedef std::tuple<const NDLComId, const RepresentationId> InKey_t;
/** tooling to use our "std::tuple" based InKey_t in an std::unordered_map */
struct keyHash : public std::unary_function<InKey_t, std::size_t> {
    std::size_t operator()(const InKey_t &k) const {
        return std::get<0>(k) ^ std::get<1>(k);
    }
};
/** specialize for "InKey_t != InKey_t" relation for the std::unordered_map */
struct keyEqual : public std::binary_function<InKey_t, InKey_t, bool> {
    bool operator()(const InKey_t &k1, const InKey_t &k2) const {
        return ((std::get<0>(k1) == std::get<0>(k2)) &&
                (std::get<1>(k1) == std::get<1>(k2)));
    }
};
/**
 * and finally the actual database
 *
 * why is this using "unordered_map"? "map" would be sufficient?
 */
typedef std::unordered_map<InKey_t, std::deque<ndlcom::IncomingPayload>, keyHash, keyEqual>
    InCache_t;

/**
 * @brief Caching of all packets sent to us with "senderId+packetType"
 *
 * Has to derive from "ndlcom::NodeHandler" to see _all_ passing packets on
 * "this" Node. Stores each packet with the key "receiverId+repreType" into the
 * map.
 *
 * NOTE: due to how the key is organized, packets directed at the "ownSenderId"
 * and those directed at the NDLCOM_ADDR_BROADCAST will alias... please speak
 * if this is a problem. can be fixed, but needs some more lines of code...
 */
class CachingIncomingPacketHandler : public ndlcom::NodeHandler {
  public:
    /** nothing special in the ctor */
    CachingIncomingPacketHandler(struct NDLComNode &node);
    /**
     * will be called from the context of the bridge-thread for every passing
     * packet. it'll store it in a cache, with the key "receiverId+repreType"
     * for packets bigger than "sizeof(struct Representation)".
     */
    void handle(const struct NDLComHeader *header, const void *payload,
                const struct NDLComExternalInterface *origin) final ;
    /**
     * obtain a packet from the cache
     */
    ndlcom::IncomingPayload getPastPacket(const NDLComId fromDeviceId,
                                          const RepresentationId packetId,
                                          std::chrono::milliseconds maxAge) ;

    /**
     * allows to receive a range of packets, effectivly a "buffer" based on the
     * "receiveAt" time of each ndlcom::IncomingPayload.
     *
     * TODO: needs better testing, some condition might be wrong
     */
    std::vector<ndlcom::IncomingPayload> getWindowedPackets(
        const NDLComId fromDeviceId, const RepresentationId packetId,
        std::chrono::time_point<std::chrono::system_clock> oldestTimepoint,
        std::chrono::time_point<std::chrono::system_clock> newestTimepoint);

    /**
     * templated variant
     *
     * extracts the reprePacketId from T at compile time, added check if T is
     * statically sized.
     *
     * TODO: would be easily possible to return a
     * "represupport::TypedIncomingPayload<T>".  just "upcast" the untyped
     * ndlcom::Payload of getPastPacket
     */
    template <typename T>
    ndlcom::IncomingPayload getPastPacket(const NDLComId fromDeviceId,
                                          std::chrono::milliseconds maxAge) {
        auto retval = getPastPacket(
            fromDeviceId, represupport::RepreTypeToId<T>::value, maxAge);
        /* as far as I undestand compile-time programming a proper compiler
         * should remove this check for T without dynamic size. these are not
         * many, so a TODO: test this... */
        if (!represupport::RepreTypeHasDynamicSize<T>::value) {
            if (sizeof(T) != retval.payload.size()) {
                throw std::runtime_error(
                    "size mismatch for statically sized packet with "
                    "RepresentationId '" +
                    std::to_string(represupport::RepreTypeToId<T>::value) +
                    "', expected " + std::to_string(sizeof(T)) +
                    " but received " + std::to_string(retval.payload.size()));
            }
        }
        return retval;
    }
    /**
     * historical sidenote: this _was_ a reference to an external cache. did
     * not work. now it is our "own cache". does work.
     */
    InCache_t ownCache;

    const std::chrono::milliseconds keepTime = std::chrono::milliseconds(0);
};

} // namespace represupport

#endif /*REPRESENTATION_CACHING_INCOMING_PACKET_HANDLER_HPP*/
