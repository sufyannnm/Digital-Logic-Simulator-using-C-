#ifndef ORGATE_H
#define ORGATE_H

#include "gate.h"

class OrGate : public Gate
{
public:
    GateType getType() const override { return GateType::OR; }
    int getRequiredInputs() override  { return 2; }

    void computeLogic() override
    {
        if (!validateInputs()) { output.state = false; return; }
        output.state = inputs[0]->state || inputs[1]->state;
    }
};

#endif