#ifndef REGISTERHANDLER_H
#define REGISTERHANDLER_H

#include "repreSupport/RegisterSupport.h"

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

struct NDLComHeader;

void registerDescriptionQueryHandler(void *context,
                                     const struct NDLComHeader *header,
                                     const void *payload, const void *origin);
void registerValueQueryHandler(void *context, const struct NDLComHeader *header,
                               const void *payload, const void *origin);
void registerValueWriteHandler(void *context, const struct NDLComHeader *header,
                               const void *payload, const void *origin);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REGISTERHANDLER_H*/
