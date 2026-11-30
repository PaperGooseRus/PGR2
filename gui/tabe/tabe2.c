#include "tabe2.h"
#include "table.h"
#include "system.h"

/**
 * \brief   Создаёт и наполняет данными вкладку "Информация о системе".
 * \return  Указатель на виджет-таблицу с данными о системе.
 */
GtkWidget* create_filling_tab2(void) {
    // Заголовки столбцов таблицы — первый ряд GtkGrid.
    // Массив строк передаётся в table_create(), который создаёт GtkGrid
    // и размещает эти заголовки в нулевой строке с CSS-классом "heading".
    // G_N_ELEMENTS() вычисляет количество элементов массива на этапе компиляции
    // (sizeof(массив) / sizeof(элемент)), поэтому отдельная переменная
    // с числом столбцов не нужна — это защищает от рассинхронизации при
    // добавлении/удалении заголовка.
    const char* colums[] = {
        "ИНСТРУМЕНТ",
        "ВЕРСИЯ",
        "ПУТЬ",
        "ВКЛЮЧЕНИЕ В PATH"
    };

    // Создаём таблицу. Внутри table_create() также сохраняет в объекте GtkGrid
    // служебное состояние (количество столбцов и номер следующей свободной
    // строки), чтобы table_add_row() могла добавлять строки без повторной
    // передачи числа столбцов.
    GtkWidget *table_ = table_create(colums, G_N_ELEMENTS(colums));

    // Данные первой строки: GCC.
    // Массив соответствует столбцам таблицы по порядку и длине:
    // инструмент, версия, путь установки, признак наличия в PATH.
    const char *row1_[] = {
        "GCC",
        system_get_version("gcc"),
        system_get_path("gcc"),
        (system_check_program("gcc") == TRUE) ? "TRUE" : "FALSE"
    };
    
    const char *row2_[] = {
        "G++",
        system_get_version("g++"),
        system_get_path("g++"),
        (system_check_program("g++") == TRUE) ? "TRUE" : "FALSE"
    };

    const char *row3_[] = {
        "GIT",
        system_get_version("git"),
        system_get_path("git"),
        (system_check_program("git") == TRUE) ? "TRUE" : "FALSE"
    };

    const char *row4_[] = {
        "PYTHON",
        system_get_version("python"),
        system_get_path("python"),
        (system_check_program("python") == TRUE) ? "TRUE" : "FALSE"
    };

    const char *row5_[] = {
        "CALNG",
        system_get_version("clang"),
        system_get_path("clang"),
        (system_check_program("clang")) ? "TRUE" : "FALSE"
    };

    // Добавляем строки в таблицу. table_add_row() создаёт по ячейке-метке
    // на каждый столбец и размещает их в очередной свободной строке GtkGrid,
    // увеличивая внутренний счётчик next_row. Вызывать в произвольном порядке
    // нельзя: строки добавляются последовательно, сверху вниз.
    table_add_row(table_, row1_);
    table_add_row(table_, row2_);
    table_add_row(table_, row3_);
    table_add_row(table_, row4_);
    table_add_row(table_, row5_);

    // Возвращаем готовую таблицу. Владение переходит к вызывающему
    // (create_page() → create_notebook() → activate()), который поместит
    // её на вкладку notebook. Отдельно освобождать table_ не нужно —
    // это сделает контейнер-владелец при уничтожении.
    return table_;
}