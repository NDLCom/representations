#ifndef REGISTERSUPPORT_H
#define REGISTERSUPPORT_H

#include "representations/Register.h"

#include "ndlcom/list.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/**
 * Special reserved register ids.
 *
 * Dangerous to use em wrong!
 */
#define REPRESENTATIONS_REGISTER_DYNAMIC_ID (RepresentationsRegisterId)(-1)
#define REPRESENTATIONS_REGISTER_INVALID_ID (RepresentationsRegisterId)(-2)

/** forward decl */
struct RepresentationConfig;

/**
 * @brief Unchangeable properties of a Register
 *
 * For static registers this shall be read-only on the language level
 */
struct RegisterInformationProps {
    /**
     * @brief Set to REPRESENTATIONS_REGISTER_DYNAMIC_ID for dynamic registers,
     *        or the actual static register id
     *
     * The _intended_ registerId to use. Set to the special value of
     * "REGISTER_DYNAMIC_REGISTER_ID" if a non static ID is intented, so that a
     * suitable one will be chosen and used during the call to
     * "registerStorageAdd()". Otherwise an allocated static registerId is
     * uses, assigned from the RobotConfig database for example.
     */
    RepresentationsRegisterId intendedRegisterId;
    /**
     * Valuetype identifier, @see representations/Register.h
     *
     * Not storing as full enum to safe some space.
     */
    uint8_t type;
    /**
     * A string describing the register. Keep it not to too long, but
     * informative. Can also be NULL, for no description present.
     */
    const char *description;

/**
 * values? scales? bits? these are not part of the register per se, but...
 * essentially go by the xsd: min? max? default? unit? editor?
 * defaultScale?
 */
#if 0
    RepresentationsRegisterValue minValue;
    RepresentationsRegisterValue maxValue;
    RepresentationsRegisterValue defaultValue;
#endif
};

struct RegisterInformation;
/**
 * @brief callbacks for every register ("read" and "write"), called by handler
 *
 * NOTE:
 * - having "variable" as const for the readCb is stupid? Callbacks might want
 *   to update this location, so that the defaultReadCb can be called
 *   afterwards?
 *
 * @param value The value contained in the RegisterValueQuery/Write packet
 * @param variable The memory pointed to by the "address" field
 * @param context The value stored in "context"
 */
/* typedef void (*RepresentationsRegisterReadCallback)( */
/*     RepresentationsRegisterValue *value, const void *variable, void *context); */
/* typedef void (*RepresentationsRegisterWriteCallback)( */
/*     const RepresentationsRegisterValue *value, void *variable, void *context); */

/**
 * Callback has all pointers, can check limits as well?
 *
 * The "type" field in the passed RepresentationsRegisterValue will be set
 * correctly before calling.
 *
 * return value?
 * - true: copy data from "toBeWritten" into "info->address"
 * - false: nothing (this is effectively a "ROM" register)
 */
typedef void (*RepresentationsRegisterWriteCallback)(
    struct RegisterInformation *info,
    const RepresentationsRegisterValue *toBeWrittenFrom);
/**
 *
 * The "type" field in the received RepresentationsRegisterValue will be
 * checked against the value stored in the Info-struct before calling.
 *
 * return value?
 * - true: copy data from "info->address" into "toBeReadInto"
 * - false: nothing
 *
 * send correct response packet in any case
 */
typedef void (*RepresentationsRegisterReadCallback)(
    const struct RegisterInformation *info,
    RepresentationsRegisterValue *toBeReadInto);

/**
 * Reads from the specified "address" into the passed "value"
 *
 * Forward decl needed by the macros
 *
 * @param value to be tranmitted value
 * @param variable pointer to memory location represented by this register.
 *                 read from here into the "value"
 * @param context What was set in "context" of the info-struct
 */
void registerDefaultValueReadCallback(
    const struct RegisterInformation *info,
    RepresentationsRegisterValue *toBeReadInto);

