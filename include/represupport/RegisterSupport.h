#ifndef REGISTERSUPPORT_H
#define REGISTERSUPPORT_H

#include "representations/Register.h"

#include "ndlcom/list.h"
#include "ndlcom/Types.h"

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
 * @brief Unchangeable properties of a register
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
     * used, assigned from the RobotConfig database for example.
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
 * @param value to be transmitted value
 * @param variable pointer to the memory location represented by this register.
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
     * non-changable properties, possibly generated from a static database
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
 * @brief Send RegisterValueResponse of given registerId to given deviceId
 * 
 * This message is "fake" because there was no query received, which would
 * normally precede a response.
 *
 * Create and send a message which contains the current value, obtained by
 * calling the readCallback of the register.
 *
 * While this is actually a helper-function for registerValueQueryHandler(), it
 * can be useful for sending the current state after bootup for example, so that
 * the other end knows our current value.
 *
 * Note that an invalid registerId will cause a packet to be sent, with type
 * set to "ERROR". This is a quirk.
 *
 * @param config the config to use
 * @param receiverId ndlcom deviceId to send the message to
 * @param registerId the internal register id, either assigned by
 *                   robotconfig via define, or received as return value
 *                   form "commRegisterAdd()"
 */
void registerSendCurrentValue(const struct RepresentationConfig *config,
                              const NDLComId receiverId,
                              const RepresentationsRegisterId registerId);

/**
 * @brief Writing to "RegisterInformation", read from void-pointer
 *
 * Chooses the cast based on "mType" of the RegisterInformation at runtime.
 *
 * @param from Memory location to access when reading bytes. Be sure that its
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
#define REGISTERNAME_TO_DESCNAME(registerName) regDesc_##registerName
#define REGISTERNAME_TO_READ_CB(registerName) regReadCb_##registerName
#define REGISTERNAME_TO_WRITE_CB(registerName) regWriteCb_##registerName

#define REGISTER_ASSIGN(registerName, value)                                   \
    REGISTERNAME_TO_VARNAME(registerName) = value

#define CREATE_REGISTER_DESC(descName, registerDesc)                           \
    static const char descName[] = registerDesc;

/**
 * @brief declare and define constant properties of register
 *
 * Has to be "static" to be able to avert the "static initialisation order
 * fiasco" by calling this macro inside an initialization function. See
 * microDMSBoard.
 *
 * creates a variable and initialize with the given members.
 */
#define CREATE_REGISTER_PROPS(propsName, registerId, cType, registerDesc)      \
    static const struct RegisterInformationProps propsName = {                 \
        registerId, CTYPE_TO_REGISTERTYPE(cType), registerDesc};

/**
 * @brief declare and define the runtime-information for a register
 *
 * Has to be "static" to be able to avert the "static initialisation order
 * fiasco" by calling this macro inside an initialization function. See
 * microDMSBoard.
 *
 * The runtime-info contains a lot of of pointers, the callbacks as well as the
 * linked-list anchors.
 *
 * NOTE: although this "info" struct may contain a seemingly valid "registerId"
 * for static registers, you sill have to register the register at the storage.
 */
#define CREATE_REGISTER_INFO(infoName, address, readCallback, writeCallback,   \
                             context, propsPointer, actualRegisterId)          \
    static struct RegisterInformation infoName =                                      \
        {/** explicit casting, required by the gcc-4.8 of psoc creator... */   \
         ((void *)address),                                                    \
         readCallback,                                                         \
         writeCallback,                                                        \
         ((void *)context),                                                    \
         propsPointer,                                                         \
         actualRegisterId,                                                     \
         {(struct list_head *)((void *)0), (struct list_head *)((void *)0)}};

/**
 * @brief declare and define a complete register
 *
 * Tying the const and non-const parts of a "register" together with one macro.
 */
#define CREATE_REGISTER_WO_DESC(cType, registerName, address, registerId,              \
                        readCallback, writeCallback)                           \
    CREATE_REGISTER_PROPS(REGISTERNAME_TO_PROPSNAME(registerName), registerId, \
                          cType, NULL)                                         \
    CREATE_REGISTER_INFO(REGISTERNAME_TO_INFONAME(registerName), address,      \
                         readCallback, writeCallback, ((void *)0),             \
                         &REGISTERNAME_TO_PROPSNAME(registerName), registerId)

#define CREATE_REGISTER_WITH_DESC(cType, registerName, address, registerId,    \
                                  readCallback, writeCallback, registerDesc)   \
    CREATE_REGISTER_DESC(REGISTERNAME_TO_DESCNAME(registerName), registerDesc) \
    CREATE_REGISTER_PROPS(REGISTERNAME_TO_PROPSNAME(registerName), registerId, \
                          cType, REGISTERNAME_TO_DESCNAME(registerName)) \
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
                                 registerId, registerDesc)                     \
    CREATE_REGISTER_VAR(cType, REGISTERNAME_TO_VARNAME(registerName),          \
                        initialValue)                                          \
    CREATE_REGISTER_WITH_DESC(                                                 \
        cType, registerName, &REGISTERNAME_TO_VARNAME(registerName),           \
        registerId, &registerDefaultValueReadCallback,                         \
        &registerDefaultValueWriteCallback, registerDesc)

/**
 * Dynamic registers don't need a registerId
 */
#define CREATE_DYNAMIC_REGISTER_FULL(                                          \
    cType, registerName, address, readCallback, writeCallback, registerDesc)   \
    CREATE_REGISTER_WITH_DESC(cType, registerName, address,                              \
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
                                         registerDesc)                         \
    CREATE_REGISTER_VAR(cType, REGISTERNAME_TO_VARNAME(registerName),          \
                        initialValue)                                          \
    CREATE_DYNAMIC_REGISTER_FULL(                                              \
        cType, registerName, &REGISTERNAME_TO_VARNAME(registerName),           \
        &registerDefaultValueReadCallback, &registerDefaultValueWriteCallback, \
        registerDesc)

/**
 * another variant of the macro, which allows to give the read/write callbacks
 * directly
 */
#define CREATE_DYNAMIC_REGISTER_WITH_CB(cType, registerName, initialValue,     \
                                        readCallback, writeCallback,           \
                                        registerDesc)                          \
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
    CREATE_REGISTER_WO_DESC(cType, registerName, address, registerId,          \
                            readCallback, writeCallback)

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
                                        registerId)                            \
    CREATE_REGISTER_VAR(cType, REGISTERNAME_TO_VARNAME(registerName),          \
                        initialValue)                                          \
    CREATE_STATIC_REGISTER_FULL(cType, registerName,                           \
                                &REGISTERNAME_TO_VARNAME(registerName),        \
                                registerId, &registerDefaultValueReadCallback, \
                                &registerDefaultValueWriteCallback)

/**
 * another variant of the macro, which allows to give the read/write callbacks
 * directly
 */
#define CREATE_STATIC_REGISTER_WITH_CB(cType, registerName, initialValue,      \
                                       registerId, readCallback,               \
                                       writeCallback)                          \
    CREATE_REGISTER_VAR(cType, REGISTERNAME_TO_VARNAME(registerName),          \
                        initialValue)                                          \
    CREATE_STATIC_REGISTER_FULL(cType, registerName,                           \
                                &REGISTERNAME_TO_VARNAME(registerName),        \
                                registerId, readCallback, writeCallback)

/**
 * a very simple one
 */
#define CREATE_DYNAMIC_REGISTER_SHORT(cType, registerName)                     \
    CREATE_DYNAMIC_REGISTER_WITH_VAR(cType, registerName, 0, "")

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REGISTERSUPPORT_H*/
