#ifndef REPRESENTATIONS_DEBUG_PLOT_H
#define REPRESENTATIONS_DEBUG_PLOT_H

#include "representation.h"

/** Length of the mName (without the terminating 0,
 *  how strlen returns the value)). */
#define REPRESENTATIONS_DEBUG_PLOT_STRLEN 63

/** Use this type to send something to the gui to be plotted. */
struct RepresentationsDebugPlot
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /** Value which should be inserted into the plotter. Little-endian. */
    float mValue;

    /** Name of the data-vault (null-terminated!) */
    char mName[REPRESENTATIONS_DEBUG_PLOT_STRLEN + 1];

    /* append string after this struct (this allows a dynamic size) */
} __attribute__((packed));


#ifdef __cplusplus
namespace representations
{
    /* shorter name inside the namespace */
    struct DebugPlot : public ::RepresentationsDebugPlot {} __attribute__((packed));
}; //of namespace
#endif

#endif