/**
 * Writes into the specified "address" from the passed "value"
 *
 * Forward decl needed by the macros
 *
 * @param value newly received value
 * @param variable pointer to memory location represented by this register.
 *                 write the new value here.
 * @param context What was set in "context" of the info-struct
 */
void registerDefaultValueWriteCallback(
    struct RegisterInformation *info,
    const RepresentationsRegisterValue *toBeWrittenFrom);

/**
 * @brief Structure with information about a _single_ register
 *
 * NOTE: It would be nice to keep this struct as a "const static" in memory, as
 * registers going during runtime are not supported at all. Once this struct is
 * assigned a registerId during registration, it has to stay as it is to not
 * confuse other devices.
 *
 * If a user wants to register (SIC!) a register, he has to create one of these
 * structs as a static variable in his code and provide its pointer when
 * calling "registerStorageAdd()".
 *
 * TODO:
 * - persistent storage? write-to-flash, read-from-flash?
 */
struct RegisterInformation {
    /**
     * Address of a backed variable. Having only the address allows to keep the
     * data possibly anywhere, and not as part of this struct.
     */
    void *address;
    /**
     * Will be called before a RegisterValueQuery is performed
     *
     * Can be used to actively read a "fresh" value in case the register
     * represents a volatile state.
     *
     * When this pointer is zero, no data is put into the "Value" sent back.
     * Will report effectively zero for the register.
     */
    RepresentationsRegisterReadCallback readCallback;
    /**
     * Will be called after a RegisterValueWrite has been actually performed.
     *
     * Can be used to reset the value after the write.
     *
     * When pointer is zero no writes will be performed.
     */
    RepresentationsRegisterWriteCallback writeCallback;
    /**
     * This context-pointer will be passed into the two callbacks upon
     * invocation.
     */
    void *context;
    /**
     * non-changable properties, possibly generated from da static database
     */
    struct RegisterInformationProps const *props;
    /**
     * The registerId under which this register is known to the outside world.
     *
     * This is value is the same as in "props->intendedRegisterId" for static
     * registers or will be choosen in registerStorageAdd() for dynamic
     * registers.
     */
    RepresentationsRegisterId actualRegisterId;
    /**
     * When a register is added using registerStorageAdd() it will be inserted
     * into a linked list, which needs an anchor-point
     */
    struct list_head list;
};

/**
 * @brief Information database about all registers inside one device
 */
struct RegisterStorage {
    /**
     * Where is the first dynamic register. Need the number to be able to count
     * up correctly for new registerIds when adding dynamic registers, which
     * will be continously incremented (starting from this number) when added
     * to the storage.
     *
     * Can be obtained from RobotConfig.
     */
    RepresentationsRegisterId mostRecentDynamicRegisterId;
    /**
     * Using linked list to get rid of compile-time allocated storage.
     *
     * Unoptimized lookup of a RegisterInformation for a given RegisterId has
     * similar complexity: Both would need to traverse the storage to search
     * for a given entry.
     */
    struct list_head registerList;
};

/**
 * @brief Prepare the storage memory in the database
 *
 * @param storage database to use
 * @param firstDynamicReg Can be obtained from RobotConfig for example
 */
void registerStorageInit(struct RegisterStorage *storage,
                         const RepresentationsRegisterId firstDynamicReg);

/**
 * @brief Add new entry into database
 *
 * @param storage Database to use
 * @param entry Entry to add to linked list of the database
 *
 * @return the actual registerId which was used for the given register, needed
 *         for dynamic registers
 */
RepresentationsRegisterId registerStorageAdd(struct RegisterStorage *storage,
                                             struct RegisterInformation *entry);

/**
 * @brief Lookup of the given registerId in linked list
 *
 * @param storage The database to use
 * @param actualRegisterId The registerId to search
 *
 * @return pointer to corresponding RegisterInformation (or zero)
 */
struct RegisterInformation *
registerInfoForId(const struct RegisterStorage *storage,
                  const RepresentationsRegisterId actualRegisterId);

