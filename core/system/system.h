/** @file system.h
 *  @brief Выполнение команд Windows и диагностика инструментов.
 */
#ifndef SYSTEM_H
#define SYSTEM_H
#include <stdbool.h>
#include <stdlib.h>

/** @brief Выполняет команду и дописывает её вывод в лог-файл.
 *
 *  Команда запускается через cmd.exe без консольного окна; вывод (stdout+stderr)
 *  дописывается в конец файла вместе с самой командой и кодом завершения.
 *
 *  @param[in] command  Команда для cmd.exe.
 *  @param[in] log_file Путь к лог-файлу (открывается в режиме дозаписи).
 *  @return    Код завершения команды; -1 при ошибке запуска или записи лога.
 */
int system_run(const char *command, const char *log_file);

/** @brief Возвращает объединённый stdout/stderr команды.
 *
 *  @param[in] command Команда для cmd.exe.
 *  @return    Динамическая строка с выводом (освобождать через free) либо NULL при ошибке.
 */
char *system_get_output(const char *command);

/** @brief Проверяет, доступен ли инструмент в PATH.
 *
 *  @param[in] program Имя инструмента (например, "gcc").
 *  @return    true, если инструмент найден в PATH.
 */
bool system_check_program(const char *program);

/** @brief Возвращает версию инструмента.
 *
 *  Для GCC/G++ используется -dumpfullversion -dumpversion, для остальных — --version;
 *  берётся первая строка вывода.
 *
 *  @param[in] program Имя инструмента (например, "gcc").
 *  @return    Динамическая строка с версией (освобождать через free) либо NULL при ошибке.
 */
char *system_get_version(const char *program);

/** @brief Возвращает полный путь к инструменту из PATH.
 *
 *  Поиск выполняется через where.exe.
 *
 *  @param[in] program Имя инструмента (например, "gcc").
 *  @return    Динамическая строка с путём (освобождать через free) либо NULL, если не найден.
 */
char *system_get_path(const char *program);

#endif // SYSTEM_H