LEVI OPTIMIZER - STARTER FILES

This package contains:
1. .github/workflows/build.yml - workflow created for GitHub Actions.
2. examples/full-cpp-mod/* - files copied unchanged from the supplied
   LeviLauncher-Android-1.7.8.zip archive.

IMPORTANT:
- This is a build-test starter, not yet the finished Levi Optimizer.
- The C++ example keeps its original LiteLDev demo identity and behavior.
- The workflow fetches the current preloader-android default branch.
  If its API has changed since the v1.7.8 source snapshot, the build may
  fail; pinning the matching preloader commit will then be necessary.
- Do not create a preloader-android folder manually. The workflow clones
  the SDK to app/src/main/cpp/preloader, which is the path expected by
  the example CMakeLists.txt.
- The expected artifact after a successful run is:
  dist/arm64-v8a/full-cpp-mod.levipack