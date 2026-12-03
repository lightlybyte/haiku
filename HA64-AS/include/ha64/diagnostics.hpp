
#pragma once

#include <string>

namespace ha64
{

    enum class Severity
    {
        Warning,
        Error
    };

    struct Diagnostic
    {
        Severity severity;
        std::string file;
        unsigned line;
        std::string message;
    };

    void report(const Diagnostic &diagnostic);

}
