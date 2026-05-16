#ifndef NANDGATE_H
#define NANDGATE_H

#include "gate.h"

class NandGate : public Gate
{
public:
    GateType getType() const override { return GateType::NAND; }
    int getRequiredInputs() override { return 2; }

    void computeLogic() override
    {
        if (!validateInputs())
        {
            output.state = false;
            return;
        }

        bool andResult = inputs[0]->state && inputs[1]->state;

        output.state = !andResult; // AND + NOT
    }
};

#endif