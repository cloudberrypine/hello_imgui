#pragma once
#include <stdexcept>

namespace HelloImGui
{
    // Only failures before the renderer is ready use this boundary.
    class GraphicsStartupError : public std::runtime_error
    {
    public:
        using std::runtime_error::runtime_error;
    };
}
