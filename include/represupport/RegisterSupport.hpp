#ifndef REPRESUPPORT_REGISTERSUPPORT_HPP
#define REPRESUPPORT_REGISTERSUPPORT_HPP

#include "represupport/RegisterSupport.h"

/**
 * I am actually not very happy with usage of "throw"... embedded systems need
 * simpler c++... but then they can use the c-interface...
 */
#include <stdexcept>
#include <atomic>

/**
 * this file provides a c++ class for a "register". in the end you create an
 * object like this:
 *

    // note: this struct is normally contained in the "class RepresentationConfig".
    struct RegisterStorage storage;
    ...
    class RegisterDynamic<uint16_t> myDynamicRegister(
            &storage, "my description");

    // or, for static registers:
    class RegisterStatic<float> myStaticRegister(
            &storage, robotconfig::ThePredefinedRegisterId);

    // or rely on the factory-function provided by RepresentationConfig:
    auto r config.lock()->createStaticRegister(robotconfig::ThePredefinedRegisterId);

 *
 * In order to create a new, derived implementation for a custom static
 * register with a custom write-callback do something like this:
 * 

    class MrReg : public represupport::RegisterStatic<float> {
       MrReg(struct RegisterStorage *storage,
             RepresentationsRegisterId registerId, const T init = T()):
                RegisterStatic<float>(storage, registerId, init) {};
        void writeCallback(
            struct RegisterInformation *info,
            const RepresentationsRegisterValue *toBeWrittenFrom) override {
            if (getValue() == 13.f) {
                RegisterBase::writeCallback(info, toBeWrittenFrom);
            }
            return;
        };
    };
    auto p = config.lock()->createRegister<MrReg>();

 * 
 * 
 */
