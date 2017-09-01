#include "represupport/RegisterSupport.hpp"

#include <iostream>

using namespace represupport;

/* clang-format off */
// formatting disabled, humans are better than tools. in this case of bulkness
// at least.
namespace represupport {
// use this poor-many type-introspection instead of cpp's "type_info"
const char registerType_c_name_uint8[]       = "uint8_t";
const char registerType_c_name_uint16[]      = "uint16_t";
const char registerType_c_name_uint32[]      = "uint32_t";
const char registerType_c_name_uint64[]      = "uint64_t";
const char registerType_c_name_int8[]        = "int8_t";
const char registerType_c_name_int16[]       = "int16_t";
const char registerType_c_name_int32[]       = "int32_t";
const char registerType_c_name_int64[]       = "int64_t";
const char registerType_c_name_singleFloat[] = "float";
const char registerType_c_name_doubleFloat[] = "double";
// static strings for error reporting
const static std::string repreUint8       = "REPRESENTATIONS_REGISTER_UINT8";
const static std::string repreInt8        = "REPRESENTATIONS_REGISTER_INT8";
const static std::string repreUint16      = "REPRESENTATIONS_REGISTER_UINT16";
const static std::string repreInt16       = "REPRESENTATIONS_REGISTER_INT16";
const static std::string repreSingleFloat = "REPRESENTATIONS_REGISTER_SINGLEFLOAT";
const static std::string repreUint32      = "REPRESENTATIONS_REGISTER_UINT32";
const static std::string repreInt32       = "REPRESENTATIONS_REGISTER_INT32";
const static std::string repreDoubleFloat = "REPRESENTATIONS_REGISTER_DOUBLEFLOAT";
const static std::string repreUint64      = "REPRESENTATIONS_REGISTER_UINT64";
const static std::string repreInt64       = "REPRESENTATIONS_REGISTER_INT64";
const static std::string repreError       = "REPRESENTATIONS_REGISTER_ERROR";
// the actual function to return these:
const std::string registerValueToRegisterTypeName(const RepresentationsRegisterValue *val) {
    switch (val->type) {
        case 0:  return repreUint8;
        case 1:  return repreInt8;
        case 2:  return repreUint16;
        case 3:  return repreInt16;
        case 4:  return repreSingleFloat;
        case 5:  return repreUint32;
        case 6:  return repreInt32;
        case 7:  return repreDoubleFloat;
        case 8:  return repreUint64;
        case 9:  return repreInt64;
        case 255:return repreError;
        default: return "seriously invalid ("+std::to_string((int)val->type)+")";
    }
}
}
/* clang-format off */

RegisterBase::RegisterBase(struct RegisterStorage *storage, 
                           RepresentationsRegisterType type,
                           const char *description,
                           RepresentationsRegisterId intendedRegisterId)
    : /* "type" is stored in "props" as int8_t, not native enum, to preserve memory */
      props({intendedRegisterId, (uint8_t)type, description}),
      /* this looks scary, but the initialization of the "info" struct should
       * be done (due to the initializer list), when giving the pointer to the
       * info-struct into registerStorageAdd() to fill an additional member?
       *
       * also giving "nullptr" into the address field, as these cpp-classes are
       * built to be thread-safe (as possible...) by using std::atomic<T> to
       * store the actual value. this is different in the c-variant, where the
       * raw value-pointer is stored in the info struct to provide common
       * access.
       */
      info({nullptr, &readCallbackWrapper, &writeCallbackWrapper, this, &props,
            registerStorageAdd(storage, &info)}) {

    // check that everything is alright. maybe get rid of this throw...
    if (info.actualRegisterId == REPRESENTATIONS_REGISTER_INVALID_ID) {
        throw std::runtime_error("RegisterBase: cannot create registerId " +
                                 std::to_string(intendedRegisterId));
    }
}

RepresentationsRegisterId RegisterBase::getRegisterId() const {
    // should not need locking, as it is not supposed to be changed by anyone
    return info.actualRegisterId;
}

/*
void RegisterBase::readCallback(const struct RegisterInformation *info,
                                RepresentationsRegisterValue *toBeReadInto) {
    registerDefaultValueReadCallback(info, toBeReadInto);
}

void RegisterBase::writeCallback(
    struct RegisterInformation *info,
    const RepresentationsRegisterValue *toBeWrittenFrom) {
    // this operates on the pointer to an std::atomic... safe?
    registerDefaultValueWriteCallback(info, toBeWrittenFrom);
    // 
    // why have this class no "T" type information...?
    // 
    // adopt this?
    //registerWriteToUnionFromVoid(toBeReadInto, info->address);
}
*/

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
