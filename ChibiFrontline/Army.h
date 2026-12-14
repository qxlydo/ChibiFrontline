#pragma once
#include <vector>
#include <memory>
#include <SDL3/SDL.h>
#include "Unit.h"

class Army
{
public:
    Army() = default;

    void addToReserve(std::unique_ptr<Unit> unit) {
        reserve.push_back(std::move(unit));
    }

    void deployFromReserve() {
        if (reserve.empty())
            return;

        activeUnits.push_back(std::move(reserve.front()));
        reserve.erase(reserve.begin());
    }

    void update(float deltaTime) {
        for (const auto& u : activeUnits) {
            if (u) u->update(deltaTime);
        }
    }

    void draw() {
        for (const auto& u : activeUnits) {
            if (u) u->draw();
        }
    }

    void checkStopDistance(Unit* targetBase, float stopDistance) {
        if (!targetBase) return;

        float baseLeftEdge = targetBase->getDest().x;

        for (const auto& u : activeUnits) {
            if (!u) continue;

            float unitRightEdge = u->getDest().x + u->getDest().w;
            float distance = baseLeftEdge - unitRightEdge;

            if (distance <= stopDistance)
                u->setSpeed(0);
        }
    }

private:
    std::vector<std::unique_ptr<Unit>> reserve;
    std::vector<std::unique_ptr<Unit>> activeUnits;
    std::vector<std::unique_ptr<Unit>> enemyUnits;
};
