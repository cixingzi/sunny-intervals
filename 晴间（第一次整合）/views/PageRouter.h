#pragma once

class AbstractGameView;

/** 应用内页面编号。 */
enum class PageId {
    Home = 0,
    Todo = 1,
    Calendar = 2,
    Focus = 3,
    TimeDetail = 4,
    Report = 5,
    Notes = 6,
    Knowledge = 7,
    Settings = 8,
    EventPicker = 9,
    KnowledgeCatalog = 10,
    Ledger = 11,
    RelatedTodo = 12,
    SevenDay = 13
};

/** 按编号创建页面对象；调用方把返回值交给 changeView。 */
AbstractGameView* createPage(PageId id);
