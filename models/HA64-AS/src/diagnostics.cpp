
#include "ha64/diagnostics.hpp"

#include <iostream>

namespace ha64
{

    void report(const Diagnostic &diagnostic)
    {
        const char *level =
            diagnostic.severity == Severity::Error
                ? "error"
                : "warning";

        std::cerr
            << diagnostic.file
            << ':' << diagnostic.line
            << ": " << level
            << ": " << diagnostic.message
            << '\n';
    }

}
