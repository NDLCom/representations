/**
 * @file   representation.h
 *
 * @brief  Define a struct as a common base for representations.
 * This file can be included in C files.
 */

#ifndef REPRESENTATIONS_REPRESENTATION_H
#define REPRESENTATIONS_REPRESENTATION_H


#ifdef __cplusplus
namespace Representations
{
#endif

    /**
     * \class Representation
     * \brief Abstract Representation class
     */
    struct Representation
    {
        int mId;
    };

#ifdef __cplusplus
}; //of namespace
#endif
#endif
