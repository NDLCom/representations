/**
 * \file names.h
 * \brief Get name strings and identifier for representations and devices.
 */

#ifndef REPRESENTATIONS_NAMES_H
#define REPRESENTATIONS_NAMES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * \relates representations::Names
 * search for the id of the represenation by the (class-)name.
 */
uint8_t representationsNamesGetRepresentationId(const char* name);

/**
 * \relates representations::Names
 * get c-string of the (class-)name of a representation by it's id.
 */
const char* representationsNamesGetRepresentationName(uint8_t id);

#ifdef __cplusplus
}; //of extern "C"
#endif

#ifdef __cplusplus
namespace representations
{
    /**
     * Class with functions for name-id mapping.
     */
    class Names
    {
    public:
        static uint8_t getRepresentationId(const char* name)
        {
            return representationsNamesGetRepresentationId(name);
        }

        static const char* getRepresentationName(uint8_t id)
        {
            return representationsNamesGetRepresentationName(id);
        }
    };
}; //of namespace

#endif //of __cplusplus


#endif
