#include "represupport/RegisterSupport.hpp"

using namespace represupport;

RegisterBase::RegisterBase(struct RegisterStorage *storage, void *address,
                           RepresentationsRegisterType type,
                           const char *description,
                           RepresentationsRegisterId intendedRegisterId)
    /* "type" is stored as int8_t instead of the enum to preserve memory */
    : props({intendedRegisterId, (uint8_t)type, description}) {

    info.props = &props;
    info.readCallback = &readCallbackWrapper;
    info.writeCallback = &writeCallbackWrapper;
    info.context = this;
    info.address = address;

    RepresentationsRegisterId ret = registerStorageAdd(storage, &info);
    // check that everything is alright. maybe get rid of this throw...
    if (ret == REPRESENTATIONS_REGISTER_INVALID_ID) {
        throw std::runtime_error("RegisterBase: cannot create registerId " +
                                 std::to_string(intendedRegisterId));
    }
}

RepresentationsRegisterId RegisterBase::getRegisterId() const {
    return info.actualRegisterId;
}

void RegisterBase::readCallback(const struct RegisterInformation *info,
                                RepresentationsRegisterValue *toBeReadInto) {
    registerDefaultValueReadCallback(info, toBeReadInto);
}
void RegisterBase::writeCallback(
    struct RegisterInformation *info,
    const RepresentationsRegisterValue *toBeWrittenFrom) {
    registerDefaultValueWriteCallback(info, toBeWrittenFrom);
}

void RegisterBase::readCallbackWrapper(
    const struct RegisterInformation *info,
    RepresentationsRegisterValue *toBeReadInto) {
    // cast and call:
    class RegisterBase *self = static_cast<class RegisterBase *>(info->context);
    self->readCallback(info, toBeReadInto);
}

void RegisterBase::writeCallbackWrapper(
    struct RegisterInformation *info,
    const RepresentationsRegisterValue *toBeWrittenFrom) {
    // cast and call:
    class RegisterBase *self = static_cast<class RegisterBase *>(info->context);
    self->writeCallback(info, toBeWrittenFrom);
}

/**
 * very important: the default implementation of the template is "ERROR",
 * as only the 8 specialized types are supported!
 */
namespace represupport {
template <typename T>
RepresentationsRegisterType RegisterCommon<T>::getType() const {
    return REPRESENTATIONS_REGISTER_ERROR;
}
/**
 * here come the 8 different specializations for the "RegisterCommon" template class
 * - four signed int (8, 16, 32 and 64)
 * - four unsigned int (8, 16, 32 and 64)
 * - two floating point (float+double)
 */
/** signed int: */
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
/** unsigned int: */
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
/** floating point: */
template <> RepresentationsRegisterType RegisterCommon<float>::getType() const {
    return REPRESENTATIONS_REGISTER_SINGLEFLOAT;
}
template <> RepresentationsRegisterType RegisterCommon<double>::getType() const {
    return REPRESENTATIONS_REGISTER_DOUBLEFLOAT;
}
}
