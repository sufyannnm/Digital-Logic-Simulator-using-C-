#ifndef OUTPUTNODE_H
#define OUTPUTNODE_H

#include "gate.h"

class OutputNode : public Gate
{
public:
    GateType getType() const override
    {
        return GateType::OUTPUT;
    }
    int getRequiredInputs() override
    {
        return 1;
    }
    void computeLogic() override
    {
        if (!validateInputs())
        {
            output.state = false;
            return;
        }
        output.state = inputs[0]->state;
    }
};

#endif