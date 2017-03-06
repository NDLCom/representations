#ifndef REPRESENTATION_REPRESENTATIONCONFIG_HPP
#define REPRESENTATION_REPRESENTATIONCONFIG_HPP

#include "ndlcom/InternalHandler.hpp"
#include "represupport/RepresentationSupport.h"

namespace represupport {

/**
 * this cpp-wrapper does basically provide nothing on its own except some
 * housekeeping ;-)
 *
 * NOTE: by directly inheriting "NodeHandlerBase" we state that we'll register
 * the c-level callback ourselves... dangerous terretory! Another reason is
 * because we have to implement the "registerHandler" outselfes.
 */
class Config : public ndlcom::NodeHandlerBase {
  public:
    Config(struct NDLComNode &node,
           const RepresentationsRegisterId firstDynamicRegisterId,
           RepresentationTimestamp (*timeStamper)());

#ifdef __linux
    Config(struct NDLComNode &node,
           const RepresentationsRegisterId firstDynamicRegisterId);
#endif

    ~Config() {
        // TODO:destroy owned handers?
    }

    /**
     * careful... multithreading... eieiei...
     */
    RepresentationTimestamp getCurrentTimestamp() const;


    // this is the default "send" method. dont want this!
    void send(const NDLComId receiverId, const void *payload,
              const size_t length) = delete;

    // will only transmit when registered to a NDLComNode
    void send(const RepresentationId id, const NDLComId receiverId,
              void *payload, const size_t dataLen) {
        representationSend(&config, id, receiverId, payload, dataLen);
    }

    void registerHandler() override final;
    void deregisterHandler() override final;

    /**
     * register additional callbacks.
     * 
     * NOTE: a number of callbacks are present by default!
     * - Ping
     * - RegisterValueWrite, RegisterValueQuery, RegisterDescriptionQuery
     * - RepresentationsRoutingTable (only handles requests...)
     *
     * Only one callback can be present for each mBase-id...
     */
    void register_c_Callback(const RepresentationId id,
                             RepresentationMapperFunction callback,
                             void *context);

  public:
    struct RepresentationConfig config;
};

}

#endif /*REPRESENTATION_REPRESENTATIONCONFIG_HPP*/
