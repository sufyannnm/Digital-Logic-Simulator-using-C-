#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <functional>
#include "gate.h"

class Simulator
{
public:
    void addGate(Gate* gate)
    {
        gates.push_back(gate);
    }

    void simulate()
    {
        for (Gate* g : topologicalSort())
            g->computeLogic();
    }
    void clear()
    {
        gates.clear();
    }
private:
    std::vector<Gate*> gates;

    std::vector<Gate*> topologicalSort()
    {
        std::vector<Gate*> result;
        std::unordered_set<Gate*> visited;
        std::unordered_map<Pin*, Gate*> pinOwner;

        for (Gate* g : gates)
            pinOwner[g->getOutputPin()] = g;

        std::function<void(Gate*)> visit = [&](Gate* g)
        {
            if (visited.count(g)) return;
            visited.insert(g);

            for (int i = 0; i < g->getInputCount(); i++)
            {
                Pin* p = g->getInputPin(i);
                if (p && pinOwner.count(p))
                    visit(pinOwner[p]);
            }

            result.push_back(g);
        };

        for (Gate* g : gates)
            visit(g);

        return result;
    }

};

#endif