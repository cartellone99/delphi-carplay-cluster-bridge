# GitHub release setup

Repository: cartellone99/delphi-carplay-cluster-bridge
Suggested tag: v1.0-rc.1
Title: Delphi CarPlay Cluster Bridge v1.0-rc.1 — RGI-only source candidate
Mark as: Pre-release
Do not mark as a stable/latest functional release.

## Copyable release body

Experimental RGI-only source candidate for Delphi MST2_EU_VW_P0879D. Adds independent sender/controller source, persistent default-OFF settings backend and guidance-reader isolation, plus tested fixes for routing, lanes, UTF-8 text, reconnection state and stale guidance.

Locally: seven C RGI test programs pass; 10,034 controller checks, 26 fake-OS process checks and 24 settings/reader checks pass. Node: 102 passed, 1 skipped. The isolated HMI subset compiles against the supplied firmware's reconstructed interfaces.

**Not installable or hardware-validated. The visible MIB/App-Connect menu item is not wired yet. ARM/QNX build/load, process lifecycle and real iPhone/NavBAP bench tests remain open.** No firmware, vendor classes or compiled payloads are included. Legacy installer code does not support this profile.

MIT; original and third-party notices preserved in NOTICE and THIRD_PARTY_LICENSES. See RELEASE_NOTES.md for scope and limitations.
