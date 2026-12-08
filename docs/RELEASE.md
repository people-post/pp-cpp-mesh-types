# Releasing pp-cpp-mesh-types

A library: it releases tags, nothing else. Every PR lands on `main` (merge commits; the `required` check of
[build CI](../.github/workflows/build.yml) and one approving review); once main's build has passed, a release is a tag
on it:

```sh
git tag -a vX.Y.Z <commit> -m "pp-cpp-mesh-types X.Y.Z"
git push origin vX.Y.Z
```

`project(pp-cpp-mesh-types VERSION …)` in `CMakeLists.txt` names the version being released; move it in the PR that
prepares the release (or its own `chore: bump version` PR), so the tag's tree says its own version.

**Semver on the public surface:** everything under `include/mesh/types/`, by path, name and meaning. A change that
breaks a consumer's build is a major; additions are minors; fixes that change no surface are patches. The first is
`v1.0.0`: the types as they left pp-cpp-mesh v11.0.0 (pp-dude capability-repos CR031, step 2).

**Pins:** this repo pins pp-cpp-common (`PP_CPP_COMMON_GIT_TAG` in `CMakeLists.txt`) and moves that pin first, then
tags. Consumers (pp-cpp-mesh, pp-cpp-core, pp-cpp-comms, pp-node, pp-dude) pin a tag and move it in a pins-only PR
after the tag, bottom up. To work on this repo and a consumer at once, build the consumer against a checkout.

**Maintenance:** a major that a supported app release still pins keeps a `release/vX` branch here for fixes
(capability-repos CR031, rules); none exists yet.
