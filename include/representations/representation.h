/**
 * @file   representation.h
 *
 * @brief  Define a struct as a common base for representations.
 * This file can be included in C files.
 */

#ifndef REPRESENTATIONS_REPRESENTATION_H
#define REPRESENTATIONS_REPRESENTATION_H

/* for size_t */
#include "stdint.h"

/**
 * \class Representation
 * \brief Abstract Representation class
 */
struct Representation
{
    uint8_t mId;
}  __attribute__((packed));

#ifdef __cplusplus
extern "C"
{
#endif
    
int representationsGetSize(uint8_t id);

#ifdef __cplusplus
}

/**
 * \namespace Representations
 * \brief Common code for data storage shared by microcontroller and GUI programs.
 */
namespace Representations
{
    /**
     * Create class in Representations-Namespace.
     */
    struct Representation: public ::Representation { } __attribute__((packed));

    /**
     * @brief Wrapper function around plain C function representationsGetSize(uint8_t) inside of C++ namespace.
     */
    static inline int getSize(uint8_t id) { return representationsGetSize(id); }
}; //of namespace
#endif

#endif
