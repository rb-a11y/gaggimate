#ifndef ORIGINCHECK_H
#define ORIGINCHECK_H

#include <string>

// Stops other websites from driving the machine through the user's browser. Requests without an Origin are not from a
// web page. localhost covers the phone app's webview and the dev server.
// shortcut: no protection against DNS rebinding or other devices on the LAN; that needs a password.
inline bool isOriginAllowed(const std::string &origin, const std::string &host) {
    if (origin.empty())
        return true;
    const auto scheme = origin.find("://");
    if (scheme == std::string::npos)
        return false; // "null" from sandboxed pages and files
    const std::string authority = origin.substr(scheme + 3);
    return authority == host || authority.substr(0, authority.find(':')) == "localhost";
}

#endif // ORIGINCHECK_H
