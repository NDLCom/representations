#ifndef PINGSUPPORT_H
#define PINGSUPPORT_H

#include "represupport/RepresentationSupport.h"

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/**
 * handler to handle
 */
void pingHandler(void *context, const struct NDLComHeader *header,
                 const void *payload, const void* origin);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*PINGSUPPORT_H*/
