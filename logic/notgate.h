#ifndef NOTGATE_H
#define NOTGATE_H

#include "gate.h"

class NotGate : public Gate
{
public:
    GateType getType() const override { return GateType::NOT; }
    int getRequiredInputs() override  { return 1; }

    void computeLogic() override
    {
        if (!validateInputs()) { output.state = false; return; }
        output.state = !inputs[0]->state;
    }
};

#endif