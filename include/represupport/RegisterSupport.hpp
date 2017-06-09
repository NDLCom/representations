#ifndef REPRESUPPORT_REGISTERSUPPORT_HPP
#define REPRESUPPORT_REGISTERSUPPORT_HPP

#include "represupport/RegisterSupport.h"

#include <iostream>
#include <stdexcept>

namespace represupport {

class RegisterBase {
  public:
    RegisterBase(struct RegisterStorage *storage, void *address,
                 RepresentationsRegisterType type, const char *description,
                 RepresentationsRegisterId intendedRegisterId = -1)
        /* "type" is stored as int8_t instead of the enum to preserve memory */
        : props({intendedRegisterId, (uint8_t)type, description}) {

        info.props = &props;
        info.readCallback = &readCallbackWrapper;
        info.writeCallback = &writeCallbackWrapper;
        info.context = this;
        info.address = address;

        RepresentationsRegisterId ret = registerStorageAdd(storage, &info);
        // check that everything is alright
        if (ret == REPRESENTATIONS_REGISTER_INVALID_ID) {
            throw std::runtime_error("RegisterBase: cannot create registerId " +
                                     std::to_string(intendedRegisterId));
        }
    }

    /** once a "Register" was created it shall never be removed. other devices
     * might have queried its id+type and rely on it not to change.
     * 
     * having no dtor does not work with shared_ptr...
     */
    ~RegisterBase(){};//= delete;

    /**
     * this class always inserts its own callbacks before the "default"
     * callback so that deriving classes can overload this function.
     */
    virtual void readCallback(const struct RegisterInformation *info,
                              RepresentationsRegisterValue *toBeReadInto) {
        registerDefaultValueReadCallback(info, toBeReadInto);
    }
    virtual void
    writeCallback(struct RegisterInformation *info,
                  const RepresentationsRegisterValue *toBeWrittenFrom) {
        registerDefaultValueWriteCallback(info, toBeWrittenFrom);
    }

  private:
    /** wrapper functions to translate from c-level api into c++ */
    static void
    readCallbackWrapper(const struct RegisterInformation *info,
                        RepresentationsRegisterValue *toBeReadInto) {
        class RegisterBase *self =
            static_cast<class RegisterBase *>(info->context);
        self->readCallback(info, toBeReadInto);
    }
    static void
    writeCallbackWrapper(struct RegisterInformation *info,
                         const RepresentationsRegisterValue *toBeWrittenFrom) {
        class RegisterBase *self =
            static_cast<class RegisterBase *>(info->context);
        self->writeCallback(info, toBeWrittenFrom);
    }

    /**
     * store actual properties of the Register, which are queried from the
     * c-level API.
     */
    struct RegisterInformation info;
    /** contract: never ever need to change this variable! */
    const struct RegisterInformationProps props;
};

template <typename T> class RegisterCommon : public RegisterBase {
  public:
    RegisterCommon(struct RegisterStorage *storage, const char *description,
                   RepresentationsRegisterId intendedRegisterId, const T init)
        : RegisterBase(storage, &value, getType(), description,
                       intendedRegisterId),
          value(init){};

    // template-derived mapping of "c type" to "register type enum". we could
    // also read from the const "props" struct... well...
    RepresentationsRegisterType getType() const;

    // aand this is the memory which actually backs this register:
    T value;

    T getValue() const { return value; }
    void setValue(const T val) { value = val; }
};

template <typename T> class RegisterDynamic : public RegisterCommon<T> {
  public:
    RegisterDynamic(struct RegisterStorage *storage, const char *description,
                    const T init = T())
        : RegisterCommon<T>(storage, description, init,
                            REPRESENTATIONS_REGISTER_DYNAMIC_ID){};
};

template <typename T> class RegisterStatic : public RegisterCommon<T> {
  public:
    RegisterStatic(struct RegisterStorage *storage,
                   RepresentationsRegisterId registerId, const T init = T())
        : RegisterCommon<T>(storage, NULL, registerId, init){};
};
}

#endif /*REPRESUPPORT_REGISTERSUPPORT_HPP*/
