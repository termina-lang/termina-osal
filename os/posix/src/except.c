#include <termina.h>
#include <termina/shared/except.h>

void termina__os__except__init_emitter(void) {
    
    // Nothing to do for POSIX
    return;

}

void termina__os__except__set_cause(const termina__enum__Exception_t variant) {

    // Nothing to do for POSIX
    (void)variant;

}
