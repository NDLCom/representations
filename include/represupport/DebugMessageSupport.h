#ifndef REPRESENTATIONS_MESSAGESUPPORT_H
#define REPRESENTATIONS_MESSAGESUPPORT_H

// this pulls in the defines mentioned later */
#include "representations/DebugMessage.h"
#include "ndlcom/Types.h"

// provide 'PRIu32' and co for printf-like formatting:
#include <inttypes.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

struct RepresentationConfig;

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
 * Sets the given id as new default-destination for debug-messages.
 *
 * Not sure if this file is the right location...
 */
void representationsDebugMessageSetDefaultDestination(
    struct RepresentationConfig *config, const NDLComId destinationId);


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
void representationsDebugMessage(struct RepresentationConfig *config,
                                 const int messageLevel, const char *text);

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
void representationsDebugMessagePrintLevel(struct RepresentationConfig *config,
                                           const int messageLevel,
                                           const char *format, ...)
    __attribute__((format(printf, 3, 4)));

/**
 * forwarding of variadic arguments to representationsDebugMessagePrintLevel
 *
 * from http://c-faq.com/varargs/handoff.html:

   It's a good idea to write two versions of it: one (like verror) which
   accepts a va_list and does the work, and one (like the revised error) which
   is a simple wrapper.

 */
void vrepresentationsDebugMessagePrintLevel(struct RepresentationConfig *config,
                                            const int messageLevel,
                                            const char *format, va_list argp)
    __attribute((format(printf, 3, 0)));

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONS_MESSAGESUPPORT_H*/
