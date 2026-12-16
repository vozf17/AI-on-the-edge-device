# Parameter `AnalogPhaseOffset`

Experimental. Disabled by default. Only applied when `ContinuousLastDigit` is true,
digit ROIs are present and there are exactly two analog ROIs in the number sequence.

The upper pointer is evaluated by subtracting the lower pointer's phase and the
configured offset, then rounding to the nearest integer (with wraparound).
A positive offset compensates for an upper pointer that leads the lower one.

Range: -0.49 to 0.49 pointer divisions. Start with 0.20 for the T-FLOW test meter.
Compare against actual photographs before using readings for billing or control.
Disable the checkbox to restore the original algorithm. The lowest analog pointer,
CNN models, continuous digit calculation and rate checks are unchanged.
