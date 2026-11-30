#ifndef TABLE_H
#define TABLE_H

#include <gtk/gtk.h>

/**
 * \brief   Создаёт таблицу на основе GtkGrid с заголовками столбцов.
 * \param   column_names Массив строк-заголовков столбцов.
 * \param   n_columns    Количество столбцов (длина column_names).
 * \return  Указатель на созданный GtkGrid либо NULL при некорректных аргументах.
 */
GtkWidget *table_create(const char *const column_names[], guint n_columns);

/**
 * \brief   Добавляет строку данных в таблицу.
 * \param   table  Виджет GtkGrid, созданный через table_create().
 * \param   values Массив строк-значений длиной не меньше числа столбцов таблицы.
 * \return  TRUE при успешном добавлении, FALSE при некорректных аргументах
 *          или отсутствии состояния таблицы.
 */
gboolean table_add_row(GtkWidget *table, const char *const values[]);

#endif // TABLE_H