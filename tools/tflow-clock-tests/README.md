# T-FLOW v1.1 — clock alignment

Incremental patch for T-FLOW v1 (original 67dfaac plus tflow-source-patch-v1.zip). The recognition, Analog Phase Offset and ContinuousLastDigit implementation are unchanged. Apply to the existing tflow branch, not the original upstream branch.

## Host checks
From the repository root:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -pedantic -Icode/components/jomjol_flowcontroll tools/tflow-clock-tests/test_clock_round_scheduler.cpp -o /tmp/tflow-clock-test
/tmp/tflow-clock-test
node tools/tflow-clock-tests/test_clock_config.js
```

The C++ test checks startup, boundaries, processing overruns, offset, manual round recalculation, NTP forward/backward steps, and late wakeups. The JS test checks existing config defaults, serialization/reparse and UI wiring. These are host tests, not a full ESP-IDF build or hardware test.

## Enable after OTA
Under Auto Timer: Round Interval = 5 minutes, Synchronize to Clock = enabled, Time Offset Seconds = 0. Keep the existing timezone (Vietnam UTC+7), valid NTP server, and all recognition settings. Save and reboot. The first automatic round waits for the next boundary. With no valid RTC/NTP time, the aligned scheduler waits rather than generating bad timestamps. A running round is never interrupted; missed boundaries are not replayed. MQTT/REST manual triggers do not reset the clock schedule. Actual image timestamps and MQTT receipt can be a few seconds after the nominal boundary. Large backwards time corrections rebase the schedule instead of waiting indefinitely; after a large correction absolute clock labels can repeat. Disabling synchronization restores the original timer.

Use GitHub Actions to produce the OTA update ZIP; this source patch is not an OTA image. The existing Actions update package includes firmware, web UI and CNN models, not the device config.ini.
