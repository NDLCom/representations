#ifndef REPRESENTATIONSUPPORT_H
#define REPRESENTATIONSUPPORT_H

#include "representations/Representation.h"
#define WITH_REGISTER 0
#if WITH_REGISTER
#include "repreSupport/RegisterSupport.h"
#endif

// this is a straight dependency to ndlcom... makes me unhappy... well...
#include "ndlcom/NodeHandler.h"
#include "ndlcom/Node.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/** see http://stackoverflow.com/a/7266266 */
#define ISSIGNED(t) (((t)(-1)) < ((t) 0))
#define UMAXOF(t) (((0x1ULL << ((sizeof(t) * 8ULL) - 1ULL)) - 1ULL) | \
                    (0xFULL << ((sizeof(t) * 8ULL) - 4ULL)))
#define SMAXOF(t) (((0x1ULL << ((sizeof(t) * 8ULL) - 1ULL)) - 1ULL) | \
                    (0x7ULL << ((sizeof(t) * 8ULL) - 4ULL)))
#define MAXOF(t) ((unsigned long long) (ISSIGNED(t) ? SMAXOF(t) : UMAXOF(t)))

/**
 * Discussion:
 *
 * There are three special, empty packets: "Stop", "Resume" and "Reset". These
 * are supported to a certain degree by default: Receiving a Stop will start
 * skipping handling of most messages at the messageId level. However, the
 * Resume and Reset packages will still be handled to allow returning to normal
 * operation.
 *
 * The FPGA will handle it in a similar way. How similar?
 *
 * Should the sending of internal messages also be disabled?
 */


/**
 * The per-id-callback for representation handlers.
 *
 * Similar to the NDLComInternalHandlerFkt callback, so we just reuse it ,-)
 */
typedef NDLComNodeHandlerFkt RepresentationMapperFunction;

/**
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
struct RepresentationHandler {
    /** our own context... */
    void *context;
    RepresentationMapperFunction callback;
};

/**
 * @brief Central configuration of one instance
 *
 * Contains callback per Id, the timestamp-stuff, register, ping...
 */
struct RepresentationConfig {
    /**
     * One callback per representation id...? Should one id have multple
     * handlers?  Wouldbe nice, but complicated...
     */
    struct RepresentationHandler table[MAXOF(RepresentationId) + 1];
    /**
     * @brief Adapter-object to call callback will be called from NDLComNode
     */
    struct NDLComNodeHandler handler;
    /**
     * @brief where to send debug-messages
     *
     * Destination of printf filled text messages
     */
    NDLComId debugMessageDestinationId;
    /**
     * @brief Function to trigger a reset of the device
     *
     * Not implemented on linux
     */
    void (*resetDevice)(void);
    /**
     * Implement pausing of the internal message handling at the
     * repre-support layer.
     *
     * The "resume" and "reset" handlers will still be serviced.
     *
     * NOTE: What if some qt-application comes and wraps another independent
     * layer around this?
     */
    uint8_t stopped;
    /**
     * The timestamp representing the start of the system. For a PC this is
     * process-start times while embedded devices shall use their local clock.
     *
     * Will be set by the "pingHandler" after receiving certain messages.
     */
    RepresentationTimestamp missionStart;
    /**
     * Function to obtain timestamps. Defaults to use "clock_gettime()" in
     * linux.
     */
    RepresentationTimestampGet getTimestamp;
#if WITH_REGISTER
    /**
     * @brief holds information about the active registers of an instance
     *
     * will be initialized with the rest of the struct
     *
     * FIXME: proper first dynamic register id?
     */
    struct RegisterStorage storage;

    /**
     * by default we provide a common register present at all devices which is
     * the ndlcom-deviceId... not sure to keep this...
     */
    struct RegisterInformation reg_ndlcomId;
#endif
};

// needs to be here, as the "timestamp" stuff there refers to the
// Config-struct... hrmpf...
#include "repreSupport/RepresentationTimestamp.h"

/**
 * @brief
 */
void representationMapperHandleMessage(void *context,
                                       const struct NDLComHeader *header,
                                       const void *payload, const void *origin);

void representationSetResetFunction(struct RepresentationConfig *config,
                                    void (*resetFunction)(void));

/**
 * @brief register a new handler function for the given "id"
 *
 * again providing a new context-pointer.
 */
void representationMapperRegister(struct RepresentationConfig *config,
                                  const RepresentationId id,
                                  const RepresentationMapperFunction callback,
                                  void *context);

void representationConfigInit(struct RepresentationConfig *config,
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
void representationConfigInitDefault(struct RepresentationConfig *config);
#endif

/**
 * @brief Register callback from config-struct at the given node
 *
 * @param config The config to register
 * @param node The node to register at
 */
void representationConfigRegister(struct RepresentationConfig *config,
                                  struct NDLComNode *node);

/**
 * @brief Clear connection to attached NDLComNode
 */
void representationConfigDeregister(struct RepresentationConfig *config);

/**
 * @brief fill in mId and timestamp prior to sending
 *
 * The constructor of any representations struct.
 *
 * Will do nothing if dataLen is not sufficiently long enough to hold the
 * messageId and timestamp.
 *
 * @param config The configuration to use
 * @param id The value of the actual messageId to be used
 * @param payload Pointer to the memory to be filled
 * @param dataLen Size of the memory to be filled
 */
void representationPreparePacket(const struct RepresentationConfig *config,
                                 const RepresentationId id, void *payload,
                                 const size_t dataLen);

/**
 * @brief Prepare and send a packet
 *
 * Fills the mId and timestamp for an ndlcom message and sends it using the
 * NDLComNode stored in the "config" struct.
 *
 * By modifying the "payload" pointer it cannot be const...
 *
 * @param config The configuration to use
 * @param id The value of the actual messageId to be used
 * @param receiverId The deviceId where to send to
 * @param payload Pointer to the memory to be filled
 * @param dataLen Size of the memory to be filled
 */
void representationSend(const struct RepresentationConfig *config,
                        const RepresentationId id, const NDLComId receiverId,
                        void *payload, const size_t dataLen);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONSUPPORT_H*/
