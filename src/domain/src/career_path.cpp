#include "companion/domain/career_path.hpp"

#include <algorithm>
#include <utility>

namespace companion::domain {

CareerPath::CareerPath(Career first) {
    enter(std::move(first));
}

void CareerPath::enter(Career next) {
    m_careers.push_back(std::move(next));
}

const Career &CareerPath::current() const {
    return m_careers.back();
}

const std::vector<Career> &CareerPath::careers() const {
    return m_careers;
}

int CareerPath::advancesLeft(const Profile &profile, Characteristic characteristic) const {
    int allowed = 0;
    for (const Career &career : m_careers) {
        allowed = std::max(allowed, career.scheme.advances(characteristic));
    }
    return std::max(allowed - profile.advancesTaken(characteristic), 0);
}

} // namespace companion::domain
