#ifndef REGISTERSUPPORT_H
#define REGISTERSUPPORT_H

#include "representations/Register.h"

#include "ndlcom/list.h"

#include <stddef.h>

/** things we'll need later */
enum RepresentationsRegisterMemType {
    REPRESENTATIONS_REGISTER_PROM = 0,
    REPRESENTATIONS_REGISTER_RAM,
    REPRESENTATIONS_REGISTER_RO
};

/**
 * Special reserved register ids.
 *
 * Dangerous to use em wrong!
 */
#define REPRESENTATIONS_REGISTER_DYNAMIC_ID (RepresentationsRegisterId)(-1)
#define REPRESENTATIONS_REGISTER_INVALID_ID (RepresentationsRegisterId)(-2)


// forward decl
struct RepresentationConfig;
struct RegisterInformation;

struct RegisterInformationProps {
    /**
     * to be set to REPRESENTATIONS_REGISTER_DYNAMIC_ID for dynamic registers, or
     * the actual static register id
     *
     * The intended static registerId to use. Set to the special value of
     * "REGISTER_DYNAMIC_REGISTER_ID" if a non static ID is intented, so that a
     * suitable one will be chosen and used during the call to
     * "registerStorageAdd()". Otherwise use an allocated static registerId,
     * via RobotConfig for example.
     */
    RepresentationsRegisterId intendedRegisterId;
    /**
     * the value-type. note: this does not hold the full "RegisterValue" union...
     *
     * this is also not the correct enum...?
     */ 
    uint8_t type;
    /**
     * Type identifier. @see representations/register.h
     */
    uint8_t mem_type;
    const char* name;
    /**
     * A string describing the register. Keep it not to too long, but
     * informative. Can also be NULL, for no description present.
     */
    const char* description;
    /* values? scales? bits? these are not part of the register per se, but... */
    /* essentially go by the xsd: min? max? default? unit? editor? defaultScale? */

    const char* unit;
    struct list_head scaleList;
    struct list_head bitList;
    struct list_head valueList;
    /* RepresentationsRegisterUnion minValue; */
    /* RepresentationsRegisterUnion maxValue; */
    /* RepresentationsRegisterUnion defaultValue; */

};

struct RegisterScale {
    /* RepresentationsRegisterUnion scaleFactor; */
    const char* name;
    const char* unitToScaleInto;
    struct list_head list;
};

struct RegisterBit {
    int bitValue;
    const char* name;
    struct list_head list;
};

struct RegisterValue {
    /* RepresentationsRegisterUnion valueValue; */
    const char* name;
    struct list_head list;
};

/**
 * Each register can have two callbacks ("beforeRead" and "afterWrite")
 *
 * TODO:
 * - additional custom context?
 * - multiple callbacks per register?
 * - provide intended and previous value?
 *
 * @param config The RepresentationConfig from where the triggering register
 *               packet was received
 * @param regInfo pointer to the regInfo which belongs to the respective register
 */
typedef void (*RepresentationsRegisterCallback)(
    struct RepresentationConfig *config,
    const struct RegisterInformation *regInfo);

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
 * - readonly registers?
 * - persistent storage? write-to-flash, read-from-flash?
 * - have more than one callback? would be handy for the after-write callback.
 */
