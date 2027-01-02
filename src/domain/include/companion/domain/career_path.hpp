#pragma once

#include "companion/domain/career.hpp"
#include "companion/domain/characteristic.hpp"
#include "companion/domain/profile.hpp"

#include <vector>

namespace companion::domain {

/// The careers a character has had, oldest first, and what they allow together.
class CareerPath {
  public:
    /// Every character starts in a career, so a path can't be empty.
    explicit CareerPath(Career first);

    /// Goes on to another career. Exits, trappings and XP are checked elsewhere.
    void enter(Career next);

    [[nodiscard]] const Career &current() const;
    [[nodiscard]] const std::vector<Career> &careers() const;

    /// How many more advances this character may buy in a characteristic. In a new career
    /// the higher of the old and the new scheme counts, one characteristic at a time
    /// (2eCore p. 28). 0 if he has as many as allowed, or more.
    [[nodiscard]] int advancesLeft(const Profile &profile, Characteristic characteristic) const;

  private:
    std::vector<Career> m_careers;
};

} // namespace companion::domain
