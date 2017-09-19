#ifndef REGISTERHANDLER_H
#define REGISTERHANDLER_H

#include "represupport/RegisterSupport.h"
#include "ndlcom/Types.h"

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/** forward decl */
struct RepresentationConfig;
struct NDLComExternalInterface;

void registerDescriptionQueryHandler(
    void *context, const struct NDLComHeader *header, const void *payload,
    const struct NDLComExternalInterface *origin);
void registerValueQueryHandler(void *context, const struct NDLComHeader *header,
                               const void *payload,
                               const struct NDLComExternalInterface *origin);
void registerValueWriteHandler(void *context, const struct NDLComHeader *header,
                               const void *payload,
                               const struct NDLComExternalInterface *origin);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REGISTERHANDLER_H*/
