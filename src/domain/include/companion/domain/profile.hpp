#pragma once

#include "companion/domain/characteristic.hpp"

#include <array>
#include <string>
#include <vector>

namespace companion::domain {

/// A permanent change that isn't an advance, for example from a talent. The source says
/// where it comes from, so that the sheet can explain a number.
struct Modifier {
    int amount = 0;
    std::string source;
};

/// A character's characteristics. Keeps what was rolled, bought and given apart, and works
/// out the current values from them. A new profile has 0 everywhere.
class Profile {
  public:
    /// Sets the value from character creation. Advances and modifiers stay as they are.
    /// @throws std::invalid_argument if the value is negative
    void setStarting(Characteristic characteristic, int value);

    /// Adds one advance. Whether the career allows it, and the XP, are checked elsewhere.
    void takeAdvance(Characteristic characteristic);

    void addModifier(Characteristic characteristic, Modifier modifier);

    [[nodiscard]] int starting(Characteristic characteristic) const;
    [[nodiscard]] int advancesTaken(Characteristic characteristic) const;
    [[nodiscard]] const std::vector<Modifier> &modifiers(Characteristic characteristic) const;

    /// Starting value + advances + modifiers, but never below 0.
    [[nodiscard]] int current(Characteristic characteristic) const;

    /// The tens digit of current Strength: S 38 gives 3 (2eCore p. 18).
    [[nodiscard]] int strengthBonus() const;
    /// The tens digit of current Toughness (2eCore p. 18).
    [[nodiscard]] int toughnessBonus() const;

  private:
    struct Entry {
        int starting = 0;
        int advances = 0;
        std::vector<Modifier> modifiers;
    };

    [[nodiscard]] Entry &entry(Characteristic characteristic);
    [[nodiscard]] const Entry &entry(Characteristic characteristic) const;

    std::array<Entry, characteristicCount> m_entries;
};

} // namespace companion::domain
