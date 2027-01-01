#pragma once

#include <cstddef>
#include <cstdint>

namespace companion::domain {

/// Everything in a character's profile that can be raised with an advance. Strength and
/// Toughness Bonus are missing on purpose: they always follow S and T. So are Insanity
/// and Fate Points, which are gained and spent in play (2eCore pp. 17-18, 27).
enum class Characteristic : std::uint8_t {
    WeaponSkill,
    BallisticSkill,
    Strength,
    Toughness,
    Agility,
    Intelligence,
    WillPower,
    Fellowship,
    Attacks,
    Wounds,
    Movement,
    Magic,
};

/// Must follow the last entry above.
inline constexpr std::size_t characteristicCount =
    static_cast<std::size_t>(Characteristic::Magic) + 1;

/// The Main Profile goes from 0 to 100, the Secondary Profile usually from 0 to 10
/// (2eCore p. 17).
[[nodiscard]] constexpr bool isInMainProfile(Characteristic characteristic) noexcept {
    return characteristic <= Characteristic::Fellowship;
}

/// What one advance adds: 5 in the Main Profile, 1 in the Secondary (2eCore p. 27).
[[nodiscard]] constexpr int advanceStep(Characteristic characteristic) noexcept {
    return isInMainProfile(characteristic) ? 5 : 1;
}

} // namespace companion::domain
