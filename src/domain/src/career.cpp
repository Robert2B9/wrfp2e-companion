#include "companion/domain/career.hpp"

#include <stdexcept>

namespace companion::domain {

void AdvanceScheme::set(Characteristic characteristic, int amount) {
    const int step = advanceStep(characteristic);
    if (amount < 0 || amount % step != 0) {
        throw std::invalid_argument("An advance scheme needs a whole number of advances");
    }
    m_advances.at(characteristic) = amount / step;
}

int AdvanceScheme::advances(Characteristic characteristic) const {
    return m_advances.at(characteristic);
}

} // namespace companion::domain
