#ifndef MINUNIT_H
#define MINUNIT_H

#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>

// see
// - http://www.jera.com/techinfo/jtns/jtn002.html

#define mu_assert(message, test)                                               \
    do {                                                                       \
        if (!(test)) {                                                         \
            printf("FAIL: '%s'\n", #test);                                     \
            kill(getpid(), SIGSEGV);                                           \
        }                                                                      \
    } while (0)

#define mu_run_test(test)                                                      \
    do {                                                                       \
        char *message = test();                                                \
        tests_run++;                                                           \
        if (message) {                                                         \
            printf("in '%s' of %s:%i\n", #test, __FILE__, __LINE__);           \
            return message;                                                    \
        }                                                                      \
    } while (0)

#define mu_run_group(group_name)                                               \
    {                                                                          \
        tests_run = 0;                                                         \
        char *result = group_name();                                           \
        if (result != 0) {                                                     \
            printf("reason: '%s'\n", result);                                  \
            /* this can be catched by gdb: */                                  \
            kill(getpid(), SIGSEGV);                                           \
        } else {                                                               \
            printf("'%s' passed %d tests\n", #group_name, tests_run);          \
        }                                                                      \
    }

extern int tests_run;

#endif /*MINUNIT_H*/
