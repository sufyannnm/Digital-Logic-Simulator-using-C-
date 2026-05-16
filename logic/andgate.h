#ifndef ANDGATE_H      // Header guard start
#define ANDGATE_H

#include "gate.h"      // Includes base Gate class

// AND logic gate derived from Gate base class
class AndGate : public Gate
{
public:
    // Returns type of gate
    GateType getType() const override
    {
        return GateType::AND;
    }

    // AND gate requires 2 inputs
    int getRequiredInputs() override
    {
        return 2;
    }

    // Computes AND logic operation
    void computeLogic() override
    {
        // If inputs are invalid, output LOW
        if (!validateInputs())
        {
            output.state = false;
            return;
        }

        // Output HIGH only if both inputs are HIGH
        output.state =
            inputs[0]->state &&
            inputs[1]->state;
    }
};

#endif // ANDGATE_H