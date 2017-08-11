/**
 * \file names.h
 * \brief Get name strings and identifier for representations and devices.
 */

#ifndef REPRESENTATIONS_NAMES_H
#define REPRESENTATIONS_NAMES_H

#include "representations/Representation.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * \relates representations::Names
 * search for the id of the represenation by the (class-)name.
 */
RepresentationId representationsNamesGetRepresentationId(const char* name);

/**
 * \relates representations::Names
 * get c-string of the (class-)name of a representation by it's id.
 */
const char* representationsNamesGetRepresentationName(const RepresentationId id);

int representationsNamesIsDynamicSized(const RepresentationId id);

const char* representationsNamesGetHeader(const RepresentationId id);

/**
 * \relates representations::Names
 * interpret a given raw-memory to extract the representation id from it. allows "automatic" c-style
 * casts if the mId-byte should move in the future.
 */
const uint8_t* representationsAccessExtractId(const void* data, size_t len);

#ifdef __cplusplus
} //of extern "C"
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
        static RepresentationId getRepresentationId(const char* name)
        {
            return representationsNamesGetRepresentationId(name);
        }

        static const char* getRepresentationName(const RepresentationId id)
        {
            return representationsNamesGetRepresentationName(id);
        }

        static int isDynamicSized(const RepresentationId id)
        {
            return representationsNamesIsDynamicSized(id);
        }

        static const char* representationsNamesGetRepresenationsHeader(const RepresentationId id)
        {
            return representationsNamesGetHeader(id);
        }
    };

    /**
     * class with a function where some automatic static cast is performed... more for the lazy
     * typist than for the efficient language usage
     */
    class Access
    {
        static const RepresentationId* extractId(const void* data, size_t len)
        {
            return representationsAccessExtractId(data, len);
        }
    };
} //of namespace

#endif //of __cplusplus


#endif
