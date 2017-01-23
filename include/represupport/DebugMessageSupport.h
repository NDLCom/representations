#ifndef REPRESENTATIONS_MESSAGESUPPORT_H
#define REPRESENTATIONS_MESSAGESUPPORT_H

#include "representations/DebugMessage.h"
#include "represupport/RepresentationSupport.h"

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/**
 * The following values for the message-level are defined in "DebugMessage.h":

    REPRESENTATIONS_DEBUG_MESSAGE_DEBUG 0
    REPRESENTATIONS_DEBUG_MESSAGE_INFO 1
    REPRESENTATIONS_DEBUG_MESSAGE_WARNING 2
    REPRESENTATIONS_DEBUG_MESSAGE_ERROR 3
    REPRESENTATIONS_DEBUG_MESSAGE_CRITICAL 4

 * Their value will incluence for example the color used to print message in
 * the gui. Use them wisely!
 */

/**
 * @brief Send a text-message to some default-destination
 *
 * Will use the "debugMessageDestinationId" stored in the current
 * RepresentationConfig.
 *
 * @param config The config to use
 * @param messageLevel Encodes the urgency
 * @param text The actual string to send
 */
void message(struct RepresentationConfig *config, const int messageLevel,
             const char *text);

/**
 * @brief Send a printf-formatted string to some default destination
 *
 * Will use the "debugMessageDestinationId" stored in the current
 * RepresentationConfig.
 *
 * This is a variadic function
 *
 * @param config The config to use
 * @param messageLevel
 * @param format String passed to to printf
 */
void messagePrintLevel(struct RepresentationConfig *config, const int messageLevel,
                  const char *format, ...)
    __attribute__((format(printf, 3, 4)));

/**
 * Same as "messagePrintLevel" but always uses
 * "REPRESENTATIONS_DEBUG_MESSAGE_DEBUG" as message level.
 */
void messagePrint(struct RepresentationConfig *config, const char *format, ...)
    __attribute__((format(printf, 2, 3)));

/**
 * not sure if this is the right location...
 *
 * Sets the given id as new default-destination for debug-messages.
 */
void messageSetDefaultDestination(struct RepresentationConfig *config,
                                  const NDLComId destinationId);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONS_MESSAGESUPPORT_H*/
