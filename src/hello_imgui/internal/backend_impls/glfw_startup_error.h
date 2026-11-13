#pragma once
#include "hello_imgui/graphics_startup_error.h"
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <cstring>
#include <string>

namespace HelloImGui
{
    // Explicit diagnostic fault injection. Unset during normal startup.
    inline bool InjectGlfwStartupFailure(const char* stage)
    {
        const char* value = std::getenv("HELLOIMGUI_TEST_GRAPHICS_FAILURE");
        return value && std::strcmp(value, stage) == 0;
    }

    [[noreturn]] inline void ThrowGlfwStartupError(const char* message)
    {
        const char* description = nullptr;
        int code = glfwGetError(&description);
        std::string detail(message);
        if (code != GLFW_NO_ERROR)
            detail += " (GLFW " + std::to_string(code) + ": " + (description ? description : "unknown error") + ")";
        throw GraphicsStartupError(detail);
    }
}
