#ifndef XNORGATE_H
#define XNORGATE_H

#include "gate.h"

class XnorGate : public Gate
{
public:
    GateType getType() const override
    {
        return GateType::XNOR;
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
            !(inputs[0]->state ^
              inputs[1]->state);
    }
};

#endif