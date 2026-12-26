#include "GameRunTimeData.h"
#include "../views/AbstractGameView.h"

GameRunTimeData runtimeData;

AbstractGameView* GameRunTimeData::getCurrView() const {
    return currView;
}

void GameRunTimeData::changeView(AbstractGameView* nextView) {
    if (currView != nullptr) {
        if (retiredView != nullptr) {
            delete retiredView;
        }
        retiredView = currView;
    }
    currView = nextView;
}

void GameRunTimeData::requestViewChange(AbstractGameView* nextView) {
    if (nextView == nullptr) {
        return;
    }
    AbstractGameView* previous = pendingView.exchange(nextView);
    if (previous != nullptr && previous != nextView) {
        delete previous;
    }
}

AbstractGameView* GameRunTimeData::takePendingView() {
    return pendingView.exchange(nullptr);
}

void GameRunTimeData::cleanupRetiredView() {
    if (retiredView != nullptr) {
        delete retiredView;
        retiredView = nullptr;
    }
}
