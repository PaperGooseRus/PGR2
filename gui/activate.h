#ifndef ACTIVATE_H
#define ACTIVATE_H

#include <gtk/gtk.h>

/**
 * \brief   Колбэк активации GTK4-приложения: создаёт и отображает главное окно.
 * \param   _application Указатель на GtkApplication, к которому относится колбэк.
 * \param   user_data    Пользовательские данные, переданные при подключении сигнала
 *                       (не используются).
 */
void activate(GtkApplication *_application, gpointer user_data);

#endif // ACTIVATE_H