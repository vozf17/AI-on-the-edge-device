# Parameter `TimeOffsetSeconds`
Default Value: `0`

Unit: seconds, integer 0 to 59.

Delays the clock-aligned automatic round by the specified number of seconds after each interval boundary. For example, with a 5-minute interval, 10 starts rounds at :00:10, :05:10, :10:10, etc. Use 0 to match a V-BOX 5-minute schedule. Ignored when `SynchronizeToClock` is disabled. Save and reboot to apply.