struct RegisterInformation {
    /**
     * Address of the backed variable. Having only the address allows to keep
     * the data possibly anywhere, and not as part of this struct.
     */
    void *address;
    /**
     * Will be called before a RegisterValueQuery is performed
     *
     * Can be used to actively read a "fresh" value in case the register
     * represents a volatile state.
     */
    RepresentationsRegisterCallback callbackBeforeRead;
    /**
     * Will be called after a RegisterValueWrite has been actually performed.
     *
     * Can be used to reset the value after the write.
     */
    RepresentationsRegisterCallback callbackAfterWrite;
    /**
     * non-changable properties, possibly generated from da static database
     */
    struct RegisterInformationProps const *props;
    /**
     * The registerId under which this register is known to the outside world.
     *
     * This is value is the same as in "props->intendedRegisterId" for static
     * registers or will be choosen during "registerStorageAdd" for dynamic
     * registers.
     */
    RepresentationsRegisterId actualRegisterId;
    /**
     * When a register is added to the RegisterSupport code it is inserted
     * into a linked-list. problem: no passing of const-pointers anymore.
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
     * Using a linux-kernel-linked list to get rid of compile-time allocated
     * storage. Unoptimized lookup of a RegisterInformation for a given
     * RegisterId has similar complexity: Both would need to traverse the
     * storage to search for a given entry.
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
 * Ouch. No "const" pointer anymore, as the RegisterInformation will be
 * inserted into the linked-list-of-registers, which is starting in the
 * RegisterStorage.
 *
 * @param storage database to use
 * @param entry entry to add
 *
 * @return the actual registerId which was used for the given register, needed
 *         for dynamic registers
 */
RepresentationsRegisterId
registerStorageAdd(struct RegisterStorage *storage,
                   struct RegisterInformation *entry);

/**
 * @brief Lookup of the given registerId to return the correspondig register
 *
 * @param storage the database to use
 * @param id the id to search
 *
 * @return pointer to RegisterInformation or zero
 */
struct RegisterInformation *
registerInfoForId(const struct RegisterStorage *storage,
                  const RepresentationsRegisterId id);

/**
 * @brief Writing to "RegisterInformation", read from void-pointer
 *
 * Chooses the cast based on "mType" of the RegisterInformation at runtime.
 *
 * @param from Memory location to access when reading bytes. Be sure thats its large enough!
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
#define CREATE_REGISTER_VAR(cType, varName, initialValue)              \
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
#define REGISTERNAME_TO_READ_CB(registerName)                                  \
    regBeforeReadCallback_##registerName
#define REGISTERNAME_TO_WRITE_CB(registerName)                                 \
    regAfterWriteCallback_##registerName
#define REGISTERNAME_TO_DESCRIPTION(registerName, registerDesc)                \
    #registerName ": " registerDesc

#define REGISTER_ASSIGN(registerName, value) \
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
        struct RepresentationConfig * config,                                  \
        const struct RegisterInformation *regInfo)
/** same for "write": */
#define REGISTER_WRITE_CB(registerName)                                        \
    void REGISTERNAME_TO_WRITE_CB(registerName)(                               \
        struct RepresentationConfig * config,                                  \
        const struct RegisterInformation *regInfo)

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
#define CREATE_REGISTER_WEAK_CBS(registerName)                                 \
    REGISTER_READ_CB(registerName) __attribute__((weak));                      \
    REGISTER_WRITE_CB(registerName) __attribute__((weak));

/**
 * creates the struct and fills with the given members
 */
#define CREATE_REGISTER_PROPS(propsName, registerName, registerId,             \
                              cType, registerMemType, registerDesc)     \
    const static struct RegisterInformationProps propsName = {                 \
        registerId, CTYPE_TO_REGISTERTYPE(cType), registerMemType, #registerName,              \
        registerDesc};

/**
 * the runtime-info:
 */
#define CREATE_REGISTER_INFO(infoName, address, cbBeforeRead, cbAfterWrite,    \
                             propsPointer, actualRegisterId)                   \
    static struct RegisterInformation infoName = {address,                     \
                                                  cbBeforeRead,                \
                                                  cbAfterWrite,                \
                                                  propsPointer,                \
                                                  actualRegisterId,            \
                                                  {0, 0}};

/**
 * standard macro for static and dynamic registers:
 * - declare actual static variable "regVar_$name" to be used for the register,
 *   initialize it to zero
 * - two callbacks with weak binding "regBeforeReadCallback_$name" and
 *   "regAfterWriteCallback_$name". If needed you can define the function later
 *   to make them be called.
 * - and a "RegisterProps" as well as a "RegisterInformation" struct, holding
 *   all relevant info
 *
 * the function-pointers of symbols with weak binding are zero (hence not
 * present) when no additional symbol overwriting these weak symbols is
 * declared
 *
 * NOTE: you still have to add this register to the database manually!
 */
#define CREATE_REGISTER(cType, registerName, initialValue,              \
                        registerMemType, registerId, registerDesc)             \
    /* a memory location to hold the actual data of a register: */             \
    CREATE_REGISTER_VAR(cType, REGISTERNAME_TO_VARNAME(registerName),   \
                        initialValue)                                          \
    /* at first we need symbols for the callbacks: */                          \
    CREATE_REGISTER_WEAK_CBS(registerName)                                     \
    /* next the read-only "props" part of the register: */                     \
    CREATE_REGISTER_PROPS(                                                     \
        REGISTERNAME_TO_PROPSNAME(registerName), registerName, registerId,     \
        cType, registerMemType,                                         \
        REGISTERNAME_TO_DESCRIPTION(registerName, registerDesc))               \
    /* the "info" struct which shall be added to the storage: */               \
    CREATE_REGISTER_INFO(REGISTERNAME_TO_INFONAME(registerName),               \
                         &REGISTERNAME_TO_VARNAME(registerName),               \
                         &REGISTERNAME_TO_READ_CB(registerName),               \
                         &REGISTERNAME_TO_WRITE_CB(registerName),              \
                         &REGISTERNAME_TO_PROPSNAME(registerName),             \
                         registerId)

#define CREATE_DYNAMIC_REGISTER_FULL(cType, registerName, initialValue,      \
                                registerMemType, registerDesc)                 \
    CREATE_REGISTER(cType, registerName, 0,                             \
                    REPRESENTATIONS_REGISTER_RAM,                              \
                    REPRESENTATIONS_REGISTER_DYNAMIC_ID, registerDesc)

#define CREATE_DYNAMIC_REGISTER(cType, registerName)               \
    CREATE_REGISTER(cType, registerName, 0,                             \
                    REPRESENTATIONS_REGISTER_RAM,                              \
                    REPRESENTATIONS_REGISTER_DYNAMIC_ID, "")

#endif /*REGISTERSUPPORT_H*/
