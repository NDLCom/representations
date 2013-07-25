#ifndef REPRESENTATIONS_DEBUG_PLOT_VECTOR_H
#define REPRESENTATIONS_DEBUG_PLOT_VECTOR_H

#include "Representation.h"

/** Length of the mName (without the terminating 0,
 *  how strlen returns the value)). */
#define REPRESENTATIONS_DEBUG_PLOT_VECTOR_STRLEN 63

/** Use this type to send three values to the gui to be plotted as an x-y-z vector. */
struct RepresentationsDebugPlotVector
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /** Values which should be inserted into the plotter. Little-endian. */
    float mValue[3];

    /** Origin (start point of mValues-vector) */
    float mOrigin[3];

    /** If zero, only draw the mOrigin+mValues end-point.
     * If not zero, paint a line from mOrigin to mOrigin+mValues.
     */
    unsigned char mLineFromOrigin;

    /** Name of the data-vault (null-terminated!) */
    char mName[REPRESENTATIONS_DEBUG_PLOT_VECTOR_STRLEN + 1];

    /* append string after this struct (this allows a dynamic size) */
} __attribute__((packed));


#ifdef __cplusplus
namespace representations
{
    /* shorter name inside the namespace */
    struct DebugPlotVector : public ::RepresentationsDebugPlotVector {} __attribute__((packed));
}; //of namespace
#endif

#endif
