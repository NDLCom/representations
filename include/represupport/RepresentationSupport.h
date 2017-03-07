#ifndef REPRESENTATIONSUPPORT_H
#define REPRESENTATIONSUPPORT_H

#include "representations/Representation.h"
#include "represupport/RegisterSupport.h"
#include "represupport/RepresentationTimestamp.h"

// this is a straight dependency to ndlcom... makes me unhappy... well...
#include "ndlcom/Node.h"
#include "ndlcom/NodeHandler.h"
#include "ndlcom/list.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/** see http://stackoverflow.com/a/7266266 */
#define ISSIGNED(t) (((t)(-1)) < ((t)0))
#define UMAXOF(t)                                                              \
    (((0x1ULL << ((sizeof(t) * 8ULL) - 1ULL)) - 1ULL) |                        \
     (0xFULL << ((sizeof(t) * 8ULL) - 4ULL)))
#define SMAXOF(t)                                                              \
    (((0x1ULL << ((sizeof(t) * 8ULL) - 1ULL)) - 1ULL) |                        \
     (0x7ULL << ((sizeof(t) * 8ULL) - 4ULL)))
#define MAXOF(t) ((unsigned long long)(ISSIGNED(t) ? SMAXOF(t) : UMAXOF(t)))

/**
 * Discussion:
 *
 * There are three special, empty packets: "Stop", "Resume" and "Reset". These
 * are supported to a certain degree by default: Receiving a Stop will start
 * skipping handling of most messages at the messageId level. However, the
 * Resume and Reset packages will still be handled to allow returning to normal
 * operation.
 *
 * The FPGA will handle this in a similar way. How similar?
 *
 * Should the sending of internal messages also be disabled at the Node-level?
 */

/**
 * The per-id-callback for representation handlers.
 *
 * Similar to the NDLComInternalHandlerFkt callback, copied in fact. At least
 * in the moment.
 */
typedef void (*RepresentationMapperFunction)(void *context,
                                             const struct NDLComHeader *header,
                                             const void *payload,
                                             const void *origin);

/**
 * @brief Obtains current timevalue in microseconds
 *
 * A "timestamp" as used in the representation messages is a 64bit value in
 * microseconds, inserted directly behind the message-id if every packet. This
 * function shall return the current "RepresentationsTimestamp" when called.
 */
typedef RepresentationTimestamp (*RepresentationTimestampGet)();

/**
 * @brief datastructure to describe one handler
 *
 * NDLCom will filter out messages by looking at the receiverId.
 * Represupport in turn will filter out messages per messageId.
 *
 * Each "handler" object consists of a callback-function and the
 * context-pointer. The context pointer can be given by the user during
 * registration of the handler.
 */
struct RepresentationPacketHandler {
    /** our own context, passed into the callback when called */
    void *context;
    /** the actual function which is called */
    RepresentationMapperFunction callback;
    /**
     * Individual handlers are stored in a linked list which is traversed
     * during handling of each message.
     */
    struct list_head list;
    /** which id is handled */
    RepresentationId packetId;
};

/**
 * @brief Representation-configuration of one NDLCom instance (eg: "Node")
 *
 * Contains callback per packetId, the timestamping-stuff, and default-handlers
 * for:
 * - stop/resume/reset
 * - register
 * - ping
 * - routingTable
 */
struct RepresentationConfig {
    /**
     * uses a linked list to store individual handlers accociated which each
     * packetId. The list may have multiple handlers packetId
     */
    struct list_head representationHandlerList;

    struct RepresentationPacketHandler pingHandler;
    struct RepresentationPacketHandler routingTableHandler;
    struct RepresentationPacketHandler registerValueQueryHandler;
    struct RepresentationPacketHandler registerValueWriteHandler;
    struct RepresentationPacketHandler registerDescriptionQueryHandler;
    struct RepresentationPacketHandler resumeHandler;
    struct RepresentationPacketHandler stopHandler;
    struct RepresentationPacketHandler resetHandler;

