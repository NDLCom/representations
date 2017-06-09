#include "represupport/RegisterSupport.hpp"

using namespace represupport;



namespace represupport {
template <> RepresentationsRegisterType RegisterCommon<int8_t>::getType() const {
    return REPRESENTATIONS_REGISTER_INT8;
}
template <> RepresentationsRegisterType RegisterCommon<int16_t>::getType() const {
    return REPRESENTATIONS_REGISTER_INT16;
}
template <> RepresentationsRegisterType RegisterCommon<int32_t>::getType() const {
    return REPRESENTATIONS_REGISTER_INT32;
}
template <> RepresentationsRegisterType RegisterCommon<int64_t>::getType() const {
    return REPRESENTATIONS_REGISTER_INT64;
}

template <> RepresentationsRegisterType RegisterCommon<uint8_t>::getType() const {
    return REPRESENTATIONS_REGISTER_UINT8;
}
template <> RepresentationsRegisterType RegisterCommon<uint16_t>::getType() const {
    return REPRESENTATIONS_REGISTER_UINT16;
}
template <> RepresentationsRegisterType RegisterCommon<uint32_t>::getType() const {
    return REPRESENTATIONS_REGISTER_UINT32;
}
template <> RepresentationsRegisterType RegisterCommon<uint64_t>::getType() const {
    return REPRESENTATIONS_REGISTER_UINT64;
}

template <> RepresentationsRegisterType RegisterCommon<float>::getType() const {
    return REPRESENTATIONS_REGISTER_SINGLEFLOAT;
}
template <> RepresentationsRegisterType RegisterCommon<double>::getType() const {
    return REPRESENTATIONS_REGISTER_DOUBLEFLOAT;
}
}
