#include "PageRouter.h"

#include "pages/CalendarPage.h"
#include "pages/EventPickerPage.h"
#include "pages/GamePage.h"
#include "pages/HomePage.h"
#include "pages/KnowledgeCatalogPage.h"
#include "pages/KnowledgePage.h"
#include "pages/LedgerPage.h"
#include "pages/NotesPage.h"
#include "pages/RelatedTodoPage.h"
#include "pages/SevenDayPage.h"
#include "pages/ResultPage.h"
#include "pages/SettingsPage.h"
#include "pages/TimeDetailPage.h"
#include "pages/TodoPage.h"

AbstractGameView* createPage(PageId id) {
    switch (id) {
    case PageId::Home:
        return new HomePage();
    case PageId::Todo:
        return new TodoPage();
    case PageId::Calendar:
        return new CalendarPage();
    case PageId::Focus:
        return new GamePage();
    case PageId::TimeDetail:
        return new TimeDetailPage();
    case PageId::Report:
        return new ResultPage();
    case PageId::Notes:
        return new NotesPage();
    case PageId::Knowledge:
        return new KnowledgePage();
    case PageId::Settings:
        return new SettingsPage();
    case PageId::EventPicker:
        return new EventPickerPage();
    case PageId::KnowledgeCatalog:
        return new KnowledgeCatalogPage();
    case PageId::Ledger:
        return new LedgerPage();
    case PageId::RelatedTodo:
        return new RelatedTodoPage();
    case PageId::SevenDay:
        return new SevenDayPage();
    }
    return new HomePage();
}