/**
 * @brief Writing to "RegisterInformation", read from void-pointer
 *
 * Chooses the cast based on "mType" of the RegisterInformation at runtime.
 *
 * @param from Memory location to access when reading bytes. Be sure thats its
 *             large enough!
 * @param to Holds type-information and storage location for written bytes
 */
void registerConvertPointerToInfo(const void *from,
                                  struct RegisterInformation *to);

/**
 * @brief Writing to void-pointer, read from a "RegisterInformation"
 *
 * Chooses the cast based on "mType" of the RegisterInformation at runtime
 *
 * @param from Holds type-information and storage location for reading bytes
 * @param to Location to access when writing bytes
 */
void registerConvertInfoToPointer(const struct RegisterInformation *from,
                                  void *to);

/**
 * some mapping-defines to get from one to the other via string-expansion at
 * preprocessor-time.
 */
/* unsigned integers */
#define CTYPE_REPRESENTATIONS_REGISTER_UINT8 uint8_t
#define REGID_uint8_t REPRESENTATIONS_REGISTER_UINT8
#define CTYPE_REPRESENTATIONS_REGISTER_UINT16 uint16_t
#define REGID_uint16_t REPRESENTATIONS_REGISTER_UINT16
#define CTYPE_REPRESENTATIONS_REGISTER_UINT32 uint32_t
#define REGID_uint32_t REPRESENTATIONS_REGISTER_UINT32
#define CTYPE_REPRESENTATIONS_REGISTER_UINT64 uint64_t
#define REGID_uint64_t REPRESENTATIONS_REGISTER_UINT64
/* signed integers */
#define CTYPE_REPRESENTATIONS_REGISTER_INT8 int8_t
#define REGID_int8_t REPRESENTATIONS_REGISTER_INT8
#define CTYPE_REPRESENTATIONS_REGISTER_INT16 int16_t
#define REGID_int16_t REPRESENTATIONS_REGISTER_INT16
#define CTYPE_REPRESENTATIONS_REGISTER_INT32 int32_t
#define REGID_int32_t REPRESENTATIONS_REGISTER_INT32
#define CTYPE_REPRESENTATIONS_REGISTER_INT64 int64_t
#define REGID_int64_t REPRESENTATIONS_REGISTER_INT64
/* floating point values */
#define CTYPE_REPRESENTATIONS_REGISTER_DOUBLEFLOAT double
#define REGID_double REPRESENTATIONS_REGISTER_DOUBLEFLOAT
#define CTYPE_REPRESENTATIONS_REGISTER_SINGLEFLOAT float
#define REGID_float REPRESENTATIONS_REGISTER_SINGLEFLOAT

/**
 * mapping-macro to convert the "register type" enum into an actual "c
 * typename". can be used for variable declarations.
 *
 * converts something like "REPRESENTATIONS_REGISTER_UINT8" to "uint8_t"
 */
#define REGISTERTYPE_TO_CTYPE(value) CTYPE_##value
/**
 * convert the "c typename" to a value of the "register type" enum. can be used
 * in lookups
 *
 * converts something like "uint8_t" to "REPRESENTATIONS_REGISTER_UINT8"
 */
#define CTYPE_TO_REGISTERTYPE(value) REGID_##value

/**
 * creates a new variable of static linkage of given type and name
 *
 * Used to provide an actual memory location needed when creating a register
 *
 * NOTE: initializes to given value!
 */
#define CREATE_REGISTER_VAR(cType, varName, initialValue)                      \
    static cType varName = initialValue;

/**
 * some naming conversions. to have common prefixed names for different
 * auto-created symbols.
 *
 * we'll use the abstract word "registerName" to derive all types of variable
 * names when calling one of the later defines.
 */
#define REGISTERNAME_TO_VARNAME(registerName) regVar_##registerName
#define REGISTERNAME_TO_INFONAME(registerName) regInfo_##registerName
#define REGISTERNAME_TO_PROPSNAME(registerName) regProps_##registerName
#define REGISTERNAME_TO_READ_CB(registerName) regReadCb_##registerName
#define REGISTERNAME_TO_WRITE_CB(registerName) regWriteCb_##registerName

