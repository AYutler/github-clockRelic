#include "TurnManager.hpp"

#include "../model/ElementRules.hpp"
#include "../model/Unit.hpp"

#include <algorithm>
#include <vector>

std::vector<Unit*> TurnManager::buildOrder(const std::vector<Unit*>& units, int round) {
    (void)round;

    std::vector<Unit*> order;
    for (std::size_t i = 0; i < units.size(); ++i) {
        if (units[i] != nullptr && units[i]->alive()) {
            order.push_back(units[i]);
        }
    }

    std::sort(order.begin(), order.end(), [round](Unit* left, Unit* right) {
        bool leftAscend = left->hasAscendPriority(round);
        bool rightAscend = right->hasAscendPriority(round);
        if (leftAscend != rightAscend) {
            return leftAscend;
        }

        int leftPriority = ElementRules::priority(left->element());
        int rightPriority = ElementRules::priority(right->element());
        if (leftPriority != rightPriority) {
            return leftPriority < rightPriority;
        }

        if (left->side() != right->side()) {
            return left->side() == Side::PLAYER;
        }

        return left->position() < right->position();
    });

    return order;
}
