# Delphi CarPlay Cluster Bridge

## v1.0-rc.1 — experimental RGI source candidate

**Not an installable or hardware-validated release.** This revision focuses on CarPlay route-guidance indications (maneuvers, distance, street and lanes). Cockpit map/video work is deferred.

The RGI-only profile has a standalone iAP2 sender, an isolated HMI reader and a persistent ON/OFF settings backend. The feature defaults to OFF. **The visible MIB / App-Connect menu item is not yet wired to its HMI view/event.** No working-on-car claim is made.

[Italiano](README.it.md) · [Release notes](RELEASE_NOTES.md) · [RGI-only design and limits](docs/RGI_ONLY.md) · [Validation summary](docs/validation/summary.json) · [Credits](NOTICE)

### Included

- RGI decoder, Identify preparation, route state and synthetic regression tests.
- Fixes for multi-component addressing, grouped lanes, long UTF-8 display text, reconnect markers and stale guidance.
- Independent RGI-only sender source: no AirPlay hooks, stream 111 or video transport.
- Persistent settings backend and guidance-only HMI activator, with default OFF.
- The reviewed TearDown pass-through correction for the legacy AirPlay hook.

### Offline checks

Node 22 or later, without npm dependencies:

```sh
npm test
cmake -S native/rgi -B build/rgi
cmake --build build/rgi
ctest --test-dir build/rgi --output-on-failure
```

Additional host checks are described in [test/offline-rgi](test/offline-rgi/README.md). CMake registers seven RGI test programs. The GitHub workflow runs source checks only; it does not publish device payloads or install anything.

### Before a functional release

1. Implement the actual visible MIB / App-Connect settings view/event binding.
2. Build and verify the native ARM/QNX profile and its process launch/lifecycle with the correct SDK.
3. Validate real iPhone guidance and NavBAP display on a compatible bench, including toggles, reconnects, faults and recovery.

The legacy `installer/`, video sources, `build-stage.cjs` and legacy build scripts remain as upstream research/reference code. **They do not support this RGI-only candidate and must not be used to install it.** There is no supported installation procedure in this release.

This archive contains source and synthetic tests only. It excludes firmware, vendor libraries/classes and compiled payloads. Version v1.0-rc.1 is a prerelease designation, not a stability guarantee. Original and third-party MIT notices are preserved; see [NOTICE](NOTICE).
