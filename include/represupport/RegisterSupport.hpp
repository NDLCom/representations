#ifndef REPRESUPPORT_REGISTERSUPPORT_HPP
#define REPRESUPPORT_REGISTERSUPPORT_HPP

#include "represupport/RegisterSupport.h"

// TODO: not happy with usage of "throw"... embedded systems need simpler c++...
#include <stdexcept>

/**
 * this file provides a c++ class for a "register". in the end you create an object like this:

    // note: this struct is normally contained in the "class RepresentationConfig".
    struct RegisterStorage storage;
    ...
    class RegisterDynamic<uint16_t> myDanymicRegister(
            &storage, "my description");

    // or, for static registers:
    class RegisterStatic<float> myStaticRegister(
            &storage, robotconfig::ThePredefinedRegisterId);

 */
namespace represupport {

/**
 * this is the c++ version of the  "RegisterInformation" struct
 *
 * can essentially replace the CREATE_STATIC_REGISTER macros and the manual
 * call to "registerStorageAdd".
 *
 * this class automatically adds its own RegisterInformation struct to the
 * given RegisterStorage upon creation. The dtor shouldn't exist as removing a
 * register is not possible. so do not hapharzardly create and destory this
 * object -- keep it alive for as long as your process is running. this can be
 * achieved by using "RepresentationConfig::createRegister" for example.
 *
 * this class uses the "context" pointer of the c struct. if you want/need to
 * attach context to a specific register just derive class as descendend of
 * RegisterBase.
 *
 * note that this base-class does not provide an actual register yet. this is only scaffolding.
 */
class RegisterBase {
  public:
    RegisterBase(struct RegisterStorage *storage, void *address,
                 RepresentationsRegisterType type, const char *description,
                 RepresentationsRegisterId intendedRegisterId);

    /**
     * once a "Register" was created it shall never be removed. other devices
     * might have queried its id+type and rely on it to _not_ change. to
     * clarify: there is intentionally no way to remove a register once it was
     * added.
     *
     * having no (or private) dtor does not work as nicely as it should,
     * combined with the factory-functions in represupport::Config. someone
     * will have to delete the object sometime in the future...
     */
    ~RegisterBase(){};//= delete;

    /**
     * this will return the registerId known for this register. this is
     * determined at configure-time for static registers and at "add-time" for
     * dynamic registers.
     */
    RepresentationsRegisterId getRegisterId() const;

    /**
     * this class always inserts its own callbacks before the "default"
     * callback so that deriving classes can overload. this is a slight
     * inefficiency, but meh.
     */
    virtual void readCallback(const struct RegisterInformation *info,
                              RepresentationsRegisterValue *toBeReadInto);
    /** some for the write callback */
    virtual void
    writeCallback(struct RegisterInformation *info,
                  const RepresentationsRegisterValue *toBeWrittenFrom);

  private:
    /** wrapper functions to translate from c-level api into c++ */
    static void readCallbackWrapper(const struct RegisterInformation *info,
                                    RepresentationsRegisterValue *toBeReadInto);
    /** wrapper functions to translate from c-level api into c++ */
    static void
    writeCallbackWrapper(struct RegisterInformation *info,
                         const RepresentationsRegisterValue *toBeWrittenFrom);

    /**
     * stores actual properties of the Register, which are queried from the
     * c-level API.
     */
    struct RegisterInformation info;
    /**
     * contract: never ever need to change this variable!
     */
    const struct RegisterInformationProps props;
};

/**
 * deriving the "RegisterBase" to actually add a variable of the given type to the class
 *
 * the possible types a determined by the explicit specializations, the RegisterSupport.cpp
 */
template <typename T> class RegisterCommon : public RegisterBase {
  public:
    RegisterCommon(struct RegisterStorage *storage, const char *description,
                   RepresentationsRegisterId intendedRegisterId, const T init)
        : RegisterBase(storage, &value, getType(), description,
                       intendedRegisterId),
          value(init){};

    /**
     * template-derived mapping of "c type" to "register type enum".  this
     * function is used to filled by the "const RegisterProps" struct.
     */
    RepresentationsRegisterType getType() const;

    /** aand this is the memory which actually backs this register: */
    T value;

    /** simple getter and setter for the contained value */
    T getValue() const { return value; }
    void setValue(const T val) { value = val; }
};

/**
 * a wrapper class to have a nice "dynamic" register, with added description
 *
 * the registerId is not to be chosen from the user, as it will be determined
 * by the register-backend during adding.
 *
 * note that the third ctor-argument can be used to give the register a
 * non-default default value.
 */
template <typename T> class RegisterDynamic : public RegisterCommon<T> {
  public:
    RegisterDynamic(struct RegisterStorage *storage, const char *description,
                    const T init = T())
        : RegisterCommon<T>(storage, description,
                            REPRESENTATIONS_REGISTER_DYNAMIC_ID, init){};
};

/**
 * wrapper ctor for "static" registers, where the intended registerId is known
 * a-priori. no description is attached for this type of register, as it will
 * be retrieved from the xml-database.
 */
template <typename T> class RegisterStatic : public RegisterCommon<T> {
  public:
    RegisterStatic(struct RegisterStorage *storage,
                   RepresentationsRegisterId registerId, const T init = T())
        : RegisterCommon<T>(storage, NULL, registerId, init){};
};
}

#endif /*REPRESUPPORT_REGISTERSUPPORT_HPP*/
