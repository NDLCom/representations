#include "represupport/RepresentationConfig.hpp"

using namespace represupport;

Config::Config(struct NDLComNode &node,
               const RepresentationsRegisterId firstDynamicRegisterId) {
    representationConfigInitDefault(&config, firstDynamicRegisterId);
}

void Config::register_c_Callback(const RepresentationId id,
                                 RepresentationMapperFunction callback,
                                 void *context) {
    representationMapperRegister(&config, id, callback, context);
}

void Config::registerHandler() {
    /* will also register the internal NDLComNodeHandler */
    representationConfigRegister(&config, &caller);
}

void Config::deregisterHandler() {
    /* will also deregister the internal NDLComNodeHandler */
    representationConfigDeregister(&config);
}
