#include "represupport/DebugMessageSupport.h"
#include "represupport/RepresentationSupport.h"

#include "representations/DebugMessage.h"
#include "representations/id.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define MAX_BUF_LEN (255 - sizeof(struct DebugMessage))

void representationsDebugMessageSetDefaultDestination(
    struct RepresentationConfig *config, const NDLComId destinationId) {
    config->debugMessageDestinationId = destinationId;
}

void representationsDebugMessage(struct RepresentationConfig *config,
                                 const int messageLevel, const char *text) {

    // and how long is the text actually?
    const size_t str_len = strlen(text);

    // leave on extra room for the null-termination
    if (str_len + 1 >= MAX_BUF_LEN) {
        return;
    }

    // this is where we copy the string into:
    struct {
        struct DebugMessage mDebugMessage;
        char msg[MAX_BUF_LEN];
    } __attribute__((packed)) pkg;

    // zero out the whole array, to obtain null-terminated strings
    memset(pkg.msg, 0, MAX_BUF_LEN);
    // set the level in the packet
    pkg.mDebugMessage.mLevel = messageLevel;

    // copy the given string into our temporary packet
    strncpy(pkg.msg, text, MAX_BUF_LEN);

    // one byte extra, for null-termination
    representationSend(config, REPRESENTATIONS_REPRESENTATION_ID_DebugMessage,
                       config->debugMessageDestinationId, &pkg,
                       str_len + 1 + sizeof(struct DebugMessage));
}

void representationsDebugMessagePrintLevel(struct RepresentationConfig *config,
                                           const int messageLevel,
                                           const char *format, ...) {
    va_list argp;
    va_start(argp, format);
    vrepresentationsDebugMessagePrintLevel(config, messageLevel, format, argp);
    va_end(argp);
}

void vrepresentationsDebugMessagePrintLevel(struct RepresentationConfig *config,
                                            const int messageLevel,
                                            const char *format, va_list argp) {
    // this is where we copy the string into:
    struct {
        struct DebugMessage mDebugMessage;
        char msg[MAX_BUF_LEN];
    } __attribute__((packed)) pkg;

    // print directly into the buffer reserved inside "pkg"
    int str_len = vsnprintf(pkg.msg, MAX_BUF_LEN, format, argp);

    // set the level in the packet
    pkg.mDebugMessage.mLevel = messageLevel;

    // the sprintf-result is already null-terminated
    representationSend(config, REPRESENTATIONS_REPRESENTATION_ID_DebugMessage,
                       config->debugMessageDestinationId, &pkg,
                       str_len + sizeof(struct DebugMessage));
}
