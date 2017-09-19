#ifndef REPRESENTATION_PACKET_HANDLER_HPP
#define REPRESENTATION_PACKET_HANDLER_HPP

#include "ndlcom/InternalHandler.hpp"
#include "represupport/RepresentationPacketHandler.h"

namespace represupport {

/**
 * This is the base-class for a custom "PacketHandler"
 *
 * When giving the intended "RepresentationId" as second argument into the
 * parent ctor, the underlying code will take care to only call this objects
 * "handle" function when a packet with the matching packet-id is received.
 *
 * Reuses some structures of the "ndlcom" dependency. Hope noone minds. The
 * structure is just very similar.
 */
class PacketHandler
    : public ndlcom::InternalHandler<struct RepresentationConfig,
                                     struct RepresentationPacketHandler> {
  public:
    template <typename... Args>
    PacketHandler(struct RepresentationConfig &_caller, const RepresentationId id,
                  Args &&... args)
        : InternalHandler(_caller, internal, std::forward<Args>(args)...) {
        representationPacketHandlerInit(&internal, id, handleWrapper, this);
    }
    /**
     * can be used to transmit packets via the connected bridge
     *
     * uses the stored reference to the "caller", obtained from the
     * template-argument of the ndlcom::InternalHandler
     */
    void send(const RepresentationId id, const NDLComId receiverId,
              void *payload, const size_t dataLen);
    /**
     * To be called after ctor
     */
    void registerHandler() final;
    /**
     * To be called before dtor
     */
    void deregisterHandler() final;

  private:
    /** Intentionally kept private! */
    struct RepresentationPacketHandler internal;
};
} // namespace represupport

#endif /*REPRESENTATION_PACKET_HANDLER_HPP*/
