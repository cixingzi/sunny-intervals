#include <easyx.h>

#include "AbstractGameView.h"
#include "../global/GameRunTimeData.h"

void AbstractGameView::onEnter() {
    init();
    status = ViewStatus::ON_UPDATE;
}

void AbstractGameView::update(long long dlt) {
    BeginBatchDraw();
    cleardevice();
    draw(dlt);
    EndBatchDraw();
}

void AbstractGameView::onExit() {
    status = ViewStatus::NONE;
    if (nextView != nullptr) {
        runtimeData.changeView(nextView);
    }
}

ViewStatus AbstractGameView::getStatus() const {
    return status;
}

void AbstractGameView::applyViewChange(AbstractGameView* view) {
    nextView = view;
    status = ViewStatus::ON_EXIT;
}

void AbstractGameView::changeView(AbstractGameView* view) {
    runtimeData.requestViewChange(view);
}
