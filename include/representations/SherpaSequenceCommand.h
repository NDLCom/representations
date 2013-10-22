/**
 * @file include/representations/SequenceCommnd.h
 *
 * @author
 * @date  2013
 */
#ifndef _REPRESENTATIONS_SHERPASEQUENCECOMMAND_H_
#define _REPRESENTATIONS_SHERPASEQUENCECOMMAND_H_

#include "Representation.h"

/**
 *
 */
struct RepresentationsSherpaSequenceCommand
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    float timeToReachPosition; //in seconds
    float legJoint[4][6]; // the number of legs is hard-coded to avoid a dependency of lib/kinematics. unit: radian

    float manipulator[6]; // in radian
} __attribute__((packed));


#ifdef __cplusplus

namespace representations
{
    struct SherpaSequenceCommand : public ::RepresentationsSherpaSequenceCommand {} __attribute__((packed));
};

#endif/*__cplusplus*/

#endif /* _REPRESENTATIONS_SHERPASEQUENCECOMMAND_H_ */

