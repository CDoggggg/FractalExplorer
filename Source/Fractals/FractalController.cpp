#include "FractalController.h"

bool FractalController::GoToNextIteration() {
    const bool returnVal = currentIteration <= maxNumberOfIterations;

    if (currentIteration <= maxNumberOfIterations) {
        currentIteration++;
        UpdateNumberOfVertexGroups();
    }

    return returnVal;
}

bool FractalController::GoToPreviousIteration() {
    const bool returnVal = currentIteration != 0;

    if (currentIteration != 0) {
        currentIteration--;
        UpdateNumberOfVertexGroups();
    }

    return returnVal;
}

int FractalController::GetNumberOfVertexGroups() const {
    return numberOfVertexGroups;
}