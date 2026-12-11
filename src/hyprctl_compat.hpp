#pragma once

#include <hyprland/src/plugins/PluginAPI.hpp>
#include <utility>

namespace pointer_feel {
#ifdef POINTER_FEEL_HYPRLAND_SOCKET1
using HyprctlCommand = IPC::Socket1::SCommand;
using HyprctlFormat = IPC::Socket1::eOutputFormat;
inline constexpr auto JSON_OUTPUT = IPC::Socket1::FORMAT_JSON;

inline SP<HyprctlCommand> registerCommand(HANDLE handle, std::string name, bool exact,
                                         std::string (*handler)(HyprctlFormat, std::string)) {
    return HyprlandAPI::registerHyprCtlCommand(handle, {
        .name = std::move(name),
        .match = exact ? IPC::Socket1::COMMAND_MATCH_EXACT : IPC::Socket1::COMMAND_MATCH_PREFIX,
        .handler = [handler](const IPC::Socket1::SRequest& request) {
            return handler(request.format, request.command);
        },
    });
}
#else
using HyprctlCommand = SHyprCtlCommand;
using HyprctlFormat = eHyprCtlOutputFormat;
inline constexpr auto JSON_OUTPUT = FORMAT_JSON;

inline SP<HyprctlCommand> registerCommand(HANDLE handle, std::string name, bool exact,
                                         std::string (*handler)(HyprctlFormat, std::string)) {
    return HyprlandAPI::registerHyprCtlCommand(handle, {
        .name = std::move(name),
        .exact = exact,
        .fn = handler,
    });
}
#endif
}
