#pragma once

namespace companion::domain {

/// Half of a characteristic, rounded up. Used when a character tries a basic skill he
/// hasn't learned: S 31 gives 16 (2eCore pp. 88-89).
/// @param value a characteristic, 0 or more
[[nodiscard]] constexpr int halfRoundedUp(int value) noexcept {
    return value / 2 + value % 2;
}

} // namespace companion::domain
