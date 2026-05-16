#ifndef XORGATE_H
#define XORGATE_H

#include "gate.h"

class XorGate : public Gate
{
public:
    GateType getType() const override
    {
        return GateType::XOR;
    }

    int getRequiredInputs() override
    {
        return 2;
    }

    void computeLogic() override
    {
        if (!validateInputs())
        {
            output.state = false;
            return;
        }

        output.state =
            inputs[0]->state ^ inputs[1]->state;
    }
};

#endif