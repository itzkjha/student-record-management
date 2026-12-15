# Current verification

The included build script was freshly executed with SANITIZE=1 in an isolated copy. 109 distinct assertions passed normally and the same 109 passed with AddressSanitizer/UndefinedBehaviorSanitizer; zero compiler warnings/reported sanitizer errors and zero live nodes remained. A fresh synthetic add/sort/search/update/delete/display session is included as text, not a terminal screenshot. Reproduce it after building with ./build/student-record-management < assets/demonstrations/session-input.txt. Apple leaks was not rerun.

All 13 technical diagrams across the portfolio were rendered and inspected in light/dark variants with Mermaid CLI 12.2.0 and a local headless browser. Hosted CI subsequently passed; GitHub-native Mermaid rendering remains a separate rendering check.

## Earlier recorded baseline


Fresh local execution on December 15, 2026: Apple Clang 21.0.0, C++17. `SANITIZE=1 ./build.sh` compiled application and tests without warnings, passed 109 assertions, then passed all 109 under AddressSanitizer and UndefinedBehaviorSanitizer with no reported errors. The menu also launched and exited with synthetic input.

Earlier verification reported zero leaks using Apple leaks, with an inspection restriction warning. That leak-tool result was not rerun during repository assembly. Allocation-failure injection remains unperformed. No benchmark or hosted CI pass is claimed.

Run `./build.sh` for normal verification and `SANITIZE=1 ./build.sh` for supported sanitizer builds. CI prepares the same sanitizer command on Ubuntu with Clang. CMake was unavailable locally; no extra installation was needed because the compiler script is sufficient.

## Reproduction boundaries

Commands match the included scripts and configuration. The results above describe recorded executions, not a new test run whenever this document changes. A fresh manual setup on a second computer remains unverified; hosted CI subsequently passed. Mermaid definitions were checked against implementation relationships; local light/dark rendering has been inspected; GitHub-native rendering remains unverified.

## Hosted publication verification

[Verify run](https://github.com/itzkjha/student-record-management/actions/runs/49537912559) passed for `4ebf0f654a5e87a3b24b1b1e621c6710de189620`. C++17 build passed; 109 assertions passed normally and the same 109 passed under ASan/UBSan, with all nodes released.
