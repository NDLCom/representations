#include "representations/Representation.h"
#include "representations/names.h"

#include <stdio.h>
#include <unistd.h> /* for stderr */

void outputAllHeaderIncludes() {
    RepresentationId id;
    for (id = 1; id < 255; ++id) {
        const char *name = representationsNamesGetRepresentationName(id);
        if (name) {
            // this will print some header-names more than once... we do not care yet?
            printf("#include \"representations/%s\"\n", representationsNamesGetHeader(id));
        }
    }
}

void outputIsRepreTypeTemplate() {
    RepresentationId id;

    printf("\ntemplate <typename T> struct IsRepreType : std::false_type {};\n");
    for (id = 1; id < 255; ++id) {
        const char *name = representationsNamesGetRepresentationName(id);
        if (name) {
            printf("template <> struct IsRepreType<struct %s> : std::true_type {};\n",
                   name);
        }
    }
}

void outputRepreTypeToId() {
    RepresentationId id;

    //printf("\ntemplate <typename T, typename = enable_if_t<!representations::IsRepreType<T>::value>> struct RepreTypeToId {};\n");
    // TODO: enable_if_t is missing
    printf("\ntemplate <typename T> struct RepreTypeToId {};\n");
    for (id = 1; id < 255; ++id) {
        const char *name = representationsNamesGetRepresentationName(id);
        if (name) {
            // why need to use "::" before the repre-struct name to break out
            // of the namespace? bad?
            printf("template <> struct RepreTypeToId<struct %s> : std::integral_constant<RepresentationId, REPRESENTATIONS_REPRESENTATION_ID_%s> {};\n",
                    name, name);
        }
    }
}

void outputRepreTypeHasDynamicSize() {
    RepresentationId id;

    printf("\ntemplate <typename T> struct RepreTypeHasDynamicSize : std::false_type {};\n");
    for (id = 1; id < 255; ++id) {
        const char *name = representationsNamesGetRepresentationName(id);
        if (name) {
            int dyn = representationsNamesIsDynamicSized(id);
            if (dyn) {
                printf("template <> struct RepreTypeHasDynamicSize<struct %s> : std::true_type {};\n",
                       name);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    printf("#ifndef REPRESENTATIONS_ID_HPP\n"
           "#define REPRESENTATIONS_ID_HPP\n"
           "\n"
           "/* GENERATED FILE. DO NOT MODIFY, CHANGES WILL BE LOST! */\n"
           "/* Add your representation-name to names.c instead. */\n"
           "\n");

    printf("#include \"representations/id.h\"\n");
    outputAllHeaderIncludes();
    // i do not get it why these template-support classes cannot be in
    // "representations" namespace... does not work then... somehow lookup of
    // "struct T" fails...
    printf("namespace represupport {\n");
    // helper:
    printf("\ntemplate <bool B, class T = void>\n"
           "using enable_if_t = typename std::enable_if<B, T>::type;\n");

    outputIsRepreTypeTemplate();

    outputRepreTypeToId();

    outputRepreTypeHasDynamicSize();

    printf("}\n");

    printf("\n"
           "#endif /*REPRESENTATIONS_ID_HPP*/\n");
    return 0;
}
