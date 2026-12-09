# RGI offline checks added during the review

`native/rgi/tests/robustness_test.c` covers multi-component addressing, grouped lanes and UTF-8 display bounds. `chain_test.c` creates synthetic cross-language fixtures. Both are registered in the RGI CMake project.

The Identify error/reconnection check extracts the current hook function and uses actual `dcc_identify.c` / `dcc_rgi.c` with fake device, file and logging operations:

    node tools/check-rgi-identify.cjs PATH_TO_HOST_C_COMPILER PATH_TO_OUTPUT_DIRECTORY

TinyCC 0.9.27 on Windows was used for this check; a host GCC-compatible command line is expected. The test does not run on the head unit, exercise real filesystem failures, or validate interprocess concurrency. Never use its generated executable on the vehicle.

The template uses synthetic data. Original upstream notices remain in the project. This review is not an installable release.

RGI-only additions:
- `native/rgi/tests/rgi_only_test.c`: pure controller and actual start/stop frame decoder.
- `test/offline-rgi/rgi_only_process_test.c`: compile with native/rgi/include and native/delphi-qnx/include plus native/rgi/src/dcc_rgi_only.c; it includes the actual native main and fakes only OS/client dependencies.
- `node tools/check-rgi-relay.cjs COMPILER OUTPUT_DIRECTORY`: callback marker rearming.
- `RgiOnlyCheck.java`: compile with RgiSettings, RgiOnlyStateReader, Snapshot, LaneData and the existing INavLaneGuidanceDataNavBap test interface. Run with a dedicated writable output directory as its argument. Its fake Publisher, Guard and Stage must not be packaged in the runtime bundle.
