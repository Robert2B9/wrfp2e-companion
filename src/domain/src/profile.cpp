#include "companion/domain/profile.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace companion::domain {

void Profile::setStarting(Characteristic characteristic, int value) {
    if (value < 0) {
        throw std::invalid_argument("A starting characteristic can't be negative");
    }
    entry(characteristic).starting = value;
}

void Profile::takeAdvance(Characteristic characteristic) {
    ++entry(characteristic).advances;
}

void Profile::addModifier(Characteristic characteristic, Modifier modifier) {
    entry(characteristic).modifiers.push_back(std::move(modifier));
}

int Profile::starting(Characteristic characteristic) const {
    return entry(characteristic).starting;
}

int Profile::advancesTaken(Characteristic characteristic) const {
    return entry(characteristic).advances;
}

const std::vector<Modifier> &Profile::modifiers(Characteristic characteristic) const {
    return entry(characteristic).modifiers;
}

int Profile::current(Characteristic characteristic) const {
    const Entry &values = entry(characteristic);

    int total = values.starting + values.advances * advanceStep(characteristic);
    for (const Modifier &modifier : values.modifiers) {
        total += modifier.amount;
    }
    return std::max(total, 0);
}

int Profile::strengthBonus() const {
    return current(Characteristic::Strength) / 10;
}

int Profile::toughnessBonus() const {
    return current(Characteristic::Toughness) / 10;
}

Profile::Entry &Profile::entry(Characteristic characteristic) {
    return m_entries.at(static_cast<std::size_t>(characteristic));
}

const Profile::Entry &Profile::entry(Characteristic characteristic) const {
    return m_entries.at(static_cast<std::size_t>(characteristic));
}

} // namespace companion::domain