namespace represupport {

/**
 * @brief This is the c++ version of the "RegisterInformation" struct
 *
 * It can essentially replace the CREATE_STATIC_REGISTER macros and the manual
 * call to "registerStorageAdd", which are used in the c-level api.
 *
 * This class automatically adds its own RegisterInformation struct to the
 * given RegisterStorage upon creation. The dtor shouldn't exist as removing a
 * register is not possible. Please do not hapharzardly create and destory this
 * object -- keep it alive once it was created for as long as your process is
 * running. This can be achieved by using a factory function like
 * "RepresentationConfig::createRegister" for example.
 *
 * This class uses the "context" pointer of the struct RegisterInformation to
 * be able to obtain c++ objects in the c-callback. If you want/need to attach
 * context to a specific register just derive a class as descendend of
 * RegisterBase.
 *
 * Note that this base-class does not provide an actual register yet, it
 * consists of mainly just some scaffolding.
 */
class RegisterBase {
  public:
    RegisterBase(struct RegisterStorage *storage, 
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
     *
     * NOTE: if you derive from this class and reimplement the callbacks and
     * access state within another thread YOU have to take care to properly
     * lock the access!
     */
    virtual void readCallback(const struct RegisterInformation *info,
                              RepresentationsRegisterValue *toBeReadInto) = 0;
    /** some for the write callback */
    virtual void
    writeCallback(struct RegisterInformation *info,
                  const RepresentationsRegisterValue *toBeWrittenFrom) = 0;

  private:
    /** wrapper functions to translate from c-level api into c++ */
    static void readCallbackWrapper(const struct RegisterInformation *info,
                                    RepresentationsRegisterValue *toBeReadInto);
    /** wrapper functions to translate from c-level api into c++ */
    static void
    writeCallbackWrapper(struct RegisterInformation *info,
                         const RepresentationsRegisterValue *toBeWrittenFrom);

    /**
     * contract: never ever need to change this variable!
     * 
     * declared _before_ the info-struct, so that "props" is already usable
     * when "info" is being initialized.
     */
    const struct RegisterInformationProps props;
    /**
     * stores actual properties of the Register, which are queried from the
     * c-level API.
     *
     * does not need locking per se, as it is seldom written to?
     * 
     * would be nice to pull-off some ninja, so that this member is only
     * writable by the constructor...
     */
    struct RegisterInformation info;
};

/**
 * very important: the default implementation of the template is to have the
 * type "ERROR", as only the 8 specialized types are supported!
 */
template <typename T>
struct fundamentalTypeToRegisterType
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_ERROR> { };
/**
 * here come the 8 different specializations for the "type to id" converter:
 * 
 * - four signed int (8, 16, 32 and 64)
 * - four unsigned int (8, 16, 32 and 64)
 * - two floating point (float+double)
 */
/** signed integers: */
template<> struct fundamentalTypeToRegisterType<int8_t>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_INT8> { };
template<> struct fundamentalTypeToRegisterType<int16_t>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_INT16> { };
template<> struct fundamentalTypeToRegisterType<int32_t>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_INT32> { };
template<> struct fundamentalTypeToRegisterType<int64_t>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_INT64> { };
/** unsigned integers: */
template<> struct fundamentalTypeToRegisterType<uint8_t>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_UINT8> { };
template<> struct fundamentalTypeToRegisterType<uint16_t>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_UINT16> { };
template<> struct fundamentalTypeToRegisterType<uint32_t>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_UINT32> { };
template<> struct fundamentalTypeToRegisterType<uint64_t>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_UINT64> { };
/** floating point: */
template<> struct fundamentalTypeToRegisterType<float>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_SINGLEFLOAT> { };
template<> struct fundamentalTypeToRegisterType<double>
    : std::integral_constant<RepresentationsRegisterType, REPRESENTATIONS_REGISTER_DOUBLEFLOAT> { };

extern const char registerType_c_name_uint8[];
extern const char registerType_c_name_uint16[];
extern const char registerType_c_name_uint32[];
extern const char registerType_c_name_uint64[];
extern const char registerType_c_name_int8[];
extern const char registerType_c_name_int16[];
extern const char registerType_c_name_int32[];
extern const char registerType_c_name_int64[];
extern const char registerType_c_name_singleFloat[];
extern const char registerType_c_name_doubleFloat[];

/**
 * template-based "type to string" conversion for the fundamental c-types
 * supported by the register framework. could use the c++ provided type_info
 * subsystem, but this seems to excessive for just printing 8 strings.
 */
template <typename T> struct fundamentalTypeToCTypeName {};
template <>
struct fundamentalTypeToCTypeName<uint8_t>
    : std::integral_constant<const char *, registerType_c_name_uint8> {};
template <>
struct fundamentalTypeToCTypeName<uint16_t>
    : std::integral_constant<const char *, registerType_c_name_uint16> {};
template <>
struct fundamentalTypeToCTypeName<uint32_t>
    : std::integral_constant<const char *, registerType_c_name_uint32> {};
template <>
struct fundamentalTypeToCTypeName<uint64_t>
    : std::integral_constant<const char *, registerType_c_name_uint64> {};
template <>
struct fundamentalTypeToCTypeName<int8_t>
    : std::integral_constant<const char *, registerType_c_name_int8> {};
template <>
struct fundamentalTypeToCTypeName<int16_t>
    : std::integral_constant<const char *, registerType_c_name_int16> {};
template <>
struct fundamentalTypeToCTypeName<int32_t>
    : std::integral_constant<const char *, registerType_c_name_int32> {};
template <>
struct fundamentalTypeToCTypeName<int64_t>
    : std::integral_constant<const char *, registerType_c_name_int64> {};
template <>
struct fundamentalTypeToCTypeName<float>
    : std::integral_constant<const char *, registerType_c_name_singleFloat> {};
template <>
struct fundamentalTypeToCTypeName<double>
    : std::integral_constant<const char *, registerType_c_name_doubleFloat> {};

/**
 * lookup of "unionType to string" can only be done at runtime, as we have to
 * check the actual value inside memory and compare it to the compiled-in type
 * of T. this function uses simple switch-case construct to return a const-char
 * string.
 */
const std::string registerValueToRegisterTypeName(const RepresentationsRegisterValue *val);

/**
 * templated typeId-vs-T checker. will throw up its hand in the air!
 */
template <typename T> void checkUnion(const RepresentationsRegisterValue *val) {
    if (val->type != fundamentalTypeToRegisterType<T>::value) {
        throw std::runtime_error(
            "mismatched registerType: union contains type '" +
            registerValueToRegisterTypeName(val) + "' while '" +
            std::string(fundamentalTypeToCTypeName<T>::value) +
            "' was expected");
    }
}

/**
 * more template magic...  struct with static access-functions to convert data
 * between the RepresentationsRegisterValue union and an actual T.
 */
// decl:
template <typename T> struct accessUnion  {
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           T toBeWrittenFrom);
    static T readUnion(const RepresentationsRegisterValue *toBeReadFrom);
};
// spcl, 4 unsigned integers:
template <> struct accessUnion<uint8_t> {
    typedef uint8_t f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.uint8 = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.uint8;
    };
};
template <> struct accessUnion<uint16_t> {
    typedef uint16_t f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.uint16 = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.uint16;
    };
};
template <> struct accessUnion<uint32_t> {
    typedef uint32_t f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.uint32 = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.uint32;
    };
};
template <> struct accessUnion<uint64_t> {
    typedef uint64_t f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.uint64 = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.uint64;
    };
};
// spcl: 4 signed integers
template <> struct accessUnion<int8_t> {
    typedef int8_t f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.int8 = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.int8;
    };
};
template <> struct accessUnion<int16_t> {
    typedef int16_t f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.int16 = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.int16;
    };
};
template <> struct accessUnion<int32_t> {
    typedef int32_t f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.int32 = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.int32;
    };
};
template <> struct accessUnion<int64_t> {
    typedef int64_t f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.int64 = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.int64;
    };
};
// spcl: 2 floating points
template <> struct accessUnion<double> {
    typedef double f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.doubleFloat = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.doubleFloat;
    };
};
template <> struct accessUnion<float> {
    typedef float f_type;
    static void writeUnion(RepresentationsRegisterValue *toBeReadInto,
                           f_type toBeWrittenFrom) {
        toBeReadInto->type = fundamentalTypeToRegisterType<f_type>::value;
        toBeReadInto->as.singleFloat = toBeWrittenFrom;
    }
    static f_type readUnion(const RepresentationsRegisterValue *toBeReadFrom) {
        checkUnion<f_type>(toBeReadFrom);
        return toBeReadFrom->as.singleFloat;
    };
};

