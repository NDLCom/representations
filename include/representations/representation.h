/**
 * @file lib/representation/include/representations/representation.h
 *
 * @brief  Define a struct as a common base for representations.
 * This file can be included in C files.
 */

#ifndef _REPRESENTATIONS_REPRESENTATION_H_
#define _REPRESENTATIONS_REPRESENTATION_H_

#include "stdint.h" /* for size_t */

/**
 * @addtogroup group_NDLCom
 * @{
 * @defgroup group_NDLCom_representation Representation
 * @{
 * 
 * A "Representation" is a possibility to easily define a portable message type by using a id
 * prepended the raw-data. Doing so, the raw data can be transmitted as a serial data stream between systems.
 *
 * Using the preprended id, the reciever can interpret this and do the "right" cast of the following
 * data. After casting, the values inside the raw-data can be accessed like normal c-structs.
 *
 * Each representation get a 8bit number, so 255 possible datatypes could be defined in the moment.
 *
 * The data and its length following is not limited by lib/representation itself. As long a both
 * hosts know the same definition of the representation, both can access the data. Keep in mind that
 * NDLCom limits packets to a length of 255byte, leaving 254bytes of payload for each
 * representation.
 *
 * Besides coding raw serial data, Representation is also used to declare the Receiver- and
 * TransmitterIds of the NDLCom protocol-header. Both functionalities are independent but use
 * similar code.
 *
 * a number of convenience functions and defines are provided by this module. Keep in mind that some
 * of them are created out of the code at compile time.
 *
 * to create a new representation do the following steps:
 *
 * create a new header file which will keep all neccessary stuff:
 *
 * @example example.h
 *
 * This is it basically... No you can use them, for to check a packet fora certain kind of data:
 *
 * @code
 *  const struct ProtocolHeader* hdr;
 *  const void* data;
 *  const struct Representation* r = (const struct Representation*)data;
 *  if ( (r->mId == REPRESENTATIONS_REPRESENTATION_ID_Example)
 *          && (hdr->mDataLen == sizeof(struct Example)) )
 *  {
 *      // do something
 *  }
 * @endcode
 *
 */

/**
 * @class Representation
 * @brief Abstract Representation class
 *
 * Is used to carry an id which denotes a registertype. Can be prepended a raw data field to give
 * a hint how to correctly interpret the data.
 */
struct Representation
{
    uint8_t mId; /** the register id */
}  __attribute__((packed));

#ifdef __cplusplus
extern "C"
{
#endif/*__cplusplus*/
    
/**
 * representationsGetSize -- query the size of a representation
 *
 * @param id which representation
 *
 * @return return the size in bytes needed by the given representation.
 */
int representationsGetSize(uint8_t id);

#ifdef __cplusplus
}
#endif/*__cplusplus*/

#ifdef __cplusplus
/**
 * @namespace Representations
 *
 * @brief Common code for data storage shared by microcontroller and GUI programs.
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
};
#endif/*__cplusplus*/

/**
 * @}
 * @}
 */

#endif/*_REPRESENTATIONS_REPRESENTATION_H_*/
