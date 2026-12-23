#pragma once

// Include Arduino.h through this header, never directly.
//
// This project compiles its own code with -Werror and a large warning set. The
// Arduino and IDF headers do not survive that — they produce hundreds of
// diagnostics — and PlatformIO puts them on the include path with -I rather
// than -isystem, so the compiler does not know they are third-party.
//
// `#pragma GCC system_header` makes the compiler treat the remainder of this
// file, and everything it includes, as a system header: their warnings are
// suppressed while ours stay fully armed. This replaces an earlier attempt at
// listing individual warnings to ignore, which needed extending every time a
// new flag was added and could not suppress the untagged preprocessor
// diagnostics at all.
#pragma GCC system_header

#include <Arduino.h>
