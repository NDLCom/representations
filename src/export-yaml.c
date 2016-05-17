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
            printf("      id: %i\n", (int)id);
            printf("      packetSize: %i\n", representationsGetSize(id));
            printf("      extendedPacketSize: %s\n", representationsNamesIsDynamicSized(id) ? "true" : "false");
            printf("      headerFile: %s\n", representationsNamesGetHeader(id));
        }
    }
    return 0;
}
