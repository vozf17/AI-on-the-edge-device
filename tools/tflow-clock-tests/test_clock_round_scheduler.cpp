#include "ClockRoundScheduler.h"
#include <cassert>
#include <iostream>

int main() {
    const int64_t b = 1797386400000LL; // exact five-minute epoch boundary
    assert(b % 300000 == 0);
    ClockRoundScheduler normal(300000, 0);
    assert(!normal.poll(b + 123000));
    assert(normal.nextBoundaryMs() == b + 300000);
    assert(!normal.poll(b + 299999));
    assert(normal.poll(b + 300000));
    normal.beginWait();
    assert(!normal.poll(b + 310000)); // processing time does not drift schedule
    assert(normal.nextBoundaryMs() == b + 600000);
    assert(normal.poll(b + 600030));
    normal.beginWait();
    assert(!normal.poll(b + 920000)); // flow overran a boundary; skip it
    assert(normal.nextBoundaryMs() == b + 1200000);

    ClockRoundScheduler offset(300000, 10000);
    assert(!offset.poll(b + 1000));
    assert(offset.nextBoundaryMs() == b + 10000);
    assert(offset.poll(b + 10002));
    offset.beginWait(); // manual flow completed before next boundary
    assert(!offset.poll(b + 123456));
    assert(offset.nextBoundaryMs() == b + 310000);
    assert(offset.poll(b + 310000));

    ClockRoundScheduler jumps(300000, 0);
    assert(!jumps.poll(b + 20000));
    assert(!jumps.poll(b + 701000)); // forward correction, skip old boundaries
    assert(jumps.nextBoundaryMs() == b + 900000);
    assert(jumps.poll(b + 900001));
    jumps.beginWait();
    assert(!jumps.poll(b + 899000)); // small backward adjustment
    assert(jumps.nextBoundaryMs() == b + 1200000);
    assert(!jumps.poll(b + 150000)); // large backward correction: rebase
    assert(jumps.nextBoundaryMs() == b + 300000);
    assert(jumps.poll(b + 300000));
    jumps.beginWait();
    assert(!jumps.poll(b + 310000));
    assert(!jumps.poll(b + 595000));
    assert(!jumps.poll(b + 603000)); // >2 seconds late: skip
    assert(jumps.nextBoundaryMs() == b + 900000);

    ClockRoundScheduler reboot(300000, 0);
    assert(!reboot.poll(b)); // boot exactly on boundary: wait for next
    assert(reboot.nextBoundaryMs() == b + 300000);
    assert(reboot.poll(b + 302000)); // allowed grace
    ClockRoundScheduler invalid(300000, 600000);
    assert(!invalid.poll(b + 100));
    assert(invalid.nextBoundaryMs() == b + 300000);
    std::cout << "ClockRoundScheduler: all assertions passed\n";
}
