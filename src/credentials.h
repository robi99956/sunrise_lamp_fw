#pragma once

// Wi-Fi credentials, reached without ever putting them in the repository.
//
// The real values come from the environment at build time: platformio.ini
// turns $SUNRISE_WIFI_SSID and $SUNRISE_WIFI_PASSWORD into -D flags for src/
// only. See credentials.env.example for the shape of the file to source.
//
// **The build must succeed when they are unset.** The agent never has the
// credentials and still has to compile and run the host tests, so "missing"
// is a normal state rather than an error: kWifiConfigured goes false and the
// lamp does not join a network. Making it a hard failure would mean the agent
// could never verify its own work.
//
// Macros appear here and nowhere else. The preprocessor is the only way a
// build-time value reaches the source, so it is converted to constexpr
// immediately — see rule B7 in agent/conventions.md.

#ifndef SUNRISE_WIFI_SSID
#define SUNRISE_WIFI_SSID ""
#endif

#ifndef SUNRISE_WIFI_PASSWORD
#define SUNRISE_WIFI_PASSWORD ""
#endif

namespace credentials {

inline constexpr const char* kWifiSsid = SUNRISE_WIFI_SSID;
inline constexpr const char* kWifiPassword = SUNRISE_WIFI_PASSWORD;

// False when the SSID is unset or empty. Check this before attempting to
// connect, rather than testing the strings at each call site.
inline constexpr bool kWifiConfigured = kWifiSsid[0] != '\0';

}  // namespace credentials

#undef SUNRISE_WIFI_SSID
#undef SUNRISE_WIFI_PASSWORD