#define REGISTER_ASSIGN(registerName, value)                                   \
    REGISTERNAME_TO_VARNAME(registerName) = value

/**
 * macro to convert a "registerName" to the callback signature
 *
 * Macro can be invoked independently from the location of the register-define.
 * The linker, not the compiler, will put everything together. C at its best!
 *
 * NOTE: This is the central place to change the callback-signature
 *
 * the one for "read":
 */
#define REGISTER_READ_CB(registerName)                                         \
    void REGISTERNAME_TO_READ_CB(registerName)(                                \
        RepresentationsRegisterValue * value, const void *variable,            \
        void *context)
#define REGISTER_WRITE_CB(registerName)                                        \
    void REGISTERNAME_TO_WRITE_CB(registerName)(                               \
        const RepresentationsRegisterValue *value, void *variable,             \
        void *context)

/**
 * @brief
 *
 * Macro to declare two "weak" symbols. No additional function is created, but
 * their names can be used to initialize the "struct RegisterInformation". As
 * long as no real function with the identical signature exists, these symbols
 * here will just be zero.
 *
 * So to actually implement one of the callback-functions (for example
 * enforcing the value to be always zero) declare them later like so:
 *

 REGISTER_READ_CB(testtetst) {
    *info->mAddress = 0;
 }


 *
 * TODO: maybe make the arguments and returnvalue of the callbacks typed in a
 * more intelligent manner?  could provide "currentVar" and "oldVar" in the two
 * variants.
 */
#if 0
#define CREATE_REGISTER_WEAK_CBS(registerName)                                 \
    REGISTER_READ_CB(registerName) __attribute__((weak));                      \
    REGISTER_WRITE_CB(registerName) __attribute__((weak));
#endif

/**
 * @brief declare and define constant properties of register
 *
 * creates a variable and initialize with the given members.
 */
#define CREATE_REGISTER_PROPS(propsName, registerId, cType, registerDesc)      \
    const static struct RegisterInformationProps propsName = {                 \
        registerId, CTYPE_TO_REGISTERTYPE(cType), registerDesc};

/**
 * @brief declare and define the runtime-information for a register
 *
 * needs to be "static" because...
 *
 * The runtime-info contains a lot of of pointers, the callbacks as well as the
 * linked-list anchors.
 */
#define CREATE_REGISTER_INFO(infoName, address, readCallback, writeCallback,   \
                             context, propsPointer, actualRegisterId)  \
    static struct RegisterInformation infoName =                               \
        {/** explicit casting, required by the gcc-4.8 of psoc creator... */   \
         ((void *)address),                                                    \
         readCallback,                                                         \
         writeCallback,                                                        \
         ((void *)context),                                            \
         propsPointer,                                                         \
         actualRegisterId,                                                     \
         {(struct list_head *)((void *)0), (struct list_head *)((void *)0)}};

/**
 * @brief declare and define a complete register
 *
 * Tying the const and non-const parts of a "register" together with one macro.
 */
#define CREATE_REGISTER(cType, registerName, address, registerId,              \
                        readCallback, writeCallback, registerDesc)             \
    CREATE_REGISTER_PROPS(REGISTERNAME_TO_PROPSNAME(registerName), registerId, \
                          cType, (const char *)registerDesc)                   \
    CREATE_REGISTER_INFO(REGISTERNAME_TO_INFONAME(registerName), address,      \
                         readCallback, writeCallback, ((void *)0),             \
                         &REGISTERNAME_TO_PROPSNAME(registerName), registerId)

/**
 * @brief Standard macro for static and dynamic registers backed by variable
 *
 * - Declare actual static variable "regVar_$name" to be used for the register,
 *   initialize it to zero. This is where the current value of a register will
 *   be stored.
 * - A "RegisterInformationProps" as well as a "RegisterInformation"
 *   struct, holding all relevant info of the register.
 * - Two callbacks with weak binding "regBeforeReadCallback_$name" and
 *   "regAfterWriteCallback_$name". If needed you can define the function later
 *   to make them be called.
 *
 * The function-pointers of symbols with weak binding are zero (hence not
 * present) when no additional symbol overwriting these weak symbols is
 * declared.
 *
 * NOTE: You still have to add this register to the database manually!
 */
