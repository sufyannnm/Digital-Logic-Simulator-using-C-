#ifndef GATE_H          // Header guard start
#define GATE_H

#include <vector>       // For std::vector
#include "pin.h"        // Includes Pin class

// Types of logic gates supported
enum class GateType
{
    AND,
    OR,
    NOT,
    XOR,
    XNOR,
    NAND,
    NOR,
    INPUT,
    OUTPUT
};

class Gate
{
protected:
    std::vector<Pin*> inputs; // Input pin connections
    Pin output;               // Output pin of gate

public:
    virtual ~Gate() {} // Virtual destructor for proper cleanup

    // Pure virtual functions to be implemented by derived gates
    virtual void computeLogic() = 0;
    virtual int getRequiredInputs() = 0;
    virtual GateType getType() const = 0;

    // Checks if required number of inputs are connected
    bool validateInputs()
    {
        return (int)inputs.size() == getRequiredInputs();
    }

    // Connects a pin to a given input index
    void connectInput(int index, Pin* pin)
    {
        // Resize vector if index exceeds current size
        if (index >= (int)inputs.size())
            inputs.resize(index + 1, nullptr);

        inputs[index] = pin;
    }

    // Sets all input pins at once
    void setInputs(const std::vector<Pin*>& in)
    {
        inputs = in;
    }

    // Returns pointer to output pin
    Pin* getOutputPin()
    {
        return &output;
    }

    // Returns pointer to a specific input pin
    Pin* getInputPin(int index)
    {
        if (index < (int)inputs.size())
            return inputs[index];

        return nullptr; // Invalid index
    }

    // Returns current number of input slots
    int getInputCount()
    {
        return (int)inputs.size();
    }
};

#endif // GATE_H