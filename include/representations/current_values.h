#ifndef _CURRENTVALUES_H_
#define _CURRENTVALUES_H_

#include "representation.h"

struct CurrentValues
{
    /**
     * Sruct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    int16_t data[40][3];
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct CurrentValues : public ::CurrentValues {} __attribute__((packed));
}; //of namespace
#endif

#endif //_CURRENTVALUES_H_
