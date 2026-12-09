# v1.0-rc.1 — RGI-only experimental source candidate

Source revision of Delphi CarPlay Cluster Bridge, incorporating the reviewed Beta 18-derived components and the local RGI fixes.

## Verified locally

- Seven native C RGI test programs pass.
- 10,034 controller checks, 26 process checks with fake OS/client, 24 settings/reader checks and 6 relay-rearm checks pass.
- Existing 1,705 chain, 107 robustness, 18 Identify and HMI freshness checks remain documented.
- Node suite: 102 passed, 1 skipped, 0 failed.
- The isolated HMI source subset compiles with Java 1.3 source/target against classes reconstructed from the supplied P0879D firmware; legacy video reader/map ownership components are excluded.

## Not complete

The visible MIB / App-Connect settings binding, native ARM/QNX SDK build/load and process-launch integration, and real iPhone/NavBAP bench validation are still required. The setting is default OFF. This is not a working-on-vehicle or stable release claim.

No firmware, vendor classes, installer package or compiled payload is supplied. Legacy installer/build-stage/video code is retained only as upstream reference and does not support this profile. Use GitHub's **pre-release** option for tag `v1.0-rc.1`.

See [NOTICE](NOTICE) for preserved attribution and [docs/validation](docs/validation) for scoped results.
