#ifndef WELCOMEHUB_DB_H
#define WELCOMEHUB_DB_H

#include <stddef.h>

/* Read the Welcome Hub visible flag. Returns 0 on success. */
int welcomehub_get_visible(const char *database_path, int *visible,
                           char *error_message, size_t error_message_size);

/* Set the visible flag in every tbl_iconinfo_* table. Returns 0 on success.
 *
 * visible = 1 also installs the keep-visible triggers (see below) so the flag
 * survives the console rewriting the row; visible = 0 removes them first, so the
 * console's own behaviour is untouched while the hub is switched off. */
int welcomehub_set_visible(const char *database_path, int visible,
                           char *error_message, size_t error_message_size);

/* Are the keep-visible triggers installed on every user's icon table?
 * Sets *armed to 1 or 0. Returns 0 on success. */
int welcomehub_get_armed(const char *database_path, int *armed,
                         char *error_message, size_t error_message_size);

/* One-time fix: make sure the Welcome Hub entries exist, and, when the hub is
 * switched on, repair it for every user and (re)install the keep-visible triggers.
 * If tables_changed is not NULL it receives how many users' rows were switched
 * from hidden to visible (Home only lists the hub after SceShellUI restarts, see
 * shellui.h). Returns 0 on success. */
int welcomehub_activate(const char *database_path, char *error_message, size_t error_message_size,
                        int *tables_changed);

#endif
