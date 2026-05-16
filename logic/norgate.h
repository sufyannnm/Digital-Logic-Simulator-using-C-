#ifndef NORGATE_H
#define NORGATE_H

#include "gate.h"

class NorGate : public Gate
{
public:
    GateType getType() const override
    {
        return GateType::NOR;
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
            !(inputs[0]->state ||
              inputs[1]->state);
    }
};

#endif