#include "ui/RefreshPolicy.h"

namespace ui {

RefreshPolicy::Action RefreshPolicy::decide(bool changed, uint32_t nowMs) {
  if (changed) {
    lastChangeMs_ = nowMs;
    // A count beyond the limit (fullEvery 0 or 1) means every change is a full refresh.
    const uint16_t limit = typing_ ? config_.typingFullEvery : config_.fullEvery;
    if (++partials_ >= limit) return full(nowMs);
    return Action::Partial;
  }
  // Typing paused: clear the ghosts now rather than in the middle of a sentence.
  if (typing_ && partials_ >= config_.settleAfter && static_cast<uint32_t>(nowMs - lastChangeMs_) >= config_.settleMs)
    return full(nowMs);
  if (config_.maxStaticMs != 0 && static_cast<uint32_t>(nowMs - lastFullMs_) >= config_.maxStaticMs) return full(nowMs);
  return Action::None;
}

}  // namespace ui
