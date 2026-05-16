#ifndef CONNECTION_H      // Header guard start
#define CONNECTION_H

#include "gate.h"         // Includes Gate class definition

// Represents a wire/connection between two gates
struct Connection
{
    Gate* fromGate;       // Source gate (output comes from here)
    Gate* toGate;         // Destination gate (input goes here)

    // Which input of destination gate to connect to
    int toInputIndex;

    // Applies the connection
    void apply()
    {
        // Connect source gate's output pin
        // to destination gate's input pin
        toGate->connectInput(
            toInputIndex,
            fromGate->getOutputPin()
        );
    }
};

#endif // CONNECTION_H