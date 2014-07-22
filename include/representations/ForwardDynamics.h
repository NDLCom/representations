#ifndef _FORWARDDYNAMICS_H_
#define _FORWARDDYNAMICS_H_

#include "Representation.h"

/**
 * 
 */
struct ForwardDynamics
{
    int32_t p[3];
    int32_t w[3];
    int32_t dw[3];    
    int32_t ddp[3];
    
} __attribute__((packed)); 

/**
 * 
 * 
 */
struct ForwardDynamicsMessage
{
    struct Representation mBase;

    struct ForwardDynamics fwddyn;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct ForwardDynamicsMessage : public ::ForwardDynamicsMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_FORWARDDYNAMICS_H_
