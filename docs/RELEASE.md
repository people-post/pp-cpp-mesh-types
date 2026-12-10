# Releasing pp-cpp-mesh-types

A library: it releases tags, nothing else. Every PR lands on `main` (merge commits; the `required` check of
[build CI](../.github/workflows/build.yml) and one approving review).

A release is the last commit of the feature PR it releases, `release: vX.Y.Z` (or `chore: vX.Y.Z`): it moves
`project(pp-cpp-mesh-types VERSION …)` in `CMakeLists.txt`, so the tag's tree says its own version. No separate bump
PR. Once every check of that PR has passed, its merge commit is tagged (annotated), without waiting for main's build:

```sh
git tag -a vX.Y.Z <merge commit> -m "pp-cpp-mesh-types X.Y.Z"
git push origin vX.Y.Z
```

**Semver on the public surface:** everything under `include/mesh/types/`, by path, name and meaning. A change that
breaks a consumer's build is a major; additions are minors; fixes that change no surface are patches. The first is
`v1.0.0`: the types as they left the library that runs the mesh, unchanged.

**Pins:** this repo pins pp-cpp-common (`PP_CPP_COMMON_GIT_TAG` in `CMakeLists.txt`) and moves that pin first, then
tags. Consumers (the libraries and apps above this one) pin a tag and move it in a pins-only PR after the tag, bottom
up. To work on this repo and a consumer at once, build the consumer against a checkout.

**Maintenance:** a major that a supported app release still pins keeps a `release/vX` branch here for fixes; none
exists yet.
