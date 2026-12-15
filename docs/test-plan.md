# Test coverage and remaining checks

The fresh harness in tests/test_main.cpp passes 109 assertions. It uses synthetic data and the same CS305_TESTING definition for every test translation unit.

Coverage includes empty/single/multiple lists, duplicate and invalid IDs, GPA boundaries, update atomicity, first/middle/last deletion, ascending/descending/mixed sorting, forward/backward integrity, repeated clear, malformed UTF-8, EOF and live-node cleanup. Separate synthetic menu checks were executed during earlier verification.

The build script reruns the harness; SANITIZE=1 repeats it with AddressSanitizer and UndefinedBehaviorSanitizer. These are current automated tests, not the recovered project's historical test harness.

Remaining: allocation-failure injection, exhaustive locale behavior, and resource limits on arbitrarily long console input. Code-point validation does not count user-perceived grapheme clusters. No performance benchmark or exhaustive memory-safety guarantee is claimed.
