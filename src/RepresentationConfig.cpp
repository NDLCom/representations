#include "repreSupport/RepresentationConfig.hpp"

using namespace representations;

void Config::register_c_Callback(const RepresentationId id,
                                 RepresentationMapperFunction callback,
                                 void *context) {
    representationMapperRegister(&config, id, callback, context);
}
