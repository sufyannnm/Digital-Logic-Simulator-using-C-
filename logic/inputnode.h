#ifndef INPUTNODE_H
#define INPUTNODE_H

#include "gate.h"

class InputNode : public Gate
{
public:
    InputNode()
    {
        output.state = false;
    }

    GateType getType() const override
    {
        return GateType::INPUT;
    }

    int getRequiredInputs() override
    {
        return 0;
    }

    void computeLogic() override
    {
        // output already forced manually
    }

    void setValue(bool v)
    {
        output.state = v;
    }

    bool value() const
    {
        return output.state;
    }
};

#endif