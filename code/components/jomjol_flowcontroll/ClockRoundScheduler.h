#pragma once

#include <cstdint>

// Pure wall-clock scheduling logic. Time values are Unix milliseconds.
// A round already in progress is never interrupted or replayed.
class ClockRoundScheduler {
public:
    ClockRoundScheduler(int64_t intervalMs, int64_t offsetMs)
        : interval_(intervalMs > 0 ? intervalMs : 60000),
          offset_(offsetMs >= 0 && offsetMs < interval_ ? offsetMs : 0) {}

    void beginWait() {
        next_ = 0;
        previous_ = 0;
    }

    // First poll always selects the next future boundary. A late wakeup
    // within the grace window is accepted; older missed slots are skipped.
    bool poll(int64_t nowMs) {
        if (next_ == 0 || nowMs < previous_) {
            next_ = nextAfter(nowMs);
        }
        previous_ = nowMs;
        if (nowMs < next_) return false;
        if (nowMs - next_ > kLateGraceMs) {
            next_ = nextAfter(nowMs);
            return false;
        }
        lastBoundary_ = next_;
        next_ = 0;
        return true;
    }

    int64_t nextBoundaryMs() const { return next_; }

private:
    static constexpr int64_t kLateGraceMs = 2000;
    const int64_t interval_;
    const int64_t offset_;
    int64_t next_ = 0;
    int64_t previous_ = 0;
    int64_t lastBoundary_ = 0;

    int64_t nextAfter(int64_t nowMs) {
        // If the RTC was far ahead and NTP corrects it backwards, rebase
        // instead of stopping readings for hours. Small corrections cannot
        // repeat the most recently executed automatic boundary.
        if (lastBoundary_ != 0 && nowMs < lastBoundary_ - interval_) {
            lastBoundary_ = 0;
        }
        const int64_t phase = ((nowMs - offset_) % interval_ + interval_) % interval_;
        const int64_t candidate = nowMs + interval_ - phase;
        return lastBoundary_ != 0 && candidate <= lastBoundary_
            ? lastBoundary_ + interval_ : candidate;
    }
};
