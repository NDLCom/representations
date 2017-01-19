#ifndef REPRESENTATION_REPRESENTATIONCONFIG_H
#define REPRESENTATION_REPRESENTATIONCONFIG_H

#include "ndlcom/InternalHandler.hpp"
#include "represupport/RepresentationSupport.h"

namespace represupport {

/**
 *
 * this cpp-wrapper does basically provide nothing on its own except some
 * housekeeping ;-)
 *
 * by inheriting "NodeHandlerBase" we state that we'll register the c-level
 * callback ourselves... dangerous terretory!
 */
class Config : public ndlcom::NodeHandlerBase {
  public:
// narf... is c++ a first class citizen?
#ifdef __linux
    Config(struct NDLComNode &node)
        : ndlcom::NodeHandlerBase(node, config.handler, "representations") {
        representationConfigInitDefault(&config, 0);
    }
#endif
    ~Config() {
   // TODO:destroy owned handers
    }

    // this is the default "send" method. dont want this!
    void send(const NDLComId receiverId, const void *payload,
              const size_t length) = delete;

    // will only transmit when registered to a NDLComNode
    void send(const RepresentationId id, const NDLComId receiverId,
              void *payload, const size_t dataLen) {
        representationSend(&config, id, receiverId, payload, dataLen);
    }

    void registerHandler() override final {
        /* will also register the internal NDLComNodeHandler */
        representationConfigRegister(&config, &caller);
    }
    void deregisterHandler() override final {
        /* will also deregister the internal NDLComNodeHandler */
        representationConfigDeregister(&config);
    }

    /**
     * register additional callbacks.
     * 
     * NOTE: a number of callbacks are present by default!
     * - Ping
     * - RegisterValueWrite, RegisterValueQuery, RegisterDescriptionQuery
     * - RepresentationsRoutingTable (only handles requests...)
     *
     * only one callback can be present for each mBase-id... this is likely to
     * change...
     */
    void register_c_Callback(const RepresentationId id,
                             RepresentationMapperFunction callback,
                             void *context);

  public:
    struct RepresentationConfig config;
};

}

#endif /*REPRESENTATION_REPRESENTATIONCONFIG_H*/
