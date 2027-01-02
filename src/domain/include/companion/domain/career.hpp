#pragma once

#include "companion/domain/characteristic.hpp"
#include "companion/domain/per_characteristic.hpp"

#include <string>

namespace companion::domain {

/// How far a career lets each characteristic be raised (2eCore p. 27).
class AdvanceScheme {
  public:
    /// @param amount as the book prints it: 20 for "+20%", 2 for "+2"
    /// @throws std::invalid_argument if it is negative or not a whole number of advances
    void set(Characteristic characteristic, int amount);

    /// The same as a number of advances: "+20%" is 4. 0 if the career doesn't offer any.
    [[nodiscard]] int advances(Characteristic characteristic) const;

  private:
    PerCharacteristic<int> m_advances;
};

struct Career {
    std::string name;
    AdvanceScheme scheme;
};

} // namespace companion::domain
