/**
 * very simple binary
 *
 * printing the id, size and name of all representations
 *
 */
#include "representations/names.h"
#include "representations/Representation.h"

#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    printf("---\nrepresentations:\n");
    RepresentationId id;
    // starting at "1" to not export the "ERROR" field
    for (id = 1; id < 255; ++id) {
        const char *name = representationsNamesGetRepresentationName(id);
        if (name) {
            printf("    - name: %s\n", name);
            printf("      mId: %i\n", (int)id);
            printf("      sizeof: %i\n", representationsGetSize(id));
            printf("      dynamicSize: %s\n", representationsNamesIsDynamicSized(id)?"true":"false");
            printf("      header: %s\n", representationsNamesGetHeader(id));
        }
    }
    return 0;
}
