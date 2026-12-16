# Parameter `SynchronizeToClock`
Default Value: `false`

When enabled, automatic rounds start on Unix-clock interval boundaries instead of relative to device startup or the previous round. With a 5-minute interval and zero offset, Vietnam local time starts at :00, :05, :10, and so on.

The first automatic round waits for the next future boundary. The timer waits for a valid system clock (NTP or retained RTC). Missed rounds are skipped; a running round is never interrupted. Manual MQTT/REST requests can start an extra round while the timer is waiting with a valid clock, without shifting subsequent automatic boundaries.

The clock aligns the start of the round, not MQTT arrival or camera exposure. The actual image timestamp remains unchanged. Disable this option to restore the original timer. Save and reboot to apply.
