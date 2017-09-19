#include "represupport/CachingIncomingPacketHandler.hpp"


using namespace represupport;

CachingIncomingPacketHandler::CachingIncomingPacketHandler(
    struct NDLComNode &node)
    : ndlcom::NodeHandler(node, "CachingIncomingPacketHandler"){};

void CachingIncomingPacketHandler::handle(
    const struct NDLComHeader *header, const void *payload,
    const struct NDLComExternalInterface *origin) {
    /**
     * because this handler is called for every passing packet (derived
     * from ndlcom::NodeHandler) we have to check if the packet is empty
     * (or badly malformed).
     */
    if (header->mDataLen < sizeof(struct Representation)) {
        return;
    }
    const Representation *r = (const Representation *)payload;
    /* emplace! patting on shoulders. */
    const InKey_t k = std::make_tuple(header->mSenderId, r->mId);
    ownCache[k].emplace_back(ndlcom::IncomingPayload(
        header, payload, origin, std::chrono::system_clock::now()));
    /**
     * throwing away too old messages. TODO: can this be optimized? use stl
     * algorithm... the deque is already sorted, so...
     *
     * the loop compares the difference of stored timestamps instead of
     * obtaining a new timestamp "now()".
     *
     * NOTE: do not use ">=" (but ">") as comperator, so that always at least
     * one packet remains in the queue.
     */
    while ((ownCache[k].back().receivedAt - ownCache[k].front().receivedAt) >
           keepTime) {
        ownCache[k].pop_front();
    }
};

// POC...
//
// stl for the win... this is so very easy...
std::vector<ndlcom::IncomingPayload>
CachingIncomingPacketHandler::getWindowedPackets(
    const NDLComId fromDeviceId, const RepresentationId packetId,
    std::chrono::time_point<std::chrono::system_clock> oldestTimepoint,
    std::chrono::time_point<std::chrono::system_clock> newestTimepoint) {
    // do not use the "[]" operator to access the map, otherwise a not-yet
    // existing queue would be default-created, which  increases the size of up
    // our cache...
    InCache_t::const_iterator d =
        ownCache.find(std::make_tuple(fromDeviceId, packetId));
    // in case we never saw anything: just return. no point in throwing
    if (d == ownCache.end()) {
        return std::vector<ndlcom::IncomingPayload>();
    }
    // find the first and last packet which are inside the timerange. As our
    // deque is sorted, this is enough.
    std::deque<ndlcom::IncomingPayload>::const_iterator oldest =
        std::find_if(d->second.cbegin(), d->second.cend(),
                  [oldestTimepoint](const ndlcom::IncomingPayload &p) {
                      return (p.receivedAt < oldestTimepoint);
                  });
    std::deque<ndlcom::IncomingPayload>::const_reverse_iterator newest =
        std::find_if(d->second.crend(), d->second.crbegin(),
                  [newestTimepoint](const ndlcom::IncomingPayload &p) {
                      return (p.receivedAt > newestTimepoint);
                  });
    // finally create a vector between these two elements
    return std::vector<ndlcom::IncomingPayload>(oldest, newest.base());
}

ndlcom::IncomingPayload
CachingIncomingPacketHandler::getPastPacket(const NDLComId fromDeviceId,
                                            const RepresentationId packetId,
                                            std::chrono::milliseconds maxAge) {
    auto it = ownCache.find(std::make_tuple(fromDeviceId, packetId));
    if (it == ownCache.end()) {
        /* check availability */
        throw std::runtime_error(
            "never received repreType '" + std::to_string(packetId) +
            "' from deviceId '" + std::to_string(fromDeviceId) + "'");
    } else {
        /* check the time */
        std::chrono::time_point<std::chrono::system_clock> now =
            std::chrono::system_clock::now();
        std::chrono::time_point<std::chrono::system_clock> point =
            it->second.back().receivedAt + maxAge;
        if (now > point) {
            throw std::runtime_error(
                "found a packet from deviceId '" +
                std::to_string(fromDeviceId) + "' and repreType '" +
                std::to_string(packetId) + "', but it is " +
                std::to_string(
                    std::chrono::duration_cast<std::chrono::milliseconds>(now -
                                                                          point)
                        .count()) +
                "ms too old");
        }
        /**
         * TODO: if we would have a runtime function like
         * "RepreIdHasDynamicSize(packetId)" we could do even better
         * checking... would be nice to have the size-check _before_ the
         * age check, as a wrong size is much more serious...
         */
        return it->second.back();
    }
};