#define CREATE_REGISTER_WITH_VAR(cType, registerName, initialValue,            \
                                 registerId, readCallback, writeCallback,      \
                                 registerDesc)                                 \
    CREATE_REGISTER_VAR(cType, REGISTERNAME_TO_VARNAME(registerName),          \
                        initialValue)                                          \
    CREATE_REGISTER(cType, registerName,                                       \
                    &REGISTERNAME_TO_VARNAME(registerName), registerId,        \
                    readCallback, writeCallback, registerDesc)

/**
 * Dynamic registers don't need a registerId
 */
#define CREATE_DYNAMIC_REGISTER_FULL(                                          \
    cType, registerName, address, readCallback, writeCallback, registerDesc)   \
    CREATE_REGISTER(cType, registerName, address,                              \
                    REPRESENTATIONS_REGISTER_DYNAMIC_ID, readCallback,         \
                    writeCallback, registerDesc)

/**
 * Use the "default" callbacks. Just a plain register, no fancy-pancy.
 */
#define CREATE_DYNAMIC_REGISTER(cType, registerName, address, registerDesc)    \
    CREATE_DYNAMIC_REGISTER_FULL(                                              \
        cType, registerName, address, &registerDefaultValueReadCallback,       \
        &registerDefaultValueWriteCallback, registerDesc)

/**
 * Additionally create a variable to hold the register
 */
#define CREATE_DYNAMIC_REGISTER_WITH_VAR(cType, registerName, initialValue,    \
                                         readCallback, writeCallback,          \
                                         registerDesc)                         \
    CREATE_REGISTER_VAR(cType, REGISTERNAME_TO_VARNAME(registerName),          \
                        initialValue)                                          \
    CREATE_DYNAMIC_REGISTER_FULL(cType, registerName,                          \
                                 &REGISTERNAME_TO_VARNAME(registerName),       \
                                 readCallback, writeCallback, registerDesc)

/**
 * Static registers don't need descriptions, won't be queried anyways.
 */
#define CREATE_STATIC_REGISTER_FULL(cType, registerName, address, registerId,  \
                                    readCallback, writeCallback)               \
    CREATE_REGISTER(cType, registerName, address, registerId, readCallback,    \
                    writeCallback, ((void *)0))

/**
 * use default callbacks
 */
#define CREATE_STATIC_REGISTER(cType, registerName, address, registerId)       \
    CREATE_STATIC_REGISTER_FULL(cType, registerName, address, registerId,      \
                                &registerDefaultValueReadCallback,             \
                                &registerDefaultValueWriteCallback)

/**
 * additionaly create variable
 */
#define CREATE_STATIC_REGISTER_WITH_VAR(cType, registerName, initialValue,     \
                                        registerId, readCallback,              \
                                        writeCallback)                         \
    CREATE_REGISTER_VAR(cType, REGISTERNAME_TO_VARNAME(registerName),          \
                        initialValue)                                          \
    CREATE_STATIC_REGISTER_FULL(cType, registerName,                           \
                                &REGISTERNAME_TO_VARNAME(registerName),        \
                                registerId, readCallback, writeCallback)

#if 0
/**
 * return true: defaultReadCb will be executed, copies data into "toBeSent"
 * return false: nothing
 */
int registerValueReadCb(struct RegisterInformation *info,
                        RepresentationsRegisterValue *toBeSent);
/**
 * return true: defaultWriteCb will be executed, copies data of "recentlyReceived"
 * return false: nothing
 */
int registerValueWriteCb(struct RegisterInformation *info,
                         RepresentationsRegisterValue *recentlyReceived);
#endif


#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REGISTERSUPPORT_H*/
