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
    ownCache.emplace(std::make_tuple(header->mSenderId, r->mId),
                     ndlcom::IncomingPayload(header, payload, origin,
                                             std::chrono::system_clock::now()));
};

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
            it->second.receivedAt + maxAge;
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
        return it->second;
    }
};
