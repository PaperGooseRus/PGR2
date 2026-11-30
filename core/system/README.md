# Системный модуль

Windows API, без зависимости от GTK. Все функции синхронные. `char *` освобождается через `free()`.

```c
char *version = system_get_version("gcc");
char *path = system_get_path("gcc");
bool found = system_check_program("gcc");
const char *row[] = {"GCC", version ? version : "N/A", path ? path : "N/A", found ? "TRUE" : "FALSE"};
table_add_row(table_, row);
free(version);
free(path);
```

`system_get_output("gcc --version")` возвращает stdout и stderr даже при ошибке команды. `system_run` возвращает код завершения и дописывает журнал. Команды должны быть доверенными. `where.exe` ищет в PATH текущего процесса, включая изменения main.bat. Версии иных инструментов зависят от поддержки --version. Прямой запуск рассчитан на EXE, не BAT/CMD. Используется ANSI Windows API, поэтому пути вне текущей кодовой страницы и кодировка вывода требуют отдельной обработки. Длительные команды блокируют вызывающий поток; таймаута нет.
