# RGI-only development profile

This profile separates guidance from the second CarPlay display. It is not an installable or hardware-validated release.

## Components

- `libmst2_eu_ipod.so`: Identify, RGI message metadata and log relay.
- `libmst2_eu_launch.so`: existing launcher support for mm-ipod.
- `mst2-rgi-only-sender`: a standalone QNX process using the stock iAP2 client. It is not loaded into CarPlay and does not hook AirPlay.
- HMI bundle with `RgiOnlyActivator`: guidance publication only. The profile does not compile `StateReader`, `Activator` or `KombiMapOwner` into its HMI JAR.

Do not run this profile together with the legacy video/attempt-level profile. The legacy `build-stage.cjs` and installer do not support this profile and must not be used to stage it.

## User choice and menu status

The intended location is MIB / App-Connect settings, label **Indicazioni CarPlay nel quadro**. `RgiSettingsMenu` supplies the label, current choice and setter. **The visible MIB view/event binding is not implemented.** Merely loading this controller will not add a menu item.

The shared setting is `/persistence/mst2-eu-rgi-enabled`, exactly `1\n` or `0\n`. Missing, partial or malformed files mean OFF. Default is OFF. Java writes, syncs and reads back the choice; write errors propagate to the future menu handler.

OFF clears displayed guidance and prevents further start requests. If a subscription was successfully requested, the sender attempts one stop request; a failed stop does not re-enable the feature. ON clears and reads back the old seen marker before attempting a new subscription. The reader waits for a new producer revision, including after process restart. The relay refreshes the seen marker on every accepted update, so it can recover after a toggle without restarting mm-ipod.

## Builds and checks

`native/delphi-qnx/build-rgi-only.sh` requires a real QNX ARMv7 SDK. It was added as a source candidate; it has not been run with that SDK. No ARM executable is supplied.

`hmi/build-rgi-only.ps1` requires JDK 8 and the target MIBHMI classpath. Source/target are Java 1.3. The RGI-only subset was also compiled locally with ECJ against classes reconstructed from this exact firmware, plus its dsiifc.jar; this is a compile check, not a radio test.

- Native CMake includes `rgi_only_test` (controller and real frame decoder).
- `test/offline-rgi/rgi_only_process_test.c` includes the actual native main with fake OS/client functions. It is a Windows host test, not a native payload.
- `tools/check-rgi-relay.cjs COMPILER OUTPUT_DIRECTORY` tests callback rearming using the actual relay source.
- `test/offline-rgi/RgiOnlyCheck.java` tests persistent settings and the actual guidance reader with fake Publisher/Guard/Stage.

Still required: native SDK build/ELF checks, a verified sender launch/lifecycle integration, the visible App-Connect menu event/view binding, and bench tests for Identify acceptance, real incoming guidance, UI toggling, disconnect/reconnect, failures and rollback. No procman changes, installer or vehicle actions are included here.
