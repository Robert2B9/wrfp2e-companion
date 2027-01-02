#pragma once

#include "companion/domain/characteristic.hpp"

#include <array>

namespace companion::domain {

/// One value of type T for each characteristic.
template <typename T> class PerCharacteristic {
  public:
    [[nodiscard]] T &at(Characteristic characteristic) {
        return m_values.at(static_cast<std::size_t>(characteristic));
    }
    [[nodiscard]] const T &at(Characteristic characteristic) const {
        return m_values.at(static_cast<std::size_t>(characteristic));
    }

  private:
    std::array<T, characteristicCount> m_values{};
};

} // namespace companion::domain
