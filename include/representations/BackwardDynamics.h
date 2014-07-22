#ifndef _BACKWARDDYNAMICS_H_
#define _BACKWARDDYNAMICS_H_

#include "Representation.h"

/**
 * 
 */
struct BackwardDynamics
{
    int32_t wrench[6];
    //int32_t tau;
    //uint8_t confidence[6];
    
} __attribute__((packed)); 

/**
 * 
 * 
 */
struct BackwardDynamicsMessage
{
    struct Representation mBase;

    struct BackwardDynamics bwddyn;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct BackwardDynamicsMessage : public ::BackwardDynamicsMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_FORWARDDYNAMICS_H_