/**
 * deriving the "RegisterBase" to actually add a variable of the given type to
 * the class
 *
 * the possible instantiation-types are determined by enable_if against the
 * obtained type-id.
 *
 * The scalar value backed by this object is stored as "std::atomic" to allow
 * easy integration in multithreaded environments. otherwise, I hope no locking
 * is needed as the rest of the properties are seldom changed at runtime.
 * granted, a relatively optimistic way of engineering...
 */
template <typename T,
          /* "enable_if" takes care to only allow supported types.
           * TODO: use "std::enable_if_t" when c++14 is used */
          typename =
              typename std::enable_if<fundamentalTypeToRegisterType<T>::value !=
                                          REPRESENTATIONS_REGISTER_ERROR,
                                      void>::type>
class RegisterCommon : public RegisterBase {
  public:
    RegisterCommon(struct RegisterStorage *storage, const char *description,
                   RepresentationsRegisterId intendedRegisterId, const T init)
        : RegisterBase(storage, fundamentalTypeToRegisterType<T>::value,
                       description, intendedRegisterId),
          value(init){};

    virtual void readCallback(const struct RegisterInformation *info,
                              RepresentationsRegisterValue *toBeReadInto) {
        accessUnion<T>::writeUnion(toBeReadInto, getValue());
    };

    /** some for the write callback */
    virtual void
    writeCallback(struct RegisterInformation *info,
                  const RepresentationsRegisterValue *toBeWrittenFrom){
        setValue(accessUnion<T>::readUnion(toBeWrittenFrom));
    };

    /**
     * aand this is the memory which actually backs this register. to provide
     * thread-safety the value is stored in an atomic, so we don't have to care
     * about locking, as long as all the rest of the class-members are not
     * changed during runtime.
     */
    std::atomic<T> value;
    /**
     * simple getter and setter for the contained value. no references to avoid
     * out-of-scope or locking related problems
     */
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

// nice helpers

std::ostream &operator<<(std::ostream &o,
                         const RepresentationsRegisterValue &r);

template <typename T>
std::ostream &operator<<(std::ostream &o,
                         const represupport::RegisterCommon<T> &r);

#endif /*REPRESUPPORT_REGISTERSUPPORT_HPP*/
