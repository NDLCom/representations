/**
 * @file   representation.h
 *
 * @brief  Define a struct as a common base for representations.
 * This file can be included in C files.
 */

#ifndef REPRESENTATIONS_REPRESENTATION_H
#define REPRESENTATIONS_REPRESENTATION_H

#include "stdint.h"

#ifdef __cplusplus
/**
 * \namespace Representations
 * \brief Common code for data storage shared by microcontroller and GUI programs.
 */
namespace Representations
{
#endif

    /**
     * \class Representation
     * \brief Abstract Representation class
     */
    struct Representation
    {
        uint8_t mId;
    }  __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif
#endif
