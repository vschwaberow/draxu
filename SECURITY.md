# Security Policy

## Supported Versions
"draxu" 0.1.0 receives fixes on the main branch. Patch releases follow as needed.

## Threat Model
The tool is designed to process untrusted text payloads. Default limits clamp bytes (8 MiB), item count (1,000,000), and JSON depth (64) to reduce resource exhaustion. Hardening flags are enabled for GCC, Clang, and MSVC builds, and the GitHub Actions matrix enforces the same configuration.

## Defensive Controls
- Mandatory use of checked IO wrappers that throw when byte or item ceilings are crossed.
- JSON parsing via simdjson ondemand APIs with depth guards.
- CSV parsing through fast-cpp-csv-parser with explicit delimiter control.
- Sanitizer job on Linux runs AddressSanitizer and UndefinedBehaviorSanitizer in CI.

## Reporting a Vulnerability
Report suspected vulnerabilities to "security@schwaberow.de" with repro steps and impact. Expected first response within five business days. Coordinated disclosure is appreciated so fixes can roll out with binaries and documentation.