    /**
     * @brief Will be called from NDLComNode when a packet "for us" got received
     *
     * Inside, we'll then call our own handlers based on the packetId
     */
    struct NDLComNodeHandler handler;
    /**
     * @brief where to send debug-messages
     *
     * Destination of printf-filled text messages. Defaults to "1", which is
     * the GUI by convention.
     */
    NDLComId debugMessageDestinationId;
    /**
     * @brief Function to trigger a reset of the device
     *
     * By default, none is set. See representationSetResetFunction()
     */
    void (*resetDevice)(void);
    /**
     * @brief Pausing of the internal message handling at representation layer
     *
     * The "resume" and "reset" handlers will still be serviced.
     *
     * Question:
     * - What if some qt-application comes and wraps another independent layer
     *   around this?
     * - is sending messages still allowed?
     */
    uint8_t stopped;
    /**
     * @brief Obtain current timestamp in microseconds
     *
     * Defaults to use "clock_gettime()" on Linux.
     */
    RepresentationTimestampGet getTimestamp;
    /**
     * The timestamp representing the start of the system. For a PC this is
     * process-start times while embedded devices shall use their local clock.
     *
     * - Will be written by the "pingHandler" after receiving certain messages.
     * - The name "timeOffset" would be better?
     */
    RepresentationTimestamp missionStart;
    /**
     * @brief holds information about known registers of an instance
     *
     * Will be initialized with the rest of the struct
     */
    struct RegisterStorage storage;
    /**
     * The registerId used for the deviceId-register
     *
     * later: compare this define with the output of RobotConfig!
     */
#define NDLCOM_DEVICEID_REGISTERID 0
    /**
     * By default we provide a common register which shall be present on all
     * devices: The NDLCom-deviceId...
     */
    struct RegisterInformation regInfo_ndlcomOwnDeviceId;
};

void representationConfigInit(struct RepresentationConfig *config,
                              RepresentationsRegisterId firstDynamicRegisterId,
                              RepresentationTimestampGet getter);

#ifdef __linux
/**
 * @brief Linux-only initialization wrapper
 *
 * Will call "representationConfigInit" using the default-timestamper
 *
 * @param config the config to work on
 * @param node the node to use as communication framework
 */
void representationConfigInitDefault(
    struct RepresentationConfig *config,
    RepresentationsRegisterId firstDynamicRegisterId);
#endif

/**
 * @brief Register callback from config-struct at the given node
 *
 * Needs to be called after "init" to actually add the callback of the
 * RepresentationConfig to the NDLComNode.
 *
 * @param config The config to register
 * @param node The node to register at
 */
void representationConfigRegister(struct RepresentationConfig *config,
                                  struct NDLComNode *node);

/**
 * @brief Severe connection to attached NDLComNode
 *
 * To be called on system-shutdown.
 */
void representationConfigDeregister(struct RepresentationConfig *config);

/**
 * @brief Fill in mBase part (mId and timestamp) of given packet
 *
 * The constructor of a representations struct.
 *
 * Will do nothing if dataLen is not sufficiently long enough to hold the
 * messageId and timestamp.
 *
 * @param config The configuration to use
 * @param packetId The value of the actual messageId to be used
 * @param payload Pointer to the memory to be filled
 * @param dataLen Size of the memory to be filled
 */
void representationPreparePacket(const struct RepresentationConfig *config,
                                 const RepresentationId packetId, void *payload,
                                 const size_t dataLen);

/**
 * @brief Prepare and send a packet
 *
 * Send the packet using the NDLComNode stored in the "config" struct. Because
 * the "payload" pointer will be modified when calling
 * representationPreparePacket() it cannot be const...
 *
 * NOTE: Setting the "config->stopped" option will prevent ANY outgoing
 * pakets, silently...!
 *
 * @param config The configuration to use
 * @param packetId The value of the actual messageId to be used
 * @param receiverId The deviceId where to send to
 * @param payload Pointer to the memory to be filled
 * @param dataLen Size of the memory to be filled
 */
void representationSend(const struct RepresentationConfig *config,
                        const RepresentationId packetId,
                        const NDLComId receiverId, void *payload,
                        const size_t dataLen);

/**
 * @brief initialize
 *
 * @param handler
 * @param packetId
 * @param callback
 * @param context pointer passed into the callback function when invoked
 */
void representationPacketHandlerInit(
    struct RepresentationPacketHandler *handler, RepresentationId packetId,
    RepresentationMapperFunction callback, void *context);

/**
 * @brief register
 * 
 * @param config
 * @param handler
 */
void representationPacketHandlerRegister(
    struct RepresentationConfig *config,
    struct RepresentationPacketHandler *handler);

/**
 * @brief the registerWrite-callback which is used for the deviceId register
 *
 * Activated after calling "representationConfigRegister()"
 *
 * Will take care that the internal mechanism of the Node+Bridge know the
 * updated deviceId after writing to the corresponding register. Provided here
 * so that others can wrap their own callback around this one, and forward the
 * pointers to make the magic happen.
 */
void ndlcomDeviceIdWriteCallback(struct RegisterInformation *info,
                                const RepresentationsRegisterValue *toBeWrittenFrom);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONSUPPORT_H*/
