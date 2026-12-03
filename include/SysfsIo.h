#pragma once

#include <cstdint>
#include <string>

namespace oplus_displaypanel {

// Read up to 4096 bytes from a sysfs/procfs file and trim trailing ASCII whitespace.
// Returns 0 on success, or -errno on failure.
int readSysfsString(const std::string& path, std::string* out);

// Write a string to an existing sysfs file using O_WRONLY|O_TRUNC (falling back to
// O_WRONLY on EINVAL for kernel sysfs nodes). Never uses O_CREAT.
// Returns 0 on success, or -errno on failure.
int writeSysfsString(const std::string& path, const std::string& value);

// Strict integer parsing (allows surrounding ASCII whitespace, rejects trailing garbage).
bool parseStrictInt(const std::string& s, int32_t* out);

// Parse the leading integer token from a multi-token sysfs line (e.g. "120 1" -> 120).
bool parseFirstInt(const std::string& s, int32_t* out);

}  // namespace oplus_displaypanel
