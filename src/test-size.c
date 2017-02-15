#include "representations/Representation.h"
#include "representations/names.h"

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int result = EXIT_SUCCESS;

    //loop over all represenation ids
    int i;
    for (i = 0; i < 255; ++i)
    {
        ssize_t s = representationsGetSize(i);
        if (s > 255)
        {
            const char* name = representationsNamesGetRepresentationName(i);
            fprintf(stderr, "test-size: error: Represenentation \"%s\" (repr-id %d) is too large: %zd Byte (> 255 Byte)!\n",
                    name, i, s);
            result = EXIT_FAILURE;
        }
    }

    // do not print anything, as this test will be executed on every native
    // compilation run.
    //fprintf(stderr, "test successfull\n");
    return result;
}
